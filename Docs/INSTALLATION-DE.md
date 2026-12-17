# Installation und lokaler Test — OathOfTheGuilds 0.1

## 1. Voraussetzungen
- Windows 10/11 64 Bit; Unreal Engine **5.5.x** im Epic Games Launcher.
- Visual Studio 2022 Community, Workload "Game development with C++" bzw.
  "Spieleentwicklung mit C++", MSVC v143 und aktuelles kompatibles Windows SDK.
- Ausreichend freier SSD-Speicher (Engine/Compiler/Cache können viele GB belegen).
- Für dieses reduzierte Starterprojekt ist ein Ryzen 7 5700X, RX 6700 XT
  und 32 GB RAM eine brauchbare Ausgangsbasis. Grafiklast hängt später von Assets ab.

Keine Fab-Downloads, Plugins von Drittanbietern oder API-Schlüssel erforderlich.
Das integrierte GameplayAbilities-Plugin wird in der Projektdatei aktiviert.

## 2. Bauen und öffnen
1. Alle Dateien in einen neuen Ordner entpacken, nicht direkt im ZIP öffnen.
2. Rechtsklick auf `OathOfTheGuilds.uproject` → "Generate Visual Studio project files".
   Fehlt der Eintrag, UE 5.5 im Epic Launcher prüfen und ggf. "Switch Unreal
   Engine version..." für die Projektdatei verwenden.
3. Doppelklick auf das Projekt. Den Dialog zum Neubau fehlender Spielmodule
   bestätigen. Alternative: die erzeugte .sln in Visual Studio öffnen,
   "Development Editor" / "Win64" wählen und OathOfTheGuilds bauen.
4. Kommandozeilenalternative (Pfad an deine Installation anpassen):

   ```bat
   Tools\Build-Windows.bat "C:\Program Files\Epic Games\UE_5.5"
   ```

5. Bei Compiler-Fehlern den ersten konkreten Fehler aus dem Build-Log notieren.
   Keine automatisch erzeugten .generated.h-Dateien manuell schreiben.

## 3. Testkarte anlegen (erforderlicher Editor-Schritt)
Die Engine-Entry-Map ist nur ein Platzhalter in der Konfiguration. Erzeuge
eine eigene .umap; die ZIP-Datei enthält keine binären Editor-Assets.

1. Im Editor File → New Level → **Empty Level**. Falls nicht angeboten,
   eine andere leere Karte erstellen und ihre Umgebung löschen.
2. Unter `/Game/Maps/OG_Outpost` speichern (Content/Maps).
3. Edit → Project Settings → Maps & Modes:
   - Default GameMode: OGGameMode
   - Editor Startup Map und Game Default Map: OG_Outpost
4. In World Settings den GameMode Override auf None oder OGGameMode setzen.
5. Keine zusätzlichen PlayerStarts, Böden oder Charaktere nötig: Der GameMode
   erzeugt eine Testarena beim Spielstart. Im Editor vor Play bleibt die Karte leer.
6. Play im Selected Viewport auswählen, nicht Simulate; bei Bedarf ins
   Spielfenster klicken, damit Maus und Tastatur erfasst werden.

**Erwarteter Zustand nach lokalem Build:** ummauerte graue rechteckige Arena,
primitive Körper mit Namensschildern, zwei verbündete Begleiter, drei Gegner,
Kamera hinter der Spielfigur und Debug-HUD. Grau und einfache Beleuchtung
sind Absicht. Das ist noch keine grafisch ausgearbeitete Fantasy-Welt.

## 4. Steuerung

| Taste | Funktion |
|---|---|
| WASD | Bewegen (kameraorientiert) |
| Maus | Kamera drehen |
| Leertaste | Springen |
| Tab | Nächsten feindlichen Charakter im Umkreis wählen |
| Q | Ziel abwählen |
| 1–8 | Fertigkeiten aktivieren |
| C | Klasse wechseln, sofern sämtliche Slot-Cooldowns abgelaufen sind |
| Esc / Stop | PIE beenden (Editor) |

Feindangriffe benötigen Reichweite und freie Sicht. Heilung und Sammlung
benötigen kein ausgewähltes Ziel. 1 Unreal Unit entspricht hier 1 cm.
Tote Figuren bleiben absichtlich sichtbar. Start/Stop setzt die Arena zurück.

## 5. Lokaler Abnahmetest (noch nicht ausgeführt)
- [ ] Projektdatei öffnen, UHT/UBT-Build für Development Editor erfolgreich.
- [ ] Leere Karte anlegen und speichern, Play startet mit Kamera/Steuerung.
- [ ] Boden hat Kollision, auch im Client-Fenster; Figuren fallen nicht durch.
- [ ] Tab wechselt zwischen lebenden Gegnern; Q löscht Auswahl.
- [ ] Zielfähigkeiten ohne Ziel oder außerhalb Reichweite verursachen keinen Schaden.
- [ ] Innerhalb Reichweite reduzieren Fertigkeiten die Ziel-LP und eigene Energie.
- [ ] Wiederholung während Cooldown nicht möglich; keine Kosten bei Ablehnung.
- [ ] Selbstheilung/Energie bleiben auf Maximalwert begrenzt, auch bei Wiederholung.
- [ ] Begleiter folgen, greifen an; Gegner kämpfen und sterben bei 0 LP.
- [ ] Klassenwechsel zeigt unterschiedliche Slots, nur ohne aktive Cooldowns.
- [ ] Lokaler Koop: zwei PIE-Spieler, serverautoritativ konsistente LP/Ziele/Cooldowns.
- [ ] Ein Spieler verlässt Server; seine Begleiter werden entfernt (gesondert prüfen).
- [ ] Zonewechsel zur gespeicherten Test-Wilds-Karte, unbekannte Zone abweisen.
- [ ] Optional: Session Frontend / Tools → Test Automation:
      OathOfTheGuilds.Combat.Loadouts suchen und ausführen.
- [ ] Optional: Windows Development Package bauen und außerhalb des Editors testen.

## 6. Koop im lokalen Editor prüfen
Play-Dropdown → Advanced Settings/Multiplayer Options:
- Number of Players: 2; Net Mode: Play As Listen Server.
- Play starten, ggf. "Run Under One Process" aktiv lassen für einfachen Test.
- Spieler 1 und 2 bewegen; Spieler 1 wählt Ziel, Spieler 2 sieht die
  replizierten LP, aber hat eine eigene Zielauswahl. Beide besitzen eigene Begleiter.
- Die Demo nutzt gemeinsame Fraktion, keine getrennten Parteien pro Server.
  Es gibt absichtlich kein PvP und keine öffentliche Lobby.

Für getrennte Prozesse: im selben LAN ein Spiel im Standalone-Modus starten,
Konsole mit der je nach Tastaturlayout belegten Konsolentaste öffnen,
`open /Game/Maps/OG_Outpost?listen` eingeben; anderer Client:
`open 127.0.0.1:7777` auf demselben PC bzw. LAN-IP des Host-PCs verwenden.
Firewall-Freigabe nur im privaten LAN. Kein Portforwarding nötig.

## 7. Zonenwechsel vorbereiten
Leere weitere Karten /Game/Maps/OG_Wilds und /Game/Maps/OG_Crypt speichern.
Für spätere Pakete alle drei Karten in Project Settings → Packaging →
Maps to include in a packaged build aufnehmen.
Trusted GameMode-/Level-Blueprint kann den GameInstanceSubsystem
OGZoneSubsystem abrufen und TravelParty mit Wilds oder Crypt aufrufen.
Der Aufruf muss serverseitig erfolgen (Authority); er wechselt die Karte für
den gesamten Server und nicht nur für einzelne Parteien. Beim Übergang startet
die Demo neu; dauerhafte Speicherung ist noch nicht implementiert.
Keine direkte Client-RPC für freie Map-Namen vorhanden.

## 8. Fehlerbehebung
- "Missing modules": Editor schließen; Toolchain/UE-Version prüfen, dann
  Build über Visual Studio. Bei Bedarf Binaries/Intermediate des entpackten
  Projekts löschen und Projektdateien neu generieren, niemals Source löschen.
- Kein Pawn/HUD: Default GameMode, Level Override und Player Start-Modus prüfen.
- Eingaben fehlen: Viewport fokussieren; DefaultInput.ini beibehalten, nicht
  gleichzeitig fremdes Enhanced-Input-Setup installieren.
- Dunkles Bild: Testkarte/Beleuchtung und Exposure prüfen. Diese Demo hat
  nur einfache Laufzeitbeleuchtung. Für professionelle Grafik später SkyLight,
  SkyAtmosphere, PostProcessVolume und Materialien in eigener Karte einsetzen.
- Kein Schaden: Ziel mit Tab wählen, Abstand prüfen, Energie und Cooldown beachten.
- Engine-Version abweichend: zuerst mit 5.5 kompilieren. Bei anderen Versionen
  EngineAssociation, BuildSettings und IncludeOrder ggf. anpassen.
