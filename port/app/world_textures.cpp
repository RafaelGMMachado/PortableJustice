// A cache das texturas do mundo. O mapa é dividido em células de 100 colunas; as da célula da câmera e das oito vizinhas ficam na memória, em páginas de
// 128 KB, e a mais próxima que falta é lida do disco aos poucos. As tabelas ficam nos endereços do jogo, porque o C dele também as usa.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <utility>

#include "console.hpp"
#include "disc.hpp"
#include "world_pieces.hpp"

using namespace jlh::app;

extern "C" float port_across;  // camera.c: menor que 1 quando a imagem é mais larga que 4:3
extern "C" int32_t disc_find_file(const char* name, uint32_t* sector, uint32_t* size, int32_t);

namespace {

constexpr int kSlots = 9, kPagesPerSlot = 128, kPageShift = 17;
constexpr int32_t kPage = 1 << kPageShift;
constexpr uint8_t kNoPage = 0xFF;

struct Cell {
    int32_t offset;  // no arquivo NOME.tex; 0: não está nele
    int32_t size;
};
struct World {
    uint8_t before[0x58];
    int32_t firstCell, lastCell, pageCount;
    Cell* cells;
    float cellSize;
    uint8_t between[0x10];
    uint8_t* pages;
};
static_assert(offsetof(World, pages) == 0x7C);

struct CellTexture {
    uint8_t before[6];
    uint16_t quads;  // da lista de envio
    uint16_t flags;
    uint16_t mark;
    uint32_t unused;
    uint32_t data;  // no arquivo, a posição; na memória, o endereço
    uint32_t page, slot;
    int32_t ready;
    uint8_t after[0x20];
};
static_assert(sizeof(CellTexture) == 0x40);
struct CellHeader {  // o começo dos dados de uma célula
    int32_t count;
    uint8_t padding[0x3C];
    CellTexture textures[1];
};

enum : int8_t { kChoose = 0, kRead = 1, kEvict = 2, kWait = 3 };

World*& g_world = at<World*>(0x003F7368);
int8_t &g_state = at<int8_t>(0x003FB12C), &g_slot = at<int8_t>(0x003FB12D), &g_pageRead = at<int8_t>(0x003FB12E);
int8_t &g_busy = at<int8_t>(0x003F8450), &g_fileOpen = at<int8_t>(0x003F849F);
int16_t& g_wanted = at<int16_t>(0x003FB130);
int32_t &g_evicted = word(0x003F848C), &g_pagesRead = word(0x003F8490);
int32_t* const g_loaded = &word(0x006B7740);                  // célula de cada vaga; -1: nenhuma
int8_t* const g_slotOf = &at<int8_t>(0x006A6800);             // vaga de cada célula; -1: nenhuma
int8_t* const g_pageUsed = &at<int8_t>(0x006B7640);
int8_t* const g_toEvict = &at<int8_t>(0x006BC200);
CellHeader** const g_headers = &at<CellHeader*>(0x006B0440);  // de cada vaga; depois das nove, as células sempre presentes
struct AlwaysLoaded {
    int32_t cell;
    CellHeader* header;
};
AlwaysLoaded* const g_always = &at<AlwaysLoaded>(0x006BC210);
int32_t& g_alwaysCount = word(0x003FB134);
constexpr int kAllSlots = 17, kCells = 40000, kPages = 256;
using PageList = uint8_t[kPagesPerSlot];
PageList* const g_pageLists = &at<PageList>(0x006B6DC0);      // de cada vaga, em ordem; termina em kNoPage

const Cell& cellOf(int32_t number) { return g_world->cells[number - g_world->firstCell]; }
int32_t pagesFor(const Cell& cell) { return (cell.size + kPage - 1) >> kPageShift; }

// Escolhe a célula mais próxima da câmera que falta, e quem sai para ela caber.
void choose(int32_t only) {
    const float* const camera = &at<float>(0x006BC900);
    const int32_t column = static_cast<int32_t>(std::floor(camera[0] / g_world->cellSize)) + 50;
    const int32_t row = static_cast<int32_t>(std::floor(camera[1] / g_world->cellSize)) + 50;
    int32_t near[kSlots] = {};
    if (only == -1)
        for (int i = 0; i < kSlots; ++i) near[i] = (row + i / 3 - 1) * 100 + column + i % 3 - 1;
    else
        near[0] = only;
    const auto isNear = [&](int32_t cell) { return std::find(near, near + kSlots, cell) != near + kSlots; };
    const auto isLoaded = [&](int32_t cell) { return std::find(g_loaded, g_loaded + kSlots, cell) != g_loaded + kSlots; };

    bool stays[kSlots];
    for (int i = 0; i < kSlots; ++i) stays[i] = g_loaded[i] != -1 && isNear(g_loaded[i]);
    int32_t wanted = -1;
    float best = 1e10f;
    for (int i = 0; i < kSlots; ++i) {
        if (isLoaded(near[i]) || near[i] < g_world->firstCell || near[i] > g_world->lastCell || !cellOf(near[i]).size) continue;
        // O jogo mede a linha a partir da coluna, e não da linha; a escolha tem que ser a mesma.
        const float x = (static_cast<float>(column + i % 3 - 51) + 0.5f) * g_world->cellSize - camera[0];
        const float y = (static_cast<float>(column + i / 3 - 51) + 0.5f) * g_world->cellSize - camera[1];
        const float distance = x * x + y * y;
        if (distance < best) best = distance, wanted = near[i];
    }
    g_busy = wanted != -1;
    if (call<int32_t>(0x001767C8)) return;  // o disco está ocupado
    if (wanted == -1) {
        g_busy = 0;
        return;
    }

    g_evicted = 0;
    int32_t free = static_cast<int32_t>(std::count(g_pageUsed, g_pageUsed + std::max(g_world->pageCount, 0), 0));
    g_slot = -1;
    do {
        const int slot = static_cast<int>(std::find(stays, stays + kSlots, false) - stays);
        if (slot == kSlots) return;
        stays[slot] = true;
        const int32_t cell = g_loaded[slot];
        if (cell != -1 && g_slotOf[cell] != -1) {
            g_slotOf[cell] = -1;
            g_toEvict[g_evicted++] = static_cast<int8_t>(slot);
            free += pagesFor(cellOf(cell));
        }
        g_slot = static_cast<int8_t>(slot);
    } while (free < pagesFor(cellOf(wanted)));

    // No console, uma thread prepara as texturas novas; a que ela estiver preparando pode ser de quem sai.
    if (int32_t& preparing = word(0x003FB120)) {
        for (int i = 0; i < kPieces; ++i)
            if (pieceAt(i).texture == static_cast<uint32_t>(preparing)) pieceAt(i).texture = 0;
        preparing = 0;
    }
    word(0x003FB128) = word(0x003FB124) = 0;
    g_state = kWait;
    g_wanted = static_cast<int16_t>(wanted);
    const int32_t offset = cellOf(wanted).offset;
    g_fileOpen = offset != 0;
    if (offset) {
        char name[80];
        std::snprintf(name, sizeof name, "%s.tex", &at<char>(0x004D5B28));
        call(0x00176378, name, offset);
    }
    g_busy = 1;
}

void evict() {
    for (int i = 0; i < g_evicted; ++i) {
        const int slot = g_toEvict[i];
        CellHeader* const header = g_headers[slot];
        for (int32_t k = 0; header && k < header->count; ++k) call(0x001B3560, &header->textures[k]);
        for (int k = 0; k < kPagesPerSlot && g_pageLists[slot][k] != kNoPage; ++k) g_pageUsed[g_pageLists[slot][k]] = 0;
        g_headers[slot] = nullptr;
        g_loaded[slot] = -1;
    }
    g_pageRead = 1;
    g_evicted = g_pagesRead = 0;
    g_state = kRead;
}

void read() {
    if (!g_pageRead || call<int32_t>(0x001767F0)) return;
    const int32_t left = ((cellOf(g_wanted).size + 0x7FF) & ~0x7FF) - (g_pagesRead << kPageShift);
    uint8_t* const pages = g_pageLists[g_slot];
    if (left > 0) {
        const int page = static_cast<int>(std::find(g_pageUsed, g_pageUsed + g_world->pageCount, 0) - g_pageUsed);
        if (page >= g_world->pageCount) fail("cache of world textures: no free page");
        if (g_fileOpen) call(0x00176468, g_world->pages + (page << kPageShift), &g_pageRead, std::min(left, kPage));
        g_pageUsed[page] = 1;
        pages[g_pagesRead++] = static_cast<uint8_t>(page);
        return;
    }
    if (g_fileOpen) call(0x00176508);
    CellHeader* const header = g_headers[g_slot] = reinterpret_cast<CellHeader*>(g_world->pages + (pages[0] << kPageShift));
    std::fill(pages + std::min(g_pagesRead, kPagesPerSlot), pages + kPagesPerSlot, kNoPage);
    g_state = kChoose;
    g_pageRead = 0;
    if (!g_fileOpen) header->count = 0;
    for (int32_t k = 0; k < header->count; ++k) call(0x001AEEC0, g_world, &header->textures[k], pages, g_world->pages);
    g_slotOf[g_wanted] = g_slot;
    g_loaded[g_slot] = g_wanted;
}

// Com a imagem mais larga aparecem quadrados além dos oito vizinhos, e a parede de um quadrado sem textura não é desenhada: surgia de repente quando a
// câmera chegava perto. O port guarda, fora da memória do jogo, uma cópia dos quadrados até duas colunas e duas fileiras da câmera (a de duas fileiras é o
// prédio do fundo), os mais próximos primeiro, e só aponta para ela quando o jogo não tem a dele; o que o jogo carrega e descarta fica como no console.
// Cabem 15: as posições 17 a 31 de g_headers estão livres (em 32 começa a pilha de uma thread).
constexpr int kFarFirst = kAllSlots, kFarReach = 2;
static_assert(kFarFirst + kFarCells <= 32);
struct FarCell {
    int32_t cell = -1;
    int leaving = 0;  // chamadas desde que deixou de ser dos escolhidos
} g_far[kFarCells];

void forgetFarCells() {
    for (FarCell& far : g_far) far = {};
}

void farCells() {
    if (g_alwaysCount > kFarFirst - kSlots) return;
    const float* const camera = &at<float>(0x006BC900);
    const int32_t column = static_cast<int32_t>(std::floor(camera[0] / g_world->cellSize)) + 50;
    const int32_t row = static_cast<int32_t>(std::floor(camera[1] / g_world->cellSize)) + 50;
    const auto header = [](int i) { return reinterpret_cast<CellHeader*>(kFar + i * kFarCellSize); };

    // Os escolhidos: dos que têm textura em volta da câmera, os mais próximos. Há quadrados vazios, sem posição no arquivo, que não contam.
    std::pair<float, int32_t> wanted[(2 * kFarReach + 1) * (2 * kFarReach + 1)];
    int count = 0;
    for (int32_t r = row - kFarReach; r <= row + kFarReach; ++r)
        for (int32_t c = std::max(column - kFarReach, 0); c <= std::min(column + kFarReach, 99); ++c) {
            const int32_t cell = r * 100 + c;
            if (cell < g_world->firstCell || cell > g_world->lastCell || !cellOf(cell).offset || !cellOf(cell).size || static_cast<uint32_t>(cellOf(cell).size) > kFarCellSize) continue;
            const float x = (static_cast<float>(c - 50) + 0.5f) * g_world->cellSize - camera[0], y = (static_cast<float>(r - 50) + 0.5f) * g_world->cellSize - camera[1];
            wanted[count++] = {x * x + y * y, cell};
        }
    std::sort(wanted, wanted + count);
    count = std::min(count, kFarCells);
    const auto isWanted = [&](int32_t cell) { return std::any_of(wanted, wanted + count, [&](const auto& one) { return one.second == cell; }); };

    for (int i = 0; i < kFarCells; ++i) {
        FarCell& far = g_far[i];
        if (far.cell == -1) continue;
        if (!isWanted(far.cell)) {
            // Primeiro o jogo deixa de apontar; a memória só é solta depois que o quadro já montado foi desenhado, como o jogo faz com as dele.
            if (g_slotOf[far.cell] == kFarFirst + i) g_slotOf[far.cell] = -1;
            if (++far.leaving < 3) continue;
            for (int32_t k = 0; k < header(i)->count; ++k) call(0x001B3560, &header(i)->textures[k]);
            g_headers[kFarFirst + i] = nullptr;
            far = {};
        } else {
            far.leaving = 0;
            if (g_slotOf[far.cell] == -1) g_slotOf[far.cell] = static_cast<int8_t>(kFarFirst + i);
        }
    }

    // Uma por chamada, a mais próxima primeiro. A leitura é a do port, direto do disco: a do jogo troca de tela enquanto espera.
    if (port_across >= 1.0f) return;
    int free = 0;
    while (free < kFarCells && g_far[free].cell != -1) ++free;
    if (free == kFarCells) return;
    const auto missing = std::find_if(wanted, wanted + count, [](const auto& one) {
        return std::none_of(g_far, g_far + kFarCells, [&](const FarCell& far) { return far.cell == one.second; });
    });
    if (missing == wanted + count) return;
    const int32_t cell = missing->second;
    uint8_t inOrder[kPages];
    for (int i = 0; i < kPages; ++i) inOrder[i] = static_cast<uint8_t>(i);
    CellHeader* const data = header(free);
    char name[80];
    std::snprintf(name, sizeof name, "%s.tex", &at<char>(0x004D5B28));
    uint32_t sector = 0, size = 0;
    if (!disc_find_file(name, &sector, &size, 0)) return;
    readDisc(sector + (cellOf(cell).offset >> 11), (cellOf(cell).size + 0x7FF) >> 11, reinterpret_cast<uint8_t*>(data));
    for (int32_t k = 0; k < data->count; ++k) call(0x001AEEC0, g_world, &data->textures[k], inOrder, data);
    g_far[free].cell = cell;
    g_headers[kFarFirst + free] = data;
    if (g_slotOf[cell] == -1) g_slotOf[cell] = static_cast<int8_t>(kFarFirst + free);
}

}  // namespace

extern "C" {

void world_textures_stream(int32_t only) {
    if (!g_world) return;
    switch (g_state) {
        case kChoose: choose(only); break;
        case kRead: read(); break;
        case kEvict: evict(); break;
        case kWait: g_state = kEvict; break;
    }
    if (only == -1) farCells();
}

// Na carga da fase: as células sempre presentes, cada uma no seu bloco de memória, fora das páginas.
void world_textures_load_permanent() {
    uint8_t inOrder[kPages];
    for (int i = 0; i < kPages; ++i) inOrder[i] = static_cast<uint8_t>(i);
    for (int32_t i = 0; i < g_alwaysCount; ++i) {
        const int32_t number = g_always[i].cell, size = (cellOf(number).size + 0x7FF) & ~0x7FF;
        CellHeader* const header = call<CellHeader*>(0x0017B478, size, 0x003D5728);
        g_always[i].header = g_headers[kSlots + i] = header;
        g_slotOf[number] = static_cast<int8_t>(kSlots + i);
        char name[80];
        std::snprintf(name, sizeof name, "%s.tex", &at<char>(0x004D5B28));
        call(0x00176720, name, header, size, cellOf(number).offset);
        for (int32_t k = 0; k < header->count; ++k) call(0x001AEEC0, g_world, &header->textures[k], inOrder, header);
    }
}

// Reserva a memória em que a cache recorta as texturas.
void texture_buffer_realloc() {
    call(0x0017C618);
    int32_t& memory = word(0x003F8454);
    if (memory) call(0x0017B458, memory);
    memory = call<int32_t>(0x0017B478, 0x500100, 0x003D5628);
    const int32_t start = (memory + 0x7F) & ~0x7F;
    at<int8_t>(0x003F84A0) = 1;
    word(0x003FB11C) = start + 0x70;
    word(0x003F8458) = start;
    at<int8_t>(0x003F845C) = 0;
    if (call<int32_t>(0x0014FD40)) return;
    const auto expect = [](uint32_t measure, int32_t least, uint32_t message) {  // só avisa
        const int32_t free = call<int32_t>(measure);
        if (free < least) call(0x00380EC0, 0x20, message, least, free), call(0x0017B3F0);
    };
    expect(0x0017B4E0, word(0x003F84A8), 0x003D57C8);
    expect(0x0017B418, word(0x003F84A4), 0x003D5820);
}

// Na troca de fase: esquece todas as células. No console, aqui a thread que prepara as texturas também recomeça.
void world_textures_reset() {
    word(0x003FB128) = word(0x003FB124) = word(0x003FB120) = 0;
    g_busy = 0;
    at<int8_t>(0x003F8451) = 0;
    for (int32_t i = 0; i < g_alwaysCount; ++i)
        if (g_always[i].header) call(0x0017B458, g_always[i].header), g_always[i].header = nullptr;
    forgetPieces();
    forgetFarCells();
    std::fill(g_slotOf, g_slotOf + kCells, -1);
    std::fill(g_loaded, g_loaded + kAllSlots, -1);
    std::memset(g_pageLists, kNoPage, sizeof(PageList) * kAllSlots);
    std::memset(g_pageUsed, 0, kPages);
    g_state = kChoose;
    struct Sent { uint8_t* texture; int16_t first, end, users, pad; };
    Sent* const ring = &at<Sent>(0x006B44C0);
    for (int32_t i = word(0x003FB118);; i = (i + 1) & 15) {
        *reinterpret_cast<int16_t*>(ring[i].texture + 0x18) = 0;
        if (i == word(0x003FB114)) break;
    }
    call(0x001AF110);
    at<int8_t>(0x003F845C) = 0;
}

// Pede `size` bytes do arquivo aberto por FUN_00176378; quem lê é a tarefa do disco. `done` vira 1 no fim.
void disc_stream_read_async(int32_t to, int8_t* done, int32_t size) {
    if (at<int8_t>(0x003F7BD8)) {  // a leitura estava em pausa
        call(0x0034CD38);
        at<int8_t>(0x003F7BD8) = 0;
        at<int8_t>(0x003F7BC1) = 1;
    }
    if (!at<int8_t>(0x003F7BC1)) fail("disc read without an open file");
    word(0x003FADFC) = static_cast<int32_t>(reinterpret_cast<uint32_t>(done));
    *done = 0;
    word(0x003F7BD0) = to;
    word(0x003F7BD4) = size;
    at<int8_t>(0x003F7BC0) = 1;
}

// Troca as posições de uma textura no arquivo da célula por endereços; `map` diz em que página ficou cada 128 KB.
void sprite_relocate(void*, CellTexture* texture, const uint8_t* map, uint32_t pages) {
    if (texture->ready) return;
    const auto place = [&](uint32_t offset) { return pages + (map[offset >> kPageShift] << kPageShift) + (offset & (kPage - 1)); };
    texture->mark = 0xA7FB;
    texture->ready = -1;
    texture->data = place(texture->data);
    if (!(texture->flags & 0x100)) return;
    // Em pedaços: a paleta e retângulos de blocos, cada bloco com o seu endereço.
    uint32_t* next = reinterpret_cast<uint32_t*>(texture->data);
    *next = place(*next), ++next;
    int32_t quads = 0x48;
    for (;;) {
        int8_t side[4];
        std::memcpy(side, next, 4);
        if (side[0] == -1) break;
        ++next;
        quads += 6 + (side[2] - side[0] + 1) * 8 * (side[3] - side[1] + 1) * 2;
        for (int y = side[1]; y <= side[3]; ++y)
            for (int x = side[0]; x <= side[2]; ++x, ++next) *next = place(*next);
    }
    texture->quads = static_cast<uint16_t>(quads);
}

}  // extern "C"
