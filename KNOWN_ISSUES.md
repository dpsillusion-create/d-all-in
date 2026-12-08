# KNOWN_ISSUES – Risiken, Einschränkungen, Unverifiziertes

Status-Legende: 🔴 blockierend · 🟠 hoch · 🟡 mittel · ⚪ niedrig

## Technische Risiken für das Koop-Ziel

| ID | Risiko | Stufe | Gegenmaßnahme |
|---|---|---|---|
| R0 | **Kein Zugriff der aktuellen Cloud-Sitzung auf den Windows-Rechner.** Ohne Zugriff kann weder kompiliert, gestartet noch getestet werden. Unreal-Projekte lassen sich nicht sinnvoll „blind“ entwickeln. | 🔴 | Claude Code lokal auf dem Windows-Rechner oder Remote Control (NEXT_ACTION.md). |
| R1 | **Dedicated Server mit Launcher-Engine.** Bei den bisherigen UE5-Versionen enthalten Launcher-Installationen keine Server-Target-Unterstützung (`*Server.Target.cs` baut nicht). Für 5.8.4 auf dem Zielrechner noch nicht verifiziert. | 🔴 | Source-Build UE 5.8.4 von GitHub (Epic-Account mit GitHub verknüpfen, Tag `5.8.4-release`). Kein stiller Rückfall auf Listen Server. |
| R2 | Source-Build: ~150–250 GB Speicher, 1–4 h Kompilierzeit, Visual Studio 2022 (aktuelle Version) mit C++-Workload, Windows SDK, passende .NET-Version. | 🟠 | Am Tag 1 parallel zu Code-Grundlage bauen; Engine-Verzeichnis außerhalb des Projekts benötigt **Zustimmung des Benutzers** (Änderung außerhalb Projektordner). |
| R3 | Blueprints, Maps, Animation-Assets sind Binärdateien – Claude kann sie nicht als Text schreiben. | 🟠 | Code-first: Logik in C++, Blueprints nur dünne Unterklassen; Asset-Erstellung über Unreal-Python-Editor-Skripte (`PythonScriptPlugin`, Engine-Bestandteil) und Commandlets. Manuelle Editor-Schritte klar dokumentieren. |
| R4 | Fab-Assets erfordern Epic-Login + „Kaufen/Hinzufügen“ für 0 € in Browser/Launcher. Claude hat keinen Login. | 🟠 | Benutzer fügt Assets zur Bibliothek hinzu, oder Claude nutzt Computer-Use mit Bestätigung. Preis 0 € vor jedem Klick prüfen. Fallback: Epic-eigene kostenlose Inhalte (z. B. Lyra-Starter-Assets, Mannequins, Paragon-Charaktere) – Lizenz jeweils prüfen. |
| R5 | Third-Person-Schuss vs. Kamera: Parallaxe zwischen Kamera und Lauf führt zu „Schüssen in Wände“. | 🟡 | Zwei-Phasen-Trace (Kamera → Zielpunkt, dann Lauf → Zielpunkt), siehe TECHNICAL_ARCHITECTURE §5. |
| R6 | TP→FP-Wechsel beim Zielen in Multiplayer: Mesh-Sichtbarkeit (OwnerNoSee/OnlyOwnerSee), Animation-Sync. | 🟡 | FP-Arme nur lokal, Third-Person-Mesh für andere; nur `bIsAiming` repliziert. |
| R7 | Seamless Travel Hub↔Mission mit Erhalt von Inventar/PlayerState. | 🟡 | `CopyProperties`/`OverrideWith` im PlayerState, Persistenz zusätzlich vor jedem Travel speichern. |
| R8 | Spieleridentität ohne Online-Subsystem (NULL OSS vergibt pro Start andere IDs) → Persistenz-Zuordnung. | 🟡 | Login-Option `?Profile=<Name>` im Prototyp; Interface für späteren Account-Dienst. |
| R9 | Nutzungslimits / Sitzungsabbrüche. | 🟡 | Wiederaufnahme-Dateien, kleine abgeschlossene Schritte, häufige Commits. |
| R10 | UE 5.8.4 als Hotfix-Version nicht öffentlich bestätigt (Recherche fand nur 5.8). | ⚪ | Am Zielrechner per `Build.version` prüfen. |
| R11 | Windows-Firewall-Abfrage beim ersten Serverstart. | ⚪ | Für lokalen Test 127.0.0.1; Firewall-Änderungen nur mit Zustimmung. |

## Bekannte Fehler
- Keine (kein Code vorhanden).

## Noch nicht verifizierte Funktionen
- Alles. Siehe PROJECT_STATE.md.
