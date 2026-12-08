@echo off
rem ARKFALL - gemeinsame Pfade. UE_ROOT auf die Engine zeigen lassen (Ordner, der "Engine\" enthaelt).
rem Beispiel Launcher:     set UE_ROOT=C:\Program Files\Epic Games\UE_5.8
rem Beispiel Source-Build: set UE_ROOT=E:\UE5\UnrealEngine-5.8.4
if "%UE_ROOT%"=="" set UE_ROOT=C:\Program Files\Epic Games\UE_5.8
set ARK_PROJECT=%~dp0..\ARKFALL.uproject
set ARK_EDITOR=%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor.exe
set ARK_BUILD=%UE_ROOT%\Engine\Build\BatchFiles\Build.bat
if not exist "%ARK_EDITOR%" echo [ARKFALL] WARNUNG: UnrealEditor.exe nicht gefunden unter %UE_ROOT%
