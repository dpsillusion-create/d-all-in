@echo off
rem Baut das Dedicated-Server-Target. Erfordert Source-Build der Engine.
call "%~dp0ArkEnv.bat"
call "%ARK_BUILD%" ARKFALLServer Win64 Development -Project="%ARK_PROJECT%" -WaitMutex
