#!/usr/bin/env python3
"""Generate / verify v1/docs/GPIO_MAP.md from v1/firmware/include/board_profile.h.

Usage:
    python v1/tools/check_gpio_docs.py          # verify (exit 1 if out of date)
    python v1/tools/check_gpio_docs.py --write  # regenerate the tables
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROFILE = ROOT / "firmware" / "include" / "board_profile.h"
DOC = ROOT / "docs" / "GPIO_MAP.md"
BEGIN = "<!-- BEGIN GENERATED: board_profile.h -->"
END = "<!-- END GENERATED -->"

SIGNALS = [
    ("ROTARY_CLK_PIN", "Encoder A / CLK"),
    ("ROTARY_DT_PIN", "Encoder B / DT"),
    ("ROTARY_SW_PIN", "Encoder push switch"),
    ("STOP_BTN_PIN", "STOP button"),
    ("BUZZER_PIN", "Buzzer driver"),
    ("DFPLAYER_RX_PIN", "DFPlayer link: ESP RX (from DFPlayer TX)"),
    ("DFPLAYER_TX_PIN", "DFPlayer link: ESP TX (to DFPlayer RX via 1k)"),
    ("I2C_SDA_PIN", "I2C SDA"),
    ("I2C_SCL_PIN", "I2C SCL"),
]


def parse_profiles(text):
    """Return {profile_name: {MACRO: (value, gpio, note)}}."""
    blocks = {}
    pcb = re.search(r"#if defined\(BOARD_ESP12F_PCB_V1\)(.*?)#else", text, re.S)
    # The NodeMCU block runs from "#else // BOARD_NODEMCU_V1" to the end of the
    # file; only "#define NAME value // GPIOn | note" lines are pin entries.
    node = re.search(r"#else\s*//\s*BOARD_NODEMCU_V1[^\n]*\n(.*)", text, re.S)
    for name, m in (("BOARD_NODEMCU_V1", node), ("BOARD_ESP12F_PCB_V1", pcb)):
        if not m:
            raise SystemExit(f"profile block {name} not found")
        pins = {}
        for line in m.group(1).splitlines():
            d = re.match(r"\s*#define\s+(\w+)\s+(\S+)\s*//\s*([^|]+)\|\s*(.*)", line)
            if d:
                pins[d.group(1)] = (d.group(2), d.group(3).strip(), d.group(4).strip())
        blocks[name] = pins
    return blocks


def render(blocks):
    node, pcb = blocks["BOARD_NODEMCU_V1"], blocks["BOARD_ESP12F_PCB_V1"]
    out = [BEGIN, "",
           "| Signal | NodeMCU field unit (`env:nodemcu`) | ESP-12F PCB (`env:esp12f_pcb_v1`) |",
           "|---|---|---|"]
    for macro, label in SIGNALS:
        n = node.get(macro)
        p = pcb.get(macro)
        fmt = lambda e: "not fitted" if e is None or e[0] == "-1" else f"{e[1]} (`{e[0]}`) - {e[2]}"
        out.append(f"| {label} | {fmt(n)} | {fmt(p)} |")
    out += ["", END]
    return "\n".join(out)


def main():
    blocks = parse_profiles(PROFILE.read_text(encoding="utf-8"))
    doc = DOC.read_text(encoding="utf-8")
    if BEGIN not in doc or END not in doc:
        raise SystemExit("generated markers missing in GPIO_MAP.md")
    new = doc[:doc.index(BEGIN)] + render(blocks) + doc[doc.index(END) + len(END):]
    if "--write" in sys.argv:
        DOC.write_text(new, encoding="utf-8", newline="\n")
        print("GPIO_MAP.md regenerated")
        return 0
    if new != doc:
        print("GPIO_MAP.md is OUT OF DATE with board_profile.h (run with --write)")
        return 1
    print("GPIO_MAP.md matches board_profile.h")
    return 0


if __name__ == "__main__":
    sys.exit(main())
