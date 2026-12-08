# ARKFALL – 10-Tage-Entwicklungsplan

Regel: Vorzeitig erreichte Tagesziele → sofort nächster Tag bzw. Zusatzprioritäten. Jeder Tag endet mit einem dokumentierten, gebauten und (soweit möglich) getesteten Stand.
Kritischer Pfad: **Engine-Source-Build** → Server-Target → zwei Clients → Movement → Waffen → KI → Mission → Loot → Hub → Persistenz.

| Tag | Inhalt | Abnahmekriterium (muss getestet sein) |
|---|---|---|
| **1** | Zielrechner prüfen (Engine-Version, Toolchain). Source-Build 5.8.4 anstoßen (falls nötig, mit Zustimmung). C++-Projekt, Module, 4 Targets, Log-Kategorien, GameInstance/Modes/States/Controller-Gerüst, Test-Maps (Graybox Hub + Mission). Start-Skripte (`Tools/RunServer.bat`, `RunClient.bat`). | Server-Build startet, **zwei Clients verbinden sich mit 127.0.0.1:7777** und spawnen. |
| **2** | `AArkCharacter`, eigene CMC (Sprint via SavedMove), Enhanced Input, TP-Kamera, Lokomotions-AnimBP (Mannequin/kostenlose Animationen), Replikation Aim-Pitch. | Zwei Spieler bewegen sich synchron, auch mit `PktLag=100` ohne sichtbare Korrekturen. |
| **3** | ADS: TP→FP-Übergang, FP-Arme, Sight-Sockets, FOV je Waffe, Zielfernrohr-Overlay, Waffenpositionierung, Mesh-Sichtbarkeit. | Zielen funktioniert für beide Clients; Gegenseite sieht korrekte Zielpose. |
| **4** | `AArkWeapon` + Definitionen (AR, Pistole, Sniper), ServerFire-Pipeline mit Validierung, Munition, Nachladen, Rückstoß, Spread-Seed, Mündungsfeuer/Einschläge (Niagara), Hitmarker. Zieldummy. | Treffer aus TP und FP registrieren serverseitig zuverlässig, auch mit Latenz. |
| **5** | GAS-Setup, AttributeSet (Health/Shield), Damage-GE, Tod, Respawn, 1–2 Fähigkeiten mit Cooldown, HUD (Leben, Munition, Cooldown). | Spieler können sterben/respawnen, Fähigkeiten replizieren korrekt. |
| **6** | Gegner-Basisklasse, AI Perception, Verfolgung, Nah- und Fernangriff, Spawner, Tod, Loot-Hook. | Zwei Spieler bekämpfen gemeinsam Gegner auf dem Dedicated Server. |
| **7** | ItemDefinitions, Seltenheit, LootTables, Drops, Aufnahme, FastArray-Inventar, Ausrüsten von Waffen aus dem Inventar, Inventar-UI (einfach). | Loot droppt, wird aufgehoben, korrekt nur beim Aufheber im Inventar und ausrüstbar. |
| **8** | Hauptmenü (Verbindung + Profilname), Raumstation (Graybox → kostenlose Sci-Fi-Assets), Interaktionssystem, Missionsterminal mit Bereitschaft, Seamless Travel. | Beide Spieler starten aus der Station gemeinsam eine Mission. |
| **9** | Testmission (Räumen → Aktivieren/Verteidigen → Elite → Abschluss), gemeinsamer Fortschritt im GameState, Rückkehr zum Hub, Persistenz-Subsystem. | Vollständiger Kreislauf; nach Server-Neustart ist Inventar erhalten. |
| **10** | Gesamttest gemäß 11-Punkte-Szenario, Packaging (Client + Server Shipping/Development), Netzwerktests mit Lag/Loss, Bugfixing, Doku vervollständigen. | Das komplette Testszenario läuft mit gepackten Builds. |

## Zusatzarbeit bei Vorsprung (in dieser Reihenfolge)
Gunplay-Feinschliff → Animationen FP/TP → zusätzliche Waffen → weiterer Gegnertyp → Loot-Varianten/Stats → Stationsgestaltung → weitere Missionsziele → Netzwerkstabilität/Lag Compensation → HUD → Mobilität (Dash/Jetpack, Anthem-Gefühl).

## Asset-Strategie
1. Graybox zuerst (Engine-Basisformen, Mannequin) → Spielkreislauf nie durch Assets blockiert.
2. Fab-Suche gezielt nach Kategorie (Station, Innenräume, Waffen, Gegner, Animationen, VFX, Sounds, UI), nur 0 € zum Zeitpunkt des Hinzufügens, Lizenz notieren (ASSET_REGISTER.md).
3. Nur benötigte Teilpakete migrieren, keine Komplettbibliotheken.
