# ARKFALL – PROJECT_STATE

> Maßgebliche Zustandsdatei. Jede Sitzung liest diese Datei und `NEXT_ACTION.md` zuerst.

| Feld | Wert |
|---|---|
| Aktueller Challenge-Tag | **Tag 1 – Projektgrundlage** (Freigabe erteilt 2026-12-08) |
| Phase | Code-Grundgerüst geschrieben; **wartet auf ersten Build auf dem Windows-Rechner** |
| Stand vom | 2026-12-08 |
| Projektpfad (verbindlich) | `E:\UE5\ARKFALL-Neu` |
| Repository | `dpsillusion-create/d-all-in`, Branch `claude/sharp-sagan-sz2mjt` (Projektwurzel = Repo-Wurzel) |
| Engine | UE 5.8.4 – auf Zielrechner **unverifiziert** |
| Ausführungsort bisher | Cloud-Container ohne Zugriff auf den Windows-Rechner |

## Status-Legende
✅ getestet · 🟨 teilweise getestet · 📝 nur implementiert · ⬜ nicht begonnen · ❌ fehlerhaft

## Systeme
| System | Status | Dateien |
|---|---|---|
| .uproject, 4 Targets (Game/Client/Server/Editor), Build.cs | 📝 | `ARKFALL.uproject`, `Source/*.Target.cs` |
| Log-Kategorien, Modul | 📝 | `Source/ARKFALL/ARKFALL.cpp`, `ArkLog.h` |
| GameInstance (JoinServer mit `?Profile=`) | 📝 | `Core/ArkGameInstance.*` |
| GameModeBase/Hub/Mission, Login-Profil, Seamless Travel aktiv | 📝 | `Game/*` |
| GameState (SessionPhase), PlayerState (ProfileId, CopyProperties) | 📝 | `Game/*` |
| Character (TP-Kamera, Platzhalter-Körper, Aim-Replikation) | 📝 | `Player/ArkCharacter.*` |
| Movement mit vorhergesagtem Sprint/Aim (SavedMove-Flags) | 📝 | `Player/ArkCharacterMovementComponent.*` |
| Enhanced Input zur Laufzeit erzeugt (WASD, Maus, Space, Shift, RMB, LMB) | 📝 | `Player/ArkPlayerController.*` |
| Konfiguration (Maps, GameModes je Map-Präfix, Port 7777, Input) | 📝 | `Config/*.ini` |
| Graybox-Maps-Generator (Python, Editor) | 📝 | `Tools/Editor/create_graybox_maps.py` |
| Start-/Build-/Prüfskripte | 📝 | `Tools/*.bat` |
| Animationen, Waffen, KI, Loot, Mission, Persistenz | ⬜ | – |

## Letzte erfolgreiche Tests
- Keine. Einziger Check: Python-Syntax des Map-Skripts (py_compile) ✅.

## Aktuell bearbeitete Aufgabe
- Tag-1-Abnahme: Build + 1 Server + 2 Clients. Blockiert durch fehlenden Zugriff auf Windows-Rechner.

## Nächster konkreter Schritt
- Siehe `NEXT_ACTION.md`.
