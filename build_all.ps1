[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
$repoRoot = $PSScriptRoot
$buildRoot = Join-Path $repoRoot '.build'
$isWindowsHost = $env:OS -eq 'Windows_NT'
$executableSuffix = if ($isWindowsHost) { '.exe' } else { '' }

function Resolve-Compiler {
  param([Parameter(Mandatory)][string]$Name)

  $command = Get-Command $Name -ErrorAction SilentlyContinue
  if (-not $command) {
    throw "Required compiler '$Name' was not found on PATH."
  }
  return $command.Source
}

function Invoke-Compile {
  param(
    [Parameter(Mandatory)][string]$Compiler,
    [Parameter(Mandatory)][string[]]$Arguments,
    [Parameter(Mandatory)][string]$Label
  )

  Write-Host "Building $Label"
  & $Compiler @Arguments
  if ($LASTEXITCODE -ne 0) {
    throw "Build failed for $Label with exit code $LASTEXITCODE."
  }
}

$gcc = Resolve-Compiler 'gcc'
$gxx = Resolve-Compiler 'g++'
New-Item -ItemType Directory -Path $buildRoot -Force | Out-Null

$foundationOut = Join-Path $buildRoot 'foundations'
New-Item -ItemType Directory -Path $foundationOut -Force | Out-Null
foreach ($index in 1..9) {
  $lab = 'Bai_{0:D2}' -f $index
  $source = Join-Path $repoRoot ("labs/foundations/$lab/src/bai{0:D2}.c" -f $index)
  $output = Join-Path $foundationOut (("bai{0:D2}" -f $index) + $executableSuffix)
  Invoke-Compile -Compiler $gcc -Label $lab -Arguments @(
    '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-O2', $source, '-o', $output
  )
}

$advancedOut = Join-Path $buildRoot 'advanced'
New-Item -ItemType Directory -Path $advancedOut -Force | Out-Null
$advancedTargets = @(
  @{ Name = 'lab02-searching-records'; Compiler = $gcc; Standard = '-std=c11'; Source = 'labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056/src/bai02.c' },
  @{ Name = 'lab03-sorting'; Compiler = $gxx; Standard = '-std=c++17'; Source = 'labs/advanced/Bai03_BatBuoc_NangCao_LuongHaiLong_22207056/Bai03_BatBuoc_LuongHaiLong_22207056.cpp' },
  @{ Name = 'lab04-required'; Compiler = $gxx; Standard = '-std=c++17'; Source = 'labs/advanced/Bai04_BatBuoc_NangCao2_LuongHaiLong_22207056/Bai04_BatBuoc_LuongHaiLong_22207056.cpp' },
  @{ Name = 'lab04-advanced'; Compiler = $gxx; Standard = '-std=c++17'; Source = 'labs/advanced/Bai04_BatBuoc_NangCao2_LuongHaiLong_22207056/Bai04_NangCao2_LuongHaiLong_22207056.cpp' },
  @{ Name = 'lab05-linked-list'; Compiler = $gxx; Standard = '-std=c++17'; Source = 'labs/advanced/Bai05_LuongHaiLong_22207056/Bai05_LuongHaiLong_22207056.cpp' },
  @{ Name = 'lab06-linked-sorts'; Compiler = $gcc; Standard = '-std=c11'; Source = 'labs/advanced/Bai06_LuongHaiLong_22207056/Bai06_LuongHaiLong_22207056.c' },
  @{ Name = 'lab07-stack-queue'; Compiler = $gxx; Standard = '-std=c++17'; Source = 'labs/advanced/Bai07_LuongHaiLong_22207056/Bai07_LuongHaiLong_22207056.cpp' },
  @{ Name = 'lab08-bst'; Compiler = $gxx; Standard = '-std=c++17'; Source = 'labs/advanced/Bai08_LuongHaiLong_22207056/Bai08_LuongHaiLong_22207056.cpp' }
)
foreach ($target in $advancedTargets) {
  $source = Join-Path $repoRoot $target.Source
  $output = Join-Path $advancedOut ($target.Name + $executableSuffix)
  Invoke-Compile -Compiler $target.Compiler -Label $target.Name -Arguments @(
    $target.Standard, '-Wall', '-Wextra', '-Wpedantic', '-O2', $source, '-o', $output
  )
}

$projectRoot = Join-Path $repoRoot 'projects/smart-campus-parking'
$projectOut = Join-Path $buildRoot 'smart-campus-parking'
New-Item -ItemType Directory -Path $projectOut -Force | Out-Null
$coreSources = Get-ChildItem -LiteralPath (Join-Path $projectRoot 'src') -Filter '*.cpp' -File |
  Sort-Object Name |
  ForEach-Object FullName
$commonProjectArguments = @(
  '-std=c++17', '-Wall', '-Wextra', '-Wpedantic', '-Wconversion', '-Wshadow', '-O2',
  ('-I' + (Join-Path $projectRoot 'include'))
)

Invoke-Compile -Compiler $gxx -Label 'Smart Campus Parking application' -Arguments @(
  $commonProjectArguments +
  $coreSources +
  (Join-Path $projectRoot 'app/main.cpp') +
  '-o' +
  (Join-Path $projectOut ('smart_parking' + $executableSuffix))
)

Invoke-Compile -Compiler $gxx -Label 'Smart Campus Parking tests' -Arguments @(
  $commonProjectArguments +
  $coreSources +
  (Join-Path $projectRoot 'tests/test_main.cpp') +
  '-o' +
  (Join-Path $projectOut ('smart_parking_tests' + $executableSuffix))
)

Write-Host "Build complete: $buildRoot"
