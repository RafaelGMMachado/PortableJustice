// Who puts pictures of any size in the place of the game's textures, and takes a copy of those (port/textures). The core only knows each texture by what
// it is made of. Everything here is called by the thread of the core.
#pragma once

#include <cstdint>
#include <vector>

#include "gs_backend.hpp"

namespace jlh::gs {

// FNV-1a, 64 bits. The names of the files in the packs come from it: it can never change.
struct Digest {
    uint64_t value = 0xCBF29CE484222325ull;
    void add(uint8_t byte) { value = (value ^ byte) * 0x100000001B3ull; }
    void add16(int number) { add(static_cast<uint8_t>(number)), add(static_cast<uint8_t>(number >> 8)); }
};

struct TextureName {
    uint64_t pixels = 0;  // of each rectangle that the game sends: x, y, width and height, 16 bits each, and one byte per texel, the number of its color
    uint32_t colors = 0;  // of each color in use, in order: its number, red, green, blue and alpha (128 is opaque); the two halves, one xor the other
};

enum class TextureUse { hud, scenery, characters, effects };

class PictureSource {
public:
    struct Entry;
    virtual ~PictureSource() = default;
    virtual bool listening() const = 0;  // there may be pictures later: what is sent now has to be known by then
    // Another number when the answers of find() may be others. 0: nothing to do, neither to put nor to take.
    virtual uint64_t generation() const = 0;
    virtual Entry* find(const TextureName& name) = 0;  // null: the texture stays as it is
    virtual const Picture* picture(Entry* entry) = 0;  // null: not yet. Good until the next call
    virtual bool wants(const TextureName& name) = 0;
    // As the game means it: a texture with the lines of the two fields apart comes with them in place. Alpha up to 128.
    virtual void take(const TextureName& name, TextureUse use, int width, int height, std::vector<uint32_t> rgba) = 0;
};

}  // namespace jlh::gs
