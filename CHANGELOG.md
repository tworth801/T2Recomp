# Changelog

## 1.2.3

- Widescreen: the black block in the floor of the last room of level 5 (Cyberdyne) is filled.

To update, replace the files of the old version with the ones from the zip below. Your settings and scores stay as they are.

**You need your own `term2.zip` (revision LA4).** No game files are included. New here? See [how to play](https://github.com/tworth801/T2Recomp#readme) and [everything in 1.2.2](https://github.com/tworth801/T2Recomp/releases/tag/v1.2.2).

## 1.2.2

### New

- **Your own music** (F1 > Sound). Play your own mp3, flac or wav files instead of the cabinet's music: one set for the Genesis music and one for the film music. The game picks files by their name, or you choose one for every level. Effects and speech stay. No music is included.
- **Arcade guns and analog joysticks** (F1 > Controls). Guns that Windows sees as a game controller now aim directly, for player 1 and player 2 separately. Shoot at three targets and press your buttons, and it is set up.
- **Recoil signals** (F1 > Controls). `P1_CtmRecoil` and `P2_CtmRecoil` on TCP port 8000, for MAMEHooker and Hook of the Reaper. Off by default, and only for programs on the same computer.
- **Wii remotes** (F1 > Controls), paired with Windows or through a DolphinBar. Experimental.
- **The cabinet's test menu is easy to use.** Press F10 once, or choose it in F1 > Game. Arrow keys, d-pad or mouse wheel to move, Enter, A or shoot to choose, Esc or B to go back.

### Better

- Widescreen: the black area at the end of level 4 is filled.
- V-Sync is now on by default. If you already have settings, yours stay as they are: turn it on in F1 > Picture.
- The glow effect follows the rules of DirectX 12 more strictly. Some drivers may have had trouble with it.
- Computers with more than one graphics card, such as many laptops: if the first card is not suitable, the game now tries the next one. You can also choose the card yourself in F1 > Picture. HDR is now also recognised when the screen is connected to the other card.
- HD sprites no longer switch back to the original for a moment. This happened when the game drew an image upside down, as it does with muzzle flashes, or when a part was outside the screen. Your existing files keep working. Exported templates are now always the whole image; some were cut off at the bottom, so export those again for the best result.
- When the graphics card stops responding, the log now says why. It also holds the driver version and picture settings.

### Not tested on real hardware yet

Arcade guns, Wii remotes and recoil solenoids. They were tested with simulated devices only. Please open an [issue](https://github.com/tworth801/T2Recomp/issues) and tell how it goes.

To update, replace the files of the old version with the ones from the zip below. Your settings and scores stay as they are.

**You need your own `term2.zip` (revision LA4).** No game files are included. New here? See [how to play](https://github.com/tworth801/T2Recomp#readme).

## 1.2.1

- Removed unused code of the menu library that used the Windows clipboard directly and could open files. Some virus scanners may react to such code. The game itself has not changed.

To update, replace the files of 1.2.0 with the ones from the zip below. Your settings and scores stay as they are.

**You need your own `term2.zip` (revision LA4).** No game files are included. New here? See [how to play](https://github.com/tworth801/T2Recomp#readme) and [everything in 1.2.0](https://github.com/tworth801/T2Recomp/releases/tag/v1.2.0).

## 1.2.0

The first public release of T2 Recomp: the 1991 Midway arcade game *Terminator 2: Judgment Day* as a native Windows program.

**You need your own `term2.zip` (revision LA4).** No game files are included.

### Highlights

- **Real widescreen.** 16:9 and 21:9 show more of the level on both sides. Nothing is stretched, and you can hit enemies there too.
- **Smooth motion** on fast screens, while the game itself keeps the speed of the arcade cabinet.
- **Sharp picture.** Sprites are drawn at the resolution of your screen, with optional glow, CRT look and softer screen flashes.
- **Purist 1991.** Press F2 for the original arcade picture.
- **Controllers.** Xbox, PlayStation, Nintendo Switch and many others, with rumble and buttons you can change. The first controller plays player 1, next to the mouse.
- **Settings menu in the game.** Press F1, Esc or Y. It has cheats, level select, picture, controls and sound, in English and Dutch.
- **Free Play** is on by default: just press Start.
- **Works with [RecompLauncher](https://recomplauncher.com):** easy setup, settings on the game's page, and backup of your settings and scores.

### How to play

1. Download `T2Recomp-v1.2.0-Windows-x64.zip` below and unzip it into a new folder.
2. Put your own `term2.zip` next to `T2Recomp.exe`. Do not unpack it.
3. Start `T2Recomp.exe` and press `1`, or Start on your controller.

Windows may show "Windows protected your PC", because the program has no digital signature. Choose **More info**, then **Run anyway**.

### Requirements

- Windows 10 or 11, 64-bit
- A DirectX 12 graphics card with Shader Model 6.0

### Known limitations

- Not tested yet: real HDR screens, variable refresh rate, real light guns and two mice at once.
- Only revision LA4 of the game works.
- No online play.

Found a problem? Open an [issue](https://github.com/tworth801/T2Recomp/issues) and add `logs/T2Recomp.log`.

This is an unofficial project, not made or endorsed by the owners of Terminator 2.
