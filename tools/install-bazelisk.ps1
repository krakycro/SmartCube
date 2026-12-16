$ErrorActionPreference = "Stop"

$version = "v1.27.0"
$url = "https://github.com/bazelbuild/bazelisk/releases/download/$version/bazelisk-windows-amd64.exe"
$expectedSha256 = "d4b5e1cea61fcdb0bed60f8868c2e37684221b65feae898d1124482cd39ec89e"
$installDirectory = Join-Path $env:LOCALAPPDATA "SmartCube\bin"
$destination = Join-Path $installDirectory "bazelisk.exe"
$download = Join-Path ([System.IO.Path]::GetTempPath()) "bazelisk-$([guid]::NewGuid()).exe"

try {
    Invoke-WebRequest -Uri $url -OutFile $download
    $actualSha256 = (Get-FileHash -Path $download -Algorithm SHA256).Hash
    if ($actualSha256 -ne $expectedSha256) {
        throw "Bazelisk SHA-256 mismatch: expected $expectedSha256, got $actualSha256"
    }

    New-Item -ItemType Directory -Path $installDirectory -Force | Out-Null
    Move-Item -LiteralPath $download -Destination $destination -Force

    $userPath = [Environment]::GetEnvironmentVariable("Path", "User")
    $pathEntries = @($userPath -split ";" | Where-Object { $_ })
    if ($pathEntries -notcontains $installDirectory) {
        [Environment]::SetEnvironmentVariable(
            "Path",
            ($pathEntries + $installDirectory) -join ";",
            "User"
        )
    }

    if (($env:Path -split ";") -notcontains $installDirectory) {
        $env:Path = "$installDirectory;$env:Path"
    }

    Write-Output "Installed Bazelisk $version at $destination"
    Write-Output "Open a new terminal if 'bazelisk' is not available."
}
finally {
    if (Test-Path -LiteralPath $download) {
        Remove-Item -LiteralPath $download -Force
    }
}
