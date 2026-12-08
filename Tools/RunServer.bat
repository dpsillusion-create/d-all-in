@echo off
rem Startet einen echten Dedicated Server (NM_DedicatedServer) aus dem Editor-Binary, ungecookt.
rem Funktioniert auch mit Launcher-Engine. Gepackter Server: siehe BuildServer.bat (Source-Build).
call "%~dp0ArkEnv.bat"
"%ARK_EDITOR%" "%ARK_PROJECT%" /Game/ARKFALL/Maps/L_Hub -server -log -port=7777 -nosteam
