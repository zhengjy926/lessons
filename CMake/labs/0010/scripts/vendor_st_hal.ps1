# ============================================================
# vendor_st_hal.ps1 - Download real STM32 HAL / CMSIS from ST GitHub
# Sources (pinned):
#   CMSIS Core  : STMicroelectronics/STM32CubeF4        (master)
#   CMSIS Device: STMicroelectronics/cmsis_device_f4    (master)
#   HAL Driver  : STMicroelectronics/stm32f4xx_hal_driver (master)
# Run from labs/0010:  powershell -ExecutionPolicy Bypass -File .\scripts\vendor_st_hal.ps1
# NOTE: ASCII-only on purpose (PowerShell 5.1 + UTF-8-no-BOM mangles CJK).
# ============================================================

$ErrorActionPreference = "Stop"
$base_cube = "https://raw.githubusercontent.com/STMicroelectronics/STM32CubeF4/master"
$base_dev  = "https://raw.githubusercontent.com/STMicroelectronics/cmsis_device_f4/master"
$base_hal  = "https://raw.githubusercontent.com/STMicroelectronics/stm32f4xx_hal_driver/master"
$root      = Split-Path -Parent $PSScriptRoot

function Get-File($url, $dest) {
    $dir = Split-Path -Parent $dest
    New-Item -ItemType Directory -Force -Path $dir | Out-Null
    $attempt = 0
    while ($true) {
        try {
            Invoke-WebRequest -Uri $url -OutFile $dest -UseBasicParsing -TimeoutSec 60
            break
        } catch {
            $attempt++
            if ($attempt -ge 3) { throw }
            Start-Sleep -Milliseconds 800
        }
    }
    Start-Sleep -Milliseconds 150
    Write-Host ("OK  " + $dest.Replace($root, "."))
}

# ---------- 1. CMSIS Core (newer CMSIS: cmFunc/Instr/Simd merged into core_cm4.h) ----------
$core_files = @("cmsis_version.h","cmsis_compiler.h","cmsis_gcc.h",
                "cmsis_armclang.h","cmsis_armcc.h","cmsis_iccarm.h",
                "core_cm4.h","mpu_armv7.h")
foreach ($f in $core_files) {
    Get-File "$base_cube/Drivers/CMSIS/Core/Include/$f" "$root/Drivers/CMSIS/Core/Include/$f"
}

# ---------- 2. CMSIS Device ----------
$dev_files = @("stm32f4xx.h","stm32f407xx.h","system_stm32f4xx.h")
foreach ($f in $dev_files) {
    Get-File "$base_dev/Include/$f" "$root/Drivers/CMSIS/Device/ST/STM32F4xx/Include/$f"
}
Get-File "$base_dev/Source/Templates/system_stm32f4xx.c" "$root/Drivers/CMSIS/Device/ST/STM32F4xx/Source/system_stm32f4xx.c"
Get-File "$base_dev/Source/Templates/gcc/startup_stm32f407xx.s" "$root/Drivers/CMSIS/Device/ST/STM32F4xx/Source/Templates/gcc/startup_stm32f407xx.s"

# ---------- 3. HAL Driver (headers + sources for GPIO blink) ----------
$hal_inc = @("stm32f4xx_hal.h","stm32f4xx_hal_conf_template.h","stm32f4xx_hal_def.h",
             "stm32f4xx_hal_cortex.h","stm32f4xx_hal_rcc.h","stm32f4xx_hal_rcc_ex.h",
             "stm32f4xx_hal_flash.h","stm32f4xx_hal_flash_ex.h","stm32f4xx_hal_flash_ramfunc.h",
             "stm32f4xx_hal_gpio.h","stm32f4xx_hal_gpio_ex.h","stm32f4xx_hal_exti.h",
             "stm32f4xx_hal_pwr.h","stm32f4xx_hal_pwr_ex.h",
             "stm32f4xx_hal_dma.h","stm32f4xx_hal_dma_ex.h")
foreach ($f in $hal_inc) {
    Get-File "$base_hal/Inc/$f" "$root/Drivers/STM32F4xx_HAL_Driver/Inc/$f"
}
Get-File "$base_hal/Inc/Legacy/stm32_hal_legacy.h" "$root/Drivers/STM32F4xx_HAL_Driver/Inc/Legacy/stm32_hal_legacy.h"

$hal_src = @("stm32f4xx_hal.c","stm32f4xx_hal_cortex.c",
             "stm32f4xx_hal_rcc.c","stm32f4xx_hal_rcc_ex.c",
             "stm32f4xx_hal_flash.c","stm32f4xx_hal_flash_ex.c",
             "stm32f4xx_hal_gpio.c",
             "stm32f4xx_hal_pwr.c","stm32f4xx_hal_pwr_ex.c",
             "stm32f4xx_hal_dma.c","stm32f4xx_hal_dma_ex.c")
foreach ($f in $hal_src) {
    Get-File "$base_hal/Src/$f" "$root/Drivers/STM32F4xx_HAL_Driver/Src/$f"
}

Write-Host ""
Write-Host "All real ST HAL/CMSIS files downloaded."
