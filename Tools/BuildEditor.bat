@echo off
call "%~dp0ArkEnv.bat"
call "%ARK_BUILD%" ARKFALLEditor Win64 Development -Project="%ARK_PROJECT%" -WaitMutex
