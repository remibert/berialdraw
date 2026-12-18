@echo off
setlocal

set "MSBUILD=%ProgramFiles(x86)%\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe"
set "PROJECT=%~dp0vs2019\pyberialdraw.vcxproj"
set "OUTPUT_DIR=%~dp0pyberialdraw"

if not exist "%MSBUILD%" (
	echo MSBuild not found: "%MSBUILD%"
	exit /b 1
)

rem /p:BerialDrawPythonOutputDir="%OUTPUT_DIR%"

for %%V in (3.14 3.11 3.15 3.10 3.12 3.13) do (
	"%MSBUILD%" "%PROJECT%" /t:Rebuild /m /p:Configuration=Release /p:Platform=x64 /p:BerialDrawPythonVersion=%%V
	if errorlevel 1 exit /b 1
)
exit /b %errorlevel%
