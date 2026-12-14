#pragma once

#include <memory>

#include "gs_backend.hpp"

namespace jlh::gs {

// Offscreen D3D11 device (WARP unless `hardware`). Throws std::runtime_error.
std::unique_ptr<Backend> createD3D11Backend(bool hardware);

}  // namespace jlh::gs
