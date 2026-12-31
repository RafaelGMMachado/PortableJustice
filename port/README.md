# port/

Native PC port, built on the code of `decomp/src` (used unchanged) plus platform layers. Nothing in here goes into the build of the decompilation: `decomp/` still gives the SHA-256 of the reference.

| Folder | Contents |
|---|---|
| `game/` | glue between the decompiled code and the port (entry point, main loop, replacements for SDK functions) |
| `platform/` | window, time, threads, memory (what the kernel/SDK of the PS2 did) |
| `graphics/` | GS/GIF/VIF/VU1 layer (the game sends GIF packets and VU1 microcode) |
| `audio/` | mixing and sound output |
| `video/` | Bink movies |
| `input/` | controllers (PS2 pad -> PC keyboard/controller) |
| `filesystem/` | reading the files of the game extracted from the user's own ISO (CDVD -> file system) |

The port moves along with the decompilation. The graphics layer (`graphics/`, see [`GRAPHICS_RESEARCH.md`](../docs/port/GRAPHICS_RESEARCH.md)) was tested with dumps of the GS and with PS2Recomp (GPL-3.0) as a reference for behaviour, without copying code from it. The code of the game itself (`game/`) is only ported one closed subsystem at a time.

The documents that this page links to are in Portuguese, except the one about [texture packs](textures/README.md).

## What exists today

| Folder | Exists | Missing |
|---|---|---|
| [`graphics/`](graphics/README.md) | replay of GS dumps (D3D11, 32-bit) and VU1 interpreter | see the README of the folder |
| [`platform/`](platform/README.md) | memory arena of the EE (32 MB + scratchpad, KSEG0/KSEG1, limits), clock (EE counters), sketch of threads/semaphores; **decision: base + offset** (measured in the README of the folder) | scheduler, event flags, alarms, DMA/INTC/SIF, return codes of the SDK |
| [`filesystem/`](filesystem/README.md) | `cdrom0:`/`cdrom:`/`host0:`/`mc0:` -> folders, ignoring case, `;1`, `\` and `/`; reading by file, by sector and by LSN (synthetic map or TSV) | writing, handles/`lseek`, asynchronous reading, real LSNs of the ISO |
| [`input/`](input/README.md) | `scePad` buffer (digital/analog/DualShock 2 with pressure), keyboard and XInput -> pad, mapping table in a file (`pad_default.cfg`, a proposal) | live input in `game_tool`, vibration, multitap, remapping at run time (the game itself, in `app/`, has its own) |
| [`game/`](game/README.md) | water: the whole "runwater" task, with the C of `decomp/src` and `FUN_00100000` rewritten; script: the scheduler ("Script" task) and the game's `free`, only with C from `decomp/src`; objects: the three tasks of each frame, with fake objects; controllers and the end of each logic step; camera: the whole task, in the frame of the game and in a tool of its own; scenery: the walk through the map, the packet of each object, the water surfaces, the pulsing lights, the particle emitters, the models of its own (with animation and pose), the height of the ground and the sky; the light of the level; particles: the emission and the task of each step | connection with the rest of the game, drawing of the water, script interpreter, the other subsystems |
| [`audio/`](audio/README.md) | mixer of the voices, music and sound of the movies, and the Windows output | |
| [`video/`](video/README.md) | decoder of the Bink movies | |
| [`textures/`](textures/README.md) | community texture packs: extract, replace, turn on and sort | the background of the loading screen |
| `saves/` | importer of PCSX2 saves (`import_tool`): reads the `.ps2` card or another folder and writes to the chosen slot, with a backup | the other way, from the port to the card |
| `app/` | the whole game: `game.exe`, put together by `tools/game_image/build.py --app` | performance in some places |

The column of what is missing speaks of the tools of each folder; what the game needs is in `app/`.

### Playing

Open `local-data/build/game-app/game.exe` with a double click, or without arguments. The first time, it creates a `recompdata` folder next to the program, where everything it writes stays, and in it `settings.txt`, with full screen, size and place of the window, scale, aspect, sharpness, frames per second, V-Sync, trail, heat haze, extra lighting, volume of the voices, buttons shown, whose controller it is when there is only one, language, folder of the disc, controls and folder of the saves, each explained in the file itself.

- The options of the port are in the menus of the game itself (`app/menus.cpp` and `app/options.cpp`), in the pause menu and in the first screen. "Options" joins the game's with the port's, in sections: "Graphics" (brightness, screen mode, aspect, resolution, frames per second, V-Sync, sharpness, trail, heat haze, extra lighting and "Texture Packs"), "Sound" (music, effects and voices), "Gameplay" (sharing of experience, damage numbers, "Cheats", only in the pause menu, and, once the story is finished, "Level Select"), "Controls" ("Change Buttons", with the keys of the character and the ones of the menus, the buttons shown, "One Controller" and vibration), "Achievements", "Language", "PSP Extras" and "Xbox Movies". The game's own change through the commands that the movie of the menu would send (`flash_command_set`), in steps of five, and are still kept in the save. "Quit to Windows" closes the program. When leaving "Options" it writes `settings.txt` and `controls.cfg` next to the program. With cheats on, the pause menu uses the line of "Quit to Windows" for them; it stays in the first screen.
- Esc goes back in a menu and pauses outside one. If the controls file uses Esc, what is there counts.
- The keys of the character are separate from the ones of the menus. The controls file has the sections `[heroes]` and `[menus]`; lines outside them count for both. The hero, the powers, the camera and the map read a pad of their own (`app/hero_pads.cpp`; the list of files is `HERO`, in `tools/game_image/build.py`), and the rest of the game reads the usual one.
- The buttons that the game shows (in the texts, in the wheel of powers and in the menus) become the keys of the controls file or the Xbox or PlayStation buttons, at once, following what player 1 used last, or who opened the menu (`app/buttons.cpp`). The texts and the wheel show the keys of the character; the menus, the ones of the menus. `button_icons = keyboard`, `xbox`, `playstation` or `ps2` fixes one of them.
- The words START and SELECT, written in some notices ("press the START button to continue"), change too: to the key of the menus in the controls file, Menu and View (Xbox) or Options and Share (PlayStation). `app/button_words.cpp` changes them when the text is measured and drawn, so the tables stay as they are and the lines break in the right place in every language. Only the whole word in capitals counts, and that is how a translation should write the two buttons. A notice for player 2 follows the controller of player 2; while player 2 has never had one, it keeps the word. Without a window, `--buttons2` chooses the ones of player 2, like `--buttons`.
- Alt+Enter or F11 switches between full screen and window. Full screen is a window without borders, of the size of the screen ("Borderless"); there is no exclusive mode, which would not show the picture any sooner.
- When it closes, the game keeps in `settings.txt` the size and place of the window, if they changed (`window` and `position`), and whether it was maximized (`window = 1280x720 maximized`). If the screen where it was does not exist any more, Windows chooses the place.
- "Voice Volume" (`voice_volume`) lowers only the voices of the game: the reactions of the heroes and the ones of the scripts all play in the middle queue of the mixer, and nothing else plays there. The effects volume of the game still counts on top. In the movies the voice is already mixed in, and nothing changes.
- "Motion Trail" (`motion_trail`) turns off the mix with the last frame, in `display_copy_to_screen`; "Heat Haze" (`heat_haze`), the waves of `FUN_0018c4b8`. The game goes on doing its own calculations: in memory only the opacity in the packet that copies the image changes. The glows have no option: `FUN_0018cfc0` also draws the orbs that are picked up, and there is no single entry for the glow.
- "Enhanced Lighting" (`lighting`, `--light 1`) does not exist in the original and starts turned off: what glows on the screen lights up what is near it. Only while playing, with 8-bit color; see "Iluminação extra" in [`graphics/README.md`](graphics/README.md).
- The files of the disc and the controls map are looked for in the folder of the program and in the ones above it.
- The messages go to `game.log`, next to the program. An error also shows up in a box. Both are in English.
- Earlier versions had these files and lines in Portuguese (`configuracao.txt`, `controles.cfg`, `conquistas.json`, `tela_cheia = sim`). At the start the game moves what it finds to the names of now and keeps the old file as `.old` (`bringOld`, in `app/launch.cpp`); the old names of the lines still work (`nameNow` and `valueNow`, in `app/settings.hpp`).
- With arguments, none of this counts: `game.exe STATE|- [options]`, with `-` for the game from the start and `--full 1` for full screen. `game.exe --help` lists the options.
- `--levels "1800:e5l1"` asks for a level at a frame, for tests. Go from the start of the game: from a savestate the notices come out without text.

- The game divides the same memory as on the PS2. When it is over, where the console would stop, a reserve of 16 MB enters (`FUN_0017b670` in `app/boot.cpp`), and `game.log` says so. Until then nothing changes, not even the addresses. `tests/test_port_memory.py` checks it.
- Two notices of the PS2 about the memory card do not show up (`app/card_notices.c`): "Reading the memory card", which held the start for 2 seconds, and "Auto-Save System", at the first save.
- The other texts about the memory card, the DUALSHOCK 2, the console and the Xbox hard disk are said for the PC (`app/pc_texts.hpp`): they are changed in memory when the game opens, and the disc stays as it is. The disc has the ones about the saves only in English, so they show in English in Spanish, German, French and Italian; the Portuguese file has its own. `tests/test_port_pc_texts.py` checks the tables and what the game has in memory in the six languages.

### Two players

The second one joins by pressing Start during a level, as on the console, and takes over the partner. In the screen where the heroes are chosen each has their own cursor. They leave in "Remove Human Player 2", in the pause menu. Both use the same button settings.

- With two controllers, the first is player 1's, along with the keyboard, and the second is player 2's. With only one, it is player 1's; in "One Controller" (`one_controller = player2`) it goes to player 2, and player 1 stays on the keyboard. Whoever is already playing with a controller keeps it (`input/players.cpp`).
- If the controller of someone who is playing drops out, the game stops with the notice of the console until it comes back. Player 1 can also go on by pressing any key; if they were playing on the keyboard, there is no notice.
- All controllers are read through SDL3 (`input/pad_sources.cpp`), with vibration. **Provisional**: tested with controllers made up by SDL (`pad_tool virtual`), never with a real PlayStation one. `pad_tool controllers` shows what the PC sees.
- Programs such as DS4Windows show the same controller twice, as an Xbox one and as a PlayStation one. If there is an Xbox one, the PlayStation one only counts after a press that the other did not repeat.
- Left out: the touch pad, the light and the triggers of the DualSense.
- With a single player, the partner writes their commands in the pad of the second port; the heroes read that one, and not the device (`app/hero_pads.cpp`).
- Without a window, `--pad2 SCRIPT` gives buttons to the second player, and `-` in a step (`600:-`) takes the controller away.

### Linux

The window, the keyboard, the controllers and the sound go through SDL3. The program is still a 32-bit Windows one, and the picture is still Direct3D 11: on Linux it runs under Proton, which needs "Proton Experimental" and "Steam Linux Runtime 4.0" installed in Steam.

It can be built there, with Python and zig 0.17 on the PATH, from the image of the PlayStation 2 disc. The tools of the decompilation are not needed:

```sh
python3 tools/asset-extractor/extract_iso_tree.py --iso game.iso --output local-data/extracted-run1 --manifest local-data/manifest-run1.json
mkdir -p local-data/target && cp "local-data/extracted-run1/SLUS_213.04;1" local-data/target/SLUS_213.04
python3 tools/package.py --no-disc
tools/run_linux.sh local-data/package/PortableJustice game.iso
```

- The graphics card needs rasterizer ordered views (in Vulkan, `VK_EXT_fragment_shader_interlock`): Intel from Skylake on, NVIDIA from the second Maxwell on. If the first card does not have them, the port looks for another one.
- Under Wine, the game sets `DXVK_CONFIG=d3d11.relaxedGraphicsBarriers=True` by itself, unless it is already set, so that the card does not wait for each draw, even when a launcher opens the game. **Provisional**: not run under Proton yet.
- The shader compiler of Wine does not know the doubles that the meshes need, so there the processor transforms them, with the same result (`openMeshes`). `test_gs_mesh` fails under Wine because of it.
- On an Intel UHD 620 the first level draws about 30 pictures per second in a window at 1x; the game keeps its speed.
- With the screen of the desktop at 125% or 150%, the full screen is larger than the real one, and slower. 100% or 200%, or a window, avoid it.

**To do: a native Linux version, with Vulkan.** What is missing:

- a Vulkan backend for `graphics/gs_backend.hpp`, next to `d3d11_backend.cpp`, with its shaders (HLSL compiled while the game runs, today) in SPIR-V; `Backend::present` receives an `HWND`, which `app/window.cpp` takes from SDL;
- a 32-bit Linux target in `tools/build_port.py` and `tools/game_image/`: the symbols have no `_` in front there, and `ram_section.py` and the renaming of objects only know PE and COFF. It has to stay 32-bit, because the code of the game keeps its pointers in 32 bits, at the addresses of the console;
- the rest of what is asked of Windows: fibers (`app/loading.cpp`), reserved memory, crash reports and the clock (`app/main.cpp`, `app/gs_thread.cpp`), folders (`app/launch.cpp`, `app/saves.cpp`), text drawn with GDI (`app/buttons.cpp`) and images opened with WIC (`textures/images.cpp`).

### Package for another PC

`python tools/package.py` puts together, in `local-data/package/PortableJustice`, a folder that runs on its own: the program, the importer of saves, the usual controls, the instructions and the files of the disc (`--no-disc` leaves these out; with them, the package is not to be shared). Doing it again updates the programs and keeps the settings, the controls and the saves that are already there.

The saves are in `recompdata/saves`, next to the program. What an earlier version left next to the program (saves, settings, controls and achievements) is copied to `recompdata`, and the originals stay. Earlier versions could use Saved Games: if `saves` is empty, the game copies to it what is there, without deleting it (`saves/old_saves.hpp`). The `saves =` line of `settings.txt` chooses another. The importer follows the same rule and does not write while the game is open.

### Texture packs

Each folder inside `textures`, in the data folder, is a pack that replaces images of the game with others, of any size. "Options", "Graphics", "Texture Packs" turns them on and off and sorts them (the `texture_packs =` line of `settings.txt`), and `game.exe --extract FOLDER` writes the game's, with the name that the pack uses. The guide for whoever makes packs is the [README of the folder](textures/README.md).

- Without any pack the picture is the same, byte by byte, in 120 pictures of 5 states (scales 1 and 2), and 300 frames take 2.22 s, against 2.20 s before: within the variation between measurements. With 126 images replaced, four times the size, 2.27 s.

### Languages

The USA disc also has the texts in Spanish, German, French and Italian, and the game never offers them. `language =` in `settings.txt`, or "Language" in "Options", chooses one; it counts from the next time on.

- At the start, `lumpInLanguage` (`app/psp.cpp`) puts the texts of the language in the place of the English ones in `GAMETEXT.LMP` and `CHARTEXT.LMP`, in memory. Changing the language in the game itself (`D_003F7380`) does not work: what has no translation shows up as "NF:Spanish:gs62", and a save in a level without a translated name, as damaged.
- The translation is the official one, with its flaws: about half of the newer menus and notices only exist in English, the description of the powers has no French or Italian, and some button names touch the next one. The voices and the pages of the port stay in English.
- Brazilian Portuguese is not in the disc: see "Translations that the disc does not have".

### Free choice of heroes and levels

Only once the story is finished, that is, in Continued Play (the game does not open a finished save; its mark, `won`, goes on to the new game). Before that nothing changes. It is in `app/free_play.c` and `app/free_heroes.c`.

- The levels with a fixed pair now open the choice screen where the story changed pairs, with the phrase "Select Heroes", from the game itself. The pair goes to the first team of the save (`D_004BFEC0`) and counts until the next choice.
- The choices that the game already had accept every unlocked hero. In the challenges and in `PSPE11` (which is a flying level) the bans remain. Episode 7 and E11L3, also flying ones, keep the fixed pair.
- In the pause menu, in "Options", "Gameplay", the last line is "Level Select": the list of levels, open at the current one; the sides move in steps of five. The change is the game's own (`FUN_003303e8`), and the save goes on from there.
- When a level in the middle of an episode with teams (6, 8 and 9) is chosen, the pair counts for all of its teams, which have not been put together yet.
- The jump uses the mark of the game for "not by finishing the level" (`D_003F75C8`), which the achievements look at.
- `tests/test_port_free_play.py` plays all of this, plus the save loaded again.
- The armor of Wonder Woman, with the sword, which the game only puts on her in episode 11, becomes her fourth costume: "Costume" in the screen of the heroes changes it, like the ones of the shop, and the save keeps it (`app/armor.c`, `tests/test_port_armor.py`). In episode 11 she always wears it, as in the original.
- With "Costume", in that screen, the hero on the pedestal changes clothes at once. On the PS2 only the portrait did (`app/select_costume.c`, `tests/test_port_costumes.py`). This one is not only for Continued Play.

### What only exists in the PSP version

Optional: with its disc, in the `psp =` line of `settings.txt` or in `--psp=ISO` (`--extras`, in the tests), Supergirl, Black Canary, three levels in the middle of the story and four challenges come into the game. Without it, nothing changes.

- In "Options", "PSP Extras" opens the window to pick the image, checks it and writes `psp =`; it counts from the next time on. With it, the line only says that the extras are already in the game.
- `app/psp.cpp` converts everything at the start, in memory and in up to four threads (a little less than one more second). From the packages of the heroines: models, cape, shadow and textures. Animations and sounds are already the same in the two versions. The image is read directly (`openExtras`, in `app/disc.cpp`).
- The program and the screens of the PS2 already knew the two of them (numbers 13 and 14): portrait, name, price of 95 shields and place in the save. The screens only showed them on the PSP; `openShelves` changes that comparison in `STATS.LMP` and `CHAR_SEL.LMP`, also in memory.
- A save in which one of them is in play, or which is in a PSP level, opened without its disc, stops with a notice. If they were only bought, the save opens normally, and the screen shows the usual 13.
- Without the disc, the three PSP levels go into the table of names as "Needs the PSP disc" (`nameExtras`): without a name, the game showed the save as damaged.
- Black Canary's cry is a hundred copies of the screen per frame, one on top of the other (the heat haze, `FUN_0018c4b8`). In the 16-bit math of the console each one darkens a little, and it turned black around it. With 8-bit color the waves do not lose anything any more, and each point of the screen gets at most two: all together, they blurred the background (`port/app/ripples.c`). With `--fine 0` it comes out as on the console.
- Supergirl floats in the choice of characters: it is her resting animation in the disc (`idleb.anm`).
- The levels: `PSPE1` (after E1L6), `PSPE5` (after E5L2), `PSPE11` (after E11L3) and `EBONUS1` to `4`. The meshes of the scenery, the record and the palette of the textures are different; objects and scripts are already the same. The reflections and the music come from the PS2 level next to it. The PSP hive (`PSPE2L5A` and `B`) is left out: it is E2L5 split in two.
- The PSP keeps the corners of the meshes without the fraction (239 where the PS2 has 240), and a line of the background showed between two pieces. `joined` moves each corner, if needed, one unit outwards, until it touches the one of the piece next to it; in E1L2, which is in both discs, the moved axes agree with the PS2 in more than 85% of the cases.
- For the story to go through them, E1L6, E5L2 and E11L3 use the script of the PSP. It asks `isPlatformPSP`, which the PS2 game does not have; the answer, "yes", goes in the place of the call. The new lines of `GAMEDATA.LMP` and `GAMETEXT.LMP` come from the PSP. The save keeps the name of the level, and not the line, so the old ones still work.
- The challenges are in "Extras", in the line "Challenge Missions", greyed out until there is a save with the story finished, as on the PSP (there it is in the first screen, where "Quit to Windows" is here). The page already existed in the menu of the PS2; the command that starts them did not: it is in `app/challenges.c`. In a challenge nothing is saved by itself, so as not to write over the save of the story, and "Restart Episode" starts the challenge itself again.
- **Provisional**: the challenges use the heroes of the open save; with none open, all of them come in unlocked and at level 20, with their points still to spend. We do not know how the PSP does it.
- `PSPE11` is all in the air and bans eight heroes; the console only keeps four, and a hero who does not fly crashed the game (`app/banned_heroes.c`).
- It does not convert models whose shadow is split into parts (enemies).
- `tests/test_port_psp.py` and `tests/test_port_psp_levels.py` use the disc of `JLH_PSP`: the image, in the tests with the game, or the folder that has `PSP_GAME`, in the ones of the converter, which also use made-up files.

### The game from the Xbox disc

The disc of the game can be the PS2 one or the Xbox one (USA and Europe), and only one of them is needed. `openDisc` (`app/disc.cpp`) finds out which it is, from the image or from the folder that has `default.xbe` and `res`. From the Xbox one:

- **The files** are converted to the formats of the PS2, in memory, when the game asks for each one (`ready`): scenery, models, textures, screens, fonts, sounds and voices (`app/xbox.cpp`, `app/xbox_sound.cpp`). The parts of a level go together, 1.3 to 3 seconds each time, and only the last two levels are kept. The voices (`MOUTH`) take 2 to 3 seconds, once. The log says what was converted and how long it took. Scripts, tables, texts and animations are already the same in both discs.
- **The data of the program** (tables, names, numbers) come from `default.xbe`. `app/xbox_recipe.hpp` has only places and sizes: what to copy from it, and where each one goes; no data of the game. `app/xbox_program.cpp` follows it, and refuses a program whose copied parts are not the ones it knows. `app/xbox_data.cpp` completes what the Xbox does not have, or has in another shape, with the source of each one beside it. Some 130 small values that nobody knows stay zero: they are messages for the developers and things that the port does not use.
- Three numbers there are ours: the brightness of the menus, of the movies and of the levels (`0x3CE768`), chosen by comparing pictures with the PS2 ones.
- The levels of the PSP are also left for when they open.
- The saves are the same: one made with a disc opens with the other.
- What the two do not share: random things (who walks by, how a fight goes) take another course, and the pictures are almost the same, but not point by point: the textures of the levels are not exactly the ones of the PS2.
- Tested: the 66 levels open and run, and their pictures were compared with the PS2 ones; the story was not played from start to end with this disc.
- `tests/test_port_xbox.py` uses the discs of `JLH_XBOX` and of the PS2.

### The movies of the Xbox version

Optional, for who plays from the PS2 disc: with the Xbox one, in the `xbox =` line of `settings.txt`, in `--xbox=ISO` or in "Options", "Xbox Movies" (`--movies`, in the tests), the movies come from there. They are the same 60, frame by frame, with 360 lines instead of 336 and twice the data. Nothing else from the disc is used, and without it nothing changes.

- `openMovies` (`app/disc.cpp`) reads the image (XDVDFS, only the part of the game or the whole disc) or the folder that has `res`, and replaces the `.BIK` files in the list of the disc. The sounds of the menus are still the PS2's.
- The movies are read one frame at a time (`discReader`): the largest one of the Xbox has 168 MB.
- The screen of the Xbox has 480 lines and the one here, 448: 360 become 336, in the same place.
- 48 of them have six sound tracks, one per speaker: front, back, bass and center. `BinkMovie::mix` makes two out of them. The order and the weights come from comparing with the stereo track of the same movies on the PS2 (least squares, in four scenes). Their sound starts 9586 samples earlier (0.2 s), with the same picture; here it waits, to be as on the PS2.
- `tests/test_port_video.py`, `test_port_wide_movies.py` and `test_port_controls.py` use the disc of `JLH_XBOX`; `test_port_launcher.py`, made-up images (`tests/xbox_disc.py`).

### Cheats

"Options", "Gameplay", "Cheats", in the pause menu, shows and changes the eleven of the game itself. They only work from there: the codes of the original (arrows while holding L1, in the pause menu) are turned off, and the function that read them (`FUN_001113a8`) is empty in the program (`app/menus.cpp`). The cheat menu of the developers, which stayed in the game's files, does not open either: its commands (`FUN_00337e00`) are empty, and the mark that shows it (`FUN_0019a390`) is always zero. What turns the cheats on is the game's own function (`FUN_001115d8`), and the page reads the game's own mark (`0x4C0120`), which the save does not keep. Five turn on and off. The other six give something that stays in the save, and ask to be confirmed twice; "250 Shields" gives 20 in the original, and "36 Boosts" is the one that the guides call 25, but the game gives six of each of the six types.

### Achievements

There are 47, from `port/achievements/achievements.json`. What unlocks them are the functions of the game itself: `app/achievement_hooks.cpp` steps in front of 31 of them (the change of level, the purchase in the shop, the point spent on a power, the scene that comes after the last fight...), calls the original, which stays in the program with the name `game_ADDRESS` (`HOOKS`, in `tools/game_image/build.py`), and sees what happened. Nothing is watched from frame to frame. A level reached through a loaded save or "Restart Episode" does not count.

- `app/achievements.cpp` keeps the ones that were unlocked in `achievements.json`, in the data folder (a file that cannot be read is put aside, as `achievements.json.damaged`), and tells RecompLauncher through the library in `third_party/recomp-achievements`. Without it nothing changes: the next time the game is opened from it, the ones already unlocked go in as old ones, and it keeps each of them only once.
- `app/achievements_draw.cpp` draws the notice, which does not show up if the launcher says that it shows its own, and the page of "Options", "Achievements".
- `python tools/achievements.py` makes again, from the list and the icons in `port/achievements/icons`, `app/achievements_list.cpp` and `port/achievements/recomplauncher.json`, which is the list in the format of the site. An icon with the name of the event is only for that achievement.
- The field `rule` is the RetroAchievements rule, over the memory. The game does not use it: `tests/test_port_achievements.py` checks it in the same runs (`--rules`), and the two have to agree. The functions are stricter in three cases, all in the tests: a loaded save or a restarted episode, an object picked up and dropped before the doors of `e3l4`, and a level with the two Green Lanterns restarted or abandoned.
- The combat ones come from the function that takes life from someone (`FUN_00163408`): around it, the function of each power tells which one is in use, and the fire remembers who lit it. A defeat by the partner also counts; with a cheat, it does not. The ones that add up from one run to another (`count`) are kept in `achievements.json`, under the key `counts`, and the page shows how much is left.
- With a cheat nothing is unlocked or counted. Once it is off, the achievements come back in the next level or in this one restarted; the cheats that give something that the save keeps (shields, boosts, powers, heroes, costumes and scenes) block that save for good. The mark is in its last four bytes, which the game leaves empty, written and read along with the heroes and the shop (`FUN_001ad3a8` and `FUN_001ad4c0`): it goes on to Continued Play, and only a new game takes it away. A save in which someone cheated before this existed, or on the console, does not have the mark.
- Four are for a single level: the civilians in the park (`e2l2`), The Key before the panels (`e3l5`), the reactor during the fight (`e5l4`) and a minute and a half in `e10l5`, by the clock of the game itself. The functions are the ones that the script of the level calls.
- `tests/test_port_achievement_fights.py` tests these thirteen: it uses the powers with the buttons, on enemies of the level placed around the hero, and checks that another attack, a cheat or fewer enemies do not unlock anything. Four levels come from the RetroAchievements savestates the first time and are kept in `local-data/build/fights`. These have no `rule`.
- "Dupla Imbatível" (the unbeatable pair) is missing: the plan does not say which pair or which challenge.

### RecompLauncher

`recomplauncher.json`, in the root, follows [its guide](https://github.com/elripalda/RecompLauncher/blob/main/docs/DEVELOPERS.md): the player picks the disc image (.iso), which is read directly, without extracting it, and the options of the screen show up in the page of the game. The launcher opens `game --game ISO --data FOLDER`:

- `--game` accepts the image or the folder with the files of the disc, in place of the `game =` line.
- `--data`, or the variable `RECOMPLAUNCHER_DATA`, puts in one folder everything that the game writes: settings, controls, saves, achievements and `game.log`. Without it, everything stays next to the program.
- With `RECOMPLAUNCHER=1` the errors do not open a box: they go to `game.log`, and the exit codes 20 (wrong copy) and 21 (wrong setting) are explained in `recomplauncher.json`.

`python tools/package.py --release 1.0.0` puts together the `.zip` of a version, with `recomplauncher.json` and nothing from the disc. A new option in `settings.hpp` also goes into `recomplauncher.json` (`tests/test_port_launcher.py` checks it).

### Translations that the disc does not have

`port/languages/portuguese.txt` has the texts in Brazilian Portuguese. It is chosen like the other languages: "Language" in "Options", `language = portuguese`, or the page of the game in RecompLauncher. Without choosing it, everything is in English, as before.

- Each `.txt` of the folder `languages`, next to the program (in the repository, `port/languages`), goes into the list, and the name of the file is the value of `language`. For another language, copy the file and translate the third column: it is the only place to change. Only RecompLauncher needs one more line, in `recomplauncher.json`.
- It is UTF-8, one line per text: table, key and text, separated by TAB. `language` is the name in the list, and `letters`, the accented letters that the texts can use. The marks (`$...(...)`, `%s`, `\n`) and the spaces at the ends stay as they are. What is missing stays in English. With an error in the file the game does not open, and it tells the line.
- The table `port` has the texts of the port itself (options, notices and achievements); the key is the text in English (`ours`, in `app/translation.cpp`).
- `useLanguage` (`app/disc.cpp`) makes the change at the start, in memory. The letters that the three fonts do not have are put together from parts of the others (the tilde of ñ, the circumflex of â, the cedilla of ç), in the place of the ones that the language does not use; the ones of the names in the credits stay. Only the ones in Latin-1, with the accents that the font already has.
- The "rank" of the list of powers is written in the movie of the screen, and not in the tables: it is only changed if its translation (`gs206`) has five letters, such as "grau ".
- These stay in English: voices, credits, texts that only the PSP disc has, names written in pictures, the names of the achievements in RecompLauncher and the error messages of the program.
- `tests/test_port_translation.py` checks the file against the disc (keys, marks, size against the German one) and plays in Portuguese. `JLH_TRANSLATION` chooses another file. Without a window, `--language portuguese`, and before it `--languages FOLDER` for another folder.
- Glossary: boost = reforço; slot = encaixar (in a power) or espaço (of a save); rank = grau; level = nível; health = vida; checkpoint = ponto de controle; shields = escudos; Watchtower = Torre de Vigia; Hall of Justice = Sala de Justiça; Queen Bee = Abelha Rainha; The Key = o Chave; Killer Frost = Nevasca; Doomsday = Apocalypse; Parademon = Parademônio; Nth Metal = Metal Enésimo; Speed Force = Aceleração; The Dark Knight (power) = Cavaleiro Sombrio.

### Speed of the game and frames per second

The logic of the game moves in steps of 1/60 of a second, apart from the drawing (`FUN_00116ec0`). In the window, each frame does the steps that the real clock asks for (`app/pace.hpp`): a PC that does not reach 60 frames per second draws fewer of them, and the game goes on at the right speed.

- Up to 4 steps per frame. Below 15 frames per second the game becomes slow.
- A delay of 15 steps or more (loading a level, dragging the window) is not made up for.
- The 30-frame mode of the console (`FUN_00148108`) is not used in the window: it existed for the same purpose.
- What the game counts per drawn frame, and not per step, still follows the frames: flashes of the screen, trail of the last frame and the upkeep of the sounds.
- Without a window the logic chooses as on the console; `--steps N` fixes the steps per frame, for tests. With `--play`, `--rate` and `--vsync` are the options of frames per second.
- On a screen above 62 Hz the window shows more than 60 pictures per second (`framerate = auto`, or "Frame Rate" in "Options", "Graphics"; `60` turns it off; 120, 144, 240 and `unlimited` are other limits). The logic stays at 60 steps: the drawing thread (`app/gs_thread.cpp`) keeps the commands of the last two frames and draws the newest one again for each picture of the screen, with the pieces on the way between the two.
  - `app/between.cpp` finds the pair of each piece by its geometry and blends the matrices, the vertices of the cloths and the places of the 2D packets. Textures and colors are the ones of the new frame. A piece without a pair, or that moved too far, stays in its new place; if a quarter of the scenery jumps, it is a camera cut and nothing is blended.
  - It is an approximation of ours, not of the console: the way between is a straight line. Trail and flashes that use the last frame follow the pictures, and not the steps.
  - The picture is not later than at 60: before, the window showed the frame before the one just drawn.
  - `vsync = yes` waits for the screen: a limit above the screen's becomes the screen's. With `no`, the clock sets the pace and the picture shows up at once, whole or cut.
    Measured in scene 0, window of 1280x720 at scale 4, screen of 100 Hz: 98 to 100 pictures per second with V-Sync at any limit above 60; without it, 118 (120), 140 (144) and 215 (240 and unlimited, as far as the PC goes). Always 59.4 steps per second. The picture shows up 26.5 ms after the step with V-Sync, as before, and 21 without it.
  - Each picture costs a whole drawing. If the graphics card or the processor cannot keep up with the screen, fewer pictures come out, at the same game speed.
  - The calls to the graphics card are in a thread of their own (`graphics/queued_backend.cpp`), so that the drawing one does not wait for the driver. At most one picture waits in that queue.
  - The graphics card hardly returns pictures during the game: the darkening of the screen does not run into the depth any more, and a target that starts out cleared as a whole does not fetch what was there.
  - The pixel program of the GS decides everything at each point. `graphics/d3d11_backend.cpp` compiles, in the background, a copy for each state that the game uses; until it is ready the general program is used, with the same picture (`--fixed never|always` forces one of the two, for tests).
  - A texture is read once for its content, with everything that was ever used of it, even when the game sends it to another address every frame (`Gs::texture`).
  - Without a window, `--between 0.5,1` draws each frame at those parts of the way, for tests.

Each tool compiles with `python tools/build_port.py [ee_tool|fs_tool|pad_tool|gs_replay|vu1_tool|water_tool|script_tool|objects_tool|game_tool|camera_tool|audio_tool|video_tool]` (without an argument: all of them) and has tests in `tests/test_port_*.py` (`python -m unittest discover -s tests`). For the graphics replay, in the root of the repository:

```
python tools/build_port.py gs_replay
python tools/gs_replay.py "local-data/gs-dumps/<dump>.gs.xz"
python tools/gs_report.py local-data/gs-dumps local-data/sessoes    # page of port x PCSX2 (with regions) in local-data/build/gs-report/
```

The port is 32-bit (i386) first (see [`PORTABILITY.md`](../docs/PORTABILITY.md)).

The order in which the subsystems were ported follows [`CLOSURE.md`](../docs/progress/CLOSURE.md) (`decomp/tools/closure.py`).

## State of the subsystems

Every function that the subsystems of [`CLOSURE.md`](../docs/progress/CLOSURE.md) reach is in C (2026-12-29), leaving out the ones that the port rewrites. The game as a whole runs in `app/`; this is what was compared with the original in the tools of each subsystem (2026-12-27):

| Subsystem | Compared in its own tool |
|---|---|
| water | simulation and drawing in the frame of the game; picture checked against the original's in 9 savestates of 6 levels |
| script (scheduler) | complete |
| objects | the three tasks; the methods of the objects are missing |
| camera | task equal to the original, in the frame of the game; the camera paths of the level are missing |
| input | controllers; the rest of the main loop is missing |
| particles, audio, HUD, save, render, frontend, character, sync, level loading | "updateParticles", "drawParticles", "drawFloorSprites", "gameDrawAutoMap", "gameMiscSync", "pathFinding", "plotroute", "characterSelectRunTask", "flashPlayerRun", "flashPlayerDraw", "transformSceneLight", "HUD Run" and "HUD Draw", the two of the HUD with fake windows |

**Borders of the port.** Those numbers already stop at the functions that the port rewrites: memory card, sound, video, controller, file reading, allocator, frame and texture cache, and what was missing from the AMX library. The list, with role and evidence, is in [`replaced.tsv`](../docs/progress/replaced.tsv). Things to mind when rewriting:

- allocator: the general heap clears the block, the pools do not; shrinking a block does not change its address;
- reading: the end arrives through a pointer to a flag, in another frame; `FUN_00176878` depends on it;
- video: closing writes `D_003F72B4` = 10, read by the HUD and by the engine;
- drawing (not in the list yet): particles and world use up the global random numbers `D_003F7278`, which gameplay uses.

**Flash.** The menus use an SWF player: `FUN_0032e748` is the loop of tags. The resource loader calls it, and it reaches almost the whole game through pointers. In the port, the player already opens, runs, draws and releases the movies with the C of the game (see [`game/`](game/README.md)).

**Omitted arguments and returns.** C that matches on the PS2 can go wrong on the PC: if it omits an argument or a `return`, the MIPS register still has the right value, and the i386 stack does not. That was the case of `FUN_0017c7e8`, `FUN_0019d150` and `FUN_00171f48`, fixed without losing the match. On 2026-12-14 the direct calls were compared with the definitions and with the original code: objects, camera and the common base were fixed then, and about 330 files of other subsystems still had something to fix or check. Before porting a subsystem, do the comparison again. The fix is in the C, not in the port.
