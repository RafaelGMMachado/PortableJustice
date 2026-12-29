#pragma once

#include <atomic>
#include <memory>

#include "gs_backend.hpp"

namespace jlh::gs {

// The pixel shader decides everything by the state, for each pixel. `ready`: a copy of it with the state already decided takes its place as soon as
// another thread has compiled it. `always`: the draw waits for that (tests). The picture is the same in the three.
enum class Fixed { never, ready, always };

// Offscreen D3D11 device (WARP unless `hardware`). Throws std::runtime_error.
// `fixedDraws` counts the draws with a copy of the shader for their state.
// The surfaces have `scale` (1, 2, 4 or 8) times the pixels of the console in each direction; the core only sees the console's.
std::unique_ptr<Backend> createD3D11Backend(bool hardware, int scale = 1, Fixed fixed = Fixed::ready, std::atomic<uint64_t>* fixedDraws = nullptr);

// The scale whose 224 lines come close to `height` pixels, if the memory of the graphics card is enough.
int scaleForHeight(int height);

// How many bytes the pictures of the texture packs may take: a third of the memory of the card, up to 1 GB, because the program has 32 bits.
size_t memoryForPictures();

}  // namespace jlh::gs
