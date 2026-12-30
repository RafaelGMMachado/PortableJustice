// O disco do jogo: os setores saem da imagem dele (.iso) ou dos arquivos extraídos, numa pasta do usuário. A tabela que o próprio jogo monta (nome, setor e tamanho de
// cada arquivo) diz de qual arquivo é cada setor. As leituras terminam na hora, sem a espera do console.
#include "../../decomp/include/function_names.h"
#include "disc.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#include "console.hpp"
#include "loading.hpp"
#include "psp.hpp"
#include "translation.hpp"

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

struct Source {
    std::filesystem::path path;
    uint64_t from;  // onde começa: 0, menos numa imagem
    uint32_t size;
    bool data;      // de GAME\\DATA
    std::shared_ptr<const Bytes> made{};  // convertido da versão de PSP: não está em arquivo
};
using Files = std::map<std::string, Source>;
Files g_files;  // "NOME.EXT;1" -> arquivo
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

void readFile(const std::string& name, uint32_t from, uint32_t size, uint8_t* to) {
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

}  // namespace

void readDisc(uint32_t sector, uint32_t count, uint8_t* to) { readSectors(sector, count, to); }

std::string openDisc(const std::filesystem::path& disc) {
    g_files.clear();
    g_open.reset();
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
    if (!onDisc("SLUS_213.04;1")) return "This is not the USA PS2 disc of Justice League Heroes (SLUS-21304).";
    return {};
}

// Um arquivo inteiro, sem usar o que o jogo tem aberto: checkExtras roda em outra thread.
static Bytes whole(const Source& source, const std::string& name) {
    if (source.made) return *source.made;
    const std::unique_ptr<std::FILE, CloseFile> file(_wfopen(source.path.c_str(), L"rb"));
    Bytes data(source.size);
    if (!file || _fseeki64(file.get(), static_cast<int64_t>(source.from), SEEK_SET) || std::fread(data.data(), 1, data.size(), file.get()) != data.size())
        throw std::invalid_argument("Could not read " + name + ".");
    return data;
}

static std::string readExtras(const std::filesystem::path& disc, Files& out) {
    constexpr const char* kOther = "This is not the PSP disc of Justice League Heroes.";
    Files files;
    std::error_code error;
    if (std::filesystem::is_regular_file(disc, error)) openImage(files, "PSP_GAME", disc);
    const auto fromPsp = [&](const std::string& name) {
        Source source{};
        if (const auto listed = files.find(name); listed != files.end()) source = listed->second;
        else {
            std::error_code missing;
            source.path = disc / "PSP_GAME" / "USRDIR" / name;
            source.size = static_cast<uint32_t>(std::filesystem::file_size(source.path, missing));
            if (missing) throw std::invalid_argument(kOther);
        }
        return whole(source, name + " in the PSP disc");
    };
    const auto fromPs2 = [&](const std::string& name) {
        const auto file = g_files.find(name + ";1");
        if (file == g_files.end()) throw std::invalid_argument("Missing: " + name + " in the PS2 disc.");
        return whole(file->second, name + " in the PS2 disc");
    };
    const auto made = [](Bytes&& data) {
        const auto kept = std::make_shared<const Bytes>(std::move(data));
        return Source{{}, 0, static_cast<uint32_t>(kept->size()), true, kept};
    };
    // Cada arquivo é convertido sozinho; juntos, em várias threads, a abertura do jogo espera menos.
    struct Work { std::string name; std::function<void(Files&)> make; Files out; std::string wrong; };
    std::vector<Work> all;
    const auto add = [&](const std::string& name, std::function<void(Files&)> make) { all.push_back({name, std::move(make), {}, {}}); };
    for (const NewLevel& level : kNewLevels)
        add(level.name, [&, name = std::string(level.name), beside = std::string(level.musicOf)](Files& to) {
            Level done = levelFromPsp(fromPsp(name + ".GOB"), fromPsp(name + ".TEX"), fromPs2(beside + ".GOB"));
            to[name + ".GOB;1"] = made(std::move(done.gob)), to[name + ".TEX;1"] = made(std::move(done.textures));
            const auto sound = g_files.find(beside + ".VAT;1");
            if (sound == g_files.end()) throw std::invalid_argument("Missing: " + beside + ".VAT in the PS2 disc.");
            to[name + ".VAT;1"] = sound->second;
        });
    for (const std::string name : kExtras) add(name, [&, name](Files& to) { to[name + ";1"] = made(lumpFromPsp(fromPsp(name))); });
    for (const std::string name : kBefore) add(name, [&, name](Files& to) { to[name + ";1"] = made(levelWithScript(fromPs2(name), fromPsp(name))); });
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
    if (!openShelves()) return "The screens of this PS2 disc are not the ones the port knows; empty the \"psp =\" line to play without the extras.";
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

static std::string readMovies(const std::filesystem::path& disc, Files& out) {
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
    }
    for (const auto& [name, source] : files) {
        if (!name.ends_with(".BIK") || name.starts_with("MENU_")) continue;  // os sons dos menus são os mesmos
        if (const auto same = g_files.find(name + ";1"); same != g_files.end()) out[same->first] = source, out[same->first].data = same->second.data;
    }
    if (!out.contains("CS00.BIK;1") || !out.contains("CS40.BIK;1")) return "This is not the Xbox disc of Justice League Heroes.";
    return {};
}

static bool g_movies = false;
bool hasMovies() { return g_movies; }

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
    if (language.column == "english") return {};
    const auto change = [](const char* name, const std::function<Bytes(const Bytes&)>& make) {
        const auto file = g_files.find(name);
        if (file == g_files.end()) return;
        const auto made = std::make_shared<const Bytes>(make(whole(file->second, file->first)));
        file->second = {{}, 0, static_cast<uint32_t>(made->size()), true, made};
    };
    constexpr const char* kTexts[] = {"GAMETEXT.LMP;1", "CHARTEXT.LMP;1"};
    if (language.file.empty()) {
        for (const char* const name : kTexts) {
            try {
                change(name, [&](const Bytes& lump) { return lumpInLanguage(lump, language.column); });
            } catch (const std::exception&) {}  // fica em inglês
        }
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
    const DiscEntry* const entry = find(upper(name) + ";1");
    if (!entry) return needsExtras(upper(name)), 0;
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
