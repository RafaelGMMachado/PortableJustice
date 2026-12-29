#include "players.hpp"

#include <algorithm>
#include <utility>

namespace jlh::input {
namespace {

bool active(const XInputPad& pad) {
    const auto away = [](int16_t v) { return v > 16000 || v < -16000; };
    return pad.buttons || pad.lt > 100 || pad.rt > 100 || away(pad.lx) || away(pad.ly) || away(pad.rx) || away(pad.ry);
}

}  // namespace

// Programas como o DS4Windows mostram o mesmo controle de PlayStation também como um de Xbox, e um jogador viraria dois. Havendo um de Xbox, o de
// PlayStation só entra depois de um aperto que o outro não repetiu em 6 leituras. A cópia pode aparecer depois: sozinho, ele vale já, mas só fica
// garantido depois de 300 leituras (cinco segundos).
bool Players::own(const Controller& one, const std::vector<Controller>& all) {
    const auto xbox = [](const Controller& c) { return c.kind == Device::xbox; };
    if (one.kind != Device::playstation) return true;
    Watch& watch = watched_[one.id];
    if (watch.own) return true;
    if (std::none_of(all.begin(), all.end(), xbox)) return watch.own = ++watch.alone >= 300, true;
    const uint16_t fresh = one.pad.buttons & ~std::exchange(watch.before, one.pad.buttons);
    if (fresh && !watch.wait) watch.wait = 6, watch.asked = fresh, watch.copied = false;
    if (!watch.wait) return false;
    for (const Controller& other : all) watch.copied |= xbox(other) && (other.pad.buttons & watch.asked);
    return watch.own = --watch.wait == 0 && !watch.copied;
}

void Players::update(const std::vector<Controller>& found, bool anyKey, bool gameKey, bool secondPlayer) {
    std::erase_if(watched_, [&](const auto& w) { return std::none_of(found.begin(), found.end(), [&](const Controller& c) { return c.id == w.first; }); });
    std::vector<Controller> real;
    for (const Controller& one : found)
        if (own(one, found)) real.push_back(one);
    if (std::exchange(second_, secondPlayer) != secondPlayer) slots_[0].id = slots_[1].id = -1, touched_ = onPad_ = false;

    for (Slot& slot : slots_) {
        const auto still = std::find_if(real.begin(), real.end(), [&](const Controller& c) { return c.id == slot.id; });
        if (still == real.end()) slot.id = -1, slot.pad = {};
        else slot.pad = still->pad;
    }
    for (const Controller& one : real) {
        if (one.id == slots_[0].id || one.id == slots_[1].id) continue;
        Slot* const slot = secondPlayer && real.size() == 1 ? &slots_[1] : slots_[0].id < 0 ? &slots_[0] : slots_[1].id < 0 ? &slots_[1] : nullptr;
        if (slot) slot->id = one.id, slot->pad = one.pad;
    }

    for (Slot& slot : slots_) {
        const bool first = &slot == slots_;
        const auto mine = std::find_if(real.begin(), real.end(), [&](const Controller& c) { return c.id == slot.id; });
        const bool played = mine != real.end() && active(mine->pad);
        if (first) {
            if (!touched_ || gameKey) slot.used = mine != real.end() && !gameKey ? mine->kind : Device::keyboard;
            if (anyKey) onPad_ = false;
            onPad_ |= played, touched_ |= played || gameKey;
        } else if (mine != real.end()) slot.used = mine->kind;
        if (played) slot.used = mine->kind;
    }
    padDropped_ = onPad_ && slots_[0].id < 0;
}

}  // namespace jlh::input
