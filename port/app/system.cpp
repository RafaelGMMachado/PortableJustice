// As funções do jogo que falam direto com o vídeo, o relógio e os semáforos do console, escritas para o PC. O build põe cada uma no lugar da
// original (tools/game_image/build.py). Nomes dos campos são hipóteses.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

#include "../input/pad.hpp"
#include "console.hpp"
#include "video.hpp"
#include "window.hpp"

namespace jlh::app {

Video g_video;

namespace {

std::map<int32_t, int32_t> g_signals;  // semáforo -> avisos ainda não consumidos

// Uma textura do jogo (FUN_001aeb60): o pacote que a leva à memória de vídeo e a página em que ela está.
struct Texture {
    int16_t width, height;
    uint16_t pages, quads, flags, magic;
    uint32_t size;     // 0x0C: campos do TEX0 já montados
    uint32_t packet;   // 0x10
    uint32_t chain;    // 0x14: lista própria; sem ela, `quads` a partir de `packet`
    int16_t page, slot;
};
struct DrawNode {
    uint32_t list, flags;
    Texture* texture;
    DrawNode* next;
};

void upload(Texture& t) {
    if (t.chain) {
        at<uint16_t>(t.chain + 0x24) = t.page;
        at<uint16_t>(t.chain + 0x484) = t.page + 4;
        sendGif(*g_video.gs, t.chain);
        return;
    }
    at<uint16_t>(t.packet + 0x14) = t.page;
    if (t.flags & 4) at<uint16_t>(t.packet + 0x474) = t.page + 4;
    else if (t.flags & 0x2000) at<uint16_t>(t.packet + 0xB4) = t.page + 4;
    sendGif(*g_video.gs, t.packet, t.quads);
}

// Escreve no começo da lista de desenho onde a textura ficou.
void place(const DrawNode& node) {
    const Texture& t = *node.texture;
    const uint64_t shape = uint64_t{t.size} << 14;
    uint64_t tex0;
    if (node.flags & 4) {
        at<uint64_t>(node.list + 0x40) |= uint64_t{static_cast<uint32_t>(t.page)} << 32;
        tex0 = static_cast<int64_t>(t.page) | shape;
    } else if (node.flags & 0x10) {
        const int32_t page = (t.page + 0x1F) >> 5;
        at<uint16_t>(node.list + 0x40) = page;
        tex0 = static_cast<int64_t>(page) << 5 | shape;
    } else {
        tex0 = static_cast<int64_t>(t.page + 4) | shape | static_cast<uint64_t>(t.page) << 37 | uint64_t{0x8000} << 47;
    }
    at<uint64_t>(node.list + 0x30) = tex0;
}

// O GS na ordem em que o jogo o programa; endereços e registradores da documentação pública.
void gsWrite(uint32_t address, uint64_t value) { g_video.gs->write(address, value); }

void drift(int32_t& level) { level = level >= 0x85 ? level - 4 : level < 0x7C ? level + 4 : 0x80; }

// FUN_00145d40, o tratador do vblank: escolhe o quadro pronto mais antigo ainda não mostrado.
void vblank() {
    struct Slot { int32_t busy, list, arg, frame; };
    Slot* const slots = &at<Slot>(0x004D5B90);
    int32_t &shown = word(0x004D5BB0), &current = word(0x004D5BB4), best = 0x7FFFFFFF, pick = -1;
    if (call<int32_t>(0x0031C5A0)) fail("vblank of the other video mode: no native version");
    for (int i = 0; i < 2; ++i)
        if (shown < slots[i].frame && slots[i].frame < best) best = slots[i].frame, pick = i;
    if (pick >= 0) {
        shown = best, current = pick;
        g_video.shown = word(slots[pick].list || !pick ? 0x003FAA7C : 0x003FAA80);
        g_video.shownHeight = slots[pick].list ? kBothFields : 224;
    }
    ++g_video.vblanks;
    at<uint8_t>(0x003F72E4) = g_video.vblanks & 1;  // campo
    ++word(0x003F72E0);
    ++g_signals[word(0x003FAAA4)], ++g_signals[word(0x003FAAA8)];
    word(0x10000000) += 9766;  // o contador T0 do console anda isso por vblank; o tempo do jogo não depende do PC
}

struct Missing { uint32_t count, caller; };
std::map<std::string, Missing> g_missing;

}  // namespace

void withPicture(std::function<void(const uint32_t*)> show) {
    g_video.gs->run([show = std::move(show), region = g_video.shownRegion()](gs::Gs& gs) {
        static std::vector<uint32_t> pixels(640 * 448);
        gs.sync(region);
        const int lines = region.y1 == 224 ? 2 : 1;  // para cada uma do buffer
        for (int y = 0; y < region.y1; ++y) {
            uint32_t* const row = &pixels[640 * lines * y];
            g_video.memory.readRow(1, region.bp, 10, 0, y, 640, row);
            for (int x = 0; x < 640; ++x) row[x] = (row[x] & 0xFF) << 16 | (row[x] & 0xFF00) | row[x] >> 16;
            if (lines == 2) std::memcpy(row + 640, row, 640 * 4);
        }
        show(pixels.data());
    });
}

void savePicture(const std::string& path) {
    withPicture([path](const uint32_t* pixels) {
        FILE* file = std::fopen(path.c_str(), "wb");
        if (!file) fail("cannot open %s", path.c_str());
        std::fprintf(file, "P6\n640 448\n255\n");
        for (int i = 0; i < 640 * 448; ++i) {
            const uint8_t rgb[3] = {static_cast<uint8_t>(pixels[i] >> 16), static_cast<uint8_t>(pixels[i] >> 8), static_cast<uint8_t>(pixels[i])};
            std::fwrite(rgb, 1, 3, file);
        }
        std::fclose(file);
    });
}

void saveTarget(const std::string& path) {
    const uint64_t frame = 0x140000 | static_cast<uint32_t>(word(0x003FAA6C) >> 13);
    g_video.gs->run([](gs::Gs& gs) { gs.sync(); });
    g_video.gs->wait();
    FILE* file = std::fopen(path.c_str(), "wb");
    std::fprintf(file, "P6\n1280 448\n255\n");
    for (int y = 0; y < 448; ++y)
        for (int x = 0; x < 1280; ++x) {
            const uint32_t pixel = gs::expand16(g_video.memory.read(2, (frame & 0x1FF) << 5, 20, x, y), 0);
            std::fwrite(&pixel, 1, 3, file);
        }
    std::fclose(file);
}

void saveLarge(const std::string& path) {
    g_video.gs->run([path, region = g_video.shownRegion()](gs::Gs& gs) {
        const std::vector<uint32_t> pixels = gs.picture(region);
        FILE* file = std::fopen(path.c_str(), "wb");
        if (!file) fail("cannot open %s", path.c_str());
        std::fprintf(file, "P6\n%d %d\n255\n", 640 * g_video.scale, region.y1 * g_video.scale);
        for (const uint32_t pixel : pixels) std::fwrite(&pixel, 1, 3, file);
        std::fclose(file);
    });
}

static int g_across = 0, g_down = 0;
void saveWindow(const char* size) {
    if (std::sscanf(size, "%dx%d", &g_across, &g_down) != 2 || g_across <= 0 || g_down <= 0) fail("--window expects WIDTHxHEIGHT");
}
void saveScreen(const std::string& path) {
    if (!g_across) return;
    g_video.gs->run([path, region = g_video.shownRegion(), fit = g_video.fit()](gs::Gs& gs) {
        const std::vector<uint32_t> pixels = gs.screenshot(region, g_across, g_down, fit);
        FILE* file = std::fopen(path.c_str(), "wb");
        if (!file) fail("cannot open %s", path.c_str());
        std::fprintf(file, "P6\n%d %d\n255\n", g_across, g_down);
        for (const uint32_t pixel : pixels) std::fwrite(&pixel, 1, 3, file);
        std::fclose(file);
    });
}

void reportMissing() {
    for (const auto& [name, m] : g_missing) std::fprintf(stderr, "no native version: %s, %u times, the first at %08x\n", name.c_str(), m.count, m.caller);
}

}  // namespace jlh::app

using namespace jlh::app;

extern "C" {

int32_t display_on_vblank(int32_t) { return vblank(), 0; }  // no console, uma interrupção

// Quem não tem versão nativa: anota e devolve zero. No fim da execução, main.cpp mostra a lista.
int32_t app_missing(uint32_t back) {
    char name[16];
    std::snprintf(name, sizeof name, "FUN_%08x", back - 5);
    Missing& m = g_missing[name];
    if (!m.count++) m.caller = reinterpret_cast<uint32_t*>(&back)[1];
    return 0;
}
extern uint8_t app_miss_entry[];
__asm__(".globl _app_miss_entry\n_app_miss_entry:\n call _app_missing\n addl $4,%esp\n ret\n");

void FlushCache(int32_t) {}
int32_t PollSema(int32_t id) { return g_signals[id] > 0 ? --g_signals[id], id : -1; }
int32_t WaitSema(int32_t id) {
    for (int i = 0; g_signals[id] <= 0; ++i) {
        if (i > 4) fail("endless wait for semaphore %d", id);
        vblank();
    }
    --g_signals[id];
    return id;
}
int32_t SignalSema(int32_t id) { return ++g_signals[id], id; }
int32_t CreateSema(void*) { static int32_t next = 100; return ++next; }
int32_t GetThreadId() { return 1; }
int32_t ChangeThreadPriority(int32_t, int32_t) { return 0; }
int32_t ReferThreadStatus(int32_t, void*) { return 0x10; }  // parada
// scePadSetActDirect: o motor fino e a força do outro.
int32_t scePadSetActDirect(int32_t port, int32_t slot, const uint8_t* motors) {
    if (!slot) vibratePad(port, motors[0] & 1, motors[1]);
    return 1;
}
// Para os motores dos dois controles.
void pad_stop_vibration() {
    at<uint8_t>(0x003FBF60) = at<uint8_t>(0x003FBF61) = 0;
    for (int32_t i = 0; i < 4; ++i) word(0x006D1140 + 4 * i) = 0;
    for (int32_t port = 0; port < 2; ++port) scePadSetActDirect(port, 0, &at<uint8_t>(0x003FBF60));
}
int32_t AddIntcHandler(int32_t, void*, int32_t) { return 0; }

unsigned frame_timer() { return static_cast<unsigned>(word(0x10000000)); }

int32_t sceGsSyncPath(int32_t, int32_t) { return 0; }  // sceGsSyncPath: o envio já terminou

// Troca as listas de desenho: a que acabou de ser montada fica para o envio.
void dma_list_begin_frame() {
    int32_t& set = word(0x003F71DC);
    set ^= 1;
    for (int i = 0; i < 8; ++i) {
        DrawNode* head = reinterpret_cast<DrawNode*>(0x004C2280 + set * 0x8000 + i * 16);
        at<DrawNode*>(0x004D2280 + set * 32 + i * 4) = head;
        head->next = nullptr;
    }
    word(0x003FAA04) = 8;
}

// Envia as oito listas. No console é uma máquina de estados na interrupção do DMA, que espera lugar na memória de vídeo; aqui cada textura é
// usada logo depois de carregada, então sempre há lugar.
int32_t dma_on_channel_done(int32_t) {
    const HostFloat host;
    const int set = word(0x003F71DC) ? 0 : 1;
    for (int i = 0; i < 8; ++i)
        for (DrawNode* n = at<DrawNode*>(0x004D2280 + set * 32 + i * 4)->next; n; n = n->next) {
            if (Texture* t = n->texture) {
                if (!t->page) {
                    call(0x001AEB60, t);
                    if (!t->page) fail("no room for texture %p", static_cast<void*>(t));
                    upload(*t);
                }
                place(*n);
            }
            sendVif1(*g_video.vif, n->list);
        }
    g_video.gs->flush();
    ++g_signals[word(0x003FAA00)];
    return 1;
}

// Reserva páginas para uma textura: um anel de 16 vagas, que despeja as mais antigas.
void texture_reserve(Texture* t) {
    struct Entry { Texture* texture; int16_t first, end; uint16_t users; int16_t pad; };
    Entry* const ring = &at<Entry>(0x006B44C0);
    int32_t &head = word(0x003FB114), &tail = word(0x003FB118);
    const int32_t pages = t->pages ? t->pages : 1;
    const auto evict = [&] {
        if (ring[tail].users) return false;
        ring[tail].texture->page = 0;
        tail = (tail + 1) & 15;
        return true;
    };
    int32_t first;
    if (head != tail && word(0x003FB10C) - ring[(head - 1) & 15].end >= pages) {
        first = ring[(head - 1) & 15].end;
    } else {
        while (ring[(head - 1) & 15].first < ring[tail].first)
            if (!evict()) return;
        first = 0;
    }
    while (tail != head && ring[tail].first >= first && ring[tail].first < first + pages)
        if (!evict()) return;
    if (((head + 1) & 15) == tail && !evict()) return;
    ring[head] = {t, static_cast<int16_t>(first), static_cast<int16_t>(first + pages), 0, ring[head].pad};
    t->page = static_cast<int16_t>(at<uint16_t>(0x003FAA84) + first);
    t->slot = static_cast<int16_t>(head);
    head = (head + 1) & 15;
}

// A ordem dos pontos de uma textura de 16 cores dentro do bloco, vista como 32 bits.
void texture_index_table_init() {
    uint8_t* to = &at<uint8_t>(0x006B77C0);
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            for (int i = 0; i < 4; ++i) {
                const int from = (y << 5 & 0xC0) + (((x & 1) | (y & 1) << 1 | (x & 6) << 1) << 2) + i;
                const int column = (from >> 3 & 1) | (from & 1) << 1, block = from >> 6 & 3;
                const int low = (from >> 2 & 1) | (from >> 3 & 6) | (from & 2) << 2;
                *to++ = static_cast<uint8_t>((low ^ ((block & 1) ^ (column >> 1)) << 2) + ((block << 2) + column << 4));
            }
}

// Uma vez por quadro: solta todas as texturas.
void texture_queue_flush() {
    // O vblank do port acontece quando o jogo espera por ele. Com dois quadros prontos na fila ele não espera, e o console seguiria mostrando; aqui a imagem e o
    // relógio dos menus parariam de vez. Sem --steps o jogo sai disso sozinho, pelo modo de 30 quadros.
    static int last = -1;
    if (g_video.steps && last == g_video.vblanks) vblank();
    last = g_video.vblanks;
    struct Entry { Texture* texture; int16_t first, end; uint16_t users; int16_t pad; };
    Entry* const ring = &at<Entry>(0x006B44C0);
    int8_t& hold = at<int8_t>(0x003F845C);
    if (hold && hold < 10) ++hold;
    int32_t &head = word(0x003FB114), &tail = word(0x003FB118);
    for (int32_t i = tail;; i = (i + 1) & 15) {
        ring[i].texture->page = 0;
        if (i == head) break;
    }
    head = tail = 0;
    for (int i = 0; i < 16; ++i) ring[i] = {&at<Texture>(0x006B4580), 0, 0, 0, ring[i].pad};
}

// Passos de lógica do quadro, para o laço do jogo e, dentro de cada passo, para a vibração do controle, que desconta esse tempo.
int32_t frame_steps_due() {
    if (g_video.steps) return 1;
    return std::clamp<int32_t>(word(0x003F7288) ? at<int8_t>(0x003F729C) + 1 : word(0x003FAA88), 1, 2);
}

// Faz os passos do quadro. Na janela, e com --steps, quem diz quantos é o port; o laço do jogo não passa de 2.
void port_run_steps(int32_t steps);  // steps.c: a do jogo
void port_keep_hero_pads(bool back);  // hero_pads.cpp: os recém-apertados, que as tarefas de desenho ainda leem
void core_run_steps(int32_t steps) {
    port_keep_hero_pads(false);
    port_run_steps(g_video.steps ? g_video.steps : steps);
    port_keep_hero_pads(true);
}

// Troca entre os modos de 60 e de 30 quadros por segundo. O de 30 é o jeito do console de não ficar lento; com os passos do port não faz falta.
void FUN_00148108(int32_t slow) {
    if (slow && g_video.steps) return;
    if (at<int8_t>(0x003F72C4) || word(0x003F72D0) < 0x80 || word(0x003F728C) == slow) return;
    word(0x003F7334) = word(0x003F728C) = slow;
    word(0x003F7288) = slow ^ 1;
}

// O número do passo dentro do quadro. Quem chama é o laço de passos.
void FUN_001481c8(int32_t step) {
    word(0x003F7294) = step;
    ++g_video.stepsTaken;
}

// Começo do quadro: alvo de desenho, recorte e limpeza. `color` zero não limpa; `keep` mantém o deslocamento do tremor de tela.
void display_begin_draw(uint32_t color, int32_t keep, int32_t field) {
    const HostFloat host;
    const uint64_t frame = static_cast<uint32_t>(word(0x003FAA6C) >> 13);
    gsWrite(0x4C, frame | 0x2140000);
    gsWrite(0x4E, call<int32_t>(0x0031C578) ? uint64_t{1} << 32 : (frame + 0x8C) | 0x2000000);
    const uint64_t scissor = (uint64_t{0xDF80} << 30 | 0x9FE0) << 11;
    gsWrite(0x40, scissor), gsWrite(0x41, scissor);
    int32_t& top = word(0x003F72B0);
    const uint64_t offset = static_cast<uint64_t>(static_cast<uint32_t>(top)) << 32 | 0x5800;
    gsWrite(0x18, offset), gsWrite(0x19, offset);
    // No console a origem sobe meia linha a cada campo, e a TV entrelaçada compensa. Na janela a imagem tremeria: fica parada.
    top = field && !port_hud_both ? 0x7208 : 0x7200;
    if (!keep) top += word(0x003F72B8) << 4;
    gsWrite(0x45, 1), gsWrite(0x49, 0), gsWrite(0x46, 1), gsWrite(0x1A, 1);
    if (color) {
        gsWrite(0x01, color), gsWrite(0x47, 0x387F4), gsWrite(0x00, 6);
        const uint64_t bottom = static_cast<uint64_t>((word(0x003F72B8) + 0x8E0) << 4) << 16;
        for (uint32_t x = 0x5800; x < 0x5800 + 20 * 0x400; x += 0x400) gsWrite(0x05, 0x72000000 | x), gsWrite(0x05, bottom | (x + 0x400));
    }
    if (!keep) {
        const uint64_t area = static_cast<uint64_t>(static_cast<uint32_t>(word(0x003F72BC))) << 32 | 0x4FF0000 |
                              static_cast<uint64_t>(static_cast<uint32_t>(word(0x003F72C0))) << 48;
        gsWrite(0x40, area), gsWrite(0x41, area);
    }
}

void display_begin_frame() {
    word(0x003F731C) = 1;
    call(0x0011AF50);
    struct Queue { int32_t ready, list, arg, fC, sentList, sentArg; }& queue = at<Queue>(0x004D5B78);
    queue.fC = 1;
    queue.sentList = queue.ready ? queue.list : 0;
    queue.sentArg = queue.ready ? queue.arg : 0;
    // Sem o espelho 0x30000000: no PC não há cache a contornar.
    word(0x003FAA64) = word(0x003FAA68) = 0x004D5C00 + (word(0x003F7370) & 1) * 0x445C0;
    queue.ready = 1;
    queue.list = word(0x003F728C);
    queue.arg = queue.list ? 0 : at<int8_t>(0x003F72E4);
}

// Fim do quadro: rastro do quadro anterior, tom da tela e cópia para o buffer de exibição.
void display_copy_to_screen(int32_t index, int32_t list, int32_t plain) {
    if (list != word(0x003F72E8)) {
        word(0x003F72E8) = list;
        call(0x001463B8, list != 0);
    }
    const int32_t mine = word(index ? 0x003FAA80 : 0x003FAA7C), other = word(index ? 0x003FAA7C : 0x003FAA80);
    int32_t &trail = word(0x003F72D0), &red = word(0x003F72D4), &green = word(0x003F72D8), &blue = word(0x003F72DC);
    const int32_t alpha = plain || !g_video.trail ? 0x80 : trail, r = plain ? 0x80 : red, g = plain ? 0x80 : green, b = plain ? 0x80 : blue;
    if (word(0x003F7288) && alpha < 0x80) {
        const HostFloat host;
        gsWrite(0x50, static_cast<uint64_t>(other >> 8 | 0xA0000) | static_cast<uint64_t>(mine >> 8 | 0xA0000) << 32);
        gsWrite(0x51, 0), gsWrite(0x52, uint64_t{224} << 32 | 640), gsWrite(0x53, 2);
    }
    at<uint8_t>(word(0x003FAAA0)) = static_cast<uint8_t>(std::clamp(alpha, 0, 0x80));
    trail += 3;
    const float level = at<float>(0x003F72C8) * 0.75f * (2.0f - call<float>(0x00165B00));
    const auto tone = [&](int32_t value) {
        const float scaled = static_cast<float>(value) * level;
        return static_cast<uint32_t>(std::clamp(static_cast<int32_t>(scaled + scaled), 0, 255));
    };
    word(word(0x003FAA98)) = tone(r) | tone(g) << 8 | tone(b) << 16;
    // A cópia que o jogo faz tem metade da largura e da altura. Para a janela fica a imagem inteira.
    if (g_video.fine)
        g_video.gs->run([shown = static_cast<uint32_t>(mine) >> 8, colors = std::array<uint32_t, 3>{tone(r), tone(g), tone(b)}, opacity = static_cast<uint32_t>(std::clamp(alpha, 0, 0x80))](jlh::gs::Gs& gs) {
            const uint32_t tones[3] = {colors[0], colors[1], colors[2]};
            gs.keep(jlh::gs::Region{jlh::gs::PSMCT16, 0, 20, 0, 0, 1280, 448}, shown, tones, opacity);
        }, true);
    drift(red), drift(green), drift(blue);
    word(word(0x003FAA9C)) = mine >> 13 | 0xA0000;
    const HostFloat host;
    sendGif(*g_video.gs, 0x0055E780);
    g_video.drawn = {0, static_cast<uint32_t>(word(list || !index ? 0x003FAA7C : 0x003FAA80)) >> 8, 10, 0, 0, 640, list ? kBothFields : 224};  // como vblank()
}

// Uma textura recém-carregada do disco: os endereços dentro dela eram relativos ao começo do arquivo.
int32_t sprite_relocate_block(uint32_t base) {
    if (word(base + 0x1C)) return 0;
    word(base + 0x1C) = -1;
    at<uint32_t>(base + 0x10) += base;
    at<uint16_t>(base + 0x0A) = 0xA7FB;
    if (!(at<uint16_t>(base + 8) & 0x100)) return 0;
    uint32_t place = at<uint32_t>(base + 0x10);
    at<uint32_t>(place) += base;
    place += 4;
    int32_t quads = 0x48;
    while (at<int8_t>(place) != -1) {
        const int8_t* area = &at<int8_t>(place);
        const int32_t count = (area[2] - area[0] + 1) * (area[3] - area[1] + 1);
        quads += 6 + 16 * count;
        place += 4;
        for (int32_t i = 0; i < count; ++i, place += 4) at<uint32_t>(place) += base;
    }
    at<uint16_t>(base + 6) = static_cast<uint16_t>(quads);
    return 0;
}

// A textura fixa da fase.
void FUN_001481d8(uint32_t texture) {
    const HostFloat host;
    const uint32_t packet = at<uint32_t>(texture + 0x10);
    at<uint16_t>(packet + 0x14) = static_cast<uint16_t>(word(0x003FAA74) >> 8);
    sendGif(*g_video.gs, packet, at<uint16_t>(texture + 6));
}

// Lê um controle no formato do jogo: os botões (1 = apertado), os quatro eixos e a pressão de dois botões.
int32_t pad_read(int32_t port, uint8_t* out) { return readGamePad(port, false, out); }
void pad_set_names() {}  // procura um multitap a cada segundo: o port não tem

// O brilho da tela, de 0 a 2: um valor para cada modo do jogo.
float FUN_00165b00() {
    const float* const level = &at<float>(0x003CE768);
    const float value = call<int32_t>(0x0014FD40) ? level[0] : call<int32_t>(0x00119690) ? level[1] : level[2];
    return std::max(0.0f, std::min(value, 2.0f));
}

// As vozes que um canal de música ocupa, um bit por voz.
uint32_t stream_flags(int32_t channel) {
    const uint32_t base = 0x0069ACD0 + channel * 0x1E8;
    uint32_t voices = word(base + 0x18) ? word(base + 0x24) : 0;
    for (int32_t i = 0; i < word(base + 0x1E4); ++i) voices |= word(base + i * 0x34 + 0x74);
    return voices;
}

// Igualdade de type_info da libgcc antiga: pelo nome.
int32_t lib_type_info_equal(const char** a, const char** b) { return a == b || !std::strcmp(*a, *b); }

// No console, acorda a thread que carrega as texturas do cenário; aqui elas ficam prontas na hora (world_decode.cpp).
void texture_thread_switch() {}

}  // extern "C"

namespace jlh::app {

void installMissing() {
    const uint32_t target = reinterpret_cast<uint32_t>(app_miss_entry);
    for (uint32_t place = kRam; place + 5 <= kTextEnd; place += 8) at<uint8_t>(place) = 0xE8, at<uint32_t>(place + 1) = target - (place + 5);
}

}  // namespace jlh::app
