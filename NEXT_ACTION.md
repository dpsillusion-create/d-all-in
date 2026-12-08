# NEXT_ACTION

## Blockiert durch: Freigabe + Ausführungsumgebung

Bevor Tag 1 beginnen kann, muss der Benutzer entscheiden/bereitstellen:

1. **Freigabe zur Entwicklung** (ausdrücklich, laut Auftrag Abschnitt 13).
2. **Ausführungsort für Claude Code** – Claude muss auf dem Windows-Rechner arbeiten, auf dem
   `E:\UE5\ARKFALL-Neu` und UE 5.8.4 liegen. Optionen:
   - A (empfohlen): Claude Code lokal auf dem Windows-Rechner starten (Desktop-App oder CLI),
     Arbeitsverzeichnis `E:\UE5\ARKFALL-Neu`.
   - B: Diesen Cloud-Sitzungstyp per Remote Control mit dem Ordner `E:\UE5\ARKFALL-Neu` verbinden
     (Claude Desktop → Settings → Claude Code → Remote Control).
3. **Engine-Variante für Dedicated Server** (siehe KNOWN_ISSUES R1): Source-Build 5.8.4 von GitHub.
4. **Git-Verknüpfung**: Soll `E:\UE5\ARKFALL-Neu` dieses Repository (`d-all-in`) als Projekt-Repo nutzen
   (Empfehlung: ja, mit Git LFS für `.uasset`/`.umap`)?

## Danach: Tag 1, Schritt 1 (auf dem Windows-Rechner)
Ausführen und Ergebnis in DEVELOPMENT_LOG.md festhalten:
```
dir E:\UE5\ARKFALL-Neu
type E:\UE5\ARKFALL-Neu\*.uproject
"<EngineDir>\Engine\Build\Build.version"          (Major/Minor/Patch prüfen = 5.8.4?)
dir "<EngineDir>\Engine\Source\Programs\UnrealBuildTool"   (existiert nur bei Source-Build)
dir "<EngineDir>\Engine\Binaries\Win64\*Server*"
```
Danach: `ARKFALLServer.Target.cs` anlegen und `Build.bat ARKFALLServer Win64 Development` testen
(siehe docs/DEVELOPMENT_PLAN.md, Tag 1).
