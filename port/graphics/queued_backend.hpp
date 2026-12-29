#pragma once

#include <memory>

#include "gs_backend.hpp"

namespace jlh::gs {

// The same backend, on a thread of its own: the calls go there in the same order, and only those that read something back wait. The picture is the
// same; the core just does not stand still while the driver works. One thread at a time may call it. What fails there is thrown at a later call.
std::unique_ptr<Backend> queued(std::unique_ptr<Backend> backend);

}  // namespace jlh::gs
