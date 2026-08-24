[CmdletBinding()]
param(
  [switch]$SkipBuild
)

$ErrorActionPreference = 'Stop'
$repoRoot = $PSScriptRoot
$buildRoot = Join-Path $repoRoot '.build'
$suffix = if ($env:OS -eq 'Windows_NT') { '.exe' } else { '' }

if (-not $SkipBuild) {
  & (Join-Path $repoRoot 'build_all.ps1')
}

$projectRoot = Join-Path $repoRoot 'projects/smart-campus-parking'
$projectBuild = Join-Path $buildRoot 'smart-campus-parking'
$testBinary = Join-Path $projectBuild ('smart_parking_tests' + $suffix)
$appBinary = Join-Path $projectBuild ('smart_parking' + $suffix)
$unitReceipt = Join-Path $projectBuild 'test-evidence.txt'

if (-not (Test-Path -LiteralPath $testBinary) -or -not (Test-Path -LiteralPath $appBinary)) {
  throw 'Smart Campus Parking binaries are missing. Run build_all.ps1 first.'
}

Push-Location $projectRoot
try {
  & $testBinary --evidence-out $unitReceipt --suite UNIT
  if ($LASTEXITCODE -ne 0) {
    throw "Smart Campus Parking tests failed with exit code $LASTEXITCODE."
  }

  & $appBinary `
    --data-dir (Join-Path $projectRoot 'data') `
    --export-json (Join-Path $projectRoot 'web/data/demo.json') `
    --test-evidence $unitReceipt
  if ($LASTEXITCODE -ne 0) {
    throw "Evidence export failed with exit code $LASTEXITCODE."
  }
}
finally {
  Pop-Location
}

$python = Get-Command python -ErrorAction SilentlyContinue
if (-not $python) {
  $python = Get-Command python3 -ErrorAction SilentlyContinue
}
if (-not $python) {
  throw 'Python 3 was not found on PATH.'
}

& $python.Source (Join-Path $repoRoot 'tools/validate_repository.py')
if ($LASTEXITCODE -ne 0) {
  throw "Repository validation failed with exit code $LASTEXITCODE."
}

Write-Host 'Verification complete.'
