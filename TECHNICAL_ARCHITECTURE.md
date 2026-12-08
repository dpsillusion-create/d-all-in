# ARKFALL – Technische Architektur (Entwurf v0.1, Tag 0)

Status: **geplant, nicht implementiert.**

## 1. Grundprinzipien
- **Dedicated Server ab Tag 1.** Jedes System wird zuerst serverautoritativ gebaut; kein Singleplayer-Zwischenstand.
- **Code-first.** Spiellogik in C++ (Modul `ARKFALL`), Blueprints nur als Daten-/Darstellungs-Unterklassen. Grund: versionierbar, für Claude prüf- und reparierbar, sauber replizierbar.
- **Daten getrieben.** Waffen, Gegner, Loot-Tabellen, Missionen als `UPrimaryDataAsset`/DataTables.
- **Native Engine-Features vor Plugins.** Geplante Engine-Plugins (alle Bestandteil von UE, 0 €): Enhanced Input, Gameplay Abilities (GAS), GameplayTags, AIModule/AI Perception, Niagara, CommonUI (optional), PythonScriptPlugin (nur Editor).

## 2. Targets & Module
```
Source/
  ARKFALL.Target.cs          (Game/Client+Standalone)
  ARKFALLClient.Target.cs    (reiner Client)
  ARKFALLServer.Target.cs    (Dedicated Server – benötigt Source-Engine)
  ARKFALLEditor.Target.cs
  ARKFALL/                   (Runtime-Modul)
    Core/       GameInstance, Settings, Log-Kategorien
    Game/       GameModes, GameStates, PlayerStates
    Player/     PlayerController, Character, MovementComponent, Kamera
    Combat/     Weapons, Hit-Validierung, Damage, Health/Attributes
    Abilities/  GAS AttributeSets, Fähigkeiten
    AI/         Gegner-Charakter, AIController, Perception
    Loot/       ItemDefinition, LootTable, Pickup, Inventory
    Mission/    MissionDefinition, Objectives, MissionManager
    Persistence/ SaveGame, IPersistenceBackend
    UI/         HUD, Widgets (C++-Basis)
```

## 3. Gameplay-Framework (Klassenübersicht)
| Klasse | Läuft auf | Aufgabe |
|---|---|---|
| `UArkGameInstance` | Client+Server | Verbindung, Profilname, Travel-Hilfen |
| `AArkHubGameMode` | Server | Raumstation, Spawn, Missionsstart-Abstimmung |
| `AArkMissionGameMode` | Server | Gegner-Spawns, Missionsablauf, Abschluss, Rückreise |
| `AArkGameState` | repliziert | Missionsstatus, Ziele, Bereitschaft der Spieler |
| `AArkPlayerState` | repliziert | Inventar (FastArray), Level/XP, ASC-Owner, Profil-ID |
| `AArkPlayerController` | Owner | Input, HUD, Client-RPCs (Trefferfeedback) |
| `AArkCharacter` | alle | TP-Mesh, FP-Arme (nur lokal), Kamera, Waffenhalterung |
| `UArkCharacterMovementComponent` | alle | Sprint über `FSavedMove`-Flags (Prediction + Reconciliation durch CMC) |
| `UArkAbilitySystemComponent` + `UArkAttributeSet` | Server-autoritativ | Health, Shield, Cooldowns, Fähigkeiten |
| `AArkWeapon` + `UArkWeaponDefinition` | alle | Feuermodus, Munition, Rückstoß, Visierung |
| `AArkEnemyCharacter` + `AArkAIController` | Server (KI) | Perception, Verfolgung, Angriff, Loot-Drop |
| `AArkLootPickup` | repliziert | Weltobjekt, Aufnahme per Server-RPC |
| `UArkPersistenceSubsystem` | Server | Laden/Speichern pro Profil |

## 4. Movement & Kamera
- CharacterMovementComponent (eingebaute Client-Prediction und Server-Korrektur). Sprint als Custom-Flag in `FSavedMove`, nicht als freies RPC → keine Korrekturen-Ruckler.
- Beschleunigung/Abbremsen über CMC-Parameter (`MaxAcceleration`, `BrakingDecelerationWalking`, `GroundFriction`) je Zustand.
- Anthem-artige Mobilität (Dash/Jetpack) ist Ausbaustufe und wird als GAS-Fähigkeit oder CMC-Custom-Mode ergänzt.
- **Kamera TP:** SpringArm, Schulteroffset. **ADS → FP:** Kamera blendet (Timeline/Interp ~0,15–0,2 s) auf Visier-Socket der Waffe (`SightSocket`), FOV je Waffe (`AdsFov`), TP-Mesh für Owner ausgeblendet, FP-Arme eingeblendet. Andere Spieler sehen weiterhin TP-Mesh in Zielpose.
- Repliziert: nur `bIsAiming`, `bIsSprinting` (CMC) und Aim-Pitch (`GetBaseAimRotation`). Kamera bleibt rein lokal.

## 5. Gunplay & Trefferregistrierung
1. Client: Trace aus Kamera (TP) bzw. Visier (FP) → Zielpunkt `P`. Zweiter Trace Lauf → `P`; trifft er vorher etwas, ist das der echte Treffer (verhindert Schüsse durch Deckungskanten, ohne Deckungssystem).
2. Client spielt Mündungsfeuer/Sound/Rückstoß **sofort lokal** (kosmetische Vorhersage).
3. `ServerFire(Origin, Direction, ClientTime, Seed)` (unreliable bei Automatik, gebündelt; reliable für Einzelschuss).
4. Server validiert: Feuerrate, Munition, Origin-Abstand zum Pawn (Toleranz), Richtung ±Toleranz, Spread über gemeinsamen Seed → führt **eigenen** Trace aus → Schaden via GAS-GameplayEffect.
5. Server → `ClientConfirmHit` (Hitmarker) an Schützen; Einschlagseffekte per Multicast unreliable mit Relevancy.
6. Ausbaustufe: serverseitiges Hitbox-Rewind (Lag Compensation) – nach Tag 10.
- Munition/Nachladen: Server autoritativ, Client sagt Magazin-Zähler voraus, Server korrigiert.
- Rückstoß: rein clientseitig auf Kamera (Kurve je Waffe), Spread serverseitig deterministisch.
- Waffentypen v1: Sturmgewehr (Kimme/Korn bzw. Rotpunkt), Handfeuerwaffe (Kimme/Korn), Scharfschützengewehr (Zielfernrohr mit Overlay/Render-Target-light).

## 6. Gesundheit, Tod, Fähigkeiten
- GAS AttributeSet: Health, MaxHealth, Shield, MaxShield, (später) Weapon-/Ability-Stats.
- Tod: Server setzt Zustand, Ragdoll/Animation lokal, Respawn nach X s am Checkpoint (Mission) bzw. Spawnpunkt (Hub). Koop: Wiederbeleben ist Ausbaustufe.
- Fähigkeiten v1: Granate, Schild-Regeneration o. Ä. – GAS-Abilities mit Cooldown-GE (Prediction integriert).

## 7. Gegner-KI (serverseitig)
- `AArkAIController` mit `UAIPerceptionComponent` (Sight + Damage), Verhalten als Behavior Tree **oder** C++-Zustandsautomat (Entscheidung Tag 6; Präferenz: BT-Assets per Python-Skript, Tasks in C++).
- Typen v1: Nahkämpfer (Rush), Fernkämpfer (Hitscan mit Ungenauigkeit). Gegner nutzen dasselbe Schaden-/Health-System.
- Tod → `ULootTable` würfelt serverseitig → spawnt `AArkLootPickup` (repliziert).

## 8. Loot & Inventar
- `UArkItemDefinition` (DataAsset): Typ, Seltenheit (Common/Uncommon/Rare/Legendary/Exotic), Basiswerte.
- `FArkItemInstance` (GUID, DefinitionId, Seltenheit, gewürfelte Stats).
- Inventar: `FFastArraySerializer` im PlayerState (Delta-Replikation, nur an Owner via `COND_OwnerOnly`).
- Aufnahme: Interaktion → `ServerPickup(Pickup)` → Distanzprüfung → Inventar. Loot v1 = individuell pro Spieler sichtbar? → **Entscheidung v1: gemeinsamer Drop, wer aufhebt bekommt es** (einfach); persönlicher Loot ist Ausbaustufe.

## 9. Raumstation, Mission, Spielfluss
- Hauptmenü (Client-Map) → `open <IP>:7777?Profile=<Name>` → Hub-Map auf Dedicated Server.
- Missionsterminal im Hub: Spieler melden Bereitschaft (Server-RPC), wenn alle bereit → `ServerTravel` (seamless) zur Missions-Map.
- Mission v1: Gebiet räumen → Objekt aktivieren/verteidigen → Boss-/Elite-Welle → Extraktionspunkt (kein Extraction-Shooter, nur Missionsende) → `ServerTravel` zurück zum Hub.
- Erweiterbarkeit: Hub- und Missionsserver später getrennt (ClientTravel zwischen Serverinstanzen, Persistenz zentral) – Schnittstellen jetzt so schneiden, dass Missionsdaten nicht im Hub-GameMode leben.

## 10. Persistenz
- `UArkPersistenceSubsystem` (GameInstanceSubsystem, nur Server) hinter Interface `IArkPersistenceBackend`.
- v1-Backend: `USaveGame` pro Profil in `Saved/SaveGames/Profiles/<Profil>.sav` auf dem **Server**.
- Gespeichert: Inventar, Ausrüstung, Level/XP, abgeschlossene Missionen.
- Speicherzeitpunkte: Missionsabschluss, Travel, Logout, periodisch.
- Später austauschbar gegen DB/Backend-Dienst.

## 11. Netzwerk-Budget-Regeln
- Kamera, Rückstoß, Animationen nie replizieren.
- Inventar nur an Owner. Effekte unreliable + Relevancy. NetUpdateFrequency pro Actor-Typ setzen (Pickups niedrig, Gegner mittel).
- Push-Model-Replikation wo sinnvoll.

## 12. Test-Setup
- Lokal: `ARKFALLServer.exe /Game/Maps/Hub -log -port=7777` + zwei `ARKFALLClient.exe 127.0.0.1:7777?Profile=P1/P2`.
- Editor: PIE „Play as Client“, 2 Spieler, „Run Under One Process“ aus für realistischere Tests.
- Netzwerkbedingungen: `Net PktLag=80`, `Net PktLoss=2` zum Härten.
