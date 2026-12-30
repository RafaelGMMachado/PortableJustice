// O programa do port. Por enquanto parte da memória de um savestate dentro de uma fase e roda os quadros no C nativo.
//
//   game_app.exe ESTADO --frames N [--picture PREFIXO] [--every K] [--pad ROTEIRO]    sem janela
//   game_app.exe ESTADO --play CONTROLES.cfg                                             com janela, teclado e controle
//
// ESTADO é montado por tools/game_image/frames.py. PROVISÓRIO: a partida pelo savestate, até a carga de fase nativa funcionar.
#include <atomic>
#include <cfenv>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include <windows.h>
#include <mmsystem.h>
#include <xmmintrin.h>

#include "../graphics/d3d11_backend.hpp"
#include "../graphics/queued_backend.hpp"
#include "achievements.hpp"
#include "console.hpp"
#include "launch.hpp"
#include "loading.hpp"
#include "disc.hpp"
#include "sound.hpp"
#include "translation.hpp"
#include "video.hpp"
#include "window.hpp"
#include "xbox_data.hpp"

extern "C" const uint32_t g_natives[][2];
extern "C" int32_t port_tasks_ready;  // em FUN_001171a8.c

namespace jlh::app {

void installMissing();
void loadGame();
void openSaves(const std::filesystem::path& folder);
[[noreturn]] void stop(int code, const char* format, ...);  // como fail(), com outro código de saída

namespace {

volatile int g_frame = 0;

void jump(uint32_t from, uint32_t to) { at<uint8_t>(from) = 0xE9, at<uint32_t>(from + 1) = to - (from + 5); }

// Os scripts já carregados na memória do estado guardam, no lugar de cada instrução, o endereço dela dentro do interpretador do console. No
// endereço antigo fica um salto para a mesma instrução do interpretador nativo. Só serve para partir de um estado: a carga usa a tabela nativa.
void adoptScripts() {
    constexpr int kInstructions = 137;
    alignas(16) static uint8_t script[0x88];
    for (const auto [flags, table] : {std::pair{0x4002, 0x003A9FA0}, {0x4000, 0x003AA1C8}}) {
        *reinterpret_cast<int32_t*>(script + 0x28) = flags;
        const uint32_t* native = nullptr;
        call(0x00323C80, script, &native, 0, 0);
        for (int i = 0; i < kInstructions; ++i)
            if (const uint32_t old = at<uint32_t>(table + 4 * i); old >= 0x00323C80 && old < 0x00325CE8) jump(old, native[i]);
    }
}

void setFloat(bool console) {
    std::fesetround(console ? FE_TOWARDZERO : FE_TONEAREST);
    _mm_setcsr(console ? (_mm_getcsr() & ~0x6000u) | 0x6000 | 0x8040 : _mm_getcsr() & ~0xE040u);
}

struct Options {
    std::string picture, profile, dump;
    std::vector<float> between;
    int frames = 60, every = 1;
    bool play = false, drawing = false;
} g_options;
gs::Fixed g_fixed = gs::Fixed::ready;  // --fixed never|always: ver d3d11_backend.hpp, para testes
std::atomic<uint64_t> g_fixedDraws;
std::map<int, std::string> g_levels;  // --levels "QUADRO:fase ...": pede a troca de fase nesses quadros, para testes

void dumpMemory() {  // a memória do jogo e a da VU1 no fim, para diagnóstico
    if (g_options.dump.empty()) return;
    FILE* const out = std::fopen(g_options.dump.c_str(), "wb");
    std::fwrite(reinterpret_cast<const void*>(kRam), 1, kRamEnd - kRam, out);
    std::fwrite(reinterpret_cast<const void*>(kVu1Data), 1, 0x4000, out);
    std::fclose(out);
}

void report(const char* what, const CONTEXT& c, unsigned long access) {
    const auto* stack = reinterpret_cast<const uint32_t*>(c.Esp);
    std::fprintf(stderr, "%s %lx access %lx frame %d stack", what, c.Eip, access, g_frame);
    std::fprintf(stderr, " [eax %lx ebx %lx ecx %lx edx %lx esi %lx edi %lx]", c.Eax, c.Ebx, c.Ecx, c.Edx, c.Esi, c.Edi);
    for (int i = 0, n = 0; i < 900 && n < 16; ++i)
        if (stack[i] > 0x02101000 && stack[i] < 0x03000000) std::fprintf(stderr, " %x", stack[i]), ++n;
    // A cadeia exata, enquanto só houver C do jogo: ele é compilado com o ponteiro de quadro.
    std::fputs("\nstuck calls", stderr);
    const uint32_t bottom = c.Esp;
    for (uint32_t frame = c.Ebp, n = 0; n < 24 && frame >= bottom && frame < bottom + 0x100000 && !(frame & 3); ++n) {
        std::fprintf(stderr, " %x", at<uint32_t>(frame + 4));
        const uint32_t next = at<uint32_t>(frame);
        if (next <= frame) break;
        frame = next;
    }
    std::fputc('\n', stderr);
    reportMissing();
    dumpMemory();
    std::fflush(nullptr);
    tell("The game stopped because of an error. The details are in game.log, next to the program.");
    TerminateProcess(GetCurrentProcess(), 5);
}

uint32_t g_watched = 0;  // --watch: diz quem escreve neste endereço, com um ponto de parada do processador

void watchWrites() {
    CONTEXT c{};
    c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    c.Dr0 = g_watched, c.Dr7 = 0x000D0001;  // escrita de 4 bytes
    SetThreadContext(GetCurrentThread(), &c);
}

LONG WINAPI crash(EXCEPTION_POINTERS* info) {
    if (g_watched && info->ExceptionRecord->ExceptionCode == EXCEPTION_SINGLE_STEP) {
        const CONTEXT& c = *info->ContextRecord;
        const auto* stack = reinterpret_cast<const uint32_t*>(c.Esp);
        std::fprintf(stderr, "write %lx value %x frame %d stack", c.Eip, at<uint32_t>(g_watched), g_frame);
        for (int i = 0, n = 0; i < 400 && n < 6; ++i)
            if (stack[i] > 0x02101000 && stack[i] < 0x03000000) std::fprintf(stderr, " %x", stack[i]), ++n;
        std::fputc('\n', stderr);
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    report("crash", *info->ContextRecord, static_cast<unsigned long>(info->ExceptionRecord->ExceptionInformation[1]));
    return 0;
}

// Um quadro que não termina: diz em que função está presa, como numa queda. São 20 segundos de processador: à espera do disco, ou da vez num
// PC ocupado, o jogo não está preso, e só depois de 2 minutos se desiste dele.
void watch(HANDLE game) {
    const auto used = [&] {
        FILETIME made, ended, kernel, user;
        if (!GetThreadTimes(game, &made, &ended, &kernel, &user)) return 0.0;
        const auto seconds = [](FILETIME t) { return static_cast<double>(static_cast<uint64_t>(t.dwHighDateTime) << 32 | t.dwLowDateTime) / 1e7; };
        return seconds(kernel) + seconds(user);
    };
    double before = 0;
    for (int last = -1, still = 0;; Sleep(1000)) {
        if (g_frame != last) still = 0, before = used(), last = g_frame;
        else ++still;
        if ((used() - before < 20 && still < 120) || IsDebuggerPresent()) continue;
        SuspendThread(game);
        CONTEXT context = {};
        context.ContextFlags = CONTEXT_FULL;
        GetThreadContext(game, &context);
        report("stuck", context, 0);
    }
}

// Onde o tempo vai: a cada milissegundo anota a função em que o jogo está (fora do programa, a que chamou o Windows).
std::map<uint32_t, uint32_t> g_samples;
std::atomic<bool> g_sampling = false;
void sample(HANDLE game) {
    timeBeginPeriod(1);
    while (g_sampling) {
        Sleep(1);
        SuspendThread(game);
        CONTEXT context = {};
        context.ContextFlags = CONTEXT_CONTROL;
        GetThreadContext(game, &context);
        uint32_t place = context.Eip;
        const uint32_t* const stack = reinterpret_cast<const uint32_t*>(context.Esp);
        const auto ours = [](uint32_t value) { return value > 0x02101000 && value < 0x03000000; };
        MEMORY_BASIC_INFORMATION area;
        VirtualQuery(stack, &area, sizeof area);  // até o fim da pilha: o driver usa bastante dela
        const uint32_t* const end = reinterpret_cast<const uint32_t*>(static_cast<const char*>(area.BaseAddress) + area.RegionSize);
        for (const uint32_t* at = stack; at < end && !ours(place); ++at) place = *at;
        ResumeThread(game);
        ++g_samples[place];
    }
}

// ESTADO: "JLHS", versão, RAM, scratchpad, microprograma e dados da VU1, VF, VI, ACC, VIF1 e o estado do GS (GS.bin do savestate).
class Reader {
public:
    explicit Reader(const char* path) : file_(std::fopen(path, "rb")) {
        if (!file_) fail("cannot open %s", path);
    }
    ~Reader() { std::fclose(file_); }
    void read(void* to, size_t size) {
        if (std::fread(to, 1, size, file_) != size) fail("the state is incomplete");
    }

private:
    FILE* file_;
};

void reserve(uint32_t address, uint32_t size) {
    if (!VirtualAlloc(reinterpret_cast<void*>(address), size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)) fail("address %08x is taken", address);
}

void openVideo() {
    if (!g_video.scale) g_video.scale = g_options.play ? gs::scaleForHeight(GetSystemMetrics(SM_CYSCREEN)) : 1;
    g_video.backend = gs::queued(gs::createD3D11Backend(true, g_video.scale, g_fixed, &g_fixedDraws));
    port_hud_both = g_video.scale > 1 || g_options.play;
    g_video.backend->setSharpness(g_video.sharpness);
    g_video.backend->drawsMeshes();  // compila o shader agora, e não no meio de uma fase
    g_video.core = std::make_unique<gs::Gs>(g_video.memory, *g_video.backend, g_video.report);
    if (g_video.fine < 0) g_video.fine = port_hud_both;
    g_video.core->setFullColor(g_video.fine != 0);
    port_waves_limit = g_video.fine ? 2 : 0;
}
// Pacotes de texturas e a gravação das do jogo (port/textures/README.md). Sem nenhum dos dois o desenho nem sabe que existem. A gravação espera um pouco:
// as listas de desenho guardadas num estado têm as imagens da HUD de outro jeito.
constexpr int kExtractFrom = 4;
std::filesystem::path g_extract;
void openPacks(const std::filesystem::path& folder, const std::string& chosen, const std::filesystem::path& extract, size_t limit) {
    auto packs = std::make_unique<textures::Packs>(*g_video.backend, limit ? limit : gs::memoryForPictures());
    if (!folder.empty()) packs->open(folder, chosen);
    g_extract = extract;
    if (packs->found().empty() && extract.empty()) return;
    port_pictures = port_hud_both = 1;  // as imagens da HUD só se juntam com as linhas dos dois campos no mesmo quadro
    g_video.packs = std::move(packs);
    g_video.core->setPictures(g_video.packs.get());
}
void startVideo() {
    g_video.gs = std::make_unique<GsThread>(*g_video.core);
    g_video.vif = std::make_unique<Vif1>(*g_video.gs);
}

void loadState(const char* path, const std::function<void()>& opened) {
    Reader in(path);
    uint32_t head[2];
    in.read(head, sizeof head);
    if (head[0] != 0x53484C4A || head[1] != 1) fail("%s is not a state of the port", path);
    in.read(reinterpret_cast<void*>(kRam), kRamEnd - kRam);
    in.read(reinterpret_cast<void*>(kScratch), 0x4000);
    std::vector<uint8_t> micro(vu1::kMicroInstructions * 8);
    in.read(micro.data(), micro.size());
    in.read(reinterpret_cast<void*>(kVu1Data), vu1::kDataBytes);
    vu1::Registers registers;
    in.read(registers.vf, sizeof registers.vf), in.read(registers.vi, sizeof registers.vi), in.read(registers.acc, sizeof registers.acc);
    Vif1::State vif;
    in.read(&vif, sizeof vif);
    std::vector<uint8_t> gs(4194813);
    in.read(gs.data(), gs.size());

    openVideo();
    opened();
    std::memcpy(g_video.memory.data(), gs.data() + 425, gs::kVramSize);
    gs::Registers state;
    const auto load = [&](size_t offset) { uint64_t v; std::memcpy(&v, gs.data() + offset, 8); return v; };
    // PROVISÓRIO: só os registradores que o jogo não reescreve a cada quadro importam.
    state.prim = load(4) & 0x7FF, state.texa = load(36), state.fogcol = load(44), state.dimx = load(52), state.dthe = load(60);
    for (unsigned i = 0; i < 2; ++i) {
        gs::ContextRegisters& c = state.context[i];
        uint64_t* const fields[] = {&c.xyoffset, &c.tex0, &c.tex1, &c.clamp, &c.miptbp1, &c.miptbp2, &c.scissor, &c.alpha, &c.test, &c.fba, &c.frame, &c.zbuf};
        for (unsigned f = 0; f < 12; ++f) *fields[f] = load(124 + 96 * i + 8 * f);
    }
    g_video.core->restore(state, gs::Vertex{});
    startVideo();
    g_video.vif->restore(vif, micro.data(), registers);
}

LARGE_INTEGER g_start;
std::thread g_sampler;
void (*g_endOfFrame)(int32_t, int32_t);

// O jogo não volta para cá: o programa acaba no meio do laço dele.
[[noreturn]] void finish() {
    closeAchievements();
    stopPads();
    keepWindow();
    g_video.gs->wait();
    if (g_video.packs) g_video.packs->finish();
    LARGE_INTEGER rate, now;
    QueryPerformanceFrequency(&rate), QueryPerformanceCounter(&now);
    dumpMemory();
    closeSound();
    if (g_sampling) {
        g_sampling = false, g_sampler.join();
        FILE* const out = std::fopen(g_options.profile.c_str(), "w");
        for (const auto& [place, count] : g_samples) std::fprintf(out, "%x %u\n", place, count);
        std::fclose(out);
    }
    const auto& stats = g_video.vif->stats;
    std::printf("%d frames in %.2f s; %d steps; %llu VU1 programs, %llu packets, %llu meshes\n", g_frame, double(now.QuadPart - g_start.QuadPart) / double(rate.QuadPart),
                g_video.stepsTaken, stats.programs, stats.packets, stats.meshes);
    if (VuProgram::compared) std::printf("VU: %llu programs equal to the interpreter's\n", VuProgram::compared);
    if (VuProgram::interpreted) std::printf("VU: %llu programs in the interpreter\n", VuProgram::interpreted);
    const gs::Report& report = g_video.report;
    std::printf("GS: %llu batches, %llu uploads, %llu textures read, %llu local copies, %llu trips back to memory, %llu targets used as textures\n", report.batches, report.transfers,
                report.texturesDecoded, report.localCopies, report.writebacks, report.targetTextures);
    FILETIME created, ended, kernel, user;
    if (GetThreadTimes(g_video.gs->handle(), &created, &ended, &kernel, &user))
        std::printf("drawing: %.3f s of processor\n", (kernel.dwLowDateTime + user.dwLowDateTime + 4294967296.0 * (kernel.dwHighDateTime + user.dwHighDateTime)) / 1e7);
    std::printf("pixels: %llu draws with the shader of their own state\n", g_fixedDraws.load());
    if (const Between::Stats& between = g_video.gs->betweenStats(); between.pieces)
        std::printf("between steps: %llu pieces, %.1f%% paired, %llu camera cuts\n", between.pieces, 100.0 * between.paired / between.pieces, between.cuts);
    if (const GsThread::Shown& shown = g_video.gs->shownStats(); shown.images)
        std::printf("screen: %llu pictures in %.1f s, %llu missed; shown on average %.1f ms after the step of the game\n", shown.images, shown.seconds, shown.missed, 1000 * shown.age / static_cast<double>(shown.images));
    if (g_video.packs) {
        const auto& s = g_video.packs->stats();
        std::printf("textures: %llu images opened, %llu ignored, %llu let go, %.1f MB at most; %llu written\n", s.loaded.load(), s.bad.load(), s.closed.load(),
                    static_cast<double>(s.most.load()) / 1048576, s.written.load());
    }
    for (const auto& [what, count] : g_video.report.unsupported) std::printf("GS: %s: %llu\n", what.c_str(), count);
    reportMissing();
    std::fflush(nullptr);
    TerminateProcess(GetCurrentProcess(), 0);
    std::abort();
}

// Cada troca de tela do jogo (FUN_00147e60) é um quadro do programa: mostra, guarda a imagem e lê o controle do próximo.
void endOfFrame(int32_t a, int32_t b) {
    const auto narrow = [lens = g_video.lens, across = port_across, sides = port_select_open && port_camera_used](gs::Gs& gs) { gs.narrowHud(across, sides), gs.lightScene(lens); };
    g_video.gs->run(narrow, true);
    g_endOfFrame(a, b);
    const HostFloat host;
    achievementsFrame();
    rulesFrame();
    if (g_options.play) presentFrame();
    else {
        soundFrame();
        if (g_video.gs->smooth()) g_video.gs->endFrame(g_video.shownRegion(), 1, 0);
    }
    if (!g_options.picture.empty() && g_frame % g_options.every == 0) {
        savePicture(g_options.picture + std::to_string(g_frame) + ".ppm");
        saveTarget(g_options.picture + std::to_string(g_frame) + "_alvo.ppm");
        if (g_video.scale > 1) saveLarge(g_options.picture + std::to_string(g_frame) + "_grande.ppm");
        saveScreen(g_options.picture + std::to_string(g_frame) + "_janela.ppm");
    }
    if (g_video.gs->smooth()) g_video.gs->run(narrow, true);  // desenhar o quadro de novo começa como da primeira vez
    // Mais largo que 4:3 só enquanto a câmera do jogo roda, e sem vídeo (o do menu inicial é o fundo dele).
    const double aspect = g_video.wanted();
    const bool playing = port_camera_used && !g_video.movie && !loadingScreen();
    port_across = playing ? static_cast<float>(4.0 / 3 / aspect) : 1.0f;
    g_video.lens = {playing && g_video.lighting && g_video.fine > 0 && !port_select_open ? at<float>(0x003F8594) : 0, port_across};
    g_video.movie = false;
    ++g_frame;
    if (g_frame == kExtractFrom && !g_extract.empty()) g_video.gs->run([](gs::Gs&) { g_video.packs->extractTo(g_extract); });
    if (g_options.play ? !windowOpen() : g_frame >= g_options.frames || leaving()) finish();
    if (const auto level = g_levels.find(int(g_frame)); level != g_levels.end()) std::snprintf(reinterpret_cast<char*>(0x00575A18), 9, "%s", level->second.c_str());
    stepsFrame(static_cast<int>(g_frame));
    nextPad(g_frame);
}

int run(int argc, char** argv) {
    std::filesystem::path disc = "local-data/extracted-run1", extras, movies, controls, achievements, textures, extract;
    size_t texturesLimit = 0;
    const bool launched = wantsLaunch();
    bool savesChosen = false;
    Settings settings;
    settings.fullScreen = false;
    auto& [picture, profile, dump, between, frames, every, play, drawing] = g_options;
    if (launched) {
        const Launch found = launch();
        if (const std::string problem = launchProblem(); !problem.empty()) stop(problemCode(), "%s", problem.c_str());
        settings = found.settings, play = true, disc = found.disc, extras = found.extras, movies = found.movies, controls = found.controls;
        g_video.scale = settings.scale, g_video.widest = settings.widest, g_video.sharpness = settings.sharpness;
        chooseButtons(settings.buttons);
        savesChosen = true, openSaves(found.saves);
        achievementsOn = false, textures = found.textures, extract = found.extract;  // sem as conquistas (achievements.hpp)
    } else addLanguages("port/languages");
    for (int i = 2; !launched && i + 1 < argc; i += 2) {
        const std::string name = argv[i];
        if (name == "--frames") frames = std::atoi(argv[i + 1]);
        else if (name == "--every") every = std::atoi(argv[i + 1]);
        else if (name == "--picture") picture = argv[i + 1];
        else if (name == "--profile") profile = argv[i + 1];
        else if (name == "--profile-gs") profile = argv[i + 1], drawing = true;
        else if (name == "--watch") g_watched = std::strtoul(argv[i + 1], nullptr, 16);
        else if (name == "--check-vu") VuProgram::checking = std::atoi(argv[i + 1]) != 0;
        else if (name == "--disc") disc = argv[i + 1];
        else if (name == "--extras") extras = argv[i + 1];
        else if (name == "--movies") movies = argv[i + 1];
        else if (name == "--languages") addLanguages(argv[i + 1]);  // outra pasta de traduções, além de port/languages; antes de --language
        else if (name == "--language") {  // o nome, como em settings.txt, ou o lugar em g_languages
            const std::string wanted = argv[i + 1];
            const auto known = std::find_if(g_languages.begin(), g_languages.end(), [&](const Language& one) { return one.setting == valueNow("language", wanted); });
            settings.language = known != g_languages.end() ? static_cast<int>(known - g_languages.begin()) : std::isdigit(static_cast<unsigned char>(wanted[0])) ? std::atoi(wanted.c_str()) : -1;
            if (settings.language < 0 || settings.language >= static_cast<int>(g_languages.size())) fail("--language: unknown: %s", wanted.c_str());
        }
        else if (name == "--dump") dump = argv[i + 1];
        else if (name == "--saves") savesChosen = true, openSaves(argv[i + 1]);
        else if (name == "--textures") textures = argv[i + 1];
        else if (name == "--packs") settings.packs = argv[i + 1];
        else if (name == "--textures-limit") texturesLimit = static_cast<size_t>(std::atoi(argv[i + 1])) << 20;
        else if (name == "--extract") extract = argv[i + 1];
        else if (name == "--achievements") achievements = argv[i + 1];
        else if (name == "--rules") openRules(argv[i + 1]);
        else if (name == "--do") openSteps(argv[i + 1]);
        else if (name == "--pad") scriptPad(argv[i + 1]);
        else if (name == "--pad2") scriptPad(argv[i + 1], 1);
        else if (name == "--levels") {
            std::istringstream list(argv[i + 1]);
            for (std::string step; list >> step;) g_levels[std::atoi(step.c_str())] = step.substr(step.find(':') + 1);
        }
        else if (name == "--audio") recordSound(argv[i + 1]);
        else if (name == "--fixed") g_fixed = !std::strcmp(argv[i + 1], "never") ? gs::Fixed::never : !std::strcmp(argv[i + 1], "always") ? gs::Fixed::always : gs::Fixed::ready;
        else if (name == "--scale") g_video.scale = std::atoi(argv[i + 1]);
        else if (name == "--wide") {
            double across = 0, down = 1;
            if (std::sscanf(argv[i + 1], "%lf:%lf", &across, &down) < 1 || across <= 0 || down <= 0) fail("--wide expects a shape, such as 16:9");
            g_video.widest = across / down;
        } else if (name == "--sharp") g_video.sharpness = std::clamp(static_cast<float>(std::atof(argv[i + 1])), 0.0f, 1.0f);
        else if (name == "--rate") settings.rate = std::atoi(argv[i + 1]);
        else if (name == "--vsync") settings.vsync = std::atoi(argv[i + 1]) != 0;
        else if (name == "--trail") settings.trail = std::atoi(argv[i + 1]) != 0;
        else if (name == "--light") settings.lighting = std::atoi(argv[i + 1]) != 0;
        else if (name == "--heat") settings.heat = std::atoi(argv[i + 1]) != 0;
        else if (name == "--voice") settings.voice = std::clamp(std::atoi(argv[i + 1]), 0, 100);
        else if (name == "--controls") loadControls(argv[i + 1]);
        else if (name == "--pick") pickIn(argv[i + 1]);
        else if (name == "--options") keepOptionsIn(argv[i + 1]);
        else if (name == "--buttons" || name == "--buttons2") {  // o segundo: o aparelho do jogador 2, nas palavras dos avisos
            std::istringstream list(argv[i + 1]);  // "xbox", ou "0:keyboard 20:xbox" para trocar no meio
            for (std::string step; list >> step;) {
                const size_t colon = step.find(':');
                ButtonStyle style;
                if (!parseButtons(step.substr(colon + 1), style)) fail("%s expects auto, keyboard, xbox, playstation or ps2", name.c_str());
                chooseButtons(style, colon == std::string::npos ? 0 : std::atoi(step.c_str()), name == "--buttons2");
            }
        } else if (name == "--fine") g_video.fine = std::atoi(argv[i + 1]) != 0;
        else if (name == "--between") {  // "0.5", ou "0.3,1": cada quadro desenhado nestes pontos do caminho desde o anterior
            std::istringstream list(argv[i + 1]);
            for (std::string share; std::getline(list, share, ',');) between.push_back(std::strtof(share.c_str(), nullptr));
        } else if (name == "--steps") g_video.steps = std::clamp(std::atoi(argv[i + 1]), 0, 4);
        else if (name == "--window") saveWindow(argv[i + 1]);
        else if (name == "--play") play = true, controls = argv[i + 1];
        else if (name == "--full") settings.fullScreen = std::atoi(argv[i + 1]) != 0;
        else fail("unknown option: %s", argv[i]);
    }
    reserve(0x10000000, 0x10000), reserve(0x11000000, 0x10000), reserve(0x12000000, 0x10000), reserve(kScratch, 0x4000), reserve(kExtra, kBeyond);
    if (const std::string wrong = openDisc(disc); !wrong.empty()) stop(kNoGame, "%s", wrong.c_str());
    if (fromXbox() && VuProgram::checking) fail("--check-vu needs the programs of the PS2 disc");
    if (!extras.empty())
        if (const std::string wrong = openExtras(extras); !wrong.empty()) stop(kBadSettings, "%s", wrong.c_str());
    if (!movies.empty())
        if (const std::string wrong = openMovies(movies); !wrong.empty()) stop(kBadSettings, "%s", wrong.c_str());
    if (const std::string wrong = useLanguage(g_languages[settings.language]); !wrong.empty()) stop(kBadSettings, "%s", wrong.c_str());
    if (extras.empty()) nameExtras();
    if (play) {
        openWindow(controls, settings);
        settings.scale = launched ? settings.scale : g_video.scale, settings.widest = g_video.widest, settings.sharpness = g_video.sharpness;
    }
    settings.widest = g_video.widest, settings.sharpness = g_video.sharpness;
    const bool boot = launched || !std::strcmp(argv[1], "-");  // sem estado: o jogo desde o começo
    if (boot) openVideo(), openPacks(textures, settings.packs, extract, texturesLimit), startVideo(), loadGame();
    else loadState(argv[1], [&] { openPacks(textures, settings.packs, extract, texturesLimit); });
    useSettings(settings);
    installMissing();
    for (int i = 0; g_natives[i][0]; ++i) {
        const bool frame = g_natives[i][0] == 0x00147E60;
        if (frame) g_endOfFrame = reinterpret_cast<void (*)(int32_t, int32_t)>(g_natives[i][1]);
        jump(g_natives[i][0], frame ? reinterpret_cast<uint32_t>(endOfFrame) : g_natives[i][1]);
    }
    if (!boot) adoptScripts(), adoptSound(argv[1]);
    if (play) openSound();
    if (play && !savesChosen) openSaves(std::filesystem::path(argv[0]).parent_path() / "saves");
    if (!play && !between.empty()) g_video.gs->startSmooth({0, nullptr, between});
    if (!achievements.empty()) openAchievements(achievements);
    g_video.shown = word(0x003FAA7C);
    if (word(0x004D5B94 + 16 * (word(0x004D5BB4) & 1))) g_video.shownHeight = kBothFields;
    if (!boot && !picture.empty()) savePicture(picture + "_antes.ppm"), saveTarget(picture + "_antes_alvo.ppm");
    HANDLE game;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &game, 0, FALSE, DUPLICATE_SAME_ACCESS);
    std::thread(watch, game).detach();
    if (!profile.empty()) g_sampling = true, g_sampler = std::thread(sample, drawing ? g_video.gs->handle() : game);
    QueryPerformanceCounter(&g_start);
    if (g_watched) watchWrites();
    nextPad(0);
    setFloat(true);
    if (boot) call(0x00117E68, 0, 0);
    port_tasks_ready = 1;
    call(0x001171A8);
    // Daqui em diante, como o main do jogo.
    for (port_tasks_ready = 0;;) call(0x00175148, 5), call(0x001171A8);
}

}  // namespace

HostFloat::HostFloat() { setFloat(false); }
HostFloat::~HostFloat() { setFloat(true); }
void consoleFloat() { setFloat(true); }

static void stopWith(int code, const char* format, va_list arguments) {
    char message[2048];
    std::vsnprintf(message, sizeof message, format, arguments);
    std::fprintf(stderr, "frame %d: %s\n", int(g_frame), message);
    reportMissing();
    std::fflush(stderr);
    tell(message);
    TerminateProcess(GetCurrentProcess(), static_cast<UINT>(code));
    std::abort();
}

void fail(const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    stopWith(6, format, arguments);
    std::abort();
}

void stop(int code, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    stopWith(code, format, arguments);
    std::abort();
}

}  // namespace jlh::app

// Só na montagem com --guard: a função que chamou saiu com a pilha estragada.
extern "C" {
uintptr_t __stack_chk_guard = 0x5AFE57AC;
[[noreturn]] void __stack_chk_fail() {
    jlh::app::fail("damaged stack at %p", __builtin_return_address(0));
}
}

// O contador de ciclos do EE.
extern "C" unsigned port_cpu_count() {
    LARGE_INTEGER now, rate;
    QueryPerformanceCounter(&now), QueryPerformanceFrequency(&rate);
    return static_cast<unsigned>(static_cast<double>(now.QuadPart) * 294912000.0 / static_cast<double>(rate.QuadPart));
}

int main(int argc, char** argv) {
    SetUnhandledExceptionFilter(jlh::app::crash);
    ULONG reserve = 0x10000;
    SetThreadStackGuarantee(&reserve);  // um estouro de pilha também diz onde foi
    SetErrorMode(3);
    if (argc == 2 && (!std::strcmp(argv[1], "--help") || !std::strcmp(argv[1], "/?"))) {
        std::fputs("usage: game [STATE|-] [--frames N] [--picture PREFIX] [--every K] [--pad SCRIPT] [--pad2 SCRIPT] [--language LANGUAGE] [--play CONTROLS] [--scale 1|2|4|8] [--wide 16:9] [--sharp 0..1] [--light 0|1] [--fine 0|1] [--steps 1..4] [--rate 0|60|...|-1] [--vsync 0|1] [--trail 0|1] [--heat 0|1] [--voice 0..100] [--between 0..1[,...]] [--window WxH] [--full 0|1] [--saves FOLDER] [--achievements FILE] [--textures FOLDER [--packs \"A | *B\"] [--textures-limit MB]] [--extract FOLDER] [--disc FOLDER] [--controls FILE --buttons keyboard|xbox|playstation|ps2 [--buttons2 ...]]\nWithout arguments: plays, with the options of settings.txt. Also to play: game [--game ISO|FOLDER] [--data FOLDER] [--extract FOLDER]; the data folder keeps the settings, controls, saves, achievements and game.log.\n", stderr);
        return 2;
    }
    try {
        const int code = jlh::app::run(argc, argv);
        std::fflush(nullptr);
        TerminateProcess(GetCurrentProcess(), code);
        return code;
    } catch (const std::exception& error) {
        std::fprintf(stderr, "error: %s\n", error.what());
        jlh::app::tell(error.what());
        return 1;
    }
}
