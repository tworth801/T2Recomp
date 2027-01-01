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
| F10 | Testmenu van de arcadekast: pijltjes, Enter, Esc |

**Controllers.** Xbox, PlayStation, Switch, 8BitDo en andere merken, ook aan te sluiten tijdens het spel. Knoppen zoals op een Xbox-controller:

| Knop | Werking |
| --- | --- |
| Linker- of rechterstick | Richten |
| RT of A | Schieten |
| LT, B of X | Raket |
| Menu / View | Start / munt |
| Y | Instellingen |

De eerste controller speelt speler 1, naast de muis; de tweede speelt speler 2. De controller die je het eerst gebruikt, telt als eerste. Samen spelen met een muis en een controller: zet F1 > Besturing > *Eerste controller speelt* op Speler 2. Daar stel je ook knoppen, richtsnelheid, dode zone en trillen in.

**Arcade guns en analoge joysticks.** Voor guns die Windows als spelcontroller ziet: F1 > Besturing > *Speler 1: instellen*. Schiet op de drie doelen en druk op de knoppen voor raket, start en munt (trekker = overslaan). Daarna hetzelfde voor speler 2.

**Wii-afstandsbediening (experimenteel).** Koppel hem aan Windows of gebruik een DolphinBar in stand 4, en zet F1 > Besturing > *Wii-afstandsbedieningen* aan. Je hebt een sensorbalk nodig. B schiet, A is raket, + is start, - is munt, Home opent het menu. Met *Speler 1: instellen* wordt het richten precies.

**Recoil.** F1 > Besturing > *Recoil-signalen* stuurt `P1_CtmRecoil` en `P2_CtmRecoil` via TCP-poort 8000, voor MAMEHooker en Hook of the Reaper op dezelfde computer.

**Eigen muziek.** Zet je eigen mp3-, flac- of wav-bestanden in `music/genesis` of `music/soundtrack` en kies F1 > Geluid > *Soundtrack*. Bestanden met bijvoorbeeld `level 1`, `title` of `ending` in de naam vinden zelf hun plek; de rest vult de levels op volgorde. Per level kun je ook zelf een bestand kiezen. Zonder bestand hoor je de arcademuziek. Er zit geen muziek bij.

**Meer dan één videokaart.** Het spel neemt de snelste die werkt. Zelf kiezen kan met F1 > Beeld > *Videokaart*; start het spel daarna opnieuw.

De eerste start duurt een paar seconden langer: het programma kalibreert dan de lightguns van de kast. Scores en credits staan in `nvram.bin`, instellingen in `config.json`.

**HD-sprites.** F1 > Beeld > *Exporteer sprites in beeld* maakt sjablonen in `hd_export`. Vergroot ze (4x bijvoorbeeld), bewaar ze als DDS (BC7) onder dezelfde naam in `hd` en herstart. Sjablonen zijn altijd het hele plaatje; een sjabloon van versie 1.2.1 of ouder kan een stuk missen, daar zie je dan het origineel. Een vervangen sprite houdt vaste kleuren en doet dus niet mee met paletfades.

## Bestanden

Alles staat naast `T2Recomp.exe`: `config.json`, `nvram.bin`, `logs`, `music` en `hd_export`. Start je het spel via RecompLauncher, dan staan ze in `recompdata` in de map van het spel.

## Een nieuwe versie uitbrengen

1. Pas het versienummer aan in `CMakeLists.txt` en `src/app/app.rc`, en schrijf in `CHANGELOG.md` wat er nieuw is.
2. Maak op GitHub een release met een nieuwe tag, bijvoorbeeld `v1.2.2` (of push die tag). GitHub bouwt dan zelf de zip en zet die er met de tekst uit `CHANGELOG.md` bij. Dat duurt een paar minuten. RecompLauncher haalt die vanzelf op.

Deel nooit: de ROM, de map `generated`, een zip met `private` in de naam, of `hd_export`. Daar zit inhoud van het spel in.
