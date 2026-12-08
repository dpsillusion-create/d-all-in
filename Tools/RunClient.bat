@echo off
rem Aufruf: RunClient.bat <Profilname> [Adresse]   z.B. RunClient.bat P1 127.0.0.1:7777
call "%~dp0ArkEnv.bat"
set ARK_PROFILE=%1
if "%ARK_PROFILE%"=="" set ARK_PROFILE=Player1
set ARK_ADDR=%2
if "%ARK_ADDR%"=="" set ARK_ADDR=127.0.0.1:7777
"%ARK_EDITOR%" "%ARK_PROJECT%" %ARK_ADDR%?Profile=%ARK_PROFILE% -game -log -windowed -ResX=1280 -ResY=720 -nosteam
