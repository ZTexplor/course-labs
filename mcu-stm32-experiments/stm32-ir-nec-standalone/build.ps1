#requires -Version 5.1
<#
    Build the STM32F103 NEC IR demo and produce stm32_ir_nec.hex.

    Usage:
        powershell -ExecutionPolicy Bypass -File .\build.ps1
        powershell -ExecutionPolicy Bypass -File .\build.ps1 -ToolchainBin "D:\arm-gcc\bin"
#>
[CmdletBinding()]
param(
    [string]$ToolchainBin = ""
)

$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $root

function Find-Tool([string]$Name) {
    $candidates = @()

    if ($ToolchainBin) {
        $candidates += (Join-Path $ToolchainBin "$Name.exe")
    }

    $cmd = Get-Command "$Name.exe" -ErrorAction SilentlyContinue
    if ($cmd) { $candidates += $cmd.Source }

    $workspace = Split-Path -Parent $root
    foreach ($base in @(
        (Join-Path $root "toolchain"),
        (Join-Path $workspace "toolchain"),
        "C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi",
        "C:\Program Files\Arm GNU Toolchain arm-none-eabi",
        "C:\Arm GNU Toolchain arm-none-eabi"
    )) {
        if (Test-Path $base) {
            $candidates += Get-ChildItem -Path $base -Filter "$Name.exe" -Recurse -ErrorAction SilentlyContinue |
                           ForEach-Object { $_.FullName }
        }
    }

    $found = $candidates | Where-Object { $_ -and (Test-Path $_) } | Select-Object -First 1
    if (-not $found) {
        throw "Cannot find $Name.exe. Install GNU Arm Embedded Toolchain, or pass -ToolchainBin <dir>."
    }
    return $found
}

function Invoke-Tool([string]$Exe, [string[]]$Arguments) {
    & $Exe @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "Command failed ($LASTEXITCODE): $Exe $($Arguments -join ' ')"
    }
}

$gcc     = Find-Tool "arm-none-eabi-gcc"
$objcopy = Find-Tool "arm-none-eabi-objcopy"
$size    = Find-Tool "arm-none-eabi-size"
$binDir  = Split-Path -Parent $gcc

Write-Host "Using toolchain: $binDir"

New-Item -ItemType Directory -Force -Path "build" | Out-Null

$cflags = @(
    "-mcpu=cortex-m3", "-mthumb", "-O2", "-g3",
    "-Wall", "-Wextra",
    "-ffreestanding",
    "-fno-unwind-tables", "-fno-asynchronous-unwind-tables",
    "-ffunction-sections", "-fdata-sections",
    "-Iinc"
)

$ldflags = @(
    "-T", "linker/stm32f103c8.ld",
    "-nostdlib",
    "-Wl,--gc-sections",
    "-Wl,-Map=build/stm32_ir_nec.map",
    "-Wl,--print-memory-usage"
)

Invoke-Tool $gcc ($cflags + @("-c", "src/main.c", "-o", "build/main.o"))
Invoke-Tool $gcc ($cflags + @("-c", "startup/startup_stm32f103.s", "-o", "build/startup.o"))

Invoke-Tool $gcc ($cflags + $ldflags + @(
    "-o", "build/stm32_ir_nec.elf",
    "build/main.o", "build/startup.o",
    "-lgcc"
))

Invoke-Tool $objcopy @("-O", "ihex", "build/stm32_ir_nec.elf", "stm32_ir_nec.hex")
Invoke-Tool $objcopy @("-O", "binary", "build/stm32_ir_nec.elf", "stm32_ir_nec.bin")

Write-Host ""
Invoke-Tool $size @("build/stm32_ir_nec.elf")
Write-Host ""
Write-Host "HEX: $root\stm32_ir_nec.hex"
Write-Host "BIN: $root\stm32_ir_nec.bin"
Write-Host "UART1: 9600 8N1, PA9=TX  PA10=RX, IR=PA8, LED=PB0"
