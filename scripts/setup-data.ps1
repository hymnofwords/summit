<#
.SYNOPSIS
    Downloads, verifies, and installs Summit 2.0 offline data packs from GitHub Releases.

.DESCRIPTION
    Fills the data files that are excluded from Git (because of GitHub's 100 MB file limit):
      - summit-data-pack.7z: data/catalog.db, data/problem-links.db, data/site-statements.db,
        data/extra-statements.db, data/catalog-updates.json, data/problem-set-statements.json,
        and public/project-euler/ assets.
      - summit-statement-library.7z: offline statement library (Papers, IOI, Solutions, Data,
        Index, Study, Books) extracted to ..\Summit Library\Collection (or $env:SUMMIT_LIBRARY_DIR).

    Requires GitHub CLI (`gh`, authenticated with access to the repo) and 7-Zip (`7z`).

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File scripts/setup-data.ps1
    npm run setup-data

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File scripts/setup-data.ps1 -Tag v2.2.1 -Only core -BuildLearn
#>
[CmdletBinding()]
param(
    [string]$Tag = "latest",
    [string]$Repo = "hymnofwords/summit",
    [ValidateSet("all", "core", "library")]
    [string]$Only = "all",
    [string]$LibraryDir = "",
    [switch]$SkipVerify,
    [switch]$KeepArchives,
    [switch]$BuildLearn
)

$ErrorActionPreference = "Stop"

$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
if (-not $LibraryDir) {
    if ($env:SUMMIT_LIBRARY_DIR) {
        $LibraryDir = $env:SUMMIT_LIBRARY_DIR
    } else {
        $LibraryDir = [System.IO.Path]::GetFullPath((Join-Path $RepoRoot "..\Summit Library\Collection"))
    }
}

function Write-Step([string]$Message) {
    $ts = Get-Date -Format "HH:mm:ss"
    Write-Host "[$ts] $Message" -ForegroundColor Cyan
}

function Find-SevenZip {
    $cmd = Get-Command 7z -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    foreach ($candidate in @(
        (Join-Path $env:ProgramFiles "7-Zip\7z.exe"),
        (Join-Path ${env:ProgramFiles(x86)} "7-Zip\7z.exe")
    )) {
        if ($candidate -and (Test-Path $candidate)) { return $candidate }
    }
    throw "7-Zip (7z.exe) was not found. Install 7-Zip from https://www.7-zip.org/ and try again."
}

function Assert-GhCli {
    if (-not (Get-Command gh -ErrorAction SilentlyContinue)) {
        throw "GitHub CLI (gh) was not found. Install it from https://cli.github.com/ and run 'gh auth login'."
    }
    & gh auth status 2>&1 | Out-Null
    if ($LASTEXITCODE -ne 0) {
        throw "GitHub CLI is not authenticated. Run 'gh auth login' first."
    }
}

function Get-ExpectedHash([string]$SumsPath, [string]$FileName) {
    foreach ($line in (Get-Content $SumsPath)) {
        $trimmed = $line.Trim()
        if (-not $trimmed -or $trimmed.StartsWith("#")) { continue }
        if ($trimmed -match '^([A-Fa-f0-9]{64})\s+\*?(.+)$') {
            $hash = $Matches[1].ToLowerInvariant()
            $name = $Matches[2].Trim()
            if ($name -ieq $FileName) { return $hash }
        }
    }
    return $null
}

Write-Step "Checking prerequisites (gh, 7-Zip)"
Assert-GhCli
$SevenZip = Find-SevenZip

$assets = @()
if ($Only -eq "all" -or $Only -eq "core") {
    $assets += "summit-data-pack.7z"
}
if ($Only -eq "all" -or $Only -eq "library") {
    $assets += "summit-statement-library.7z"
}

$WorkDir = Join-Path ([System.IO.Path]::GetTempPath()) ("summit-setup-data-" + [guid]::NewGuid().ToString("N").Substring(0, 8))
New-Item -ItemType Directory -Path $WorkDir -Force | Out-Null

try {
    $releaseArgs = @("release", "download")
    if ($Tag -and $Tag -ne "latest") {
        $releaseArgs += $Tag
    }
    $releaseArgs += @("-R", $Repo, "-D", $WorkDir, "--clobber")
    if (-not $SkipVerify) {
        $releaseArgs += @("-p", "SHA256SUMS.txt")
    }
    foreach ($a in $assets) {
        $releaseArgs += @("-p", $a)
    }

    Write-Step "Downloading $($assets -join ', ') from $Repo ($Tag)"
    & gh @releaseArgs
    if ($LASTEXITCODE -ne 0) {
        throw "gh release download failed with exit code $LASTEXITCODE."
    }

    $sumsFile = Join-Path $WorkDir "SHA256SUMS.txt"
    if (-not $SkipVerify) {
        if (-not (Test-Path $sumsFile)) {
            throw "SHA256SUMS.txt was not downloaded from the release. Re-run with -SkipVerify to bypass checksum verification."
        }
        Write-Step "Verifying SHA-256 checksums"
        foreach ($a in $assets) {
            $archivePath = Join-Path $WorkDir $a
            if (-not (Test-Path $archivePath)) {
                throw "Expected asset '$a' was not downloaded."
            }
            $expected = Get-ExpectedHash -SumsPath $sumsFile -FileName $a
            if (-not $expected) {
                throw "Checksum for '$a' not found in SHA256SUMS.txt."
            }
            $actual = (Get-FileHash -Path $archivePath -Algorithm SHA256).Hash.ToLowerInvariant()
            if ($actual -ne $expected) {
                throw "SHA-256 mismatch for $a!`n  Expected: $expected`n  Actual:   $actual"
            }
            Write-Host "  OK  $a ($actual)" -ForegroundColor Green
        }
    }

    if ($assets -contains "summit-data-pack.7z") {
        $coreArchive = Join-Path $WorkDir "summit-data-pack.7z"
        Write-Step "Extracting core data pack into $RepoRoot"
        & $SevenZip x $coreArchive "-o$RepoRoot" -y -bso0 -bsp1
        if ($LASTEXITCODE -ne 0) {
            throw "Failed to extract summit-data-pack.7z (exit code $LASTEXITCODE)."
        }
    }

    if ($assets -contains "summit-statement-library.7z") {
        $libArchive = Join-Path $WorkDir "summit-statement-library.7z"
        New-Item -ItemType Directory -Path $LibraryDir -Force | Out-Null
        Write-Step "Extracting offline statement library into $LibraryDir"
        & $SevenZip x $libArchive "-o$LibraryDir" -y -bso0 -bsp1
        if ($LASTEXITCODE -ne 0) {
            throw "Failed to extract summit-statement-library.7z (exit code $LASTEXITCODE)."
        }
    }

    if ($BuildLearn) {
        Write-Step "Building data/learn.db"
        Push-Location $RepoRoot
        try {
            & npm run build-learn
            if ($LASTEXITCODE -ne 0) {
                throw "npm run build-learn failed with exit code $LASTEXITCODE."
            }
        } finally {
            Pop-Location
        }
    }

    Write-Host ""
    Write-Host "Summit data setup complete." -ForegroundColor Green
    Write-Host "  Repo data:       $(Join-Path $RepoRoot 'data')"
    Write-Host "  Project Euler:   $(Join-Path $RepoRoot 'public\project-euler')"
    if ($assets -contains "summit-statement-library.7z") {
        Write-Host "  Offline library: $LibraryDir"
    }
    Write-Host ""
    Write-Host "Next steps:"
    if (-not $BuildLearn) {
        Write-Host "  1. npm run build-learn   # builds data/learn.db"
        Write-Host "  2. npm start             # launches http://127.0.0.1:4780"
        Write-Host "  3. npm run check-books   # optional: check your local reference books"
    } else {
        Write-Host "  1. npm start             # launches http://127.0.0.1:4780"
        Write-Host "  2. npm run check-books   # optional: check your local reference books"
    }
} finally {
    if ($KeepArchives) {
        Write-Host "Kept downloaded archives in: $WorkDir" -ForegroundColor Yellow
    } elseif (Test-Path $WorkDir) {
        Remove-Item -Path $WorkDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
