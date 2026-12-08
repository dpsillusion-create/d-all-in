# NEXT_ACTION – Tag 1 Abnahme

## Blocker
Die Cloud-Sitzung sieht `E:\UE5\ARKFALL-Neu` nicht. Nächster Schritt muss auf dem Windows-Rechner laufen:
- **Empfohlen:** Claude Code lokal starten (Claude-Desktop-App → Code, Ordner `E:\UE5\ARKFALL-Neu`), oder
- Remote Control: Claude Desktop → Settings → Claude Code → Remote Control → Ordner `E:\UE5\ARKFALL-Neu` freigeben.

## Schritte (in dieser Reihenfolge)
1. Inhalt von `E:\UE5\ARKFALL-Neu` prüfen. **Ist er leer:** `git clone -b claude/sharp-sagan-sz2mjt https://github.com/dpsillusion-create/d-all-in.git E:\UE5\ARKFALL-Neu`.
   **Liegt dort schon ein Projekt:** nichts überschreiben – Inhalt dokumentieren und Zusammenführung entscheiden.
2. `Tools\CheckEnvironment.bat` ausführen (setzt ggf. vorher `set UE_ROOT=...`). Ergebnis in DEVELOPMENT_LOG.md.
3. Rechtsklick `ARKFALL.uproject` → „Switch Unreal Engine version“ → 5.8.4 → Visual-Studio-Dateien erzeugen.
4. `Tools\BuildEditor.bat` → Compilerfehler beheben, bis der Build grün ist.
5. Editor öffnen → Tools → Execute Python Script → `Tools\Editor\create_graybox_maps.py`.
6. `Tools\RunLocalTest.bat` → im Server-Log `PostLogin: Profile=P1 …` und `Profile=P2 Players=2` bestätigen; beide Clients bewegen sich und sehen einander.
7. Erst danach Tag 1 als ✅ markieren und mit Tag 2 (Animationen/Mannequin, Movement-Feinschliff, Lag-Test `Net PktLag=100`) weitermachen.
8. Parallel (mit Zustimmung): UE-5.8.4-Source-Build für gepackten Server vorbereiten.
