[CmdletBinding()]
param(
    [ValidateSet('Status','Install','Rollback')]
    [string]$Action='Status',
    [string]$TargetDirectory='C:\AvCam-13D3-56A8'
)
Set-StrictMode -Version Latest
$ErrorActionPreference='Stop'
$target=Join-Path $TargetDirectory 'AvCamPhysicalBridge.exe'
$backup=Join-Path $TargetDirectory 'AvCamPhysicalBridge.before-stability.exe'
$incoming=Join-Path $PSScriptRoot 'AvCamPhysicalBridge.exe'
$folder=Join-Path $env:ProgramFiles 'AvCamDualCameraC270Lab'
$dll=Join-Path $folder 'AvCamDualCameraDeviceMft.dll'
$state=Join-Path $folder 'lab-install-state.json'
function HashOrMissing([string]$path) {
    if (Test-Path -LiteralPath $path -PathType Leaf) {
        return (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash
    }
    return 'NOT_FOUND'
}
if ($Action -eq 'Status') {
    [pscustomobject]@{
        InstallationState=Test-Path -LiteralPath $state
        InstalledDeviceMft=Test-Path -LiteralPath $dll
        CurrentBridge=HashOrMissing $target
        OriginalBackup=HashOrMissing $backup
        NewBridge=HashOrMissing $incoming
    } | Format-List
    return
}
if (-not [Environment]::Is64BitProcess) { throw '64-bit PowerShell required' }
$admin=[Security.Principal.WindowsPrincipal]::new(
    [Security.Principal.WindowsIdentity]::GetCurrent())
if (-not $admin.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw 'Administrator PowerShell required'
}
if (Get-Process -Name 'AvCamPhysicalBridge' -ErrorAction SilentlyContinue) {
    throw 'Stop AvCamPhysicalBridge.exe with Ctrl+C before replacing it'
}
if (-not (Test-Path -LiteralPath $target -PathType Leaf)) {
    throw "Current Bridge missing: $target"
}
if ($Action -eq 'Install') {
    if (-not (Test-Path -LiteralPath $state -PathType Leaf) -or
        -not (Test-Path -LiteralPath $dll -PathType Leaf)) {
        throw 'The existing AvCam Device MFT must remain fully installed'
    }
    if (-not (Test-Path -LiteralPath $incoming -PathType Leaf)) {
        throw "Compiled Bridge missing from package: $incoming"
    }
    if (-not (Test-Path -LiteralPath $backup -PathType Leaf)) {
        Copy-Item -LiteralPath $target -Destination $backup -ErrorAction Stop
    }
    Copy-Item -LiteralPath $incoming -Destination $target -Force -ErrorAction Stop
    if ((HashOrMissing $target) -ne (HashOrMissing $incoming)) {
        throw 'New Bridge checksum verification failed'
    }
    Write-Host 'AVCAM_OPTIMIZED_BRIDGE_INSTALLED'
    Write-Host "Original backup: $backup"
} else {
    if (-not (Test-Path -LiteralPath $backup -PathType Leaf)) {
        throw "Original Bridge backup missing: $backup"
    }
    Copy-Item -LiteralPath $backup -Destination $target -Force -ErrorAction Stop
    if ((HashOrMissing $target) -ne (HashOrMissing $backup)) {
        throw 'Bridge rollback checksum verification failed'
    }
    Write-Host 'AVCAM_ORIGINAL_BRIDGE_RESTORED'
}
