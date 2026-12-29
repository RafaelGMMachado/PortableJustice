#include "console_memory.hpp"

#include <cstdio>
#include <cstring>
#include <map>
#include <utility>
#include <vector>

#include "case_io.hpp"

namespace jlh::game {
namespace {

constexpr uint32_t kOpaque = 0x80000000;

struct Block {
    uint32_t original;
    size_t size;
    bool compared;
    std::vector<uint64_t> data;
    std::vector<int32_t> pointers;
    std::vector<uint8_t> last;  // só com keep_console_blocks
    uint8_t* global = nullptr;  // o conteúdo fica numa global, e não em `data`

    uint8_t* bytes() { return global ? global : reinterpret_cast<uint8_t*>(data.data()) + (original & 7); }  // com o alinhamento do original
    std::vector<uint8_t> converted() {
        std::vector<uint8_t> result(bytes(), bytes() + size);
        for (const int32_t at : pointers) to_original(&result[at]);
        return result;
    }
};
struct Region {
    uint32_t original;
    uint8_t* native;
    size_t size;
};
std::vector<Block> g_blocks;
std::map<uint32_t, Region> g_globals;
uint32_t g_new_memory;
bool g_keeping;
std::map<uint32_t, Region> g_by_original;
std::map<uintptr_t, Region> g_by_native;

template <typename Key>
const Region* find(const std::map<Key, Region>& regions, Key at) {
    auto next = regions.upper_bound(at);
    if (next == regions.begin()) return nullptr;
    --next;
    return at - next->first < next->second.size ? &next->second : nullptr;
}

}  // namespace

void add_console_region(uint32_t original, void* native, size_t size) {
    const Region region{original, static_cast<uint8_t*>(native), size};
    g_by_original[original] = region;
    g_by_native[reinterpret_cast<uintptr_t>(native)] = region;
}

void add_console_global(uint32_t original, void* native, size_t size) {
    g_globals[original] = {original, static_cast<uint8_t*>(native), size};
}

void* native_address(uint32_t original) {
    if (!original) return nullptr;
    if (const Region* region = find(g_by_original, original)) return region->native + (original - region->original);
    if (original >= kOpaque) g_ok = false;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(original | kOpaque));
}
uint32_t original_address(const void* pointer) {
    const auto at = reinterpret_cast<uintptr_t>(pointer);
    if (const Region* region = find(g_by_native, at)) return region->original + static_cast<uint32_t>(at - reinterpret_cast<uintptr_t>(region->native));
    return at & kOpaque ? static_cast<uint32_t>(at) & ~kOpaque : 0;
}
uint32_t console_value(const void* pointer) {
    const uint32_t original = original_address(pointer);
    return original ? original : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pointer));
}
bool has_console_block(uint32_t original) { return find(g_by_original, original) != nullptr; }

void to_native(void* field) {
    uint32_t original;
    std::memcpy(&original, field, 4);
    void* pointer = native_address(original);
    std::memcpy(field, &pointer, 4);
}
void to_original(void* field) {
    void* pointer;
    std::memcpy(&pointer, field, 4);
    const uint32_t original = console_value(pointer);  // o que não aponta para nada conhecido aparece como está, para não passar por nulo
    std::memcpy(field, &original, 4);
}

void read_console_blocks() {
    // Endereço, tamanho, se é comparado no fim de cada quadro, conteúdo e as posições dos ponteiros.
    g_new_memory = kNewMemory;
    g_blocks.assign(next(0, 1 << 18), Block{});
    for (Block& block : g_blocks) {
        block.original = static_cast<uint32_t>(next());
        block.size = static_cast<size_t>(next(1, 1 << 22));
        block.compared = next(0, 1) != 0;
        const auto global = g_globals.find(block.original);
        if (global != g_globals.end()) {
            if (global->second.size != block.size) g_ok = false;
            block.global = global->second.native;
        }
        block.data.assign(block.global ? 0 : (block.size + 14) / 8, 0);
        read_bytes(block.bytes(), block.size);
        block.pointers.assign(next(0, 1 << 18), 0);
        for (int32_t& at : block.pointers) at = next(0, static_cast<int32_t>(block.size) - 4);
        if (!g_ok) return;
        add_console_region(block.original, block.bytes(), block.size);
    }
    for (Block& block : g_blocks)
        for (const int32_t at : block.pointers) to_native(block.bytes() + at);
}

bool has_console_memory() { return g_new_memory != 0; }
void* new_console_block(size_t size, std::vector<int32_t> pointers) {
    if (!size) size = 1;  // um pedido vazio também tem endereço próprio
    g_blocks.push_back({g_new_memory, size, true, std::vector<uint64_t>((size + 7) / 8, 0), std::move(pointers), {}, nullptr});
    Block& block = g_blocks.back();
    if (g_keeping) block.last.assign(size, 0);
    add_console_region(block.original, block.bytes(), size);
    g_new_memory += (static_cast<uint32_t>(size) + 15) & ~15u;
    return block.bytes();
}

void keep_console_blocks() {
    g_keeping = true;
    for (Block& block : g_blocks) block.last = block.converted();
}
void print_console_changes() {
    std::printf("mudou");
    for (Block& block : g_blocks) {
        std::vector<uint8_t> now = block.converted();
        for (size_t at = 0; at < block.size; at += 4) {
            uint32_t value = 0, before = 0;
            const size_t left = block.size - at < 4 ? block.size - at : 4;
            std::memcpy(&value, &now[at], left);
            std::memcpy(&before, &block.last[at], left);
            if (value != before) std::printf(" %x=%x", block.original + static_cast<uint32_t>(at), value);
        }
        block.last = std::move(now);
    }
    std::printf("\n");
}

void print_console_blocks() {
    std::printf("blocos");
    for (Block& block : g_blocks) {
        if (!block.compared) continue;
        uint32_t hash = 0x811C9DC5;
        for (const uint8_t byte : block.converted()) hash = (hash ^ byte) * 0x01000193;
        std::printf(" %u,%u", block.original, hash);
    }
    std::printf("\n");
}

}  // namespace jlh::game
