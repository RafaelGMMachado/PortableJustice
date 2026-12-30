# Texture packs

A pack replaces images of the game (scenery, characters, HUD and menus) with others, of any size, without touching the files of the disc. Deleting the folder of the pack undoes everything.

## Installing

Put the folder of the pack inside `textures`, next to the program (with RecompLauncher, in the data folder), and open the game:

```
textures/
  Sharper streets/
    pack.json
    scenery/0a1b2c3d4e5f6071-8899aabb.png
```

It starts turned on. In "Options", "Graphics", "Texture Packs": left and right turn it on and off; confirm picks the pack up, up and down move it, confirm lets it go. Turning on, turning off and changing the order take effect at once; a new folder, the next time the game opens.

**Two packs with the same texture: the one higher in the list wins.** The rest of both shows up together. A pack that is not in your list yet goes in above the others.

## Making a pack

1. Open the game with `game.exe --extract FOLDER` (`PortableJustice.exe` in the package) and walk through the places you want to change. Each texture that shows up is written once, in `hud`, `scenery`, `characters` or `effects`. This is only a rough sorting (the body of some heroes lands in `scenery`): the game does not look at the folder.
2. Edit the PNG files **without changing the start of the name**. You can add something after a `_` or a space: `0a1b2c3d4e5f6071-8899aabb_wall.png`.
3. Keep only the images that you changed, in a folder inside `textures`. Folders inside it count, up to 6 levels. You can already play like this.
4. To share it, drag that folder onto `CreateTexturePack.exe`, which comes with the game. Another folder appears next to it, with `-pack` at the end of the name: the same images, compressed (DDS in BC7), which take a quarter of the memory of the graphics card and load faster. Your folder is not changed, and the second time only what changed goes in. Whoever installs it uses one of the two, not both.

The images that are written belong to the game: do not share the ones you did not change. Running `--extract` again on the same folder does not overwrite what is already there.

**Size**: any, up to 4096 on each side; the image is stretched to the place of the original. Keep the proportions, and each thing in the same place: almost every texture puts together parts of several pieces.

**Mosaics**: some textures are many small pieces side by side, such as the ones of the level map, of 10 x 10 pixels. Enlarge each piece on its own: if the enlargement mixes the edge of one with its neighbour, a thin grid shows up in the game.

**Transparency**: the usual one of PNG, 255 opaque and 0 transparent. On the PS2 opaque is 128, and in much of the scenery it is the other way round; the game does the conversion by itself. Parts of the scenery that add light use the transparency as a mask: when in doubt, keep the one of the original.

**Format**: PNG, or DDS with the DX10 header in BC7 (or BC3, or BC1), with sides that are multiples of 4 and, preferably, with the smaller levels. That is what `CreateTexturePack.exe` makes; images with other sides go in as PNG.

**`pack.json`** is optional, in UTF-8. The game shows up to 24 letters of the name and of the author, fewer if they do not fit in the line, and puts `?` in place of the accented ones. `order` only decides between packs that the player has not sorted yet: the lowest goes on top.

```json
{ "name": "Sharper streets", "author": "Someone", "version": "1.0", "order": 0 }
```

## The name of each texture

`PIXELS-PALETTE.png`: 16 digits that come from the pixels of the image and 8 that come from the colors. The name comes from the content, and not from the file in the disc: the same image in ten levels has a single name, a future version of the game does not change it, and there is no list to maintain.

- The same image with other colors has the same start and another end. `PIXELS-PALETTE.png` replaces only that one; `PIXELS.png`, without the end, replaces all of them. If the pack has both, the full one is used where it fits.
- In the scenery, the light is already painted into many textures. That is why the same floor shows up several times, slightly different, each with its own name.

The calculation, for whoever writes a tool (64-bit FNV-1a; it will not change any more, because the packs depend on it):

- pixels: for each rectangle that the game sends, x, y, width and height (2 bytes each, lowest first) and one byte per pixel, the number of the color, row by row;
- palette: for each color in use, in order, 5 bytes: number, red, green, blue and alpha of the PS2; the 8 digits are the two halves of the result, xored.

## What the game refuses

Nothing in a pack is run, and nothing outside its folder is read: Windows shortcuts inside it are skipped. A file that is damaged, cut short, larger than 96 MB or than 4096 on a side is ignored, with a line in `game.log`, and the texture of the pack below, or the game's, is used. The limit is 64 packs, and 50 thousand files in each.

## Limits of today

- Only the textures with a palette (4 and 8 bits) are replaced, which are almost all of them. Left out: the movies, the background of the loading screen and what the game draws on the spot (reflections, water, shadows).
- The images come in while the game runs: the original shows for an instant.
- Memory has a limit: a third of the graphics card, between 128 MB and 1 GB. Past it, the ones not shown for the longest time go out; if not even the ones on the screen fit, the rest stay as in the game, and `game.log` says so.

## How it works

- `packs.cpp` reads the folders at the start, only the names. `Gs::pictured` (`port/graphics/gs_core.cpp`) gives each drawn texture its name, keeps the result and asks whether there is an image. Without a pack and without `--extract`, none of this runs.
- `images.cpp` opens the files in a low priority thread: PNG through Windows (WIC), DDS directly.
- The shader (`PICTURED`, in `d3d11_backend.cpp`) filters the image with the graphics card. Where the console takes a single pixel, unfiltered, the reading does not leave the part that each rectangle asked for (`FENCED`): without this, the pieces of a mosaic would mix when the image is shown smaller than it is. In the images of the HUD, the console keeps the even rows in one half of the texture and the odd ones in the other; `--extract` writes them together, and the shader does the conversion again.
- `tool/` is `CreateTexturePack.exe` (`python tools/build_port.py pack_tool`): it opens the images with the same `images.cpp` as the game and compresses them in `bc7.cpp`.
- Tests: `tests/test_port_textures.py` and `tests/test_port_texture_tool.py`. For them, `game.exe STATE|- --textures FOLDER --packs "A | *B" --textures-limit MB --extract FOLDER` (`*`: turned off).
