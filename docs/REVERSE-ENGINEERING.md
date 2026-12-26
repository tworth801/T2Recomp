# Hoe T2 (revisie LA4) van binnen werkt

Alles hieronder is gevonden in de draaiende LA4-code en daarna getest (`tests/engine_test.cpp`). Adressen zijn bitadressen van de TMS34010. Voor LA1-LA3 is niets gecontroleerd: gebruik daar de RAM-scanner.

## Geheugenkaart

| Wat | Adres | Toelichting |
| --- | --- | --- |
| Speler 1 / speler 2 | `0x010A2300` / `0x010A28B0` | vaste structuren, 16-bit velden |
| Energie | +`0x100` | 100 = vol (hoge helft van een 16.16-getal op +`0x0F0`) |
| Gunpower | +`0x110` | 220 = koel, daalt tijdens schieten |
| Raketten | +`0x120` | 25 bij de start |
| Onkwetsbaarheid | +`0x380` | resterende tikken; de schaderoutine `0xFFC45E00` kijkt hiernaar |
| Richtpunt X / Y | +`0x0D0` / +`0x0E0` | 0..399 / 0..255 |
| Level | `0x010A32F0` | 1..7; +20 zolang een mislukte missie opnieuw begint |
| Startlevel | `0xFFC18740` | ROM-woord dat bij spelstart naar Level gaat |
| Voertuig | `0x010E4BA0` | 32-bit pointer naar een object in `0x01008000..0x01085000` |
| Treffers / schade | object +`0x4A0` / +`0x4A8` | 8-bit; kapot bij schade 6 |
| Credits | CMOS-woord `0x11C2`, controle `0x11C9` | waarde en complement, niet in werkgeheugen |

Levels: 1 slagveld, 2 schuilplaats, 3 John Connors truck, 4 Skynet, 5 Cyberdyne, 6 SWAT-busje, 7 staalfabriek/T-1000.

Twee dingen die anders bleken dan vaak wordt aangenomen:

- **Energie elke tik op 100 zetten is niet genoeg.** Meerdere treffers in een tik kunnen samen boven de 100 uitkomen. Daarom houdt de cheat ook de onkwetsbaarheidsteller van het spel zelf aan.
- **Het SWAT-busje heeft geen levensbalk.** Het ontploft als de helikopter het raakt. Die test is de sprong op `0xFFCAD990`; `Tms34010::code_hook()` slaat hem over.

## Culling en widescreen

De X-grenzen zijn 0 en 400, niet -40 en 450. Ze staan als variabelen in RAM: `0x0100F690` (links), `0x0100F6A0` (boven), `0x0100F6B0` (rechts) en `0x0100F6C0` (onder, 254).

Bij het opbouwen van de blitterlijst slaat de engine objecten buiten dat venster over, maar ze blijven gewoon meelopen. `CullingHook` (`src/engine/Widescreen.hpp`) verruimt alleen de X-waarden: 68 kolommen per kant voor 16:9, 152 voor 21:9. Spawnen en verdwijnen wordt niet aangeraakt.

Het spel gebruikt hetzelfde venster voor zijn overgangen. Staat het niet precies op 0..400, dan blijft de hook eraf. De extra kolommen tellen niet mee in de blittertijd, zodat het spel er niet trager van wordt.

Grenzen: vijanden die het spel zelf pas vlak naast 0..400 laat ontstaan, kunnen in 21:9 zichtbaar opduiken. 

**Schieten in de randen** (`edgeAim`). De lightgun-ADC is 8 bits en dekt alleen 0..399. De spelersroutine rond `0xFFC569D0` schaalt die waarde naar pixels; op `0xFFC56B80` staat het richtpunt in A3 (y:x) en de speler in A9. `Tms34010::code_hook()` vervangt daar alleen x. De treffertest (`0xFFC574E0`) vergelijkt het richtpunt met teken en in 16 bits met de rechthoek van elk object, zonder grens op 0..399, en werkt daarom ongewijzigd in de randen. De ADC zelf blijft begrensd, zodat menu's en het invoeren van je naam niets merken.

## Beeld

- Zichtbaar zijn 404 x 255 pixels (registers HEBLNK, HSBLNK, VEBLNK, VSBLNK). Het speelveld zelf is 400 x 254.
- De Y-Unit kan geen sprites schalen. T2 heeft elke vijand in meerdere formaten in ROM staan. "Zoomen" is dus wisselen van plaatje.
- Elk beeld wordt volledig opnieuw opgebouwd in een van twee pagina's. `YUnit` bewaart per beeld de blitteropdrachten plus de pixels die de CPU zelf tekende. In de test gaf dat bij 24.994 van 25.000 beelden exact het originele beeld terug; de overige zes zijn eenmalige beeldwissels.
- Het bekende vastlopen na de filmfragmenten komt door `0xFFCE64F0`: daar wordt een 16-bit paletnummer met een 32-bit opdracht gekopieerd, inclusief een nooit gevuld buurwoord.


## Breedbeeld: doorlopende lagen en HUD (v1.2.0)

Er wordt niets meer gespiegeld; dat zette teksten in spiegelbeeld. `src/engine/Backdrop.hpp` bevat een gemeten tabel met tegels die bij de 4:3-rand ophouden. `SceneBuilder::FindRowEnds()` zoekt het laatste stuk van zo'n rij en `Build()` zet dezelfde tegel door met dezelfde steek. Een kant staat alleen in de tabel als de rij daar nooit binnen beeld eindigt, zodat er niets kan verspringen. Tekenwerk dat niet te herhalen is (brandend gebouw in level 6, rotswand bij de lift in level 3) krijgt een zachte rand (`SoftEdges`, bits 8 en 9 van `cmd`).

De balken ENERGY en GUNPOWER zijn sprites (`0x7BC8E0`-`0x7BD6B0`), de scorepanelen zijn pixels in de CPU-laag (rij 0-22; speler 1 x>=214, speler 2 x<192). Met `hudEdges` schuiven ze samen naar de schermrand. Flitsen ontstaan doordat het spel de kleur van de wispen verandert; `BackdropColour()` geeft die kleur ook aan de extra kolommen.
