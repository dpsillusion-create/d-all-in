@echo off
rem Tag-1-Abnahmetest: 1 Dedicated Server + 2 Clients.
start "ARKFALL Server" "%~dp0RunServer.bat"
timeout /t 15 /nobreak >nul
start "ARKFALL Client P1" "%~dp0RunClient.bat" P1
timeout /t 3 /nobreak >nul
start "ARKFALL Client P2" "%~dp0RunClient.bat" P2
echo Im Server-Log nach "PostLogin: Profile=P1" und "Profile=P2 Players=2" suchen.
