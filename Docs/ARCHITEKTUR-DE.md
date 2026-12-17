# Technische Architektur

## Eigenständiges Spielkonzept
Oath of the Guilds ist der Titel einer eigenen Fantasy-Welt, in der sogenannte
Aschestürme die Grenzlande verwüsten. Eine Eisenwacht oder ein Glutwirker
erkundet mit Verbündeten verlassene Ruinen. Namen, Fertigkeiten und Geometrie
sind eigens für diese Vorlage erstellt.

## Code-Struktur
```
Source/OathOfTheGuilds/
  Public + Private/
    Combat/      GAS AttributeSet, GameplayEffects, UGameplayAbility, Skillklassen
    Characters/  AOGCharacter, Eingabe, Wahl der Klasse, Loadout, KI
    World/       AOGGameMode, Arena-Geometrie, Zonen-Subsystem
    UI/          C++ Canvas-Debug-HUD
  Private/Tests/ Automation-Test
Config/          Engine, Input und Projekteinstellungen
Content/Maps/    Platz für im Editor gespeicherte Maps
Tools/           Windows-Build und statische Prüfung
```

Die Gameplay-Systeme liegen in einem Runtime-Modul und getrennten
Verantwortungsbereichen; es gibt noch keine getrennten Unreal-Plugins.
Der Charakter vereint fürs MVP Input, Kämpfen und einfache KI. Diese
Verantwortlichkeiten können später in ActorComponents aufgeteilt werden.

## Kampffluss
1. Spieler drückt einen Slot. AOGCharacter sendet Slotindex über das eigene Pawn-RPC.
2. Server prüft Slotgrenzen, lebt der Charakter, gültiger GAS-SpecHandle.
3. UAbilitySystemComponent aktiviert die gewährte UOGAbility.
4. Ability validiert gegnerisches Ziel, Reichweite, Sichtlinie, Energie,
   Cooldown und GAS-Commit. Selbstfertigkeiten wählen den eigenen Charakter.
5. Instant GameplayEffects ändern Health/Energy über SetByCaller-Deltas.
6. Attribute und Ablaufzeiten replizieren; das HUD liest die Werte.
7. Ability beendet sich; bei 0 LP kann Charakter nicht weiter kämpfen.

GAS läuft absichtlich server-only. Der Prototyp hält Cooldowns in einer
replizierten Slot-Tabelle und Kosten in einem Instant-Effekt; noch keine
GameplayEffect-Duration-Tags, Prediction, TargetData oder Animation Tasks.
Die SpecHandles werden serverseitig gespeichert. Der Client übermittelt
keine Schadenswerte, Zielobjekte oder Kosten. Für öffentlichen Wettbewerb
muss das RPC-Aufruflimit zusätzlich implementiert und getestet werden.

## Klassen und Startfähigkeiten (Balance vorläufig)
| Fertigkeit | Typ | Stärke | Energie | CD (s) | Reichweite (m) |
|---|---|---:|---:|---:|---:|
| Aschehieb | Schaden | 18 | 5 | 1,4 | 2,4 |
| Torbrecher | Schaden | 34 | 16 | 5 | 2,5 |
| Eisenpuls | Schaden | 24 | 10 | 3 | 4,2 |
| Glutpfeil | Schaden | 16 | 7 | 1,5 | 14,5 |
| Aschenlanze | Schaden | 37 | 20 | 5 | 16,5 |
| Nachtfunke | Schaden | 26 | 12 | 3 | 11 |
| Dornenbolzen | Schaden | 21 | 9 | 2,4 | 10 |
| Grabmal | Schaden | 50 | 29 | 9 | 8,5 |
| Wundnaht | Selbstheilung | 32 | 18 | 8 | Selbst |
| Sammlung | Energie | 33 | 0 | 12 | Selbst |

Eisenwacht: Aschehieb, Torbrecher, Eisenpuls, Dornenbolzen, Glutpfeil,
Grabmal, Wundnaht, Sammlung.
Glutwirker: Glutpfeil, Aschenlanze, Nachtfunke, Grabmal, Dornenbolzen,
Eisenpuls, Wundnaht, Sammlung.
Start: 120 LP, 100 Energie, +4 Energie pro Sekunde.
Alle Angriffe sind sofortige Werteänderungen, noch keine Projektile, Animationen
oder Status-Effekte. Das vermeidet ungetestete Netcode-Abhängigkeiten.

## KI
Begleiter verfolgen das Ziel ihres Anführers, suchen Gegner um sich herum,
nutzen Basisangriffe, Selbstheilung und Energieauffüllung. Gegner suchen
Spieler und Verbündete innerhalb ihrer Wahrnehmungsdistanz.
Die KI basiert auf AAIController plus direkter Bewegungssteuerung im Tick;
sie nutzt noch kein NavMesh, Behavior Tree, EQS, taktische Formationen oder
generative KI. Hinter Hindernissen kann sie daher steckenbleiben.

## Server und spätere echte Instanzen
Aktuell: ein Serverprozess = eine gemeinsame Karte, ein Weltzustand.
GameMode erzeugt Gegner und Begleiter serverseitig. AOGZoneSubsystem enthält
eine festgelegte Liste zugelassener Zonen und kapselt ServerTravel.
ServerTravel bewegt alle verbundenen Spieler. Keine Persistenz zwischen Karten.

Zielarchitektur (noch nicht implementiert):
- Auth/Lobby → Party/Build-Auswahl → Instanz-Allocator.
- Separater Dedicated-Server-Prozess pro Party und Abenteuer.
- Session-/Ticketprüfung und Rückkehr in den Außenposten.
- Persistenter PlayerState plus Datenbank für Charaktere, Quests und Loot.
- Nutzung des Unreal Online Subsystems oder eines später ausgewählten Backends.
- Relevanz, Rate Limits, Validierung, Load-/Soak-Tests und Verbindungsfehler.

## Erweiterungsreihenfolge
1. Lokaler Build und Multiplayer-Tests, Fehler beseitigen.
2. Eigene Meshes, Skelette, Animationen, Niagara-Effekte und ein UMG-HUD.
3. Datengetriebene Fertigkeiten (PrimaryDataAssets), Build-Editor, GAS Tags,
   Gameplay Cues, Condition Effects und Skill-Kombinationen.
4. NavMesh und Behavior Trees, Aggro, bessere Heilung und Formation.
5. Quest-/Mission-System, Inventar, Beute, Dialoge und Speichern.
6. Instanz-Allocator, Sitzungen, Dedicated-Server-Build und Backend.

## Offizielle technische Referenzen
- Gameplay Ability System: https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-ability-system-for-unreal-engine
- Ability-Lebenszyklus: https://dev.epicgames.com/documentation/en-us/unreal-engine/using-gameplay-abilities-in-unreal-engine
- ActorInfo: https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/GameplayAbilities/UAbilitySystemComponent/InitAbilityActorInfo
Die Dokumentation kann standardmäßig neuere Engine-Versionen zeigen;
im Epic Dokumentationsmenü bei Bedarf auf 5.5 umschalten.
