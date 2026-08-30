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

$lab02Root = Join-Path $repoRoot 'labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056'
$lab02Binary = Join-Path $buildRoot ('advanced/lab02-searching-records' + $suffix)
if (-not (Test-Path -LiteralPath $lab02Binary)) {
  throw 'Lab 02 source-record binary is missing. Run build_all.ps1 first.'
}

Push-Location $lab02Root
try {
  $lab02Output = @('7.50', '10000002') | & $lab02Binary | Out-String
  if ($LASTEXITCODE -ne 0) {
    throw "Lab 02 source record failed with exit code $LASTEXITCODE."
  }
  if ($lab02Output -notmatch '10000002' -or $lab02Output -notmatch 'So duong chay = 3') {
    throw 'Lab 02 source record did not produce the expected deterministic output.'
  }
}
finally {
  Pop-Location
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
