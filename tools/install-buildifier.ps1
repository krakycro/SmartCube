$ErrorActionPreference = "Stop"

$version = "v10.3.0"
$url = "https://github.com/bazel-contrib/buildtools/releases/download/$version/buildifier-windows-amd64.exe"
$expectedSha256 = "65e88c94e1c332d7db7853f8c6e017af70970d732eaa0df5062af4e2992fbab3"
$installDirectory = Join-Path $env:LOCALAPPDATA "SmartCube\bin"
$destination = Join-Path $installDirectory "buildifier.exe"
$download = Join-Path ([System.IO.Path]::GetTempPath()) "buildifier-$([guid]::NewGuid()).exe"

try {
    Invoke-WebRequest -Uri $url -OutFile $download
    $actualSha256 = (Get-FileHash -Path $download -Algorithm SHA256).Hash
    if ($actualSha256 -ne $expectedSha256) {
        throw "Buildifier SHA-256 mismatch: expected $expectedSha256, got $actualSha256"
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

    Write-Output "Installed Buildifier $version at $destination"
}
finally {
    if (Test-Path -LiteralPath $download) {
        Remove-Item -LiteralPath $download -Force
    }
}
