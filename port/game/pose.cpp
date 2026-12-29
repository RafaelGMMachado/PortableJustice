// Pose das animações. Ler as chaves (FUN_00105130) e misturar as camadas (FUN_00105950) é o C de decomp/src; os dois microprogramas da VU0
// que ele chama estão em pose_vu0.cpp.
#include "../../decomp/include/function_names.h"
#include "pose.hpp"

#include <cstdio>
#include <cstring>
#include <vector>

#include "case_io.hpp"

namespace jlh::game {
namespace {

std::vector<PoseState> g_states;

int state_number(const PoseState* state) { return state ? static_cast<int>(state - g_states.data()) : -1; }

}  // namespace

uint32_t pose_hash(const void* data, size_t size) {
    uint32_t hash = 0x811C9DC5;
    for (size_t i = 0; i < size; ++i) hash = (hash ^ static_cast<const uint8_t*>(data)[i]) * 0x01000193;
    return hash;
}

void read_pose_states(const std::function<AnimationSlot*(int32_t)>& owner_at,
                      const std::function<const uint8_t*(int32_t)>& stream_at) {
    g_states.assign(next(0, 4096), PoseState{});
    for (size_t i = 0; g_ok && i < g_states.size(); ++i) {
        PoseState& state = g_states[i];
        read_bytes(reinterpret_cast<uint8_t*>(&state), sizeof state);
        const int32_t owner = next(), stream = next();
        state.stream = stream < 0 ? nullptr : stream_at(stream);
        state.owner = owner < 0 ? nullptr : owner_at(owner);
        if (state.owner) state.owner->keys = &state;
        state.previous = i ? &g_states[i - 1] : nullptr;
        state.next = i + 1 < g_states.size() ? &g_states[i + 1] : nullptr;
    }
    D_003FA908 = g_states.empty() ? nullptr : &g_states.front();
    D_003FA904 = g_states.empty() ? nullptr : &g_states.back();
}

PoseState* pose_state(int32_t number) {
    if (number < 0 || number >= static_cast<int32_t>(g_states.size())) g_ok = false;
    return g_ok ? &g_states[number] : nullptr;
}

void print_pose_states(const std::function<int32_t(const AnimationSlot*)>& owner_number) {
    std::printf("chaves %d", state_number(D_003FA904));
    const PoseState* previous = nullptr;
    for (const PoseState* at = D_003FA908; at; previous = at, at = at->next)
        std::printf(" %d,%d,%d,%d,%d,%u%s", state_number(at), at->owner ? owner_number(at->owner) : -1, at->bit, at->time,
                    at->angle, pose_hash(at->tracks, sizeof at->tracks), at->previous == previous ? "" : "!");
    std::printf("\n");
}

int32_t run_poses() {
    struct Source {
        int32_t bones, frames;
        const uint8_t* stream;
        const int16_t* base;
        const int8_t* parents;
        uint8_t pad14[0x34];
        uint64_t mask;
    };
    static_assert(offsetof(Source, mask) == 0x48);
    struct Blend {
        PoseBuffer* pose;
        int8_t count, pad[3];
        AnimationSlot layers[16];
    };
    static_assert(offsetof(Blend, layers) == 8 && sizeof(AnimationSlot) == 0x20);

    std::vector<Source> sources(next(0, 4096));
    std::vector<std::vector<uint8_t>> blocks;
    blocks.reserve(3 * sources.size());
    const auto block = [&blocks](int32_t size) {
        blocks.emplace_back(size);
        read_bytes(blocks.back().data(), size);
        return blocks.back().data();
    };
    for (Source& source : sources) {
        source = {};
        source.bones = next(1, 64);
        source.mask = next_wide();
        source.base = reinterpret_cast<const int16_t*>(block(8 * source.bones));
        source.parents = reinterpret_cast<const int8_t*>(block(source.bones));
        source.stream = block(next(0, 1 << 24));
    }
    std::vector<Blend> blends(next(0, 4096));
    for (Blend& blend : blends) {
        blend = {};
        blend.count = static_cast<int8_t>(next(0, 16));
        for (int i = 0; g_ok && i < blend.count; ++i) {
            const int32_t number = next(0, static_cast<int32_t>(sources.size()) - 1);
            if (g_ok) blend.layers[i].animation = &sources[number];
        }
    }
    const auto next_blend = [&blends](int32_t low) { return next(low, static_cast<int32_t>(blends.size()) - 1); };
    read_pose_states(
        [&blends](int32_t number) -> AnimationSlot* {
            if (number / 16 >= static_cast<int32_t>(blends.size())) return g_ok = false, nullptr;
            return &blends[number / 16].layers[number % 16];
        },
        [&sources](int32_t number) -> const uint8_t* {
            if (number >= static_cast<int32_t>(sources.size())) return g_ok = false, nullptr;
            return sources[number].stream;
        });
    std::vector<PoseBuffer> buffers(next(1, 4096));
    for (size_t i = 0; i <= buffers.size(); ++i) {  // o último é o temporário, fora da fila
        const bool queued = i < buffers.size();
        PoseBuffer& buffer = queued ? buffers[i] : D_004BF300;
        buffer = {};
        buffer.stamp = next();
        const int32_t owner = next_blend(-1);
        if (owner >= 0) {
            buffer.owner = &blends[owner];
            blends[owner].pose = &buffer;
        }
        if (!queued) break;
        buffer.previous = i ? &buffers[i - 1] : nullptr;
        buffer.next = i + 1 < buffers.size() ? &buffers[i + 1] : nullptr;
    }
    D_003FA910 = &buffers.front();
    D_003FA90C = &buffers.back();
    const auto number_of = [&buffers](const PoseBuffer* buffer) {
        return !buffer ? -1 : buffer == &D_004BF300 ? -2 : static_cast<int>(buffer - buffers.data());
    };

    for (int32_t steps = next(0, 1 << 20); g_ok && steps > 0; --steps) {
        D_003F7370 = next();
        const int32_t number = next_blend(0), fallback = next(), drawn = next(0, 1);
        if (!g_ok) break;
        Blend& blend = blends[number];
        for (int i = 0; i < blend.count; ++i) {
            AnimationSlot& layer = blend.layers[i];
            for (float* value : {&layer.weight, &layer.weight2, &layer.time}) *value = next_float();
            layer.flags = static_cast<int16_t>(next());
        }
        if (!g_ok) break;
        if (blend.pose) {  // como o jogo: só pede a pose de quem já soltou o buffer (senão, ele tomaria o próprio)
            blend.pose->owner = nullptr;
            blend.pose = nullptr;
        }
        anim_blend_poses(&blend, fallback);
        std::printf("pose %d", number_of(blend.pose));
        if (PoseBuffer* pose = blend.pose) {
            if (drawn) pose->stamp = D_003F7370;  // quem desenha marca o uso
            uint32_t tag;
            std::memcpy(&tag, pose->pad0 + 4, 4);
            std::printf(" %u %d ", tag, pose->count);
            const auto* data = reinterpret_cast<const uint8_t*>(pose) + 0x10;
            for (int i = 0; i < 24 * (pose->count < 64 ? pose->count + 1 : 64); ++i) std::printf("%02x", data[i]);
        }
        std::printf("\nfila %d", number_of(D_003FA90C));
        for (const PoseBuffer* at = D_003FA910; at; at = at->next)
            std::printf(" %d,%d", number_of(at), at->owner ? static_cast<int>(static_cast<Blend*>(at->owner) - blends.data()) : -1);
        std::printf("\n");
        print_pose_states([&blends](const AnimationSlot* slot) {
            const auto offset = reinterpret_cast<const uint8_t*>(slot) - reinterpret_cast<const uint8_t*>(blends.data());
            const auto within = offset % sizeof(Blend) - offsetof(Blend, layers);
            return static_cast<int32_t>(offset / sizeof(Blend) * 16 + within / sizeof(AnimationSlot));
        });
    }
    return g_ok ? 0 : 1;
}

}  // namespace jlh::game

using namespace jlh::game;

extern "C" {

PoseState *D_003FA904, *D_003FA908;
}
