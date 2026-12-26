# T2 Recomp

Windows-versie van *Terminator 2: Judgment Day* (Midway, 1991, revisie LA4). Je hebt je eigen ROM-set nodig (`term2.zip`).

## Spelen

1. Pak de zip uit, zet `term2.zip` naast `T2Recomp.exe` en start het programma. Zonder ROM vraagt het programma erom.
2. Free Play staat aan: druk op `1`, of op Start van je controller. Richt met de muis of een stick.
3. Het programma start in het Engels. Nederlands kies je in F1 > Game > Language.

| Toets | Werking |
| --- | --- |
| F1 of ESC | Instellingen: cheats, beeld, spel, besturing, geluid |
| Muis | Richten; links schieten, rechts raket |
| 1 / 2 | Start speler 1 / speler 2 |
| 5 / 6 | Munt speler 1 / speler 2 (alleen nodig met Free Play uit) |
| F2 / F3 | Puristisch 1991 / Ultra modern |
| F11 of Alt+Enter | Volledig scherm |
| P / F9 / F5 | Pauze / meetwaarden / shaders herladen |
| F10 | Testmenu van de arcadekast |

**Controllers.** Xbox, PlayStation, Switch, 8BitDo en andere merken, ook aan te sluiten tijdens het spel. Knoppen zoals op een Xbox-controller:

| Knop | Werking |
| --- | --- |
| Linker- of rechterstick | Richten |
| RT of A | Schieten |
| LT, B of X | Raket |
| Menu / View | Start / munt |
| Y | Instellingen |

De eerste controller speelt speler 1, naast de muis; de tweede speelt speler 2. De controller die je het eerst gebruikt, telt als eerste. Samen spelen met een muis en een controller: zet F1 > Besturing > *Eerste controller speelt* op Speler 2. Daar stel je ook knoppen, richtsnelheid, dode zone en trillen in.

De eerste start duurt een paar seconden langer: het programma kalibreert dan de lightguns van de kast. Scores en credits staan in `nvram.bin`, instellingen in `config.json`.

**HD-sprites.** F1 > Beeld > *Exporteer sprites in beeld* maakt sjablonen in `hd_export`. Vergroot ze (4x bijvoorbeeld), bewaar ze als DDS (BC7) onder dezelfde naam in `hd` en herstart. Een vervangen sprite houdt vaste kleuren en doet dus niet mee met paletfades.

## Bestanden

Alles staat naast `T2Recomp.exe`: `config.json`, `nvram.bin`, `logs` en `hd_export`. Start je het spel via RecompLauncher, dan staan ze in `recompdata` in de map van het spel.

## Een nieuwe versie uitbrengen

1. Pas het versienummer aan in `CMakeLists.txt` en `src/app/app.rc`, en schrijf in `CHANGELOG.md` wat er nieuw is.
2. Maak op GitHub een release met een nieuwe tag, bijvoorbeeld `v1.2.1` (of push die tag). GitHub bouwt dan zelf de zip en zet die er met de tekst uit `CHANGELOG.md` bij. Dat duurt een paar minuten. RecompLauncher haalt die vanzelf op.

Deel nooit: de ROM, de map `generated`, een zip met `private` in de naam, of `hd_export`. Daar zit inhoud van het spel in.
