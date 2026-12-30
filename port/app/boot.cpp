// O arranque do jogo sem savestate: o executável do disco na memória e a preparação do vídeo, do disco e da memória livre, que no console é feita
// por funções presas ao hardware. O resto da preparação é o main do próprio jogo (FUN_00117e68).
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <utility>

#include "console.hpp"
#include "world_pieces.hpp"
#include "disc.hpp"
#include "video.hpp"
#include "xbox_data.hpp"

using namespace jlh::app;

namespace {

// Uma lista de registradores do GS num pacote pronto para o DMA.
class Packet {
public:
    explicit Packet(uint32_t start) : start_(start), next_(start + 0x20) {}
    uint32_t add(uint8_t reg, uint64_t value) {  // devolve o endereço do valor
        at<uint64_t>(next_) = value, at<uint64_t>(next_ + 8) = reg;
        next_ += 16;
        return next_ - 16;
    }
    void close() const {
        const uint32_t pairs = (next_ - start_ - 0x20) / 16;
        at<uint64_t>(start_) = 0x60000000 | (pairs + 1);  // marca de DMA: a última
        at<uint64_t>(start_ + 8) = 0;
        at<uint64_t>(start_ + 0x10) = uint64_t{1} << 60 | 0x8000 | pairs;
        at<uint64_t>(start_ + 0x18) = 0xE;  // pares de registrador e valor
    }

private:
    uint32_t start_, next_;
};

uint64_t targetPage() { return static_cast<uint32_t>(word(0x003FAA6C) >> 13); }
uint64_t targetTexture(int32_t block) {  // o buffer de desenho como textura: 1280 de largura, 16 bits
    return static_cast<uint32_t>((word(0x003FAA6C) >> 8) + block) | uint64_t{0x28250000} | uint64_t{0xA000} << 18 | uint64_t{0x8000} << 21 | uint64_t{0x8000} << 46;
}

// A tela em quadrados de 64x64: metade esquerda do buffer de desenho e, por cima e meio a meio, a direita.
void addGrid(Packet& packet, bool field, uint32_t left) {
    const uint32_t step = field ? 0x400 : 0x200;
    for (uint32_t row = 0; row < 7; ++row)
        for (uint32_t x = 0; x < 640; x += 64) {
            const auto corner = [&](uint32_t column, uint32_t line, uint32_t v) {
                packet.add(0x03, (column * 16 + 0x10) | (v + 0x4000000 * row));
                packet.add(0x05, (column * 8 + 0x6C00 + left) | (0x7900 + step * line) << 16 | uint64_t{0xA000} << 20);
            };
            corner(x, row, 0x100000), corner(x + 64, row + 1, 0x4100000);
        }
}

}  // namespace

namespace jlh::app {

namespace {

// Os dados e o tamanho deles dentro do executável, que tem um trecho só.
std::pair<const uint8_t*, uint32_t> imageOf(const std::vector<uint8_t>& elf) {
    const auto field = [&](size_t offset) { uint32_t value; std::memcpy(&value, &elf.at(offset), 4); return value; };
    if (elf.size() < 0x100 || field(0) != 0x464C457F) fail("the executable of the disc is not an ELF");
    const uint32_t header = field(0x1C), offset = field(header + 4), address = field(header + 8), size = field(header + 0x10);
    if (address != kRam || offset + size > elf.size() || address + field(header + 0x14) > 0x00716480) fail("the executable of the disc is not the game's");
    return {&elf[offset], size};
}

}  // namespace

void loadGame() {
    std::memset(reinterpret_cast<void*>(kRam), 0, kRamEnd - kRam);
    if (fromXbox()) {
        const std::vector<uint8_t> image = xboxImage(xboxProgram());
        std::memcpy(reinterpret_cast<void*>(kRam), image.data(), image.size());
        return;
    }
    const std::vector<uint8_t> elf = discFile("SLUS_213.04;1");
    const auto [image, size] = imageOf(elf);
    std::memcpy(reinterpret_cast<void*>(kRam), image, size);
}

}  // namespace jlh::app

extern "C" {

int32_t CreateSema(void*);

// Construtores dos objetos globais do jogo, do último para o primeiro.
void run_global_constructors() {
    if (word(0x006DE750)) return;
    word(0x006DE750) = 1;
    const uint32_t* const list = &at<uint32_t>(0x003B0F40);
    uint32_t count = list[0];
    if (count == 0xFFFFFFFF)
        for (count = 0; list[count + 1];) ++count;
    for (; count; --count) call(list[count]);
}

// malloc: o jogo só o usa aqui, para pegar de uma vez a memória que ele mesmo reparte.
uint32_t lib_malloc(int32_t size) {
    static uint32_t next = 0x00716480;
    const uint32_t start = next;
    next = (next + static_cast<uint32_t>(size) + 15) & ~15u;
    if (next > kRamEnd) fail("no memory for %d bytes", size);
    return start;
}

void iop_init() {}  // programas do processador de entrada e saída: os do PC são outros
void pad_open_ports() {}  // controles: port/input
// Sem o que fazer no PC: reinício da VIF1, do DMA e do vídeo, modo de imagem, interrupções e tratamento de exceções.
void FUN_00349c20() {}
int32_t FUN_0034a568(int32_t) { return 0; }
void FUN_00349f98() {}
void FUN_0034a310() {}
void FUN_0034edb8() {}
void FUN_00349298() {}

constexpr uint32_t kMainHeap = 0x005CE6D8;
static bool g_reserveJoined = false;

// O bloco grande, em que o jogo aloca quase tudo: o cabeçalho dele e um único nó, livre, com a memória toda.
void heap_init(uint32_t heap, uint32_t start, int32_t size, uint32_t align, int32_t kind, int32_t least) {
    call(0x0017B640, heap);
    const uint32_t header = (align + 0x1B) / align * align, node = (start + align - 1) / align * align;
    const uint32_t fields[] = {start, static_cast<uint32_t>(size), static_cast<uint32_t>(size), static_cast<uint32_t>(least), align, header, static_cast<uint32_t>(kind)};
    std::memcpy(&word(heap + 0x10), fields, sizeof fields);
    const uint32_t free[] = {1, node + header, size - header, 0, 0, 0x003D1058, 0x0ABCDEF0};
    std::memcpy(&word(node), free, sizeof free);
    call(0x0017C138, heap, node, heap, heap + 8);
    if (heap == kMainHeap) g_reserveJoined = false;
}

// Pede memória. No console, sem um bloco que baste nem depois de juntar os vizinhos, o jogo para; aqui a reserva entra na lista.
uint8_t* port_heap_take(uint32_t heap, uint32_t size, const char* name, int32_t high);
uint8_t* FUN_0017b670(uint32_t heap, uint32_t size, const char* name, int32_t high) {
    if (heap == kMainHeap && !g_reserveJoined) {
        const uint32_t align = word(heap + 0x20), header = word(heap + 0x24), whole = (std::max<uint32_t>(size, word(heap + 0x1C)) + align - 1) / align * align;
        const auto fits = [&] { return call<uint32_t>(0x0017BE58, heap) >= whole; };
        if (!fits()) {
            call(0x0017C068, heap);
            if (!fits()) {
                const uint32_t node = reinterpret_cast<uint32_t>(g_reserve), free[] = {1, node + header, kReserveSize - header, 0, 0, 0x003D1058, 0x0ABCDEF0};
                std::memcpy(&word(node), free, sizeof free);
                call(0x0017C138, heap, node, heap, heap + 8);
                word(heap + 0x18) += kReserveSize - header;
                g_reserveJoined = true;
                std::printf("the memory of the console is over (%u bytes for %s): the reserve is in use\n", size, name ? name : "?");
            }
        }
    }
    return port_heap_take(heap, size, name, high);
}

// Modo de vídeo. Do que ele liga no GS, só o pontilhado do buffer de 16 bits não é escrito depois pelo jogo.
void sceGsResetGraph(int32_t, int32_t, int32_t, int32_t) {
    const uint64_t packet[] = {uint64_t{1} << 60 | 0x8002, 0xE, 0x3131757531317575, 0x44, 1, 0x45};
    g_video.gs->transfer(2, reinterpret_cast<const uint8_t*>(packet), sizeof packet);
}

// A memória que o jogo reparte: o bloco grande e as reservas de blocos pequenos.
void heap_init_all(uint32_t start, int32_t size, int32_t align, int32_t least) {
    call(0x0017B508, 0x005CE6D8, start, size, align, 2, least);
    for (int32_t i = 0; i < word(0x003F7CB0); ++i) {
        const uint32_t pool = 0x005CE3C0 + 0x48 * static_cast<uint32_t>(i);
        call(0x0017CC90, pool), call(0x0017CFF0, pool, 1), call(0x0017CD50, pool);
    }
    word(0x003FAEEC) = 0;
}

// Canais de DMA do GS, da VU0 e da VU1. Só os endereços: quem envia é o port.
void dma_open_channels() { word(0x003FAA8C) = 0x1000A000, word(0x003FAA90) = 0x10008000, word(0x003FAA94) = 0x10009000; }

// Começo da VU1. Os programas dela são funções do PC, como os da VU0 (port/app/vu0.cpp); a lista do jogo, com os originais, só serve ao interpretador.
void vu_reset() {
    if (VuProgram::checking) sendVif1(*g_video.vif, 0x003A0260);
    else {
        // Dois buffers de 379 quadwords a partir do 256: o segundo começa em 635 e acaba em 1014. O programa 0 prepara a memória da VU1.
        static const uint32_t start[] = {0x03000000 | 256, 0x02000000 | 379, 0x14000000 | 0};  // BASE, OFFSET, MSCAL
        g_video.vif->feed(start, 3), g_video.vif->runWaiting();
    }
    word(0x1100FFB4) = 0x30AE4000, word(0x1100FFB8) = 0x30BE4000;
    static const int32_t empty[] = {0x8000, 0, 0, 0};  // o pacote dos modelos sem nada a mostrar
    std::memcpy(&word(0x1100FF60), empty, sizeof empty);
}

void disc_init() {
    at<uint8_t>(0x003FADF8) = 200, at<uint8_t>(0x003FADF9) = 0, at<uint8_t>(0x003FADFA) = 0;
    listDisc();
    call(0x00174F80, 0);
}

// Esvazia a cache de texturas.
int32_t sprite_manager_shutdown() {
    int8_t& state = at<int8_t>(0x003F845C);
    if (!state) state = 1;
    if (state < 3) return 0;
    forgetPieces();
    word(0x003F8460) = 0, word(0x003FB120) = 0;
    word(0x003F84A8) = call<int32_t>(0x0017B4E0);
    word(0x003F84A4) = call<int32_t>(0x0017B418);
    if (word(0x003F8454)) call(0x0017B458, word(0x003F8454)), word(0x003F8454) = 0, word(0x003F8458) = 0;
    return 0;
}

void sceDmaSendN(uint32_t, uint32_t data, uint32_t quads) { sendGif(*g_video.gs, data, quads); }  // só o canal do GS chega aqui

int32_t sceScfGetLanguage() { return 1; }  // idioma do console: inglês, o único do jogo

void FUN_00349000() {}  // vazia no original

// Listas do quadro: as oito de cada um dos dois quadros e o pacote que troca de caminho no GS.
void dma_list_init() {
    static const int32_t swap[] = {0x10000002, 0, 0x11000000, 0x50000002, 0x8001, 0x10000000, 0xE, 0, 0, 2, 0x61, 0};
    std::memcpy(&word(0x004D22C0), swap, sizeof swap);
    word(0x003FA9F8) = 0x10008000, word(0x003FA9FC) = 0x10009000, word(0x003FA9F4) = 0x1000A000;
    const int32_t frame = word(0x003F71DC) = 1;
    for (int32_t i = 0; i < 8; ++i) {
        const int32_t list = 0x004C2280 + 0x8000 * frame + 16 * i;
        word(0x004D2280 + 32 * frame + 4 * i) = list;
        word(list + 0xC) = 0;
    }
    word(0x003FAA04) = 8;
    word(0x003FAA00) = CreateSema(nullptr);
}

// Memória de vídeo das texturas, de `start` em diante, e o pacote que mistura duas delas.
void texture_area_init(int32_t start, int32_t size) {
    word(0x003FAA84) = (start + 0xFF) >> 8;
    word(0x003FB10C) = (size - (start & 0xFF)) >> 8;
    call(0x001AF110);
    word(0x003F8464) = word(0x003FB10C) - 1;
    Packet packet(0x006B78F0);
    packet.add(0x14, 1), packet.add(0x42, 0x44), packet.add(0x00, 0x156), packet.add(0x47, 0x3001D), packet.add(0x01, 0x80808080);
    packet.close();
    word(0x006B78FC) = 0x50000006;
}

// O pacote do fim do quadro: junta as duas metades do buffer de desenho no buffer de exibição.
void display_build_redraw_packet(int32_t field) {
    Packet packet(0x0055E780);
    packet.add(0x45, 0);
    word(0x003FAA9C) = static_cast<int32_t>(packet.add(0x4C, 0x10A0000));
    const uint64_t scissor = field ? (uint64_t{0xDF80} << 31 | 0x9FC0) << 10 : (uint64_t{0xDF00} << 30 | 0x9FC0) << 10;
    packet.add(0x40, scissor), packet.add(0x41, scissor);
    packet.add(0x18, uint64_t{0xF200} << 31 | 0x6C00);
    packet.add(0x14, 0x61), packet.add(0x47, 0x31001);
    word(0x003FAA98) = static_cast<int32_t>(packet.add(0x01, 0x80808080));
    packet.add(0x00, 0x156);
    word(0x003FAAA0) = static_cast<int32_t>(packet.add(0x42, uint64_t{0x8000} << 24 | 0x64) + 4);
    packet.add(0x3F, 0);
    packet.add(0x06, targetTexture(0)), addGrid(packet, field != 0, 0);
    packet.add(0x06, targetTexture(0x140)), addGrid(packet, field != 0, 0x1400);
    packet.add(0x45, 1);
    packet.add(0x44, ((uint64_t{0xC4C5} << 32 | uint64_t{0xD5D4} << 16 | 0xC4C5) << 14) | 0x3575);
    packet.close();
}

// Estado inicial do contexto 2 do GS.
void gs_init_context2() {
    word(0x004D5BB8 + 0x10) &= ~0x1FF;
    const uint64_t depth = (targetPage() + 0x8C) | 0x2000000, scissor = (uint64_t{0xDF80} << 30 | 0x9FE0) << 11;
    at<uint64_t>(0x003F72A0) = depth;
    at<uint64_t>(0x003F72A8) = depth | uint64_t{0x8000} << 17;
    Packet packet(0x004D5C00);
    packet.add(0x4D, targetPage() | 0x2140000), packet.add(0x4F, depth);
    packet.add(0x40, scissor), packet.add(0x41, scissor);
    packet.add(0x19, uint64_t{0xE400} << 31 | 0x5800);
    packet.add(0x43, 0x2A), packet.add(0x48, 0x50013);
    packet.add(0x07, static_cast<uint32_t>(word(0x003FAA74) >> 8) | uint64_t{0x1C008000} | uint64_t{0xE000} << 17 | uint64_t{0x8000} << 46);
    packet.add(0x15, 0x61), packet.add(0x09, 0);
    packet.close();
    sendGif(*g_video.gs, 0x004D5C00);
    display_build_redraw_packet(word(0x003F728C));
}

}  // extern "C"
