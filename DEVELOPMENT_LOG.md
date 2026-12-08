# DEVELOPMENT_LOG

## 2026-12-08 – Tag 0: Technische Vorbereitung (Cloud-Sitzung)

**Geprüft**
- Ausführungsumgebung: Linux-Cloud-Container, Repository `dpsillusion-create/d-all-in` (leer, keine Commits), Branch `claude/sharp-sagan-sz2mjt`.
- Remote Control: keine freigegebenen Ordner des Windows-Rechners → `E:\UE5\ARKFALL-Neu` **nicht erreichbar**.
- Öffentliche Recherche: UE 5.8 ist veröffentlicht (Juni 2026; Launcher/GitHub/Linux). Hotfix 5.8.4 und Server-Target-Unterstützung der Launcher-Version nicht online bestätigt.

**Neue Dateien**
- PROJECT_STATE.md, NEXT_ACTION.md, DEVELOPMENT_LOG.md, TECHNICAL_ARCHITECTURE.md, ASSET_REGISTER.md, PLUGIN_REGISTER.md, KNOWN_ISSUES.md, CLAUDE.md, docs/DEVELOPMENT_PLAN.md, .gitignore

**Technische Entscheidungen (vorläufig, Tag 0)**
- Code-first C++ mit dünnen Blueprints; GAS für Attribute/Fähigkeiten; CMC-SavedMoves für Sprint; Zwei-Phasen-Trace für TP-Treffer; FastArray-Inventar; SaveGame-Backend hinter Interface; Seamless ServerTravel Hub↔Mission auf einer Serverinstanz.

**Tests**
- Keine (kein Code, kein Engine-Zugriff).

**Nicht durchgeführt**
- Keine Projektdateien in `E:\UE5\ARKFALL-Neu` verändert. Bestehendes ARKFALL-Projekt nicht berührt.

## 2026-12-08 – Tag 1: Projektgrundlage (Code, ohne Build)

Freigabe zur Entwicklung durch den Benutzer erteilt. Zugriff auf den Windows-Rechner weiterhin nicht vorhanden (Remote Control leer; die verbundenen MCP-Dienste – Gmail, Google Drive/Docs, Notion, Artifacts – haben keinen Dateisystemzugriff).

**Neue Dateien**
- `ARKFALL.uproject`, `Source/ARKFALL{,Client,Server,Editor}.Target.cs`, `Source/ARKFALL/ARKFALL.Build.cs`
- `Source/ARKFALL/ARKFALL.cpp`, `ArkLog.h`
- `Core/ArkGameInstance.*`, `Game/ArkGameModeBase.*`, `Game/ArkHubGameMode.*`, `Game/ArkMissionGameMode.*`, `Game/ArkGameState.*`, `Game/ArkPlayerState.*`
- `Player/ArkCharacter.*`, `Player/ArkCharacterMovementComponent.*`, `Player/ArkPlayerController.*`
- `Config/DefaultEngine.ini`, `DefaultGame.ini`, `DefaultInput.ini`
- `Tools/ArkEnv.bat`, `CheckEnvironment.bat`, `BuildEditor.bat`, `BuildServer.bat`, `RunServer.bat`, `RunClient.bat`, `RunLocalTest.bat`, `Tools/Editor/create_graybox_maps.py`
- `.gitattributes` (CRLF für .bat, Git LFS für .uasset/.umap)

**Technische Entscheidungen**
- Enhanced-Input-Aktionen werden zur Laufzeit erzeugt → keine Binär-Assets für Steuerung nötig.
- Sprint/Aim über `FLAG_Custom_0/1` der Saved Moves (Client-Prediction + Server-Reconciliation durch CMC).
- `bIsAiming` repliziert `COND_SkipOwner`; Kamera rein lokal.
- GameMode je Map über `GameModeMapPrefixes` (L_Hub / L_Mission).
- Profil-ID aus Login-Option `?Profile=` (bereinigt, max. 32 Zeichen), übertragen per `CopyProperties` beim Seamless Travel.
- Dedicated-Server-Tests während der Entwicklung über `UnrealEditor.exe … -server` (echter Dedicated Server, ungecookt); gepackter Server später per Source-Build.

**Tests**
- Python-Syntaxcheck des Map-Skripts ✅. C++ **nicht kompiliert** (keine Engine verfügbar). Kein Laufzeittest.
