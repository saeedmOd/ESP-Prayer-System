"""Small numpy software renderer for Room Mini preview images.

Rasterizes a triangle mesh exported from FreeCAD with per-vertex normals,
then shades it with a key light + shadow map, fill/rim lights, screen-space
ambient occlusion, a studio environment for metal reflections, a soft ground
shadow, filmic tone mapping and 2x supersampling.
"""
import json
import math

import numpy as np
from PIL import Image, ImageFilter

MATERIALS = {
    # name: (srgb colour, roughness, metallic, emissive)
    "pla": ((0.88, 0.84, 0.76), 0.65, 0.0, 0.0),
    "pla_inner": ((0.80, 0.77, 0.70), 0.70, 0.0, 0.0),
    "bezel": ((0.09, 0.09, 0.10), 0.45, 0.0, 0.0),
    "pcb": ((0.04, 0.30, 0.13), 0.28, 0.0, 0.0),
    "pcb_black": ((0.05, 0.05, 0.05), 0.30, 0.0, 0.0),
    "pcb_blue": ((0.05, 0.15, 0.40), 0.30, 0.0, 0.0),
    "rubber": ((0.045, 0.045, 0.05), 0.80, 0.0, 0.0),
    "steel": ((0.78, 0.78, 0.80), 0.22, 1.0, 0.0),
    "tin": ((0.84, 0.84, 0.85), 0.16, 1.0, 0.0),
    "gold": ((1.00, 0.78, 0.36), 0.20, 1.0, 0.0),
    "ic": ((0.035, 0.035, 0.04), 0.55, 0.0, 0.0),
    "ferrite": ((0.14, 0.14, 0.15), 0.60, 0.0, 0.0),
    "cap_tan": ((0.62, 0.50, 0.32), 0.50, 0.0, 0.0),
    "res_black": ((0.03, 0.03, 0.03), 0.45, 0.0, 0.0),
    "nylon": ((0.94, 0.93, 0.88), 0.50, 0.0, 0.0),
    "latch": ((0.80, 0.70, 0.50), 0.50, 0.0, 0.0),
    "ffc": ((0.88, 0.62, 0.22), 0.25, 0.0, 0.0),
    "red": ((0.72, 0.06, 0.06), 0.35, 0.0, 0.0),
    "alu_pouch": ((0.83, 0.84, 0.86), 0.35, 0.7, 0.0),
    "label_blue": ((0.12, 0.30, 0.65), 0.50, 0.0, 0.0),
    "kapton": ((0.92, 0.52, 0.08), 0.20, 0.0, 0.0),
    "led_amber": ((1.00, 0.62, 0.10), 0.20, 0.0, 1.5),
    "led_green": ((0.20, 1.00, 0.35), 0.20, 0.0, 1.5),
    "ground": ((0.97, 0.97, 0.97), 0.90, 0.0, 0.0),
    "charcoal": ((0.19, 0.19, 0.20), 0.58, 0.0, 0.0),
    "brass": ((0.93, 0.74, 0.42), 0.25, 1.0, 0.0),
    "brass_dark": ((0.70, 0.55, 0.30), 0.35, 1.0, 0.0),
    "oled_top": ((0.015, 0.015, 0.018), 0.06, 0.0, 0.0),
    "oled_bottom": ((0.015, 0.015, 0.018), 0.06, 0.0, 0.0),
}


def normalize(v):
    return v / np.maximum(np.linalg.norm(v, axis=-1, keepdims=True), 1e-12)


def look_at(eye, target, up=(0.0, 0.0, 1.0)):
    f = normalize(np.asarray(target, float) - np.asarray(eye, float))
    r = normalize(np.cross(f, up))
    u = np.cross(r, f)
    return r, u, f


def load_scene(path):
    data = json.load(open(path))
    v = np.asarray(data["v"], np.float64)
    n = normalize(np.asarray(data["n"], np.float64))
    t = np.asarray(data["t"], np.int64)
    names = sorted(MATERIALS)
    idx = {k: i for i, k in enumerate(names)}
    m = np.asarray([idx[x] for x in data["m"]], np.int32)
    # ground plane
    g = 400.0
    gz = -0.02
    base = len(v)
    gv = np.array([[-g, -g, gz], [g, -g, gz], [g, g, gz], [-g, g, gz]])
    v = np.vstack([v, gv])
    n = np.vstack([n, np.tile([0, 0, 1.0], (4, 1))])
    t = np.vstack([t, [[base, base + 1, base + 2], [base, base + 2, base + 3]]])
    m = np.concatenate([m, [idx["ground"], idx["ground"]]])
    return v, n, t, m, names


def rasterize(px, py, pz, tris, W, H, want_attr=True):
    """px,py: screen coords per vertex, pz: depth (smaller = closer)."""
    depth = np.full((H, W), np.inf, np.float32)
    tri_id = np.full((H, W), -1, np.int32)
    b1 = np.zeros((H, W), np.float32) if want_attr else None
    b2 = np.zeros((H, W), np.float32) if want_attr else None
    X = px[tris]
    Y = py[tris]
    Z = pz[tris]
    xmin = np.clip(np.floor(X.min(1)).astype(int), 0, W - 1)
    xmax = np.clip(np.ceil(X.max(1)).astype(int), 0, W - 1)
    ymin = np.clip(np.floor(Y.min(1)).astype(int), 0, H - 1)
    ymax = np.clip(np.ceil(Y.max(1)).astype(int), 0, H - 1)
    for i in range(len(tris)):
        if xmax[i] < xmin[i] or ymax[i] < ymin[i]:
            continue
        if not np.isfinite(Z[i]).all() or (Z[i] <= 0).any():
            continue
        x0, x1, y0, y1 = xmin[i], xmax[i], ymin[i], ymax[i]
        xs = np.arange(x0, x1 + 1) + 0.5
        ys = np.arange(y0, y1 + 1) + 0.5
        gx, gy = np.meshgrid(xs, ys)
        ax, bx, cx = X[i]
        ay, by, cy = Y[i]
        area = (bx - ax) * (cy - ay) - (cx - ax) * (by - ay)
        if abs(area) < 1e-9:
            continue
        w1 = ((cx - bx) * (gy - by) - (cy - by) * (gx - bx)) / area
        w2 = ((ax - cx) * (gy - cy) - (ay - cy) * (gx - cx)) / area
        w3 = 1.0 - w1 - w2
        inside = (w1 >= -1e-6) & (w2 >= -1e-6) & (w3 >= -1e-6)
        if not inside.any():
            continue
        za, zb, zc = Z[i]
        inv = w1 / za + w2 / zb + w3 / zc
        z = 1.0 / np.maximum(inv, 1e-12)
        sub = depth[y0:y1 + 1, x0:x1 + 1]
        upd = inside & (z < sub)
        if not upd.any():
            continue
        sub[upd] = z[upd]
        tri_id[y0:y1 + 1, x0:x1 + 1][upd] = i
        if want_attr:
            # perspective-correct weights for vertices b and c
            pb = (w2 / zb) * z
            pc = (w3 / zc) * z
            b1[y0:y1 + 1, x0:x1 + 1][upd] = pb[upd]
            b2[y0:y1 + 1, x0:x1 + 1][upd] = pc[upd]
    return depth, tri_id, b1, b2


def aces(x):
    a, b, c, d, e = 2.51, 0.03, 2.43, 0.59, 0.14
    return np.clip((x * (a * x + b)) / (x * (c * x + d) + e), 0, 1)


def render(scene_path, out_path, cam_dir, W=1600, H=1100, ss=2, fov_deg=26.0,
           target=None, dist_scale=1.0, key_dir=(-0.55, 0.65, 1.35), seed=3, debug_path=None, textures=None, pla_names=('pla', 'pla_inner'), ground_level=0.93, style='studio', focus_extra=0.0):
    rng = np.random.default_rng(seed)
    v, n, t, m, names = load_scene(scene_path)
    mat_col = np.array([MATERIALS[k][0] for k in names]) ** 2.2
    mat_rough = np.array([MATERIALS[k][1] for k in names])
    mat_metal = np.array([MATERIALS[k][2] for k in names])
    mat_emit = np.array([MATERIALS[k][3] for k in names])
    ground_id = names.index("ground")
    pla_ids = [names.index(k) for k in pla_names]

    obj = v[:-4]
    lo, hi = obj.min(0), obj.max(0)
    centre = (lo + hi) / 2 if target is None else np.asarray(target, float)
    radius = np.linalg.norm(hi - lo) / 2
    fov = math.radians(fov_deg)
    dist = radius / math.sin(fov / 2) * dist_scale
    d = normalize(np.asarray(cam_dir, float))
    eye = centre + d * dist
    r, u, f = look_at(eye, centre)

    Ws, Hs = W * ss, H * ss
    rel = v - eye
    cx = rel @ r
    cy = rel @ u
    cz = rel @ f
    focal = (Hs / 2) / math.tan(fov / 2)
    with np.errstate(divide="ignore", invalid="ignore"):
        px = Ws / 2 + focal * cx / cz
        py = Hs / 2 - focal * cy / cz
    depth, tri_id, b1, b2 = rasterize(px, py, cz, t, Ws, Hs)
    hit = tri_id >= 0

    # attributes
    tid = np.where(hit, tri_id, 0)
    ia, ib, ic = t[tid, 0], t[tid, 1], t[tid, 2]
    w2 = b1
    w3 = b2
    w1 = 1.0 - w2 - w3
    P = v[ia] * w1[..., None] + v[ib] * w2[..., None] + v[ic] * w3[..., None]
    N = normalize(n[ia] * w1[..., None] + n[ib] * w2[..., None] + n[ic] * w3[..., None])
    V = normalize(eye - P)
    flip = (N * V).sum(-1) < 0
    N[flip] *= -1
    mid = m[tid]

    # ---------- key-light shadow map (orthographic) ----------
    L = normalize(np.asarray(key_dir, float))
    lr, lu, lf = look_at(centre + L * 500, centre)
    sres = 3072
    lx = (v - centre) @ lr
    ly = (v - centre) @ lu
    lz = (v - (centre + L * 500)) @ lf
    span = radius * 1.35
    spx = (lx / span * 0.5 + 0.5) * sres
    spy = (0.5 - ly / span * 0.5) * sres
    # orthographic: depth = lz, perspective-correct math with constant w -> use large offset
    sdepth, _, _, _ = rasterize(spx, spy, lz, t[m != ground_id], sres, sres, want_attr=False)
    P_off = P + N * 0.15
    Pl_x = ((P_off - centre) @ lr / span * 0.5 + 0.5) * sres
    Pl_y = (0.5 - ((P_off - centre) @ lu) / span * 0.5) * sres
    Pl_z = (P_off - (centre + L * 500)) @ lf
    cosl = np.clip((N * L).sum(-1), 0.05, 1.0)
    sbias = 0.12 + 0.25 * np.clip(np.sqrt(1 - cosl ** 2) / cosl, 0, 6)
    shadow = np.zeros(hit.shape, np.float32)
    taps = [(0, 0)] + [(math.cos(a) * rr, math.sin(a) * rr) for rr in (2.0, 4.5) for a in np.linspace(0, 2 * math.pi, 8, endpoint=False)]
    for ox, oy in taps:
        sx = np.clip((Pl_x + ox).astype(int), 0, sres - 1)
        sy = np.clip((Pl_y + oy).astype(int), 0, sres - 1)
        occ = sdepth[sy, sx]
        shadow += (Pl_z - sbias > occ).astype(np.float32)
    lit = 1.0 - shadow / len(taps)
    if debug_path:
        Image.fromarray((np.clip(lit, 0, 1) * 255).astype(np.uint8)).save(debug_path)
        Image.fromarray((np.clip((sdepth - np.nanmin(sdepth[np.isfinite(sdepth)])) / 200, 0, 1) * 255).astype(np.uint8)).save(debug_path.replace('.png', '_smap.png'))

    # ---------- SSAO in world space ----------
    ao = np.zeros(hit.shape, np.float32)
    nsamp = 14
    radius_ao = 2.2
    T1 = normalize(np.cross(N, np.where(np.abs(N[..., 2:3]) < 0.9, [0, 0, 1.0], [1.0, 0, 0])))
    T2 = np.cross(N, T1)
    for s in range(nsamp):
        a = rng.uniform(0, 2 * math.pi)
        z = rng.uniform(0.15, 1.0)
        rad = math.sqrt(1 - z * z)
        scale = radius_ao * (0.25 + 0.75 * ((s + 1) / nsamp) ** 2)
        dirv = (T1 * (math.cos(a) * rad) + T2 * (math.sin(a) * rad) + N * z) * scale
        Q = P + dirv
        rq = Q - eye
        qz = rq @ f
        qx = Ws / 2 + focal * (rq @ r) / qz
        qy = Hs / 2 - focal * (rq @ u) / qz
        ix = np.clip(qx.astype(int), 0, Ws - 1)
        iy = np.clip(qy.astype(int), 0, Hs - 1)
        dz = depth[iy, ix]
        occl = (dz < qz - 0.05) & (qz - dz < radius_ao * 2.5)
        ao += occl.astype(np.float32)
    ao = 1.0 - 0.85 * (ao / nsamp)
    ao_img = Image.fromarray((np.clip(ao, 0, 1) * 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(1.2))
    ao = np.asarray(ao_img).astype(np.float32) / 255.0

    # ---------- shading ----------
    base = mat_col[mid]
    rough = mat_rough[mid][..., None]
    metal = mat_metal[mid][..., None]
    emit = mat_emit[mid][..., None]
    is_pla = np.isin(mid, pla_ids)
    layer = 1.0 - 0.035 * (0.5 + 0.5 * np.sin(2 * math.pi * P[..., 2] / 0.2)) * (np.abs(N[..., 2]) < 0.6)
    base = base * np.where(is_pla, layer, 1.0)[..., None]
    noise = rng.normal(0, 0.012, hit.shape).astype(np.float32)
    base = base * (1.0 + np.where(is_pla, noise, 0.0))[..., None]

    def env(R):
        sky = np.clip(R[..., 2], -1, 1)
        g = 0.5 + 0.5 * sky
        col = 0.18 + 0.95 * g ** 1.6
        soft1 = np.exp(-((R @ normalize(np.array([-0.5, 0.6, 0.75])) - 1.0) ** 2) / 0.004) * 3.5
        soft2 = np.exp(-((R @ normalize(np.array([0.8, -0.2, 0.55])) - 1.0) ** 2) / 0.006) * 2.0
        return (col + soft1 + soft2)[..., None] * np.array([1.0, 0.99, 0.97])

    NdL = np.clip((N * L).sum(-1), 0, 1)
    fillL = normalize(np.array([0.9, -0.5, 0.45]))
    rimL = normalize(np.array([0.2, -1.0, 0.6]))
    NdF = np.clip((N * fillL).sum(-1), 0, 1)
    NdR = np.clip((N * rimL).sum(-1), 0, 1)
    hemi = 0.55 + 0.45 * N[..., 2]
    diffuse_light = (1.9 * NdL * lit + 0.45 * NdF + 0.22 * NdR)[..., None] + (0.36 * hemi * ao)[..., None]
    diffuse = base * (1 - metal) * diffuse_light

    Hh = normalize(L + V)
    NdH = np.clip((N * Hh).sum(-1), 0, 1)[..., None]
    shin = np.clip(2.0 / np.maximum(rough ** 4, 1e-4) - 2.0, 2, 4000)
    VdN = np.clip((V * N).sum(-1), 0, 1)[..., None]
    F0 = 0.04 * (1 - metal) + base * metal
    fres = F0 + (1 - F0) * (1 - VdN) ** 5
    spec = fres * (NdH ** shin) * (shin + 8) / 25.0 * (2.4 * lit[..., None]) * (NdL[..., None] > 0)
    R = normalize(2 * (N * V).sum(-1, keepdims=True) * N - V)
    blur = np.clip(rough * 1.6, 0, 1)
    env_col = env(R) * (1 - blur) + env(N) * blur
    refl = fres * env_col * ao[..., None] * (0.35 + 0.65 * metal)
    col = diffuse + spec + refl * (0.25 + 0.75 * metal) + base * emit
    if textures:
        for tname, (tex, x0, x1, z0, z1, tint, gain) in textures.items():
            tm = hit & (mid == names.index(tname))
            uu = (x1 - P[..., 0]) / (x1 - x0) if x0 < x1 else (P[..., 0] - x1) / (x0 - x1)
            vv = (z1 - P[..., 2]) / (z1 - z0)
            ins = tm & (uu >= 0) & (uu < 1) & (vv >= 0) & (vv < 1)
            th, tw = tex.shape
            ti = np.clip((vv * th).astype(int), 0, th - 1)
            tj = np.clip((uu * tw).astype(int), 0, tw - 1)
            val = np.where(ins, tex[ti, tj], 0.0)
            col = col + (val[..., None] ** 2.2) * np.array(tint) * gain

    # studio background + infinite sweep: ground fades into background
    ys = np.linspace(0, 1, Hs)[:, None]
    bgc = (0.93 - 0.10 * ys) ** 2.2
    bg = np.repeat(np.repeat(bgc[..., None], Ws, axis=1), 3, axis=2) * np.array([1.0, 1.0, 1.0])
    gmask = hit & (mid == ground_id)
    dist_c = np.linalg.norm((P - centre)[..., :2], axis=-1)
    fade = np.clip((dist_c - radius * 0.9) / (radius * 1.6), 0, 1)[..., None]
    ground_col = (ground_level ** 2.2) * (0.35 + 0.65 * lit[..., None]) * (0.55 + 0.45 * ao[..., None])
    out = np.where(hit[..., None], col, bg)
    out = np.where(gmask[..., None], ground_col * (1 - fade) + bg * fade, out)

    if style == 'living':
        from scipy.ndimage import gaussian_filter
        X = P[..., 0]
        Y = P[..., 1]
        g = Y * 1.7 + 2.6 * np.sin(X * 0.013 + Y * 0.05) + 1.3 * np.sin(X * 0.041 + 1.3) + 0.6 * np.sin(X * 0.11 + Y * 0.3)
        rings = (0.5 + 0.5 * np.sin(g)) ** 1.6
        fine = 0.5 + 0.5 * np.sin(X * 1.9 + np.sin(Y * 0.7) * 3.0)
        dark = np.array([0.20, 0.11, 0.06]) ** 2.2
        light = np.array([0.46, 0.29, 0.15]) ** 2.2
        wood = dark + (light - dark) * rings[..., None]
        wood = wood * (0.92 + 0.08 * fine)[..., None]
        sheen = (np.clip((N * normalize(L + V)).sum(-1), 0, 1) ** 60 * 0.35)[..., None]
        wood_col = wood * ((1.6 * lit * np.clip(N[..., 2] * L[2], 0, 1) + 0.45)[..., None]) * (0.45 + 0.55 * ao[..., None]) + sheen * lit[..., None]
        yy = np.linspace(0, 1, Hs)[:, None, None]
        wall_top = np.array([0.78, 0.72, 0.64]) ** 2.2
        wall_bot = np.array([0.55, 0.48, 0.40]) ** 2.2
        bgw = (wall_top * (1 - yy) + wall_bot * yy) * np.ones((1, Ws, 1))
        xx = np.linspace(0, 1, Ws)[None, :, None]
        bgw = bgw * (0.75 + 0.45 * np.exp(-((xx - 0.15) ** 2) / 0.05))
        rng2 = np.random.default_rng(11)
        gy, gx = np.mgrid[0:Hs, 0:Ws]
        for _ in range(14):
            cxb = rng2.uniform(0.05, 0.95) * Ws
            cyb = rng2.uniform(0.05, 0.45) * Hs
            rb = rng2.uniform(0.02, 0.06) * Ws
            amp = rng2.uniform(0.25, 0.7)
            disk = np.clip((rb - np.sqrt((gx - cxb) ** 2 + (gy - cyb) ** 2)) / (rb * 0.15), 0, 1)
            bgw = bgw + (disk * amp)[..., None] * np.array([1.0, 0.72, 0.38])
        del gy, gx
        out = np.where(hit[..., None], col, bgw)
        out = np.where(gmask[..., None], wood_col, out)
        far = gmask & (P[..., 1] < centre[1] - radius * 2.2)
        out = np.where(far[..., None], bgw * 0.55, out)
        dfocus = (centre - eye) @ f + focus_extra
        dd = np.where(hit & ~far, depth, dfocus * 4)
        coc = np.clip(np.abs(dd - dfocus) / dfocus * 5.0, 0, 1).astype(np.float32)
        out = out.astype(np.float32)
        b1 = np.stack([gaussian_filter(out[..., c], 5 * ss) for c in range(3)], -1)
        b2 = np.stack([gaussian_filter(out[..., c], 14 * ss) for c in range(3)], -1)
        k1 = np.clip(coc * 2, 0, 1)[..., None]
        k2 = np.clip(coc * 2 - 1, 0, 1)[..., None]
        out = out * (1 - k1) + b1 * k1
        out = out * (1 - k2) + b2 * k2
        del b1, b2
    exposure = 0.95
    img = aces(out * exposure) ** (1 / 2.2)
    im = Image.fromarray((np.clip(img, 0, 1) * 255).astype(np.uint8))
    im = im.resize((W, H), Image.LANCZOS)
    # mild bloom + vignette + sharpen
    arr = np.asarray(im).astype(np.float32) / 255
    bright = np.clip(arr - 0.85, 0, 1)
    bloom = np.asarray(Image.fromarray((bright * 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(10))).astype(np.float32) / 255
    yy, xx = np.mgrid[0:H, 0:W]
    vig = 1 - 0.18 * (((xx - W / 2) / (W / 2)) ** 2 + ((yy - H / 2) / (H / 2)) ** 2)
    arr = np.clip((arr + 0.35 * bloom) * vig[..., None], 0, 1)
    im = Image.fromarray((arr * 255).astype(np.uint8)).filter(ImageFilter.UnsharpMask(radius=1.2, percent=60, threshold=2))
    im.save(out_path)
    return out_path
