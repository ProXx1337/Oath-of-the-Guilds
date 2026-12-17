# Oath of the Guilds — Unreal Engine 5 C++ RPG Starter

Community Unreal Project · Dein Eid. Deine Gilde. Dein Schicksal.

**Version:** 0.1.0 · **Ziel:** Unreal Engine 5.5, Windows 64 Bit · **Sprache der Anleitung:** Deutsch

Eigenständiges Dark-Fantasy-Gruppenrollenspiel. Das Spielprinzip kombiniert taktische
Fertigkeitsleisten, Klassen und kleine Abenteuergruppen mit späteren instanzierten
Gebieten. Es enthält keine übernommenen Spielinhalte, Karten, Charaktere, Musik oder
Oberflächen eines existierenden Spiels.

## Was bereits als C++-Quellcode enthalten ist

- Third-Person-Kamera, relative Bewegung, Sprung und freie Maussteuerung.
- Unreal Gameplay Ability System: replizierter Ability System Component, vier
  Attribute, zehn eigene Gameplay Abilities und zwei instant Gameplay Effects.
- Zwei Klassen mit jeweils acht aktiven Slots und unterschiedlichen Loadouts.
- Tab-Zielwechsel, Energie, Slot-Cooldowns, Gesundheit, Tod und Zielvalidierung
  (Team, Lebensstatus, Reichweite, Sichtlinie) auf dem Server.
- KI-Gefolgsleute (Mara und Iven) sowie drei Gegner; einfaches Folgen, Angriff und
  Selbstheilung. Kein externes KI-Modell erforderlich.
- Native Debug-HUD mit Ziel, HP, Energie und acht beschrifteten Slots.
- Prozedurale kleine Testarena aus Unreal-Engine-Primitiven; serverseitiger Spawn
  replizierter Geometrie und Charaktere.
- Vorbereitung für Listen-Server-Koop und vertrauenswürdige Kartenwechsel:
  Zonen-Subsystem mit Allowlist. Kein Matchmaking und kein fertiger Instanzdienst.
- Strukturprüfer und ein Unreal-Automation-Test für Klassen/Attribute.

**Wichtig:** Das ZIP enthält Quellcode, Konfiguration und Dokumentation, keine
kompilierten UE-Binaries, keine .umap/.uasset oder fertigen Fantasy-Grafiken.
Eine lokale Unreal-Installation ist zwingend. Der Build und das Spiel wurden
hier nicht ausgeführt, weil Unreal Engine/UBT/UHT in der Erstellungsumgebung
nicht verfügbar waren. Der Einstieg ist deshalb eine Testgrundlage, kein
garantiert startfertiges Spiel.

## Schnellstart

1. ZIP in einen kurzen Schreibpfad entpacken, z. B. `C:\Games\OathOfTheGuilds`.
2. Unreal Engine 5.5 und Visual Studio 2022 mit C++-Spieleentwicklung/Windows SDK installieren.
3. Rechtsklick auf OathOfTheGuilds.uproject → Generate Visual Studio project files.
4. Projekt öffnen und Neubau bestätigen oder das mitgelieferte Build-Skript verwenden.
5. Leere Karte erstellen, speichern und als Startkarte festlegen (siehe deutsche Anleitung).
6. Im Editor Play drücken, mit WASD laufen und mit TAB einen Gegner wählen.

Vollständige Schritte, Fehlerbehebung, Testplan: **Docs/INSTALLATION-DE.md**.
Systemübersicht und Erweiterungsplan: **Docs/ARCHITEKTUR-DE.md**.
