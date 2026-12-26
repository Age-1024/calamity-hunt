@echo off
setlocal
set "PROJECT_ROOT=%~dp0.."
set "UPROJECT=%PROJECT_ROOT%\CalamityHunt.uproject"

if defined UE_ROOT (
  set "ENGINE_ROOT=%UE_ROOT%"
) else (
  set "ENGINE_ROOT=C:\Program Files\Epic Games\UE_5.5"
)

set "UVS=%ENGINE_ROOT%\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe"
if not exist "%ENGINE_ROOT%\Engine\Build\BatchFiles\GenerateProjectFiles.bat" (
  echo Unreal Engine 5.5 was not found at "%ENGINE_ROOT%".
  echo Set UE_ROOT to your UE 5.5 install folder and rerun.
  exit /b 1
)

call "%ENGINE_ROOT%\Engine\Build\BatchFiles\GenerateProjectFiles.bat" -project="%UPROJECT%" -game -engine
exit /b %ERRORLEVEL%
