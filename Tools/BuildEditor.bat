@echo off
setlocal
set "PROJECT_ROOT=%~dp0.."
set "UPROJECT=%PROJECT_ROOT%\CalamityHunt.uproject"

if defined UE_ROOT (
  set "ENGINE_ROOT=%UE_ROOT%"
) else (
  set "ENGINE_ROOT=C:\Program Files\Epic Games\UE_5.5"
)

if not exist "%ENGINE_ROOT%\Engine\Build\BatchFiles\Build.bat" (
  echo Unreal Engine 5.5 was not found at "%ENGINE_ROOT%".
  echo Set UE_ROOT to your UE 5.5 install folder and rerun.
  exit /b 1
)

call "%ENGINE_ROOT%\Engine\Build\BatchFiles\Build.bat" CalamityHuntEditor Win64 Development -Project="%UPROJECT%" -WaitMutex
exit /b %ERRORLEVEL%
