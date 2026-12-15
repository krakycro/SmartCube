$ErrorActionPreference = "Stop"

if (-not (Get-Command winget -ErrorAction SilentlyContinue)) {
    throw "winget is required. Install App Installer from Microsoft Store, then reopen PowerShell."
}

$principal = New-Object Security.Principal.WindowsPrincipal(
    [Security.Principal.WindowsIdentity]::GetCurrent()
)
$isAdministrator = $principal.IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator
)

if (-not $isAdministrator) {
    throw "Run this script from an Administrator PowerShell to install usbipd-win."
}

winget install --interactive --exact dorssel.usbipd-win

Write-Output "Installed usbipd-win."
Write-Output "Close and reopen PowerShell if the 'usbipd' command is not available."
