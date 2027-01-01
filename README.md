# T2 Recomp

**A native Windows version of the 1991 Midway arcade game *Terminator 2: Judgment Day*,** with true widescreen, smooth motion at high frame rates, modern controllers and a settings menu in the game.

**No game files are included.** You need your own ROM set: `term2.zip`, revision LA4. Please do not ask for it here.

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

![Battlefield 2029 in widescreen](screenshots/battlefield.jpg)

**How to play:** unzip, put `term2.zip` next to `T2Recomp.exe`, start it and press `1`, or Start on a controller.

**Contents:** [Download](#download) · [Screenshots](#screenshots) · [Features](#features) · [Installing](#installing) · [RecompLauncher](#recomplauncher) · [Controls](#controls) · [FAQ: the F1 menu](#faq-the-f1-menu) · [FAQ: guns, recoil and music](#faq-guns-recoil-and-music) · [FAQ: problems](#faq-problems) · [Building from source](#building-from-source) · [Nederlandse handleiding](LEESMIJ.md)

## Download

Download the zip from the [latest release](https://github.com/tworth801/T2Recomp/releases/latest). What changed is in [CHANGELOG.md](CHANGELOG.md).

## Screenshots

| | |
| --- | --- |
| ![Level 1: the battlefield](screenshots/battlefield.jpg) | ![Level 3: John Connor's truck](screenshots/truck.jpg) |
| ![Level 5: Cyberdyne](screenshots/cyberdyne.jpg) | ![Level 7: the steel mill](screenshots/steel-mill.jpg) |

Widescreen 16:9 with the *Ultra modern* preset.

## Features

**Faithful to the arcade**
- The original game program, from your own files, at the speed of the cabinet (54.7 pictures a second)
- *Purist 1991* (F2) shows the original picture pixel for pixel, without any of the options below
- The cabinet's own test menu (F10), now easy to use with keyboard, mouse or controller
- The known hang after the film clips is fixed

**Picture**
- Widescreen, 16:9 or 21:9, that shows more of the level on both sides. Nothing is stretched, and you can hit enemies there.
- Smooth motion between the game's own pictures, for fast screens
- Sprites redrawn at the resolution of your screen
- Softer screen flashes, other crosshairs, glow, CRT look, HDR output
- Your own HD sprites

**Controls**
- 1 or 2 players with mouse, controllers, or both
- Xbox, PlayStation, Nintendo Switch, 8BitDo and many other controllers, with rumble and buttons you can change
- Two mice or two light guns
- Arcade guns and analog joysticks that Windows sees as a game controller, for each player
- Wii remotes (experimental)
- Recoil signals for MAMEHooker and Hook of the Reaper

**Music**
- The music of the cabinet, or your own files: one set for the Genesis music, one for the film music

**Settings menu in the game (F1)**, in English or Dutch
- Free Play, cheats, level select, picture, controls and sound
- Works with mouse, keyboard and controller

![The settings menu](screenshots/menu.jpg)

## Installing

1. Make a folder, for example `C:\Games\T2Recomp`.
2. Put everything from the zip in it.
3. Add your own `term2.zip`. Do not unpack it. Or start the program and pick the file when it asks.
4. Double-click `T2Recomp.exe`.

The first start takes a few seconds longer, because the light guns of the cabinet are calibrated then.

Windows may show "Windows protected your PC", because the program has no digital signature. Choose **More info**, then **Run anyway**.

## RecompLauncher

The zip contains a `recomplauncher.json`. A launcher that reads this file asks for your `term2.zip`, starts the game with it, shows the settings on the game's page and backs up your settings and scores. Everything the game writes then goes into the launcher's own data folder (`recompdata`).

You can use the same options yourself, for example in a shortcut:

| Option | What it does |
| --- | --- |
| `--rom <file>` | Use this `term2.zip` |
| `--data <folder>` | Keep settings, scores, logs and exported sprites in this folder |
| `--fullscreen`, `--windowed` | For this start only |
| `--preset purist`, `--preset modern` | Start with this picture preset |
| `--aspect 4:3`, `16:9` or `21:9` | Start with this picture shape |
| `--card "name"` | Use this graphics card, with the name as it is in the log |
| `--stage 1` to `7` | Start in this level |

Without them, everything is in the same folder as `T2Recomp.exe`. The program never goes online and does not update itself.

## Controls

| | Mouse and keyboard | Xbox | PlayStation |
| --- | --- | --- | --- |
| Aim | Mouse | Left or right stick | Left or right stick |
| Shoot | Left button | RT or A | R2 or Cross |
| Rocket | Right button | LT, B or X | L2, Circle or Square |
| Start | `1` (player 2: `2`) | Menu button | Options |
| Insert coin (only with Free Play off) | `5` (player 2: `6`) | View button | Create or Share |
| Settings | `F1` or `Esc` | Y | Triangle |
| Full screen | `F11` or `Alt+Enter` | – | – |
| Pause | `P` | – | – |
| Presets: purist / modern | `F2` / `F3` | – | – |
| Measurements | `F9` | – | – |
| Cabinet test menu | `F10` or F1 > Game | – | – |

The first controller you touch plays player 1, next to the mouse. The second plays player 2.

## FAQ: the F1 menu

**How do I open the menu?**
Press F1 or Esc, or Y (Triangle) on a controller. The game pauses while the menu is open. Changes are saved when you close it.

**How do I change something?**
- Mouse: click a line to change it. The right button goes back one step.
- Keyboard: Tab for another page, arrow keys and Enter.
- Controller: LB and RB for another page, left and right to change, A to select, B to close.

### Cheats

| Setting | What it does |
| --- | --- |
| **Unlimited energy, gun power, rockets** | For player 1, player 2 or both. |
| **Unlimited continues** | 99 credits. Not needed with Free Play. |
| **Indestructible truck and SWAT van** | For level 3 and level 6. |
| **Level** / **Start this level now** | Begins in the level you choose. |
| **RAM scanner** | Find and freeze values in the game's memory. |

Cheats are off again every time you start the program.

### Picture

| Setting | What it does |
| --- | --- |
| **Purist 1991** / **Ultra modern** | The original picture, or all improvements at once. |
| **Aspect ratio** | 4:3 (original), 16:9 or 21:9. Widescreen shows more of the level. |
| **Graphics card** | Only shown when your computer has more than one. Automatic takes the fastest one that works. Start the program again after changing it. |
| **Shoot in the extra edges** | Also hit what is in the extra picture. This makes the game a little easier. |
| **Smooth motion** | Extra steps between the game's own pictures. Costs 18 ms of picture delay; your crosshair always follows at once. |
| **Sprite scaling** | Blocks (original), sharp or smooth. |
| **Crosshair** | Original, cross, dot, circle or hidden. |
| **Screen flashes** | The original flashes, softer ones, or only the muzzle flash. |
| **HDR output** | Turn on HDR for the screen in Windows first. |
| **CRT look** | Scanlines, mask and a curved picture. |
| **HD sprites** | *Export the sprites on screen* writes templates to `hd_export`. Enlarge them, save them as DDS under the same name in the `hd` folder and start again. Templates are always the whole image. If you made one with version 1.2.1 or older, it may miss a part: that part shows the original. |

### Game

| Setting | What it does |
| --- | --- |
| **Free Play** | On: just press Start. Off: insert coins first. If the game does not follow at once, choose **Restart game**. |
| **Cabinet test menu** | Difficulty, energy, bombs per play, statistics and more, as on the real cabinet. Arrow keys, d-pad or mouse wheel to move, Enter, A or shoot to choose, Esc or B to go back to the game. A running game ends. |
| **Restart game** | Turns the cabinet off and on again. Scores are kept. |
| **Language** | English or Dutch, for the menu and messages. |
| **Quit** | Closes the program. |

### Controls and sound

| Setting | What it does |
| --- | --- |
| **First controller plays** | Player 1, or player 2 to play together with one mouse and one controller. |
| **Aiming speed**, **Dead zone**, **Rumble** | For all controllers. Raise the dead zone when the crosshair drifts by itself. |
| **Buttons** | Select an action and press the new button. |
| **Two mice / light guns** | Each player gets a mouse or light gun of their own. |
| **Arcade guns and analog joysticks** | See [below](#faq-guns-recoil-and-music). |
| **Wii remotes** | See [below](#faq-guns-recoil-and-music). |
| **Recoil signals** | See [below](#faq-guns-recoil-and-music). |
| **Volume**, **Mute** | The sound of the game. |
| **Soundtrack** | The cabinet's music, or your own files. |

## FAQ: guns, recoil and music

**How do I use an arcade gun or analog joystick?**
This is for guns and joysticks that Windows shows as a game controller. F1 > Controls > *Player 1: set up*. Shoot at the three targets and press the buttons for rocket, start and coin, or pull the trigger to skip one. Do the same for player 2. The game remembers which device belongs to which player. A gun that Windows sees as a mouse does not need this: use *Two mice / light guns*.

**How do I use a Wii remote?**
You need a sensor bar. Pair the remote with Windows, or use a Mayflash DolphinBar in mode 4. Turn on F1 > Controls > *Wii remotes*. B shoots, A is rocket, + is start, - is coin, Home opens the menu. The first remote is player 1. Choose *Player 1: set up* to make the aim exact. This was made from documentation and has not been tried with a real remote yet, so please tell me how it goes.

**How do I connect recoil?**
Turn on F1 > Controls > *Recoil signals*. The game then sends `P1_CtmRecoil`, `P2_CtmRecoil`, `P1_Damaged`, `P2_Damaged`, `P1_Life` and `P2_Life` in the format of MAME's network output, on TCP port 8000, with the game name `term2`. Only programs on the same computer can connect. The recoil follows the signal to the solenoids of the cabinet. One pulse never lasts longer than 0.15 seconds, and everything goes to 0 when the game is paused or closed.

**How do I use my own music?**
No music is included. Put your own mp3, flac or wav files in `music/genesis` or `music/soundtrack` in the data folder, or choose another folder in F1 > Sound. Then choose *Genesis* or *T2 film* as the soundtrack.
- Files with `level 1`, `title`, `game over`, `ending` and so on in their name find their own place. The other files fill the levels in order.
- You can also choose the file for the title screen, every level and the ending yourself.
- Moments without a file keep the arcade music. Effects and speech always stay.

## FAQ: problems

**It says ROM chips are missing or different.**
The program needs the complete set of revision LA4 in one `term2.zip`. Other revisions do not work.

**It says the graphics card is not supported.**
You need DirectX 12 with Shader Model 6.0. Installing the newest graphics driver often helps.

**My controller does nothing.**
Most controllers work right away, also when you connect them while playing. For an unusual one, add its line from [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB) to a `gamecontrollerdb.txt` in the data folder. A controller only counts while the game is in front.

**The picture is not smooth.**
Check that VSync is on, or lower *Render scale* in F1 > Picture.

**It says the graphics card stopped responding.**
Install the newest graphics driver and start the game again. If your computer has two graphics cards, try the other one in F1 > Picture. If it happens again, press F2 for the simplest picture, and send the log: the second time it holds more details.

**Something goes wrong. What do you need to know?**
Open an [issue](https://github.com/tworth801/T2Recomp/issues) and add `logs/T2Recomp.log`. It holds the version, your graphics card and driver, controller names and the error, and possibly the path of your ROM file.

**How do I start with everything reset?**
Close the program and delete `config.json` (settings) and `nvram.bin` (scores and cabinet settings).

## Requirements

- Windows 10 or 11, 64-bit
- A DirectX 12 graphics card with Shader Model 6.0

## Building from source

All source code is in this repository, except [SDL3](https://github.com/libsdl-org/SDL), which the build downloads. No game files are needed. On Ubuntu 24.04 (packages `cmake`, `g++-mingw-w64-x86-64-posix`, `ninja-build`, `zip`, `unzip` and `curl`):

```
bash tools/package.sh 1.2.3
```

The result is `dist/T2Recomp-v1.2.3-Windows-x64.zip`, the same way GitHub builds the releases. Visual Studio 2022 should work with the same CMake project, but has not been tested.

| Folder | What is in it |
| --- | --- |
| `src/core` | The arcade board: processors, sound and the ROM check |
| `src/engine` | Widescreen, smooth motion, cheats and settings |
| `src/app` | Window, controllers, menu and Direct3D 12 renderer |
| `shaders`, `generated_shaders` | The shaders, as text and compiled |
| `tools`, `dev`, `tests` | Packaging, icon, the static recompiler and test tools |
| `docs` | [How the game works inside](docs/REVERSE-ENGINEERING.md) (Dutch) |

**How it works:** the download contains no translated game code. It runs the original program from your own files on a built-in processor core, and draws every sprite again with Direct3D 12. You can also translate your own ROM to C++ and build a statically recompiled version:

```
cmake -S . -B build && cmake --build build --target t2recomp
build/t2recomp term2.zip tools/t2_la4.entries generated
bash tools/package.sh 1.2.3 generated
```

Both versions gave the same picture and memory on all 25,000 frames compared, across five levels. **Never share `generated/` or the zip with `private` in its name: they contain game code.**

## Known limitations

- Not tested yet: real HDR screens, variable refresh rate, real light guns, arcade guns, Wii remotes, a recoil solenoid and two mice at once.
- In 21:9, enemies can sometimes appear in view, because the game only creates them just outside the old 4:3 picture.
- The ending after level 7 and the credits have not been checked in widescreen.
- Only revision LA4 works.
- No online play.

## Credits and licenses

*Terminator 2: Judgment Day* and its program, graphics and sound belong to their owners. This is an unofficial project, not made or endorsed by them. The program icon is original artwork.

The program's own code is under the [BSD 3-Clause license](LICENSE). That does not cover the game itself or the pictures of it in `screenshots`. The processor core and the behaviour of the arcade board are based on [MAME](https://github.com/mamedev/mame). This program also uses SDL 3, Dear ImGui, ymfm, miniz, dr_libs, JSON for Modern C++ and SDL_GameControllerDB. See [THIRD_PARTY.md](THIRD_PARTY.md).
