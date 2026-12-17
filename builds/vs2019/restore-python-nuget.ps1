param(
	[Parameter(Mandatory = $true)]
	[ValidateSet('3.10.11', '3.11.9', '3.12.10', '3.13.17', '3.14.11', '3.15.3')]
	[string]$PackageVersion,
	[Parameter(Mandatory = $true)]
	[string]$PackagesRoot
)

$ErrorActionPreference = 'Stop'

$pythonAbi = switch ($PackageVersion)
{
	'3.10.11' { '310' }
	'3.11.9'  { '311' }
	'3.12.10' { '312' }
	'3.13.17' { '313' }
	'3.14.11' { '314' }
	'3.15.3'  { '315' }
}

$packageDirectory = Join-Path $PackagesRoot "python.$PackageVersion"
$toolsDirectory = Join-Path $packageDirectory 'tools'
$pythonHeader = Join-Path $toolsDirectory 'include\Python.h'
$pythonLibrary = Join-Path $toolsDirectory "libs\python$pythonAbi.lib"

if ((Test-Path -LiteralPath $pythonHeader -PathType Leaf) -and (Test-Path -LiteralPath $pythonLibrary -PathType Leaf))
{
	exit 0
}

$nugetCommand = Get-Command nuget.exe -ErrorAction SilentlyContinue
if ($null -ne $nugetCommand)
{
	$nugetExecutable = $nugetCommand.Source
}
else
{
	$nugetDirectory = Join-Path $env:LOCALAPPDATA 'BerialDraw\NuGetTools'
	$nugetExecutable = Join-Path $nugetDirectory 'nuget.exe'
	if (-not (Test-Path -LiteralPath $nugetExecutable -PathType Leaf))
	{
		New-Item -ItemType Directory -Path $nugetDirectory -Force | Out-Null
		[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
		Invoke-WebRequest -UseBasicParsing -Uri 'https://dist.nuget.org/win-x86-commandline/latest/nuget.exe' -OutFile $nugetExecutable
	}
}

New-Item -ItemType Directory -Path $PackagesRoot -Force | Out-Null
& $nugetExecutable install python -Version $PackageVersion -OutputDirectory $PackagesRoot -Source 'https://api.nuget.org/v3/index.json' -NonInteractive -Verbosity quiet
if ($LASTEXITCODE -ne 0)
{
	throw "NuGet failed to restore CPython $PackageVersion."
}

if (-not (Test-Path -LiteralPath $pythonHeader -PathType Leaf))
{
	throw "The CPython $PackageVersion NuGet package did not provide $pythonHeader."
}

if (-not (Test-Path -LiteralPath $pythonLibrary -PathType Leaf))
{
	throw "The CPython $PackageVersion NuGet package did not provide $pythonLibrary."
}
