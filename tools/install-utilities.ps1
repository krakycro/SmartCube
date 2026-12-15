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

$usbipdPackage = & winget list --exact --id dorssel.usbipd-win
if ($LASTEXITCODE -ne 0 -or $usbipdPackage -match "No installed package found") {
    & winget install --interactive --exact --id dorssel.usbipd-win
    if ($LASTEXITCODE -ne 0) {
        throw "usbipd-win installation failed with exit code $LASTEXITCODE."
    }
} else {
    Write-Output "usbipd-win is already installed."
}

$clangFormat = Get-Command clang-format -ErrorAction SilentlyContinue
if (-not $clangFormat) {
    $extensionRoots = @(
        (Join-Path $env:USERPROFILE ".vscode\extensions"),
        (Join-Path $env:USERPROFILE ".vscode-insiders\extensions")
    )

    $clangFormat = Get-ChildItem $extensionRoots -Filter clang-format.exe -Recurse `
        -ErrorAction SilentlyContinue |
        Sort-Object FullName -Descending |
        Select-Object -First 1

    if ($clangFormat) {
        $installDirectory = Join-Path $env:LOCALAPPDATA "SmartCube\bin"
        New-Item -ItemType Directory -Path $installDirectory -Force | Out-Null
        $installedClangFormat = Join-Path $installDirectory "clang-format.exe"
        Copy-Item -LiteralPath $clangFormat.FullName -Destination $installedClangFormat -Force

        $userPath = [Environment]::GetEnvironmentVariable("Path", "User")
        $pathEntries = @($userPath -split ";" | Where-Object { $_ })
        if ($pathEntries -notcontains $installDirectory) {
            [Environment]::SetEnvironmentVariable(
                "Path",
                ($pathEntries + $installDirectory) -join ";",
                "User"
            )
        }
        $env:Path = "$installDirectory;$env:Path"
        $clangFormat = Get-Item -LiteralPath $installedClangFormat
    }
}

if (-not (Get-Command clang-format -ErrorAction SilentlyContinue)) {
    throw "clang-format was not found. Install the ms-vscode.cpptools VS Code extension, then rerun this script."
}

Write-Output "Installed usbipd-win and made clang-format available."
Write-Output "Close and reopen PowerShell if 'usbipd' or 'clang-format' is not available."
