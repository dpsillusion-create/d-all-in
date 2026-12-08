@echo off
rem ARKFALL - Tag-1-Pruefung: Engine-Version, Source- oder Launcher-Build, Toolchain. Veraendert nichts.
call "%~dp0ArkEnv.bat"
echo ==== Engine: %UE_ROOT%
type "%UE_ROOT%\Engine\Build\Build.version"
echo.
if exist "%UE_ROOT%\Engine\Source\Programs\UnrealBuildTool" (echo [OK] UnrealBuildTool-Quellen vorhanden -^> vermutlich Source-Build) else (echo [INFO] Keine UBT-Quellen -^> vermutlich Launcher-Build)
if exist "%UE_ROOT%\Engine\Build\InstalledBuild.txt" (echo [INFO] InstalledBuild.txt vorhanden -^> Installed/Launcher-Build: Server-Target vermutlich NICHT baubar) else (echo [OK] Kein InstalledBuild.txt)
echo ==== Visual Studio
"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property displayName
"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -products * -property installationVersion
echo ==== .NET
dotnet --list-sdks
echo ==== Projekt
dir /b "%~dp0.."
