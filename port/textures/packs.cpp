#include "packs.hpp"

#include <algorithm>
#include <cstdio>
#include <exception>
#include <fstream>
#include <iterator>
#include <utility>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <objbase.h>

#define CJSON_HIDE_SYMBOLS
#include "../../third_party/recomp-achievements/cjson/cJSON.h"

namespace fs = std::filesystem;

struct jlh::gs::PictureSource::Entry {
    enum State { idle, asked, ready, bad, noRoom } state = idle;
    fs::path file;
    textures::FileName name;
    size_t bytes = 0;
    uint64_t used = 0;  // quando foi pedida pela última vez, em milésimos
    const Picture* picture = nullptr;
};

namespace jlh::textures {
namespace {

using Entry = gs::PictureSource::Entry;

// O Windows aceita nomes que não são texto válido, e u8string() falharia neles.
std::string utf8(const fs::path& path) {
    const std::wstring& name = path.native();
    std::string text(static_cast<size_t>(WideCharToMultiByte(CP_UTF8, 0, name.data(), static_cast<int>(name.size()), nullptr, 0, nullptr, nullptr)), 0);
    WideCharToMultiByte(CP_UTF8, 0, name.data(), static_cast<int>(name.size()), text.data(), static_cast<int>(text.size()), nullptr, nullptr);
    return text;
}

// O que vai para a tela: a fonte do jogo só tem estas letras, e a linha tem fim.
std::string plain(const char* text, size_t most) {
    std::string out;
    for (; text && *text && out.size() < most; ++text)
        if ((*text & 0xC0) != 0x80) out += *text >= ' ' && *text < 127 ? *text : '?';  // uma por letra, e não por byte
    return out;
}

void describe(Pack& pack) {
    const fs::path file = pack.place / L"pack.json";
    pack.name = plain(pack.folder.c_str(), 24);
    std::error_code error;
    if (!fs::exists(file, error)) return;
    const char* wrong = nullptr;
    cJSON* data = nullptr;
    if (const uintmax_t size = fs::file_size(file, error); error || size > 65536) wrong = "is too large";
    else {
        std::ifstream in(file, std::ios::binary);
        const std::string text{std::istreambuf_iterator<char>(in), {}};
        data = cJSON_ParseWithLength(text.c_str(), text.size() + 1);
        if (!cJSON_IsObject(data)) wrong = "is not clear";
    }
    if (wrong) std::fprintf(stderr, "textures: %s/pack.json %s; the name of the folder is used\n", pack.folder.c_str(), wrong);
    const auto text = [&](const char* name, std::string& to, size_t most) {
        if (const cJSON* const item = cJSON_GetObjectItemCaseSensitive(data, name); cJSON_IsString(item) && *item->valuestring) to = plain(item->valuestring, most);
    };
    text("name", pack.name, 24), text("author", pack.author, 24), text("version", pack.version, 12);
    if (const cJSON* const order = cJSON_GetObjectItemCaseSensitive(data, "order"); cJSON_IsNumber(order)) pack.order = std::clamp(order->valueint, -1000000, 1000000);
    cJSON_Delete(data);
}

}  // namespace

struct Packs::Files {
    const Pack* pack;
    std::unordered_map<uint64_t, std::vector<std::unique_ptr<Entry>>> byPixels;
};

std::string nameOf(const gs::TextureName& name) {
    char text[32];
    std::snprintf(text, sizeof text, "%08x%08x-%08x", static_cast<unsigned>(name.pixels >> 32), static_cast<unsigned>(name.pixels), static_cast<unsigned>(name.colors));
    return text;
}

Packs::Packs(gs::Backend& backend, size_t limit) : backend_(backend), limit_(limit) {
    thread_ = std::thread([this] { work(); });
}

Packs::~Packs() {
    {
        const std::lock_guard lock(mutex_);
        closing_ = true;
    }
    more_.notify_one();
    thread_.join();
    for (const auto& files : files_)
        for (const auto& [pixels, entries] : files->byPixels)
            for (const auto& entry : entries) close(*entry);
}

// Os arquivos de uma pasta do pacote e das de dentro dela, sem seguir atalhos para outro lugar do disco.
void Packs::scan(const fs::path& folder, int depth, Files& to, size_t& seen) {
    WIN32_FIND_DATAW item;
    const HANDLE search = FindFirstFileW((folder / L"*").c_str(), &item);
    if (search == INVALID_HANDLE_VALUE) return;
    std::vector<std::wstring> folders, names;
    do {
        const std::wstring name = item.cFileName;
        if (name == L"." || name == L".." || item.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue;
        if (++seen > kMostFiles) break;
        (item.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? folders : names).push_back(name);
    } while (FindNextFileW(search, &item));
    FindClose(search);
    std::sort(folders.begin(), folders.end()), std::sort(names.begin(), names.end());
    for (const std::wstring& name : names) {
        FileName parsed;
        if (!parseName(name, parsed)) continue;
        std::vector<std::unique_ptr<Entry>>& same = to.byPixels[parsed.pixels];
        const auto twin = std::find_if(same.begin(), same.end(), [&](const auto& e) { return e->name.anyColors == parsed.anyColors && e->name.colors == parsed.colors; });
        if (twin != same.end()) {
            std::fprintf(stderr, "textures: %s: the same texture is in %s; this one is used\n", utf8(folder / name).c_str(), utf8((*twin)->file).c_str());
            continue;
        }
        same.push_back(std::make_unique<Entry>());
        same.back()->file = folder / name, same.back()->name = parsed;
    }
    if (depth < 6)
        for (const std::wstring& name : folders) scan(folder / name, depth + 1, to, seen);
}

void Packs::open(const fs::path& folder, const std::string& chosen) {
    WIN32_FIND_DATAW item;
    const HANDLE search = FindFirstFileW((folder / L"*").c_str(), &item);
    if (search == INVALID_HANDLE_VALUE) return;
    std::vector<std::wstring> names;
    do {
        const std::wstring name = item.cFileName;
        if (name != L"." && name != L".." && (item.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) == FILE_ATTRIBUTE_DIRECTORY) names.push_back(name);
    } while (FindNextFileW(search, &item));
    FindClose(search);
    std::sort(names.begin(), names.end());
    if (names.size() > kMostPacks) std::fprintf(stderr, "textures: there are %u packs; only the first %u are used\n", static_cast<unsigned>(names.size()), static_cast<unsigned>(kMostPacks)), names.resize(kMostPacks);
    for (const std::wstring& name : names) {
        Pack pack;
        pack.folder = utf8(name), pack.place = folder / name;
        describe(pack);
        found_.push_back(std::move(pack));
    }
    found_ = arrange(std::move(found_), chosen);
    for (Pack& pack : found_) {
        files_.push_back(std::make_unique<Files>());
        size_t seen = 0;
        scan(pack.place, 0, *files_.back(), seen);
        if (seen > kMostFiles) std::fprintf(stderr, "textures: %s has too many files; the ones past %u are left out\n", pack.folder.c_str(), static_cast<unsigned>(kMostFiles));
        for (const auto& [pixels, entries] : files_.back()->byPixels) pack.files += entries.size();
        std::printf("textures: pack %s, with %u images%s\n", pack.folder.c_str(), static_cast<unsigned>(pack.files), pack.on ? "" : " (off)");
    }
    for (size_t i = 0; i < found_.size(); ++i) files_[i]->pack = &found_[i];
    choose(chosen);
}

std::vector<Pack> Packs::arrange(std::vector<Pack> packs, const std::string& chosen) {
    // Os que ainda não foram escolhidos vêm antes, pela ordem que pedem: um pacote novo aparece logo.
    std::vector<std::pair<std::string, bool>> wanted;
    for (size_t at = 0; at <= chosen.size();) {
        const size_t end = std::min(chosen.find('|', at), chosen.size());
        const size_t first = chosen.find_first_not_of(" \t", at), last = chosen.find_last_not_of(" \t", end ? end - 1 : 0);
        if (first < end && last != std::string::npos && last >= first) {
            const bool off = chosen[first] == '*';
            wanted.push_back({chosen.substr(first + off, last + 1 - first - off), !off});
        }
        at = end + 1;
    }
    const auto place = [&](const Pack& pack) {
        const auto found = std::find_if(wanted.begin(), wanted.end(), [&](const auto& w) { return w.first == pack.folder; });
        return found == wanted.end() ? -1 : static_cast<int>(found - wanted.begin());
    };
    for (Pack& pack : packs)
        if (const int at = place(pack); at >= 0) pack.on = wanted[at].second;
    std::stable_sort(packs.begin(), packs.end(), [&](const Pack& a, const Pack& b) {
        const int first = place(a), second = place(b);
        return first != second ? first < second : first < 0 && a.order < b.order;
    });
    return packs;
}

std::string Packs::chosenText(const std::vector<Pack>& packs) {
    std::string out;
    for (const Pack& pack : packs) out += (out.empty() ? "" : " | ") + std::string(pack.on ? "" : "*") + pack.folder;
    return out;
}

void Packs::extractTo(const fs::path& folder) {
    extract_ = folder;
    std::error_code error;
    fs::create_directories(folder, error);
    if (!fs::exists(folder / "pack.json", error))
        std::ofstream(folder / "pack.json", std::ios::binary) << "{\n  \"name\": \"My Pack\",\n  \"author\": \"\",\n  \"version\": \"1.0\",\n  \"order\": 0\n}\n";
    generation_ = ++changes_;
}

void Packs::choose(const std::string& chosen) {
    active_.clear();
    std::vector<Pack> packs = found_;
    for (const Pack& pack : arrange(std::move(packs), chosen)) {
        const auto files = std::find_if(files_.begin(), files_.end(), [&](const auto& f) { return f->pack->folder == pack.folder; });
        if (pack.on && pack.files) active_.push_back(files->get());
        else
            for (const auto& [pixels, entries] : (*files)->byPixels)
                for (const auto& entry : entries) close(*entry);
    }
    generation_ = active_.empty() && extract_.empty() ? 0 : ++changes_;
}

// O pacote de cima manda; dentro dele, o arquivo com a paleta vale mais que o sem.
gs::PictureSource::Entry* Packs::find(const gs::TextureName& name) {
    const std::lock_guard lock(mutex_);
    for (const Files* const files : active_) {
        const auto found = files->byPixels.find(name.pixels);
        if (found == files->byPixels.end()) continue;
        Entry* any = nullptr;
        for (const auto& entry : found->second) {
            if (entry->state == Entry::bad) continue;
            if (entry->name.anyColors) any = entry.get();
            else if (entry->name.colors == name.colors) return entry.get();
        }
        if (any) return any;
    }
    return nullptr;
}

const gs::Picture* Packs::picture(Entry* entry) {
    const uint64_t now = GetTickCount64();
    std::unique_lock lock(mutex_);
    entry->used = now;
    if (entry->state == Entry::ready) return entry->picture;
    if (entry->state == Entry::bad) {  // o de um pacote mais abaixo pode servir
        generation_ = ++changes_;
        return nullptr;
    }
    if (entry->state == Entry::noRoom) wanted_ = std::max(wanted_, entry->bytes);
    if (wanted_ && now - trimmed_ > 250) trimmed_ = now, trim(now);
    if (entry->state == Entry::idle || (entry->state == Entry::noRoom && used_ + entry->bytes <= limit_)) {
        entry->state = Entry::asked;
        asked_.push_back(entry);
        lock.unlock();
        more_.notify_one();
    }
    return nullptr;
}

// Solta as que não aparecem há mais tempo até caber o que foi pedido. As que estão na tela ficam.
void Packs::trim(uint64_t now) {
    std::vector<Entry*> old;
    for (const auto& files : files_)
        for (const auto& [pixels, entries] : files->byPixels)
            for (const auto& entry : entries)
                if (entry->state == Entry::ready && now - entry->used > 1000) old.push_back(entry.get());
    std::sort(old.begin(), old.end(), [](const Entry* a, const Entry* b) { return a->used < b->used; });
    for (Entry* const entry : old) {
        if (used_ + wanted_ <= limit_) break;
        backend_.closePicture(std::exchange(entry->picture, nullptr));
        entry->state = Entry::idle, used_ -= entry->bytes, ++stats_.closed;
    }
    if (used_ + wanted_ > limit_ && !std::exchange(told_, true))
        std::fprintf(stderr, "textures: the ones on the screen go past the limit of %u MB; those that do not fit stay as in the game\n", static_cast<unsigned>(limit_ >> 20));
    wanted_ = 0;
}

void Packs::close(Entry& entry) {
    const std::lock_guard lock(mutex_);
    if (entry.state == Entry::asked && std::erase(asked_, &entry)) entry.state = Entry::idle;  // a que já está sendo aberta fica para trim()
    if (entry.state != Entry::ready) return;
    backend_.closePicture(std::exchange(entry.picture, nullptr));
    entry.state = Entry::idle, used_ -= entry.bytes;
}

bool Packs::wants(const gs::TextureName& name) { return !extract_.empty() && !taken_.contains(nameOf(name)); }

void Packs::take(const gs::TextureName& name, gs::TextureUse use, int width, int height, std::vector<uint32_t> rgba) {
    static constexpr const char* kFolders[] = {"hud", "scenery", "characters", "effects"};
    const std::string text = nameOf(name);
    if (!taken_.insert(text).second) return;
    // No console 128 é opaco; no arquivo, 255.
    for (uint32_t& pixel : rgba) pixel = (pixel & 0xFFFFFF) | std::min<uint32_t>(((pixel >> 24) * 255 + 64) / 128, 255) << 24;
    {
        const std::lock_guard lock(mutex_);
        drawings_.push_back({extract_ / kFolders[static_cast<int>(use)] / (text + ".png"), width, height, std::move(rgba)});
    }
    more_.notify_one();
}

void Packs::finish() {
    std::unique_lock lock(mutex_);
    less_.wait(lock, [&] { return drawings_.empty() && !busy_; });
}

void Packs::load(Entry& entry) {
    struct Fits final : Room {
        Packs& packs;
        Entry& entry;
        bool full = false, held = false;  // `held`: já está em used_; numa segunda vez, entry.bytes ainda é o da primeira
        Fits(Packs& packs, Entry& entry) : packs(packs), entry(entry) {}
        bool take(size_t bytes) override {
            const std::lock_guard lock(packs.mutex_);
            entry.bytes = bytes;
            full = packs.used_ + bytes > packs.limit_;
            if (!full) held = true, packs.used_ += bytes, packs.stats_.most = std::max(packs.stats_.most.load(), packs.used_);
            return !full;
        }
    } room(*this, entry);
    std::string wrong;
    const gs::Picture* picture = nullptr;
    try {
        gs::PictureData data;
        wrong = readPicture(entry.file, entry.name.dds, room, data);
        if (wrong.empty() && !room.full && !(picture = backend_.openPicture(data))) wrong = "the graphics card did not take it";
    } catch (const std::exception&) {  // num programa de 32 bits a memória acaba antes
        wrong = "not enough memory";
    }
    if (!wrong.empty()) std::fprintf(stderr, "textures: %s ignored: %s\n", utf8(entry.file).c_str(), wrong.c_str());
    const std::lock_guard lock(mutex_);
    if (picture) entry.picture = picture, entry.state = Entry::ready, ++stats_.loaded;
    else {
        if (room.held) used_ -= entry.bytes;
        entry.state = room.full ? Entry::noRoom : Entry::bad;
        if (!room.full) ++stats_.bad;
    }
}

void Packs::work() {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);  // o jogo continua enquanto isso
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (;;) {
        Entry* entry = nullptr;
        Drawing drawing;
        {
            std::unique_lock lock(mutex_);
            busy_ = false;
            less_.notify_all();
            more_.wait(lock, [&] { return closing_ || !asked_.empty() || !drawings_.empty(); });
            if (closing_) break;
            busy_ = true;
            if (!asked_.empty()) entry = asked_.front(), asked_.pop_front();
            else drawing = std::move(drawings_.front()), drawings_.pop_front();
        }
        if (entry) {
            load(*entry);
            continue;
        }
        std::error_code error;
        if (fs::exists(drawing.file, error)) continue;  // de outra vez; pode já ter sido mudado por quem faz o pacote
        fs::create_directories(drawing.file.parent_path(), error);
        if (writePng(drawing.file, drawing.width, drawing.height, drawing.rgba)) ++stats_.written;
        else std::fprintf(stderr, "textures: could not write %s\n", utf8(drawing.file).c_str());
    }
    CoUninitialize();
}

}  // namespace jlh::textures
