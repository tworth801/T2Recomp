# T2 Recomp: overdracht

Native Windows-recompilatie van Terminator 2: Judgment Day (Midway Y-Unit, 1991, ROM-revisie LA4) in C++20/23, SDL3 en Direct3D 12. Schrijf Nederlands, kort en in gewone taal.

## Vaste regels
- Zet nooit de ROM, `generated/`, `hd_export/` of een zip met `private` in de naam in de repository of in een release. Daar zit spelcode of spelbeeld in.
- Bestanden `src/core/tms34010*`, `recomp_ops.hpp` zijn gegenereerd door `dev/port.py` uit de MAME-broncode (`src/devices/cpu/tms34010`). Wijzig `port.py`, niet de uitvoer.
- Nieuwe code-hooks: adres toevoegen aan `is_hook()`/`code_hook()` in `port.py`, daarna `t2recomp` opnieuw draaien.
- Preset Puristisch 1991 toont het originele beeld: elke nieuwe optie staat daar uit.
- Claim niets over een echte pc, HDR, VRR, lightguns of twee muizen: dat is nog nooit getest. Alles is gecontroleerd onder Wine met een softwarematige videokaart.

## Stand: 1.2.3
- [x] 1.2.3: vloer van de laatste kamer van level 5 loopt door (melding 4), nagelopen op 16:9 en 21:9.

## Stand: 1.2.2 uitgebracht
Nieuw in 1.2.2, getest met nagebootste apparaten en onder Wine met het echte spel:
- [x] **Eigen muziek**: `src/engine/MusicSlots.hpp` (welk moment is het, welk bestand hoort erbij), `src/app/Music.cpp` (afspelen). Muziekopdrachten van het spel zijn `0x01..0x1f`; die gaan niet naar de geluidskaart zolang het moment een eigen bestand heeft.
- [x] **Guns en joysticks**: `src/app/Guns.cpp`. **Wii**: `src/app/Wiimotes.cpp`, nooit met een echte getest. **Recoil**: `src/app/Outputs.cpp`.
- [x] **Testmenu**: F10 zet de schakelaar vast, toetsen worden korte drukjes op de startknoppen en trekker. "Exit" wordt herkend aan het aantal verlichte punten van het eindscherm (`WatchTestMenu`).
- [x] V-Sync standaard aan, gloed volgens de regels van D3D12, oorzaak van een driver-reset in het log. Na een crash zet de volgende start DRED aan.
- [x] **HD-sprites** (melding 9): `src/engine/HdSprites.hpp` zoekt het plaatje bij een blit, ook ondersteboven (negatieve rijlengte) of afgesneden. De echte maten staan in de programma-ROM (`FindImages`). Shaders gemaakt met dxc v1.8.2505.1, Linux-versie van GitHub.
- [x] **Videokaart kiezen**: `Start()`/`Drop()` in `src/app/Renderer.cpp` proberen elke kaart tot en met het venster; lukt dat niet, dan de volgende. Getest met een nagebootste kapotte kaart, niet op een pc met twee echte kaarten.
- [ ] Crash op een AMD Ryzen 7 mini-pc: oorzaak onbekend, wacht op het log van de speler.

## Stand: 1.2.1 uitgebracht
Af en getest:
- [x] Breedbeeld zonder spiegelen: `src/engine/Backdrop.hpp`, uitleg in `docs/REVERSE-ENGINEERING.md`. Alle 7 levels nagelopen op 16:9; op 21:9 zijn vooral de levelstarts en het einde van level 3 bekeken. Niet gezien: het einde van level 7 na de smeltpot en de aftiteling.
- [x] Energiebalk, gunpower en score aan de schermrand (`hudEdges`), 4:3 ongewijzigd.
- [x] Witte flits vult het hele brede beeld.
- [x] `engine_test`: alles geslaagd.

Gebouwd op 26 december 2026 in een sessie ZONDER ROM. Getest met de echte `main.cpp`, nagebootste SDL-controllers en een namaakbeeld, niet met het spel zelf:
- [x] **Controllers** (`src/app/Pads.cpp`): de eerste gebruikte controller is speler 1, naast de muis; de tweede is speler 2 (om te draaien met `padPlayer`). Oorzaak van "controller speler 1 doet niets bij het starten": `main.cpp` gaf de enige controller vast aan speler 2. Verder: aansluiten tijdens het spel, trillen, richtsnelheid, dode zone, knoppen aanpasbaar, `gamecontrollerdb.txt` in de zip.
- [x] **F1-menu** (`src/app/OverlayMenus.cpp`) naar het voorbeeld van Crypt Killer (github.com/tworth801/crypt-killer-windows): Cheats, Beeld, Spel, Besturing, Geluid. F1, ESC en Y openen hetzelfde menu. Nieuwe optie? Voeg een regel toe met `Rows::Toggle/Choice/Slider/Action`.
- [x] **Taal**: `tr("English","Nederlands")` uit `src/core/lang.hpp`. Engels is standaard.

- [x] **RecompLauncher** volgens github.com/elripalda/RecompLauncher (`docs/DEVELOPERS.md`, `docs/ADD-SUPPORT.md`): instellingen op de spelpagina (sleutels uit `config.json`), foutcodes 20 (ROM) en 22 (videokaart), volledig scherm in Big Picture, logbestand, alles wat het spel schrijft in de datamap. Nieuwe of hernoemde instelling? Werk `recomplauncher.json` bij en draai `tools/check_manifest.py`.

Nog te doen, alles met ROM:
- [x] **Free Play** werkt (`dev/fp.py`: 0 zonder, 100 met; beeld toont FREE PLAY). Gebouwd volgens MAME (`term2`): DIP `0x40` aan en `0x38` helemaal uit, samen `0xDFC3`; zie `EngineLoop::ApplyInput`. `dev/fp.py` en `engine_test` toetsen het. Onbekend: of het spel een wijziging meteen overneemt of pas na "Spel herstarten".
- [x] `engine_test` met ROM: alles geslaagd (1.2.1).
- [x] Menu en cheats in de Windows-exe met lopend spel (Wine). Trillen is daar niet te voelen.
- [x] Levels 2 en 6 nagelopen op 16:9, 3 en 4 op 21:9 (1.2.2).
- [x] Schermafbeeldingen in `screenshots/`.

## Bouwen
- Windows: CMake + Visual Studio, zie `README.md` (deze route is nog niet getest). Linux/WSL: `bash tools/package.sh 1.2.3` maakt de deelbare zip, met een map van `t2recomp` als tweede argument de prive-versie.
- Shaders gewijzigd? `python3 tools/embed_shaders.py <dxc> shaders generated_shaders/shader_blobs.inc`.

## Testgereedschap (`dev/`, Linux of WSL)
`bash dev/setup.sh <term2.zip>` zet een werkmap `~/t2dev` klaar. Daarin:
- `mkt.sh && ./engine_test roms`: eindtest.
- `scan <roms> <level> <tikken> <elke> <uitvoer> [1=16:9 2=21:9] [2 spelers] [schieten vanaf]`: speelt zelf en tekent het brede beeld. `MAD=1` richt op vijanden, `DUMP=<tik>` toont de spritelijst. Daarna `sht.py` (overzichtsblad) en `seam.py` (zoekt harde randen).
- `hl_rec roms 5000 eq5.txt [interp]` met `CMOS=<nvram.bin van een eerdere start>`: gerecompileerd en interpreter moeten dezelfde hash geven.
- `fp.py` en `tcore.py` vragen een `nv.bin` in de werkmap: kopieer de `nvram.bin` van een eerdere start.
- `ld.sh <start> <eind>` disassembleert, `tcore.py` stuurt de machine vanuit Python, `run/shot.sh` maakt schermafbeeldingen van de Windows-exe (vraagt Wine, Xvfb, vkd3d-proton en DXVK in `run/`).
