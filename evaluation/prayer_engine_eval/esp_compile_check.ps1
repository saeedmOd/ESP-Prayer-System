# PC-only compile check of Lotconn/adhan-cpp (pinned 8d65a29) with the isolated ESP-IDF toolchains.
# Compiles library sources to object files only: no linking, no firmware, no flashing.
$ErrorActionPreference = "Continue"
. "D:\Project\Dfplayer Athan\Dfplayer Athan\evaluation\toolchain\activate_idf.ps1" *> $null

$root = "D:\Project\Dfplayer Athan\Dfplayer Athan\evaluation\prayer_engine_eval"
$sources = Get-ChildItem "$root\adhan-cpp\src\*.cpp"
$targets = @(
    @{ name = "esp32s3"; cxx = "xtensa-esp32s3-elf-g++"; size = "xtensa-esp32s3-elf-size"; arch = @("-mlongcalls") },
    @{ name = "esp32c3"; cxx = "riscv32-esp-elf-g++"; size = "riscv32-esp-elf-size"; arch = @("-march=rv32imc_zicsr_zifencei", "-mabi=ilp32") }
)
$modes = @(
    @{ name = "no-exceptions (ESP-IDF default)"; flag = "-fno-exceptions"; tag = "noexc" },
    @{ name = "exceptions enabled"; flag = "-fexceptions"; tag = "exc" }
)
foreach ($t in $targets) {
    foreach ($m in $modes) {
        $out = "$root\build_esp\$($t.name)_$($m.tag)"
        New-Item -ItemType Directory -Force -Path $out | Out-Null
        $failed = 0
        $errors = @()
        foreach ($s in $sources) {
            $obj = Join-Path $out ($s.BaseName + ".o")
            $args = @("-std=gnu++20", "-Os", "-ffunction-sections", "-fdata-sections", $m.flag, "-I", "$root\adhan-cpp\include", "-c", $s.FullName, "-o", $obj) + $t.arch
            $result = & $t.cxx @args 2>&1
            if ($LASTEXITCODE -ne 0) {
                $failed++
                $errors += ($result | Select-String -Pattern "error" | Select-Object -First 2 | ForEach-Object { "    " + $_.Line.Trim() })
            }
        }
        "=== $($t.name) / $($m.name): $($sources.Count - $failed) of $($sources.Count) sources compiled"
        $errors | Select-Object -First 6
        $objs = Get-ChildItem "$out\*.o" -ErrorAction SilentlyContinue
        if ($objs) {
            $sizes = & $t.size -t $objs.FullName 2>$null | Select-Object -Last 1
            "    size (text data bss dec, all objects): $sizes"
        }
    }
}
