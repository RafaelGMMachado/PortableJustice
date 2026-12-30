// O cartão de memória: uma pasta do PC com os mesmos arquivos que o jogo poria no cartão. As operações, que no console andam uma por vez ao longo
// dos quadros, terminam todas na hora. Quem decide o que gravar é o serviço do próprio jogo (FUN_0031cf28).
#include "../../decomp/include/function_names.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <io.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "achievements.hpp"
#include "console.hpp"

using namespace jlh::app;
namespace fs = std::filesystem;

namespace {

fs::path g_root = "local-data/saves";
fs::path g_folder;  // vazia: a pasta pedida não existe
std::FILE* g_file = nullptr;
fs::path g_writing;  // o arquivo que g_file vai substituir; vazia: só leitura
bool g_failed = false;
bool g_copied = false;  // a gravação em andamento já tem a sua cópia de segurança

enum : int32_t { kMissing = -4, kDenied = -5, kShortRead = -50 };
enum Operation { kOpen, kClose, kSeek, kRead, kReadAny, kWrite, kList, kDelete, kInfo, kFormat, kUnformat, kEnter, kCreate, kStop };

struct Request {  // uma linha da fila do jogo, em D_005CDFB0
    int32_t operation;
    uint32_t a, b, c;
};
constexpr int32_t kRequests = 64;
int32_t& g_first = word(0x003FAEC8);
int32_t& g_next = word(0x003FAECC);
int32_t& g_result = word(0x003FAEB4);
Request* requests() { return &at<Request>(0x005CDFB0); }

struct Entry {  // sceMcTblGetDir
    uint8_t created[8], modified[8];
    int32_t size;
    uint16_t attributes, unused;
    int32_t unused2[2];
    char name[32];
};
static_assert(sizeof(Entry) == 64);

fs::path inside(uint32_t name) {
    std::string text = at<char[32]>(name);
    const bool fromRoot = !text.empty() && text[0] == '/';
    return (fromRoot ? g_root : g_folder) / text.substr(fromRoot);
}

void setTime(uint8_t* to, const fs::path& path) {
    std::error_code error;
    const auto age = fs::file_time_type::clock::now() - fs::last_write_time(path, error);
    const std::time_t when = std::time(nullptr) - (error ? 0 : std::chrono::duration_cast<std::chrono::seconds>(age).count());
    const std::tm local = *std::localtime(&when);
    const int year = local.tm_year + 1900;
    const uint8_t bytes[] = {0, static_cast<uint8_t>(local.tm_sec), static_cast<uint8_t>(local.tm_min), static_cast<uint8_t>(local.tm_hour),
                             static_cast<uint8_t>(local.tm_mday), static_cast<uint8_t>(local.tm_mon + 1), static_cast<uint8_t>(year), static_cast<uint8_t>(year >> 8)};
    std::memcpy(to, bytes, sizeof bytes);
}

// O conteúdo da pasta atual, com "." e ".." na frente, como no cartão.
int32_t list() {
    constexpr int32_t kMost = 16;
    if (g_folder.empty()) return 0;
    std::vector<fs::path> paths{".", ".."};
    std::error_code error;
    for (const auto& file : fs::directory_iterator(g_folder, error))
        if (paths.size() < kMost && file.path().extension() != ".new" && file.path().filename() != "backup" && file.path().filename().string().size() < 32) paths.push_back(file.path());
    Entry* entry = &at<Entry>(0x005CDB80);
    for (const fs::path& path : paths) {
        const bool file = fs::is_regular_file(path, error);
        *entry = Entry{};
        setTime(entry->created, path), setTime(entry->modified, path);
        entry->size = file ? static_cast<int32_t>(fs::file_size(path, error)) : 0;
        entry->attributes = file ? 0x8497 : 0x8427;
        std::strcpy(entry->name, path.filename().string().c_str());
        ++entry;
    }
    return static_cast<int32_t>(paths.size());
}

// Uma gravação vai para um arquivo à parte, que só toma o lugar do antigo depois de completo: uma queda no meio não estraga o save.
fs::path draftOf(fs::path path) { return path += ".new"; }

bool sameContent(const fs::path& a, const fs::path& b) {
    std::ifstream one(a, std::ios::binary), two(b, std::ios::binary);
    using Bytes = std::istreambuf_iterator<char>;
    return one && two && std::equal(Bytes(one), Bytes(), Bytes(two), Bytes());
}

// A cópia de segurança: a pasta do save como estava antes da primeira mudança de cada gravação, em "backup/save <data>", que o ImportSaves.exe
// sabe trazer de volta. Ficam as kCopies mais novas; o que mais houver em "backup" não é tocado.
constexpr std::size_t kCopies = 20;

void keepCopy(const fs::path& folder) {
    if (std::exchange(g_copied, true)) return;
    const std::time_t now = std::time(nullptr);
    char date[64];
    std::strftime(date, sizeof date, "save %Y-%m-%d %Hh%Mm%Ss", std::localtime(&now));
    const fs::path root = g_root / "backup";
    std::error_code error;
    fs::path copy = root / date;
    for (int i = 2; fs::exists(copy, error); ++i) copy = root / (std::string(date) + (i < 10 ? " 0" : " ") + std::to_string(i));
    const fs::path to = copy / folder.filename();
    fs::create_directories(to, error);
    for (fs::directory_iterator file(folder, error), end; !error && file != end; file.increment(error))
        if (file->is_regular_file() && file->path().extension() != ".new") fs::copy_file(file->path(), to / file->path().filename(), error);
    if (error) return void(std::fprintf(stderr, "save: no backup of %s\n", folder.filename().string().c_str()));
    std::vector<fs::path> copies;
    for (const auto& entry : fs::directory_iterator(root, error))
        if (entry.is_directory() && entry.path().filename().native().starts_with(L"save ")) copies.push_back(entry.path());
    std::sort(copies.begin(), copies.end());
    for (std::size_t i = 0; i + kCopies < copies.size(); ++i) fs::remove_all(copies[i], error);
}

// Uma linha no game.log e em saves/history.log a cada save lido ou gravado, com o bastante para saber quando um mudou sem querer.
void note(const char* what, const fs::path& path) {
    if (!path.filename().string().starts_with("slot")) return;
    std::ifstream in(path, std::ios::binary);
    uint8_t head[0x23C] = {};  // até o fim da tabela do que se junta (os escudos são o item 42)
    if (!in.read(reinterpret_cast<char*>(head), sizeof head)) return;
    int shields = 0;
    for (int i = 0; i < 32; ++i)
        if (head[0x1BC + 4 * i] == 42 && !head[0x1BD + 4 * i]) shields = head[0x1BE + 4 * i] | head[0x1BF + 4 * i] << 8;
    const std::time_t now = std::time(nullptr);
    char when[32], line[200];
    std::strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    std::snprintf(line, sizeof line, "save: %s %s %s: heroes %d (level %d) and %d (level %d), difficulty %d, %d shields", when, what, path.filename().string().c_str(), head[0x38], head[0x3C], head[0x100], head[0x104], head[0x0C], shields);
    std::puts(line);
    std::fflush(stdout);
    std::ofstream(g_root / "history.log", std::ios::app) << line << '\n';  // o game.log recomeça a cada abertura
}

bool close() {
    bool good = true;
    if (g_file) {
        const bool written = !g_writing.empty() && !std::fflush(g_file) && !_commit(_fileno(g_file));
        std::fclose(g_file);
        if (!g_writing.empty()) {
            const fs::path draft = draftOf(g_writing);
            std::error_code error;
            good = written && !g_failed;
            if (good && !sameContent(draft, g_writing)) {
                if (fs::exists(g_writing, error)) keepCopy(g_writing.parent_path());
                fs::rename(draft, g_writing, error);
                good = !error;
                if (good) note("wrote", g_writing);
            }
            fs::remove(draft, error);
        }
    }
    g_file = nullptr;
    g_writing.clear();
    g_failed = false;
    word(0x003FAEC0) = 0;
    return good;
}

int32_t open(const Request& r) {
    close();
    if (g_folder.empty()) return kMissing;
    const fs::path path = inside(r.a);
    const bool write = r.b & 2;
    std::error_code error;
    if (!write) {
        g_file = _wfopen(path.c_str(), L"rb");
        if (g_file && path.filename().string().starts_with("slot")) achievementsSaveLoaded(), note("read", path);
    } else if (const bool exists = fs::is_regular_file(path, error); exists || r.b & 0x200) {
        const fs::path draft = draftOf(path);
        if (exists) fs::copy_file(path, draft, fs::copy_options::overwrite_existing, error);
        if (!exists || !error) g_file = _wfopen(draft.c_str(), exists ? L"r+b" : L"w+b");
        if (g_file) g_writing = path;
    }
    word(0x003FAEDC) = 0;
    word(0x003FAEC0) = g_file != nullptr;
    return g_file ? 0 : kMissing;
}

int32_t info(const Request& r) {
    static bool known = false;
    const uint32_t card = 8 * r.a + 4 * r.b;
    word(0x005CDF90 + card) = word(0x005CDF80 + card) = r.a == 0 && r.b == 0;  // presente e formatado: só o primeiro
    word(0x005CDFA0 + card) = !known;                                         // trocado desde a última vez
    if (r.c) word(r.c) = 8000;                                                // kB livres
    return std::exchange(known, true) ? 0 : -1;
}

// Apagar tudo é só para o save deste jogo: a pasta é do usuário.
int32_t wipe() {
    std::error_code error;
    for (const auto& file : fs::directory_iterator(g_root / "BASLUS-21304", error))
        if (file.is_regular_file()) keepCopy(file.path().parent_path()), fs::remove(file.path(), error);
    return 0;
}

int32_t execute(const Request& r) {
    std::error_code error;
    switch (r.operation) {
    case kOpen: return open(r);
    case kClose: return close() ? 0 : kDenied;
    case kSeek: return g_file && !std::fseek(g_file, static_cast<long>(r.a), static_cast<int>(r.b)) ? static_cast<int32_t>(std::ftell(g_file)) : kDenied;
    case kRead:
    case kReadAny: {
        const int32_t size = g_file ? static_cast<int32_t>(std::fread(reinterpret_cast<void*>(r.a), 1, r.b, g_file)) : kDenied;
        return r.operation == kRead && size != static_cast<int32_t>(r.b) ? kShortRead : size;
    }
    case kWrite:
        if (!r.a) return 0;
        if (g_file && std::fwrite(reinterpret_cast<const void*>(r.a), 1, r.b, g_file) == r.b) return static_cast<int32_t>(r.b);
        g_failed = true;
        return kDenied;
    case kList: return word(0x003FAEC4) = list();
    case kDelete: {
        if (g_folder.empty()) return kMissing;
        const fs::path path = inside(r.a);
        if (fs::is_regular_file(path, error)) keepCopy(path.parent_path());
        return fs::remove(path, error) ? 0 : kMissing;
    }
    case kInfo: return info(r);
    case kFormat: return wipe();
    case kEnter: {
        const fs::path folder = inside(r.a);
        const bool found = fs::is_directory(folder, error);
        g_folder = found ? folder : fs::path{};
        return found ? 0 : kMissing;
    }
    case kCreate: return fs::create_directories(inside(r.a), error), error ? kDenied : 0;
    default: return 0;
    }
}

}  // namespace

namespace jlh::app {
void openSaves(const std::filesystem::path& folder) { g_root = folder; }
}  // namespace jlh::app

extern "C" {

void sceMcInit() {}                                                // liga o serviço do console
int32_t sceMcSync(int32_t, int32_t*, int32_t*) { return -1; }      // nunca há operação em andamento

// Põe uma operação na fila.
void card_log(int32_t operation, uint32_t a, uint32_t b, uint32_t c) {
    requests()[g_next] = {operation, a, b, c};
    g_next = (g_next + 1) % kRequests;
}

// Executa a fila. Um erro abandona o resto, menos ao entrar numa pasta ou listar: quem pergunta se há save conta com isso.
int32_t card_update(int32_t* result) {
    g_copied = false;  // o jogo enfileira cada gravação inteira de uma vez
    while (g_first != g_next) {
        const Request request = requests()[g_first];
        g_first = (g_first + 1) % kRequests;
        if (request.operation == kStop) g_first = g_next, close();
        g_result = request.operation == kStop ? static_cast<int32_t>(request.a) : execute(request);
        if (g_result >= 0 || request.operation == kEnter || request.operation == kList || request.operation == kInfo) continue;
        *result = g_result;
        g_first = g_next;
        close();
    }
    word(0x003FAED0) = 0;
    return 0;
}

// O serviço lembra, em ordem, os pedidos que esperam o fim da fila.
void card_event_push(int32_t id, int32_t a, int32_t b) {
    int8_t& next = at<int8_t>(0x003FBF8D);
    const int32_t request[] = {id, a, b};
    std::memcpy(&word(0x006D1608 + 12 * static_cast<uint32_t>(next)), request, sizeof request);
    next = static_cast<int8_t>((next + 1) % 8);
}
uint32_t card_event_pop(int32_t keep) {
    int8_t& first = at<int8_t>(0x003FBF8E);
    if (first == at<int8_t>(0x003FBF8D)) return 0;
    const uint32_t request = 0x006D1608 + 12 * static_cast<uint32_t>(first);
    if (!keep) first = static_cast<int8_t>((first + 1) % 8);
    return request;
}

void card_slots_clear() {  // as seis posições do save, vazias
    std::memset(&word(0x006D05A0), 0, 6 * 0x34);
    for (uint32_t slot = 0x006D05A0; slot < 0x006D05A0 + 6 * 0x34; slot += 0x34) {
        std::memcpy(&word(slot), &word(0x003F9EE8), 6);
        at<int8_t>(slot + 0x10) = 1;
    }
}

// Confere pelo tamanho cada arquivo do save. Uma posição estragada vira "corrupt"; os outros arquivos estragam o save todo.
int32_t card_check_files() {
    int32_t bad = 0;
    for (int32_t i = 0; i < word(0x003FAEC4); ++i) {
        const Entry& entry = at<Entry>(0x005CDB80 + 64 * static_cast<uint32_t>(i));
        const std::string name = entry.name;
        uint32_t slot;
        if (name == "icon.sys" && entry.size != 0x3C4) return 1;
        if (name == "ps2icon.ico" && entry.size != 0x8398) bad = 1;
        else if (name.find("slot") != std::string::npos && entry.size != 0xD000 + 4) {
            if (std::sscanf(name.c_str(), "slot%u.bin", &slot) != 1 || slot >= 6) continue;
            slot = 0x006D05A0 + 0x34 * slot;
            std::memset(&word(slot), 0, 0x34);
            std::memcpy(&word(slot), "corrupt", 8);
        } else if (name.find("BASLUS-21304") != std::string::npos && entry.size != 0x138) bad = 1;
    }
    return bad;
}

// Texto em Shift-JIS de largura inteira, com os dois bytes na ordem do cartão.
void text_to_sjis(const char* text, uint16_t* out) {
    for (; *text; ++text) {
        const uint32_t c = static_cast<uint8_t>(*text);
        const auto symbol = [](uint32_t index) { return at<uint16_t>(0x003A5A88 + 4 * index); };
        const auto run = [&](uint32_t index) { return static_cast<uint16_t>(at<uint16_t>(0x003A5B10 + 4 * index) + c - at<uint16_t>(0x003A5B12 + 4 * index)); };
        const uint16_t wide = c >= 0x20 && c < 0x30   ? symbol(c - 0x20)
                              : c >= 0x30 && c < 0x3A ? run(0)
                              : c >= 0x3A && c < 0x41 ? symbol(c - 0x2A)
                              : c >= 0x41 && c < 0x5B ? run(1)
                              : c >= 0x5B && c < 0x61 ? symbol(c - 0x44)
                              : c >= 0x61 && c < 0x7B ? run(2)
                              : c >= 0x7B && c < 0x7F ? symbol(c - 0x5E)
                                                      : 0;
        *out++ = static_cast<uint16_t>(wide >> 8 | wide << 8);
    }
    *out = 0;
}

}  // extern "C"
