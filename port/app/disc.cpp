// O disco do jogo: os setores saem da imagem dele (.iso) ou dos arquivos extraídos, numa pasta do usuário. A tabela que o próprio jogo monta (nome, setor e tamanho de
// cada arquivo) diz de qual arquivo é cada setor. As leituras terminam na hora, sem a espera do console.
#include "../../decomp/include/function_names.h"
#include "disc.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#include "console.hpp"
#include "loading.hpp"
#include "pc_texts.hpp"
#include "psp.hpp"
#include "translation.hpp"
#include "xbox.hpp"
#include "xbox_data.hpp"

extern "C" int port_heroes;
int port_heroes = 13;  // quantos modelos a tela de escolha carrega; ver character_select.c

namespace jlh::app {
namespace {

constexpr uint32_t kSector = 2048;
constexpr const char* kExtras[] = {"BCANARY.LMP", "SUPERGRL.LMP"};  // Canário Negro e Supergirl: o resto delas já está no disco de PS2

constexpr const char* kBefore[] = {"E1L6.GOB", "E5L2.GOB", "E11L3.GOB"};  // as que passam a seguir para as três da história
constexpr const char* kWithRows[] = {"GAMEDATA.LMP", "GAMETEXT.LMP"};    // a lista de fases e os textos
bool isNewRow(const std::string& row) { return (row.starts_with("pspe") && !row.starts_with("pspe2")) || row.starts_with("ebonus") || row == "e11part4"; }

struct DiscEntry {  // uma linha da tabela em D_003F7BB4
    char name[16];
    uint32_t sector, size, unused[2];
};
struct DiscTable {
    DiscEntry entries[1000];
    int32_t count;
};
static_assert(sizeof(DiscEntry) == 0x20 && offsetof(DiscTable, count) == 0x7D00);
DiscTable& table() { return *at<DiscTable*>(0x003F7BB4); }

struct CloseFile {
    void operator()(std::FILE* file) const { std::fclose(file); }
};

struct Later;
struct Source {
    std::filesystem::path path;
    uint64_t from;  // onde começa: 0, menos numa imagem
    uint32_t size;
    bool data;      // de GAME\\DATA
    std::shared_ptr<const Bytes> made{};  // convertido da versão de PSP ou de Xbox: não está em arquivo
    std::string pending{};                // com o disco de Xbox, ainda por converter: o nome que ready() converte. `size` é só um limite até lá
    std::shared_ptr<const Later> later{};
};
using Files = std::map<std::string, Source>;
// O lugar de um arquivo por converter, na lista do disco: os setores não existem, e sobrar não custa nada. Texturas comprimidas crescem até umas três vezes.
uint32_t roomFor(uint32_t size) { return 6 * size + (4 << 20); }
struct Later {  // o que ready() faz com um arquivo por converter, além de convertê-lo
    std::function<void(Files&)> make;    // uma fase do PSP: faz os três arquivos dela
    std::function<Bytes(Bytes&&)> patch;  // uma do Xbox em que algo muda
};
Files g_files;  // "NOME.EXT;1" -> arquivo
Files g_xbox;   // quando o jogo sai do disco de Xbox: os arquivos dele, sem o ";1"
std::recursive_mutex g_converting;  // o jogo e a conferência do disco de PSP, que roda em outra thread
std::unique_ptr<std::FILE, CloseFile> g_open;
std::filesystem::path g_openPath;
uint32_t g_streamSector = 0;

std::string upper(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return text;
}

const DiscEntry* find(const std::string& name) {
    DiscTable& files = table();
    const auto end = files.entries + files.count;
    const auto found = std::find_if(files.entries, end, [&](const DiscEntry& entry) { return name == entry.name; });
    return found == end ? nullptr : found;
}

// Um arquivo inteiro, sem usar o que o jogo tem aberto.
Bytes whole(const Source& source, const std::string& name);

// Do disco de Xbox, cada arquivo é convertido quando o jogo o pede pela primeira vez, na memória. Os três de uma fase vão juntos, e só as duas últimas ficam.
void ready(const std::string& name) {
    const std::lock_guard lock(g_converting);
    const auto file = g_files.find(name);
    if (file == g_files.end() || file->second.pending.empty() || file->second.made) return;
    static std::vector<std::string> levels;
    const std::string own = file->second.pending;
    const auto raw = [&](const char* kind) {
        const auto found = g_xbox.find(own + kind);
        return found == g_xbox.end() ? Bytes{} : whole(found->second, found->first);
    };
    const auto keep = [&](const std::string& as, Bytes&& data) {
        const auto kept = std::make_shared<const Bytes>(std::move(data));
        for (auto& [listed, source] : g_files)  // um arquivo pode ter dois nomes
            if (source.pending == own && listed.ends_with(as)) {
                if (kept->size() > source.size) throw std::runtime_error("it is larger than its place in the disc");  // o jogo leria o arquivo seguinte pela metade
                source.made = kept, source.size = static_cast<uint32_t>(kept->size());
            }
    };
    const auto remember = [&] {  // as duas últimas fases
        levels.push_back(own);
        if (levels.size() <= 2) return;
        for (auto& [listed, source] : g_files)
            if (source.pending == levels.front()) source.made.reset();
        levels.erase(levels.begin());
    };
    // No registro da partida: o que foi lido do disco e quanto custou.
    const struct Clock {
        const std::string& name;
        const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        ~Clock() { std::fprintf(stderr, "from the Xbox disc: %s, %d ms\n", name.c_str(), static_cast<int>(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count())); }
    } clock{own};
    const std::shared_ptr<const Later> later = file->second.later;
    try {
        if (later && later->make) {
            Files made;
            later->make(made);
            for (auto& [listed, source] : made) {
                if (source.size > g_files[listed].size) throw std::runtime_error("it is larger than its place in the disc");
                g_files[listed].made = source.made, g_files[listed].size = source.size;
            }
            return remember();
        }
        if (g_xbox.contains(own + ".GOB")) {
            XboxLevel level = levelFromXbox(raw(".GOB"), raw(".TEX"), raw(".VAT"));
            if (const auto scene = g_files.find(own + ".GOB;1"); scene != g_files.end() && scene->second.later) level.gob = scene->second.later->patch(std::move(level.gob));
            keep(".GOB;1", std::move(level.gob)), keep(".TEX;1", std::move(level.textures)), keep(".VAT;1", std::move(level.sounds));
            return remember();
        }
        Bytes sounds = raw(".VAT");  // só MOUTH tem
        Bytes lump = lumpFromXbox(own + ".LMP", raw(".LMP"), sounds.empty() ? nullptr : &sounds);
        keep(".LMP;1", std::move(lump));
        if (!sounds.empty()) keep(".VAT;1", std::move(sounds));
    } catch (const std::exception& wrong) {
        fail("could not convert %s: %s", own.c_str(), wrong.what());
    }
}

void readFile(const std::string& name, uint32_t from, uint32_t size, uint8_t* to) {
    ready(name);
    const auto file = g_files.find(name);
    if (file == g_files.end()) fail("the file %s is not in the disc (option --disc)", name.c_str());
    const Source& source = file->second;
    if (source.made) {
        if (from > source.made->size() || size > source.made->size() - from) fail("could not read all of %s", name.c_str());
        std::memcpy(to, source.made->data() + from, size);
        return;
    }
    if (!g_open || g_openPath != source.path) {
        g_open.reset(_wfopen(source.path.c_str(), L"rb"));
        if (!g_open) fail("could not open %s", name.c_str());
        g_openPath = source.path;
    }
    if (_fseeki64(g_open.get(), static_cast<int64_t>(source.from + from), SEEK_SET) || std::fread(to, 1, size, g_open.get()) != size) fail("could not read all of %s", name.c_str());
}

// Uma pasta de uma imagem ISO 9660. `wanted`: a única que interessa na raiz; `inside`: já dentro dela.
void listImage(Files& files, const std::string& wanted, const std::filesystem::path& image, std::FILE* file, uint32_t sector, uint32_t size, bool inside, bool data, int depth) {
    if (depth > 8 || size > 1 << 20) return;
    std::vector<uint8_t> records(size);
    if (_fseeki64(file, int64_t{sector} * kSector, SEEK_SET) || std::fread(records.data(), 1, size, file) != size) return;
    for (uint32_t at = 0; at + 33 < size;) {
        const uint8_t* const r = &records[at];
        if (!r[0]) {  // o resto do setor está vazio
            at = (at / kSector + 1) * kSector;
            continue;
        }
        if (r[0] < 34 || at + r[0] > size || 33 + r[32] > r[0]) return;
        at += r[0];
        const std::string name = upper({reinterpret_cast<const char*>(r + 33), r[32]});
        uint32_t first, length;
        std::memcpy(&first, r + 2, 4), std::memcpy(&length, r + 10, 4);
        if (name[0] < ' ') continue;  // a própria pasta e a de cima
        if (!(r[25] & 2)) files[name] = {image, uint64_t{first} * kSector, length, data};
        else if (inside || name == wanted) listImage(files, wanted, image, file, first, length, true, name == "DATA", depth + 1);
    }
}

void openImage(Files& files, const std::string& wanted, const std::filesystem::path& image) {
    const std::unique_ptr<std::FILE, CloseFile> file(_wfopen(image.c_str(), L"rb"));
    uint8_t volume[kSector];
    if (!file || _fseeki64(file.get(), 16 * kSector, SEEK_SET) || std::fread(volume, 1, kSector, file.get()) != kSector || std::memcmp(volume, "\1CD001", 6)) return;
    uint32_t root[3];
    std::memcpy(&root[0], volume + 156 + 2, 4), std::memcpy(&root[1], volume + 156 + 10, 4);
    listImage(files, wanted, image, file.get(), root[0], root[1], false, false, 0);
}

// Troca `from` por `to`, do mesmo tamanho, exatamente `times` vezes.
bool swap(Bytes& in, std::string_view from, std::string_view to, int times) {
    for (auto at = in.begin(); (at = std::search(at, in.end(), from.begin(), from.end(), [](uint8_t a, char b) { return a == static_cast<uint8_t>(b); })) != in.end(); --times) at = std::copy(to.begin(), to.end(), at);
    return !times;
}

// As telas de PS2 já têm lugar, retrato, nome e preço para as duas heroínas, mas só os usam se a plataforma for a 3, o PSP. Aqui a comparação passa a ser com a 2, o PS2;
// as que só escolhem o desenho dos botões ficam. A loja também não guardava o último item ao sair: repetia de 1 a 22.
bool openShelves() {
    using namespace std::string_view_literals;
    constexpr auto kPsp = "platform\0\x1C\x96\x03\0\0" "3\0\x0E"sv, kPs2 = "platform\0\x1C\x96\x03\0\0" "2\0\x0E"sv;
    Bytes shop = discFile("STATS.LMP;1"), choice = discFile("CHAR_SEL.LMP;1");
    if (!swap(shop, kPsp, kPs2, 4) || !swap(choice, kPsp, kPs2, 4) ||
        !swap(shop, "\x96\x0F\0\0/:numBuyItems\0\x1C\x0F\x12\x9D"sv, "\x96\x10\0\0" "00000000000024\0\x0F\x12\x9D"sv, 1)) return false;
    for (auto& [name, data] : {std::pair{"STATS.LMP;1", &shop}, std::pair{"CHAR_SEL.LMP;1", &choice}}) g_files[name] = {{}, 0, static_cast<uint32_t>(data->size()), true, std::make_shared<const Bytes>(std::move(*data))};
    return true;
}

// As fases que só existem no PSP: três da história e os quatro desafios. A música é a do mesmo lugar, na fase do PS2 ao lado, que tem mais qualidade. A colmeia de lá
// (PSPE2L5A e B) fica de fora: é a E2L5 dividida em duas.
struct NewLevel { const char *name, *musicOf; };
constexpr NewLevel kNewLevels[] = {{"PSPE1", "E1L6"}, {"PSPE5", "E5L2"}, {"PSPE11", "E11L4"}, {"EBONUS1", "E3L4"}, {"EBONUS2", "E9L1"}, {"EBONUS3", "E11L1"}, {"EBONUS4", "E2L5"}};

// As heroínas e as fases do PSP, sem o disco dele: o jogo seguiria com um pacote vazio e cairia longe daqui.
void needsExtras(const std::string& file) {
    constexpr const char* kWhere = "Write where its disc is in settings.txt, in the \"psp =\" line.";
    if (std::find(std::begin(kExtras), std::end(kExtras), file) != std::end(kExtras))
        fail("This save uses Supergirl or Black Canary, who are only in the PSP version. %s", kWhere);
    for (const NewLevel& level : kNewLevels)
        if (file.starts_with(std::string(level.name) + ".")) fail("This save is in a level that is only in the PSP version. %s", kWhere);
}

void readSectors(uint32_t sector, uint32_t count, uint8_t* to) {
    const DiscTable& files = table();
    std::memset(to, 0, count * kSector);
    for (int32_t i = 0; i < files.count; ++i) {
        const DiscEntry& entry = files.entries[i];
        if (entry.name[0] < ' ' || sector < entry.sector || sector >= entry.sector + (entry.size + kSector - 1) / kSector) continue;
        const uint32_t from = (sector - entry.sector) * kSector, size = std::min(count * kSector, entry.size - from);
        return readFile(entry.name, from, size, to);
    }
    fail("sector %u is not in any file of the game", sector);
}

Bytes whole(const Source& source, const std::string& name) {
    if (source.made) return *source.made;
    const std::unique_ptr<std::FILE, CloseFile> file(_wfopen(source.path.c_str(), L"rb"));
    Bytes data(source.size);
    if (!file || _fseeki64(file.get(), static_cast<int64_t>(source.from), SEEK_SET) || std::fread(data.data(), 1, data.size(), file.get()) != data.size())
        throw std::invalid_argument("Could not read " + name + ".");
    return data;
}

}  // namespace

void readDisc(uint32_t sector, uint32_t count, uint8_t* to) { readSectors(sector, count, to); }

static std::optional<std::string> useXbox(const std::filesystem::path& disc);

std::string openDisc(const std::filesystem::path& disc) {
    g_files.clear(), g_xbox.clear();
    g_open.reset();
    if (const std::optional<std::string> xbox = useXbox(disc)) return *xbox;
    std::error_code error;
    const auto add = [](const std::filesystem::directory_entry& item) {
        if (!item.is_regular_file()) return;
        std::string name = upper(item.path().filename().string());
        if (name.find(';') == std::string::npos) name += ";1";
        g_files[name] = {item.path(), 0, static_cast<uint32_t>(item.file_size()), upper(item.path().parent_path().filename().string()) == "DATA"};
    };
    if (std::filesystem::is_regular_file(disc, error)) {
        openImage(g_files, "GAME", disc);
        if (g_files.empty()) return "This file is not a disc image (.iso) that the game can read.";
    } else {
        // Só a raiz e GAME: a pasta pode ter outras coisas do usuário, como saves.
        for (const auto& item : std::filesystem::directory_iterator(disc, error)) add(item);
        for (const auto& item : std::filesystem::recursive_directory_iterator(disc / "GAME", error)) add(item);
        if (error || g_files.empty()) return "The folder of the disc is empty or does not exist.";
    }
    if (!onDisc("SLUS_213.04;1")) return "This is not a disc of Justice League Heroes that the game can use: the USA one for the PS2 (SLUS-21304), or the one for the Xbox.";
    return {};
}

static std::string readExtras(const std::filesystem::path& disc, Files& out) {
    constexpr const char* kOther = "This is not the PSP disc of Justice League Heroes.";
    const auto files = std::make_shared<Files>();
    std::error_code error;
    if (std::filesystem::is_regular_file(disc, error)) openImage(*files, "PSP_GAME", disc);
    // Por valor: com o disco de Xbox, as fases ficam para quando abrirem.
    const auto find = [files, disc](const std::string& name) {
        Source source{};
        if (const auto listed = files->find(name); listed != files->end()) source = listed->second;
        else {
            std::error_code missing;
            source.path = disc / "PSP_GAME" / "USRDIR" / name;
            source.size = static_cast<uint32_t>(std::filesystem::file_size(source.path, missing));
            if (missing) throw std::invalid_argument(kOther);
        }
        return source;
    };
    const auto fromPsp = [find](const std::string& name) { return whole(find(name), name + " in the PSP disc"); };
    const auto fromPs2 = [](const std::string& name) {
        const std::lock_guard lock(g_converting);  // do disco de Xbox, ele pode ter que ser convertido agora, e outra thread pode largar uma fase
        const auto file = g_files.find(name + ";1");
        if (file == g_files.end()) throw std::invalid_argument("Missing: " + name + " in the disc of the game.");
        ready(name + ";1");
        return whole(file->second, name + " in the disc of the game");
    };
    const auto made = [](Bytes&& data) {
        const auto kept = std::make_shared<const Bytes>(std::move(data));
        return Source{{}, 0, static_cast<uint32_t>(kept->size()), true, kept};
    };
    // Cada arquivo é convertido sozinho; juntos, em várias threads, a abertura do jogo espera menos.
    struct Work { std::string name; std::function<void(Files&)> make; Files out; std::string wrong; };
    std::vector<Work> all;
    const auto add = [&](const std::string& name, std::function<void(Files&)> make) { all.push_back({name, std::move(make), {}, {}}); };
    for (const NewLevel& level : kNewLevels) {
        const std::string name = level.name, beside = level.musicOf;
        const auto make = [=](Files& to) {
            Level done = levelFromPsp(fromPsp(name + ".GOB"), fromPsp(name + ".TEX"), fromPs2(beside + ".GOB"));
            to[name + ".GOB;1"] = made(std::move(done.gob)), to[name + ".TEX;1"] = made(std::move(done.textures));
            const std::lock_guard lock(g_converting);
            const auto sound = g_files.find(beside + ".VAT;1");
            if (sound == g_files.end()) throw std::invalid_argument("Missing: " + beside + ".VAT in the disc of the game.");
            to[name + ".VAT;1"] = sound->second;
        };
        if (!fromXbox()) add(name, make);
        else for (const char* const kind : {".GOB", ".TEX", ".VAT"}) {
            const uint32_t size = kind == std::string(".VAT") ? g_files[beside + ".VAT;1"].size : roomFor(find(name + kind).size);
            out[name + kind + ";1"] = {{}, 0, size, true, {}, name, std::make_shared<const Later>(make, nullptr)};
        }
    }
    for (const std::string name : kExtras) add(name, [&, name](Files& to) { to[name + ";1"] = made(lumpFromPsp(fromPsp(name))); });
    for (const std::string name : kBefore) {
        if (!fromXbox()) add(name, [&, name](Files& to) { to[name + ";1"] = made(levelWithScript(fromPs2(name), fromPsp(name))); });
        else {
            Source later = g_files[name + ";1"];
            later.size += find(name).size;  // o script de lá é maior
            later.made.reset(), later.later = std::make_shared<const Later>(nullptr, [=](Bytes&& level) { return levelWithScript(level, fromPsp(name)); });
            out[name + ";1"] = std::move(later);
        }
    }
    for (const std::string name : kWithRows) add(name, [&, name](Files& to) { to[name + ";1"] = made(lumpWithRows(fromPs2(name), fromPsp(name), isNewRow)); });
    const std::string menu = "FRONTEND.LMP";
    add(menu, [&](Files& to) { to[menu + ";1"] = made(menuWithChallenges(fromPs2(menu))); });

    std::atomic<size_t> next = 0;
    const auto run = [&] {
        for (size_t i; (i = next++) < all.size();) {
            Work& work = all[i];
            try {
                work.make(work.out);
            } catch (const std::invalid_argument& wrong) {
                work.wrong = wrong.what();
            } catch (const std::exception& wrong) {
                work.wrong = "Could not convert " + work.name + " from the PSP disc: " + wrong.what() + ".";
            }
        }
    };
    {
        std::vector<std::jthread> others;
        for (unsigned i = 1; i < std::clamp(std::thread::hardware_concurrency(), 1u, 4u); ++i) others.emplace_back(run);
        run();
    }
    for (Work& work : all) {
        if (!work.wrong.empty()) return work.wrong;
        out.merge(work.out);
    }
    return {};
}

std::string checkExtras(const std::filesystem::path& disc) {
    Files made;
    return readExtras(disc, made);
}

std::string openExtras(const std::filesystem::path& disc) {
    Files made;
    if (std::string wrong = readExtras(disc, made); !wrong.empty()) return wrong;
    for (const auto& [name, source] : made) g_files[name] = source;
    if (!openShelves()) return "The screens of this disc are not the ones the port knows; empty the \"psp =\" line to play without the extras.";
    port_heroes = 15;
    return {};
}

// A imagem de um disco de Xbox (XDVDFS). Cada pasta é uma árvore de registros, com os vizinhos da esquerda e da direita em unidades de quatro bytes.
static void listXbox(Files& files, const std::filesystem::path& image, std::FILE* file, uint64_t start, uint32_t sector, uint32_t size, int depth) {
    if (depth > 4 || !size || size > 1 << 20) return;
    std::vector<uint8_t> records(size);
    if (_fseeki64(file, static_cast<int64_t>(start + uint64_t{sector} * kSector), SEEK_SET) || std::fread(records.data(), 1, size, file) != size) return;
    std::vector<uint8_t> seen(0x10000);
    for (std::vector<uint32_t> next = {0}; !next.empty();) {
        const uint32_t at = next.back() * 4;
        next.pop_back();
        if (at + 14 > size || std::exchange(seen[at / 4], uint8_t{1})) continue;
        const uint8_t* const r = &records[at];
        uint16_t sides[2];
        uint32_t first, length;
        std::memcpy(sides, r, 4), std::memcpy(&first, r + 4, 4), std::memcpy(&length, r + 8, 4);
        if (sides[0] == 0xFFFF || at + 14 + r[13] > size) continue;
        for (const uint16_t side : sides)
            if (side) next.push_back(side);
        const std::string name = upper({reinterpret_cast<const char*>(r + 14), r[13]});
        if (!(r[12] & 0x10)) files[name] = {image, start + uint64_t{first} * kSector, length, false};
        else if (name == "RES") listXbox(files, image, file, start, first, length, depth + 1);
    }
}

// Os arquivos de "res", sem o ";1" dos nomes de PS2.
static Files xboxFiles(const std::filesystem::path& disc) {
    Files files;
    std::error_code error;
    if (std::filesystem::is_regular_file(disc, error)) {
        const std::unique_ptr<std::FILE, CloseFile> file(_wfopen(disc.c_str(), L"rb"));
        for (const uint64_t start : {uint64_t{0}, uint64_t{0x18300000}}) {  // só a parte do jogo, ou o disco inteiro
            uint8_t head[28];
            if (!file || _fseeki64(file.get(), static_cast<int64_t>(start + 32 * kSector), SEEK_SET) || std::fread(head, 1, sizeof head, file.get()) != sizeof head || std::memcmp(head, "MICROSOFT*XBOX*MEDIA", 20)) continue;
            uint32_t root[2];
            std::memcpy(root, head + 20, 8);
            listXbox(files, disc, file.get(), start, root[0], root[1], 0);
            break;
        }
    } else {
        for (const auto& one : std::filesystem::directory_iterator(disc / "res", error))
            if (std::error_code wrong; one.is_regular_file(wrong)) files[upper(one.path().filename().string())] = {one.path(), 0, static_cast<uint32_t>(one.file_size(wrong)), false};
        if (std::filesystem::is_regular_file(disc / "default.xbe", error)) files["DEFAULT.XBE"] = {disc / "default.xbe", 0, static_cast<uint32_t>(std::filesystem::file_size(disc / "default.xbe", error)), false};
    }
    return files;
}

Bytes xboxProgram() { return whole(g_xbox.at("DEFAULT.XBE"), "DEFAULT.XBE"); }

static std::string readMovies(const std::filesystem::path& disc, Files& out) {
    for (const auto& [name, source] : xboxFiles(disc)) {
        if (!name.ends_with(".BIK") || name.starts_with("MENU_")) continue;  // os sons dos menus são os mesmos
        if (const auto same = g_files.find(name + ";1"); same != g_files.end()) out[same->first] = source, out[same->first].data = same->second.data;
    }
    if (!out.contains("CS00.BIK;1") || !out.contains("CS40.BIK;1")) return "This is not the Xbox disc of Justice League Heroes.";
    return {};
}

// O jogo inteiro do disco de Xbox. Os nomes são os do PS2, que encurta dois deles; o aviso legal é o único pacote com outro nome.
// Sem valor: não é um disco de Xbox. Um texto: o que está errado, ou nada.
static std::optional<std::string> useXbox(const std::filesystem::path& disc) {
    Files files = xboxFiles(disc);
    if (!files.contains("DEFAULT.XBE")) return std::nullopt;
    if (!files.contains("ENGINE.LMP") || !files.contains("E1L1A.GOB") || !files.contains("MOUTH.VAT")) return "This is not the Xbox disc of Justice League Heroes.";
    try {
        readXboxProgram(whole(files.at("DEFAULT.XBE"), "DEFAULT.XBE"));
    } catch (const std::exception&) {
        return "This is another version of the Xbox disc of Justice League Heroes. The game can only use the one for the USA and Europe.";
    }
    g_xbox = std::move(files);
    for (const auto& [name, source] : g_xbox) {
        const size_t dot = name.rfind('.');
        const std::string own = name.substr(0, dot), kind = name.substr(dot + 1);
        if (kind == "BIK") g_files[name + ";1"] = {source.path, source.from, source.size, true};
        if (kind != "LMP" && kind != "GOB" && kind != "TEX" && kind != "VAT") continue;
        // O tamanho certo só se sabe depois de converter.
        const Source later{{}, 0, roomFor(source.size), true, {}, own};
        for (const std::string& as : {own, std::string(own == "SCIENTIST" ? "SCIENT~1" : own == "SUBSAMPLE" ? "SUBSAM~1" : own == "XBX_LEGL" ? "LGL_PS2" : own)}) g_files[as + "." + kind + ";1"] = later;
    }
    // O ícone do save no navegador do PS2, que o jogo grava junto. Só existe no disco dele; vazio, o save só não teria desenho num PS2 de verdade.
    constexpr uint32_t kIcon = 0x8398;  // o tamanho que saves.cpp confere
    g_files["PS2ICON.ICO;1"] = {{}, 0, kIcon, true, std::make_shared<const Bytes>(kIcon)};
    return "";
}

bool fromXbox() { return !g_xbox.empty(); }

static bool g_movies = false;
bool hasMovies() { return g_movies || fromXbox(); }

std::string checkMovies(const std::filesystem::path& disc) {
    Files found;
    return readMovies(disc, found);
}

std::string openMovies(const std::filesystem::path& disc) {
    Files found;
    if (std::string wrong = readMovies(disc, found); !wrong.empty()) return wrong;
    for (const auto& [name, source] : found) g_files[name] = source;
    g_movies = true;
    return {};
}

DiscReader discReader(const std::string& name) {
    ready(name);
    const Source source = g_files.at(name);
    if (source.made) return {source.size, [source](size_t at, size_t count, uint8_t* to) { std::memcpy(to, source.made->data() + at, count); }};
    const std::shared_ptr<std::FILE> file(_wfopen(source.path.c_str(), L"rb"), [](std::FILE* open) { if (open) std::fclose(open); });
    if (!file) throw std::runtime_error("could not open it");
    return {source.size, [file, from = source.from](size_t at, size_t count, uint8_t* to) {
        if (_fseeki64(file.get(), static_cast<int64_t>(from + at), SEEK_SET) || std::fread(to, 1, count, file.get()) != count) throw std::runtime_error("could not read all of a movie");
    }};
}

void nameExtras() {
    std::vector<std::string> rows;
    for (std::string row : {kNewLevels[0].name, kNewLevels[1].name, kNewLevels[2].name}) {
        std::transform(row.begin(), row.end(), row.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        rows.push_back(row);
    }
    const auto file = g_files.find("GAMETEXT.LMP;1");
    try {
        if (file == g_files.end()) return;
        const auto named = std::make_shared<const Bytes>(lumpWithNames(whole(file->second, file->first), "e1l6", rows, ours("Needs the PSP disc")));
        file->second = {{}, 0, static_cast<uint32_t>(named->size()), true, named};
    } catch (const std::exception&) {}  // sem o nome, o save aparece como estragado, mas o jogo é o mesmo
}

std::string useLanguage(const Language& language) {
    const auto change = [](const char* name, const std::function<Bytes(const Bytes&)>& make) {
        const auto file = g_files.find(name);
        if (file == g_files.end()) return;
        const auto made = std::make_shared<const Bytes>(make(whole(file->second, file->first)));
        file->second = {{}, 0, static_cast<uint32_t>(made->size()), true, made};
    };
    const auto forPc = [&](const std::string& column) {
        try {
            change("GAMETEXT.LMP;1", [&](const Bytes& lump) { return lumpWithTexts(lump, pcTexts(column)); });
        } catch (const std::exception&) {}  // ficam os do PS2
    };
    forPc("english");
    if (language.column == "english") return {};
    constexpr const char* kTexts[] = {"GAMETEXT.LMP;1", "CHARTEXT.LMP;1"};
    if (language.file.empty()) {
        for (const char* const name : kTexts) {
            try {
                change(name, [&](const Bytes& lump) { return lumpInLanguage(lump, language.column); });
            } catch (const std::exception&) {}  // fica em inglês
        }
        forPc(language.column);
        return {};
    }
    try {
        const Bytes file = whole({language.file, 0, static_cast<uint32_t>(std::filesystem::file_size(language.file)), false}, "the file");
        const Translation words = readTranslation({file.begin(), file.end()});
        for (const char* const name : kTexts) change(name, [&](const Bytes& lump) { return lumpWithTexts(lump, words.texts); });
        if (const auto rank = words.texts.find({"uistrings", "gs206"}); rank != words.texts.end())
            change("STATS.LMP;1", [&](const Bytes& lump) { return lumpWithRank(lump, rank->second); });
        std::u16string letters = words.letters;
        for (const Language& other : g_languages)  // os nomes deles, na lista de idiomas
            for (const char letter : other.label) letters.push_back(static_cast<uint8_t>(letter));
        change("FONT.LMP;1", [&](const Bytes& lump) {
            Fonts fonts = fontsWithLetters(lump, letters);
            for (const char16_t letter : fonts.missing) std::printf("translation: the font does not have the letter U+%04X\n", letter);
            return std::move(fonts.lump);
        });
        useOurs(words);
    } catch (const std::exception& wrong) {
        return "There is an error in the translation " + language.setting + ".txt: " + wrong.what() + ".";
    }
    return {};
}

bool hasExtras() { return port_heroes == 15; }

bool onDisc(const std::string& name) { return g_files.contains(name); }

std::vector<uint8_t> discFile(const std::string& name) {
    ready(name);
    const auto file = g_files.find(name);
    std::vector<uint8_t> data(file == g_files.end() ? 0 : file->second.size);
    readFile(name, 0, static_cast<uint32_t>(data.size()), data.data());
    return data;
}

// A tabela dos arquivos de GAME\\DATA. O jogo a lê do disco; aqui os setores são postos em fila, na ordem dos nomes.
void listDisc() {
    DiscTable& files = at<DiscTable>(0x005AE470);
    std::memset(&files, 0, sizeof files);
    word(0x003F7BB4) = 0x005AE470;
    files.entries[1].name[0] = 1;  // as duas primeiras linhas são a própria pasta e a de cima
    files.count = 2;
    uint32_t sector = 0x400;
    for (const auto& [name, source] : g_files) {
        if (!source.data) continue;
        if (files.count == 1000 || name.size() > 16) fail("the folder of the disc does not look like the game's (%s)", name.c_str());
        DiscEntry& entry = files.entries[files.count++];
        std::memcpy(entry.name, name.data(), name.size());
        entry.sector = sector, entry.size = source.size;
        sector += (entry.size + kSector - 1) / kSector;
    }
}

}  // namespace jlh::app

using namespace jlh::app;

extern "C" {

// Procura um arquivo na tabela do disco: setor e tamanho.
int32_t disc_find_file(const char* name, uint32_t* sector, uint32_t* size, int32_t) {
    const std::string file = upper(name) + ";1";
    DiscEntry* const entry = const_cast<DiscEntry*>(find(file));
    if (!entry) return needsExtras(upper(name)), 0;
    if (const auto listed = g_files.find(file); listed != g_files.end() && !listed->second.pending.empty()) ready(file), entry->size = listed->second.size;
    if (sector) *sector = entry->sector;
    if (size) *size = entry->size;
    return 1;
}

// Pede a leitura de um arquivo inteiro, ou de um pedaço dele, sem esperar; done vira 1 no fim.
void disc_read_start(const char* name, uint8_t* to, int8_t* done, uint32_t size, int32_t from) {
    call(0x001767F8);  // espera a leitura anterior
    uint32_t sector = 0, whole = 0;
    if (!disc_find_file(name, &sector, &whole, 0)) fail("the game asked for a file that is not in the disc: %s", name);
    word(0x003FADFC) = static_cast<int32_t>(reinterpret_cast<uint32_t>(done));
    *done = 0;
    int32_t* const request = &word(0x005B6178);
    request[0] = 1;
    request[1] = static_cast<int32_t>(sector) + (from >> 11);
    request[2] = static_cast<int32_t>((size ? size : whole) + 0x7FF) >> 11;
    request[3] = static_cast<int32_t>(reinterpret_cast<uint32_t>(to));
    call(0x00175DF0);
    at<int8_t>(0x003F7BC0) = 1;
}

// Começa a ler um arquivo aos poucos, a partir de from.
void disc_stream_seek(const char* name, int32_t from) {
    word(0x003F7BD0) = word(0x003F7BD4) = 0;
    uint32_t sector = 0, size = 0;
    if (!disc_find_file(name, &sector, &size, 0)) fail("the game asked for a file that is not in the disc: %s", name);
    at<int8_t>(0x003F7BC1) = 1;
    g_streamSector = sector + (from >> 11);
}

// libcdvd
int32_t sceCdRead(uint32_t sector, uint32_t count, uint8_t* to, const void*) {  // sceCdRead
    readSectors(sector, count, to);
    loadedFromDisc(count * kSector);
    return 1;
}
int32_t sceCdSync(int32_t) { return 0; }  // sceCdSync: a leitura já terminou
int32_t sceCdGetError() { return 0; }         // sceCdGetError
int32_t sceCdStRead(uint32_t count, uint8_t* to, int32_t, uint32_t* error) {  // sceCdStRead
    readSectors(g_streamSector, count, to);
    g_streamSector += count;
    loadedFromDisc(count * kSector);
    if (error) *error = 0;
    return static_cast<int32_t>(count);
}
int32_t sceCdStStop() { return 1; }  // sceCdStStop
int32_t sceCdStPause() { return 1; }  // sceCdStPause
int32_t sceCdStResume() { return 1; }  // sceCdStResume

}  // extern "C"
