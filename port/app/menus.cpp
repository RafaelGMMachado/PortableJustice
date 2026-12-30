// As opções do jogo, em seções (options.cpp), e uma linha nova, "Quit to Windows", na pausa e na tela inicial.
// O filme Flash guarda numa variável quantas linhas tem e desce o cursor sozinho; aqui só se aumenta esse número, se escreve o texto com a fonte do
// jogo e se atende o botão. Uma página aberta esconde as linhas do filme e usa a mesma janela e o mesmo cursor. A tela de opções é sempre uma página: entra-se nela
// pelo filme, que também a fecha, e as opções do jogo mudam pelos comandos que o filme mandaria.
// Só cabe uma linha por menu: a que o filme já tem e não mostra. Numa que não existe, o roteiro toca o filme inteiro e cai no menu de trapaças.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "achievements.hpp"
#include "options.hpp"
#include "translation.hpp"
#include "window.hpp"

namespace {

using jlh::app::Options;
using namespace jlh::app;

struct Pad { int32_t first[3], held, pressed, repeat, rest[8]; };
static_assert(sizeof(Pad) == 0x38);
struct Movie;
struct Level { int32_t pad[3]; Movie* movie; };
struct Node { Level* level; };

template <class T> T& at(uint32_t address) { return *reinterpret_cast<T*>(address); }

struct Menu {
    const char *screen, *count, *usual, *more, *line;  // o clipe, a variável com o número de linhas, o valor do jogo e o do port, a da linha atual
    int first;                                         // o número da primeira linha nova
    float top;                                         // da primeira linha de todas
    int before;                                        // quantas o jogo tem
    const char* label;
    Options::Page page;
    bool centered;
};
constexpr float kStep = 24.35f;
const Menu kMenus[] = {
    {"/Options", "", "", "", "", 0, 118, 0, "", Options::sections, false},
    {"/pause_menu", "mainItems", "7", "8", "pmVar", 8, 122, 7, "Quit to Windows", Options::quit, true},
    {"/FrontEnd", "nItems", "6", "7", "feVar", 6, 214, 6, "Quit to Windows", Options::quit, true}};
constexpr float kFrontOptions = 205;  // as opções da tela inicial ficam mais abaixo que as da pausa

std::optional<Options> g_page;
const Menu* g_menu;        // o que está na tela
const Menu* g_from;        // o da página aberta
std::string g_heading;
bool g_gone;  // escolheu-se uma fase: a página só espera o jogo sair do menu

}  // namespace

extern "C" {

void port_flash_step();
void port_flash_draw();
const char* flash_get_variable(Movie* movie, const char* name);                              // lê uma variável
void flash_set_variable(Movie* movie, const char* name, const char* value, int32_t update);  // muda
Movie* flash_find_movie(Movie* movie, const char* path);
int32_t port_free_play();  // free_play.c
int32_t port_level_count();
const char* port_level_name(int32_t index);
const char* port_level_title(const char* level);
void port_pick_level(int32_t index);
void flash_set_property(Movie* movie, uint32_t property, const char* value);
void flash_command_set(Movie* movie, const char* name, char* text, int32_t value);        // muda uma opção
void flash_command_game(Movie* movie, const char* name, int32_t unused, const char* text);  // aqui, a amostra da vibração
void FUN_001115d8(uint8_t* cheats, uint32_t which);  // liga uma trapaça; achievement_hooks.cpp
void FUN_00110c68(uint8_t* cheats, int32_t on);      // e as que se desligam
void FUN_00110c88(uint8_t* cheats, int32_t on);
void FUN_00110d30(uint8_t* cheats, int32_t on);
void FUN_00110d68(uint8_t* cheats, int32_t on);
void FUN_00110d88(uint8_t* cheats, int32_t on);
void FUN_00332088(Movie* movie, const char* label, int32_t stop);  // vai para o quadro com esse nome
void FUN_00332348(Movie* movie, int32_t frame, int32_t stop);      // ou com esse número
void string_manager_create();
void text_batch_begin(void* font, int32_t layer, uint32_t color, int32_t alpha);
void text_draw_ascii(int32_t x, int32_t y, const char* text, int32_t length);  // da esquerda
void text_draw_centered(int32_t x, int32_t y, const char* text, int32_t length);  // no meio
void text_draw_right(int32_t x, int32_t y, const char* text, int32_t length);  // da direita
void text_batch_end();

static Movie* front() {
    Node** const list = at<Node**>(0x003FA164);
    return list && *list && (*list)->level ? (*list)->level->movie : nullptr;
}

static std::string variable(Movie* movie, const char* name) {
    const char* const value = flash_get_variable(movie, name);
    return value ? value : "";
}

// A tela inicial apaga uma tela antes de acender a outra.
static bool changing(Movie* movie) { return variable(movie, "trans") == "1"; }

static Movie* piece(Movie* movie, const std::string& name) { return flash_find_movie(movie, (std::string(g_menu->screen) + "/" + name).c_str()); }

struct Piece { int32_t kind; char pad[0x2C]; Movie* movie; };
struct Placed { Piece* piece; char pad[0x1C]; Placed* next; };

// Na lista de peças da tela, tudo o que vem depois do cursor é linha: textos, barras e setas.
static Placed* cursorPiece(Movie* movie) {
    Movie* const screen = flash_find_movie(movie, g_menu->screen);
    Movie* const cursor = piece(movie, "Selector");
    Placed* at = screen ? *reinterpret_cast<Placed**>(screen) : nullptr;
    while (at && !(at->piece && at->piece->kind == 3 && at->piece->movie == cursor)) at = at->next;
    return at;
}

static void moveCursor(Movie* movie, int line) {
    if (Movie* const cursor = piece(movie, "Selector")) flash_set_property(cursor, 1, std::to_string(line * 26).c_str());
}

// As linhas que cabem, a primeira que aparece e quantas ficam livres em cima (para o aviso de sair).
struct Place { int fit, from, above; };
static Place place(int count) {
    const bool pause = at<uint32_t>(0x003FA164) == at<uint32_t>(0x003FA158);  // o filme da pausa, e não o da tela inicial
    const int fit = (pause ? 9 : 7) - (g_page->achievement() < 0 ? 0 : 3);  // embaixo fica o que a conquista pede
    return {fit, std::clamp(g_page->line() - fit / 2, 0, std::max(0, count - fit)), g_menu->page == Options::quit ? 2 : 0};
}

// As fases, para quem já terminou a história, e o lugar de cada uma na tabela do jogo.
static std::vector<int32_t> g_places;
static std::vector<Options::Row> places(int& here) {
    std::vector<Options::Row> out;
    g_places.clear();
    if (at<uint32_t>(0x003FA164) != at<uint32_t>(0x003FA158) || !port_free_play()) return out;
    for (int32_t i = 0; i < port_level_count(); ++i) {
        const char* const name = port_level_name(i);
        if (!name) continue;
        if (!std::strcmp(name, &at<char>(0x00575A21))) here = static_cast<int>(out.size());
        const char* const number = name + std::strcspn(name, "0123456789");
        out.push_back({port_level_title(name), "Ep " + std::to_string(std::atoi(number))}), g_places.push_back(i);
    }
    return out;
}

// Um texto da interface, no idioma do jogo.
static std::string words(const char* key) {
    struct Entry { int16_t delta, index; const uint16_t* (*find)(void*, const char*, const char*); };
    if (!at<char*>(0x003F81D0)) string_manager_create();
    char* const all = at<char*>(0x003F81D0);
    const Entry& entry = (*reinterpret_cast<const Entry**>(all))[3];
    std::string out;
    for (const uint16_t* text = entry.find(all + entry.delta, key, "~~U:uistrings"); text && *text; ++text) out.push_back(static_cast<char>(*text));
    return out;
}

// Os códigos do jogo (setas com L1 preso, na pausa) não valem aqui: trapaça, só pela página, que avisa das conquistas.
extern "C" void FUN_001113a8(uint8_t*) {}
// Nem o menu de trapaças de quem fez o jogo: os comandos dele não fazem nada, e a marca que o mostraria nunca liga.
extern "C" void FUN_00337e00(Movie*, const char*, const char*, int32_t) {}
extern "C" int32_t FUN_0019a390() { return 0; }

// As trapaças ligadas.
static void seeCheats() { g_page->cheating = at<uint8_t>(0x004C0120), g_page->cheated = achievementsBlocked(), g_page->cheatsKept = cheatsKept; }

static void tellCheat() {
    if (const int which = std::exchange(g_page->cheat, -1); which >= 0) {
        uint8_t* const cheats = &at<uint8_t>(0x004C0120);
        if (g_page->cheatOn) FUN_001115d8(cheats, static_cast<uint32_t>(which));
        else (which == 9 ? FUN_00110c88 : which == 10 ? FUN_00110d30 : which == 8 ? FUN_00110c68 : which == 0 ? FUN_00110d68 : FUN_00110d88)(cheats, 0);
    }
    seeCheats();
}

static void openPage() {
    g_page.emplace(openOptions(g_menu->page));
    g_from = g_menu, g_gone = false;
    if (g_menu->page != Options::sections) return;
    static const char* const kKeys[] = {"gs160", "gs161", "gs162", "gs163", "gs164", "gs165", "gs166"};
    static_assert(std::size(kKeys) == Options::kNames);
    for (int i = 0; i < Options::kNames; ++i)
        if (const std::string text = words(kKeys[i]); !text.empty()) g_page->names[i] = text;
    const auto percent = [](uint32_t where) { return static_cast<int>(at<float>(where) * 100.0f + 0.5f); };  // como FUN_00335898
    g_page->game = {percent(0x003F72C8), percent(0x003F7F80), percent(0x003F7F7C), percent(0x003F860C), at<int32_t>(0x003FA9A4) != 0, at<int32_t>(0x003F7DF8) != 0};
    g_page->places = places(g_page->here);
    g_page->canCheat = at<uint32_t>(0x003FA164) == at<uint32_t>(0x003FA158);
    seeCheats();
}

// O que mudou vale na hora. Só o que mudou: os números inteiros não guardam o valor exato do jogo.
static void tellGame(Movie* movie, const Options::Game& before) {
    const Options::Game& now = g_page->game;
    const auto set = [&](const char* name, int value, int old) { if (value != old) flash_command_set(movie, name, nullptr, value); };
    set("BRIGHTNESS", now.brightness, before.brightness);
    set("MUSIC_VOLUME", now.music, before.music);
    set("SFX_VOLUME", now.effects, before.effects);
    set("EXP_SPLIT", now.split, before.split);
    set("DAMAGE_DISPLAY", now.damage, before.damage);
    set("PAD_VIBRATION", now.vibration, before.vibration);
    if (now.vibration && !before.vibration) flash_command_game(movie, "VIBRATE_CONTROLLER", 0, nullptr);
}

// Os sons dos menus, que são um clipe do filme.
static void sounds(Movie* movie, uint32_t menu, const Options& before) {
    Movie* const clip = flash_find_movie(movie, "/Sounds");
    if (!clip) return;
    const bool pause = at<uint32_t>(0x003FA164) == at<uint32_t>(0x003FA158);
    const auto value = [](const Options& page) { return page.rows()[page.line()].value; };
    if (g_page->page() != before.page() || g_page->waiting() != before.waiting() || g_page->picking != before.picking || g_page->closed) {
        if (menu & kMenuCross || g_page->page() != before.page()) FUN_00332088(clip, "button", 1);
    } else if (g_page->line() != before.line()) {
        const bool up = menu & (kMenuUp | kMenuLeft);
        FUN_00332088(clip, pause ? up ? "scroll_up" : "scroll_down" : up ? "scrollUp" : "scrollDown", 1);
    } else if (value(*g_page) != value(before)) {
        FUN_00332348(clip, 1, 1);
    }
}

// Qual dos menus está na tela. Uma página de um que saiu fecha.
static void follow(Movie* movie) {
    g_menu = nullptr;
    const std::string screen = variable(movie, "curScreen");
    for (const Menu& menu : kMenus)
        if (screen == menu.screen) g_menu = &menu;
    if (g_page && g_menu != g_from) {  // o jogo trocou de tela
        keepOptions(*g_page);
        g_page.reset();
    }
    if (!g_menu || g_page) return;
    // Com as trapaças ou a depuração ligadas a linha já é do jogo; com o aviso de controle solto o menu some.
    const bool options = g_menu->page == Options::sections;
    if ((!options && variable(movie, "bCheat") == "1") || variable(movie, "debug") == "1" || variable(movie, "noCont") == "1") g_menu = nullptr;
    else if (options) openPage();
}

static int extraLine(Movie* movie) { return std::atoi(variable(movie, g_menu->line).c_str()) - g_menu->first; }

// Um menu está aberto? O Esc quer dizer "voltar" nele, e "pausar" fora.
bool port_menu_open() { return at<int32_t>(0x003F786C) != 0 || g_menu || g_page; }

// De quem é o menu aberto: só o controle de quem pausou mexe nele.
int port_menu_player() { return at<int32_t>(0x003FA174) == 1 ? 1 : 0; }

// A quem fala um aviso que manda apertar START ou SELECT: a quem ficou sem controle; ao jogador 2, na tela em que ele entra; na dos atributos, a quem já
// fechou a metade dele; ou a quem abriu o menu.
int port_word_player() {
    const auto padOf = [](int player) { return at<int8_t>(0x003FB1C8 + player) == 1 ? 1 : 0; };
    if (at<int8_t>(0x003F798C)) return padOf(at<int32_t>(0x003FA230) == 1);
    Movie* const movie = front();
    if (!movie) return port_menu_player();
    const std::string screen = variable(movie, "curScreen");
    if (screen == "/ContSelect" || screen == "/cont_select") return 1;
    if (at<int32_t>(0x003FABF0) == 2)
        for (int half = 0; half < 2; ++half)
            if (variable(movie, half ? "p2done" : "p1done") == "1") return padOf(half);
    return port_menu_player();
}

void task_flashPlayerRun() {
    Movie* const movie = front();
    if (!movie) {
        g_menu = nullptr;
        if (g_page) keepOptions(*g_page);
        g_page.reset();
        return port_flash_step();
    }
    Pad* const pads = at<Pad[2]>(0x005ECA50);
    const Pad before[2] = {pads[0], pads[1]};
    const Pad& mine = before[port_menu_player()];
    const auto mute = [&](uint32_t buttons) {
        for (int i = 0; i < 2; ++i) pads[i].held &= ~buttons, pads[i].pressed &= ~buttons, pads[i].repeat &= ~buttons;
    };
    const auto heading = [&](const std::string& text) {
        if (variable(movie, "Heading") != text) flash_set_variable(movie, "Heading", text.c_str(), 1);
    };
    follow(movie);
    if (g_page) {
        constexpr uint32_t kSides = kMenuUp | kMenuRight | kMenuDown | kMenuLeft;  // só eles se repetem com o botão seguro
        const bool options = g_menu->page == Options::sections;
        uint32_t pass = options && g_page->page() == Options::sections && !g_page->picking ? kMenuStart : 0;  // o que o filme ainda ouve
        if (!g_gone && !changing(movie)) {
            const Options was = *g_page;
            const uint32_t menu = (mine.repeat & kSides) | (mine.pressed & ~kSides);
            updateOptions(*g_page, menu, static_cast<uint32_t>(mine.held));
            if (options) tellGame(movie, was.game), tellCheat();
            if (menu) sounds(movie, menu, was);
        }
        if (options && g_page->closed) {
            g_page->closed = false;
            if (g_page->place >= 0 && !g_gone) keepOptions(*g_page), port_pick_level(g_places[g_page->place]), g_gone = true;
            else pass |= kMenuTriangle;  // quem sai da tela é o filme, que então guarda as opções do jogo; se ainda não pode, a página fica
        }
        mute(~pass);
        if (g_page->closed) {
            moveCursor(movie, g_menu->before);
            heading(g_heading);
            keepOptions(*g_page);
            g_page.reset();
        } else {
            heading(g_page->title());
            const Place at = place(static_cast<int>(g_page->rows().size()));
            moveCursor(movie, at.above + g_page->line() - at.from);
        }
    } else if (g_menu) {
        if (variable(movie, g_menu->count) == g_menu->usual) flash_set_variable(movie, g_menu->count, g_menu->more, 0);
        if (extraLine(movie) == 0) {
            mute(kMenuCross | kMenuLeft | kMenuRight);
            if (mine.pressed & kMenuCross && variable(movie, "scrollingMenu") == "0") {
                openPage();
                g_heading = variable(movie, "Heading");
                heading(g_page->title());
            }
        }
    }
    port_flash_step();
    for (int i = 0; i < 2; ++i) pads[i].held = before[i].held, pads[i].pressed = before[i].pressed, pads[i].repeat = before[i].repeat;
    if (Movie* const now = front()) follow(now);  // o filme pode ter acabado de trocar de tela: a primeira imagem já é a certa
}

static void write(float x, float y, const std::string& text, bool bright, int side, bool dim = false) {
    const uint32_t kPlain = dim ? 0x7F463D2B : 0x7F5B513C;
    constexpr uint32_t kBright = 0x7F007F7F;
    text_batch_begin(at<void*>(0x003F7584), 5, bright ? kBright : kPlain, 0x7F);
    (side < 0 ? text_draw_ascii : side ? text_draw_right : text_draw_centered)(static_cast<int32_t>(x), static_cast<int32_t>(y + 0.5f), text.c_str(), static_cast<int32_t>(text.size()));
    text_batch_end();
}

static void lines() {
    Movie* const movie = front();
    if (!movie || !g_menu) return;
    const bool pause = at<uint32_t>(0x003FA164) == at<uint32_t>(0x003FA158);  // o filme da pausa, e não o da tela inicial
    if (!cursorPiece(movie) || changing(movie)) return;  // a janela ainda não apareceu, ou já se vai
    float top = g_menu->top;
    if (!std::strcmp(g_menu->screen, "/Options") && !pause) top = kFrontOptions;
    if (!g_page) {
        return write(g_menu->centered ? 320 : 196, top + kStep * static_cast<float>(g_menu->before), ours(g_menu->label), extraLine(movie) == 0, g_menu->centered ? 0 : -1);
    }
    const auto rows = g_page->rows();
    const int count = static_cast<int>(rows.size());
    const auto [fit, from, above] = place(count);
    if (above) write(320, top, ours("Unsaved progress will be lost."), false, 0), write(320, top + kStep, ours("Quit to Windows?"), false, 0);
    if (!pause && g_menu->page == Options::sections) write(320, top - kStep, g_page->title(), false, 0);  // o filme da tela inicial não o mostra nas opções
    top += kStep * static_cast<float>(above);
    const bool sided = std::any_of(rows.begin(), rows.end(), [](const Options::Row& row) { return !row.value.empty(); });  // senão, todas no meio
    for (int i = from; i < std::min(count, from + fit); ++i) {
        const float y = top + kStep * static_cast<float>(i - from);
        const bool here = i == g_page->line();
        if (!sided) write(320, y, rows[i].label, here, 0);
        else write(196, y, rows[i].label, here, -1, rows[i].dim);
        if (!rows[i].value.empty()) write(446, y, rows[i].arrows ? "< " + rows[i].value + " >" : rows[i].value, here, 1, rows[i].dim);
    }
    if (g_page->achievement() >= 0) drawAchievement(g_page->achievement(), 176, static_cast<int>(top + kStep * static_cast<float>(fit)) + 6);
    if (!g_page->note().empty()) write(320, top + kStep * static_cast<float>(fit), g_page->note(), true, 0);
}

void task_flashPlayerDraw() {
    if (const int notice = nextNotice(); notice >= 0) drawNotice(notice);
    lines();  // antes: a lista de desenho é de trás para a frente
    Placed* const cursor = g_page && g_menu && front() ? cursorPiece(front()) : nullptr;
    if (!cursor) return port_flash_draw();
    Placed* const rows = std::exchange(cursor->next, nullptr);  // a página no lugar das linhas do jogo, só enquanto desenha
    port_flash_draw();
    cursor->next = rows;
}

}
