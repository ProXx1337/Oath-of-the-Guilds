@echo off
setlocal
rem Usage: Build-Windows.bat "C:\Program Files\Epic Games\UE_5.5"
if "%~1"=="" (
  echo Bitte UE 5.5 Installationspfad als erstes Argument uebergeben.
  exit /b 2
)
set "BUILD=%~1\Engine\Build\BatchFiles\Build.bat"
if not exist "%BUILD%" (
  echo Build.bat nicht gefunden: "%BUILD%"
  exit /b 2
)
for %%I in ("%~dp0..\OathOfTheGuilds.uproject") do set "PROJECT=%%~fI"
call "%BUILD%" OathOfTheGuildsEditor Win64 Development -Project="%PROJECT%" -WaitMutex
exit /b %errorlevel%
