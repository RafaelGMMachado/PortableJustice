// Traz para o port os saves de um cartão de memória do PCSX2 (.ps2) ou de outra pasta de saves. Os arquivos do save são os mesmos dos dois lados:
// um índice (BASLUS-21304), seis espaços (slot0.bin a slot5.bin) e o ícone. A origem só é lida. Antes da primeira gravação, a pasta de saves inteira
// é copiada para "backup".
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include <tlhelp32.h>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "../app/settings.hpp"
#include "../platform/say.hpp"
#include "../platform/windows_language.hpp"
#include "old_saves.hpp"

namespace fs = std::filesystem;
using jlh::say;

namespace {

using Bytes = std::vector<uint8_t>;
using Save = std::map<std::string, Bytes>;  // os arquivos de uma pasta de save

constexpr const char* kName = "BASLUS-21304";
constexpr int kSlots = 6;
constexpr size_t kEntry = 0x34, kData = 0xD000, kSlotSize = kData + 4;

struct Problem : std::runtime_error {
    using std::runtime_error::runtime_error;
};

std::wstring wide(const std::string& text) {
    std::wstring result(MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0), 0);
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), static_cast<int>(result.size()));
    return result;
}
std::string utf8(const fs::path& path) {
    const std::u8string text = path.u8string();
    return {text.begin(), text.end()};
}

Bytes readFile(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw Problem(say("cannot open ", "não consegui abrir ") + utf8(path));
    return {std::istreambuf_iterator<char>(in), {}};
}

// O arquivo novo só toma o lugar do antigo depois de completo.
void writeFile(const fs::path& path, const Bytes& data) {
    const fs::path part = fs::path(path) += ".new";
    std::ofstream out(part, std::ios::binary);
    out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
    out.close();
    std::error_code error;
    if (out) fs::rename(part, path, error);
    if (!out || error) {
        std::error_code ignored;
        fs::remove(part, ignored);
        throw Problem(say("cannot write ", "não consegui gravar ") + utf8(path));
    }
}

// --- o cartão do PS2 ------------------------------------------------------------------------------------------------------------------------------
class Card {
public:
    explicit Card(Bytes data) : data_(std::move(data)) {
        constexpr char kMark[] = "Sony PS2 Memory Card Format ";
        if (data_.size() < 0x154 || std::memcmp(data_.data(), kMark, sizeof kMark - 1)) throw Problem(say("this file is not a formatted PS2 memory card", "este arquivo não é um cartão de memória formatado do PS2"));
        page_ = at<uint16_t>(0x28), pages_ = at<uint16_t>(0x2A), clusters_ = at<uint32_t>(0x30), first_ = at<uint32_t>(0x34), root_ = at<uint32_t>(0x3C);
        if (page_ < 512 || page_ > 4096 || page_ % 512 || !pages_ || pages_ > 16 || !clusters_ || clusters_ > 1u << 20) throw Problem(say("the header of the card is damaged", "o cabeçalho do cartão está estragado"));
        // Com ou sem os bytes de correção de erro no fim de cada página: os dois tipos existem no PCSX2.
        const uint64_t all = uint64_t{clusters_} * pages_, spare = page_ / 32;
        if (data_.size() >= all * (page_ + spare)) raw_ = page_ + static_cast<uint32_t>(spare);
        else if (data_.size() >= all * page_) raw_ = page_;
        else throw Problem(say("the file of the card is incomplete", "o arquivo do cartão está incompleto"));
    }

    Save folder(const std::string& wanted) const {
        const Bytes root = chain(root_, 512);
        for (const Entry& entry : list(root_, value(root, 4)))
            if (entry.folder && entry.name == wanted) {
                Save save;
                for (const Entry& file : list(entry.cluster, entry.size))
                    if (!file.folder) save[file.name] = chain(file.cluster, file.size);
                return save;
            }
        return {};
    }

private:
    struct Entry {
        std::string name;
        bool folder;
        uint32_t size, cluster;
    };

    template <typename T>
    T at(size_t offset) const {
        T result;
        std::memcpy(&result, &data_[offset], sizeof result);
        return result;
    }
    static uint32_t value(const Bytes& bytes, size_t offset) {
        uint32_t result;
        if (offset + 4 > bytes.size()) throw Problem(say("the card is damaged", "o cartão está estragado"));
        std::memcpy(&result, &bytes[offset], 4);
        return result;
    }
    Bytes cluster(uint32_t number) const {
        if (number >= clusters_) throw Problem(say("the card is damaged", "o cartão está estragado"));
        Bytes result;
        for (uint32_t i = 0; i < pages_; ++i) {
            const auto from = data_.begin() + static_cast<ptrdiff_t>((uint64_t{number} * pages_ + i) * raw_);
            result.insert(result.end(), from, from + page_);
        }
        return result;
    }
    uint32_t next(uint32_t number) const {  // pela tabela de dois níveis
        const uint32_t per = page_ * pages_ / 4, table = number / per / per;
        if (table >= 32) throw Problem(say("the card is damaged", "o cartão está estragado"));
        return value(cluster(value(cluster(at<uint32_t>(0x50 + 4 * table)), number / per % per * 4)), number % per * 4);
    }
    Bytes chain(uint32_t number, size_t size) const {
        if (size > data_.size()) throw Problem(say("the card is damaged", "o cartão está estragado"));
        Bytes result;
        while (result.size() < size) {
            if (number >= clusters_) throw Problem(say("the card is damaged", "o cartão está estragado"));
            const Bytes part = cluster(first_ + number);
            result.insert(result.end(), part.begin(), part.end());
            if (result.size() >= size) break;
            const uint32_t after = next(number);
            if (after == 0xFFFFFFFF || !(after & 0x80000000)) throw Problem(say("a file in the card is incomplete", "um arquivo do cartão está incompleto"));
            number = after & 0x7FFFFFFF;
        }
        result.resize(size);
        return result;
    }
    std::vector<Entry> list(uint32_t number, uint32_t count) const {
        if (count > 4096) throw Problem(say("the card is damaged", "o cartão está estragado"));
        const Bytes all = chain(number, count * size_t{512});
        std::vector<Entry> result;
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t mode = value(all, 512 * i);
            const char* const name = reinterpret_cast<const char*>(&all[512 * i + 0x40]);
            const std::string text(name, strnlen(name, 32));
            if ((mode & 0x8000) && text != "." && text != "..") result.push_back({text, (mode & 0x20) != 0, value(all, 512 * i + 4), value(all, 512 * i + 0x10)});
        }
        return result;
    }

    Bytes data_;
    uint32_t page_, pages_, clusters_, first_, root_, raw_;
};

// --- os espaços -----------------------------------------------------------------------------------------------------------------------------------
std::string slotName(int slot) { return "slot" + std::to_string(slot) + ".bin"; }

// O jogo soma os bytes, com sinal, e guarda a soma no fim.
bool soundSlot(const Bytes& data) {
    if (data.size() != kSlotSize) return false;
    int32_t sum = 0, kept;
    for (size_t i = 0; i < kData; ++i) sum += static_cast<int8_t>(data[i]);
    std::memcpy(&kept, &data[kData], 4);
    return sum == kept;
}

const uint8_t* entryOf(const Save& save, int slot) { return &save.at(kName)[kEntry * slot]; }
bool emptySlot(const Save& save, int slot) { return entryOf(save, slot)[0x10] != 0; }
bool goodSave(const Save& save) { return save.count(kName) && save.at(kName).size() == kEntry * kSlots; }

std::string describe(const Save& save, int slot) {
    static const char* const kHeroes[] = {"Superman", "Martian Manhunter", "Batman", "Wonder Woman", "Flash", "Green Lantern", "Zatanna", "Green Lantern (Kyle)", "Green Lantern (Hal)",
                                          "Green Arrow", "Aquaman", "Hawkgirl", "Huntress", "Supergirl", "Black Canary"};
    static const char* const kLevels[] = {"Easy", "Medium", "Hard", "Elite", "Superhero"};
    if (emptySlot(save, slot)) return say("empty", "vazio");
    const uint8_t* const at = entryOf(save, slot);
    const std::string level(reinterpret_cast<const char*>(at), strnlen(reinterpret_cast<const char*>(at), 16));
    const auto hero = [](uint8_t id) { return id < std::size(kHeroes) ? std::string(kHeroes[id]) : "?"; };
    unsigned episode = 0, part = 0;
    char piece = 0;
    const int known = std::sscanf(level.c_str(), "e%ul%u%c", &episode, &part, &piece);
    std::string text = known >= 2 ? say("episode ", "episódio ") + std::to_string(episode) + say(", level ", ", fase ") + std::to_string(part) + (known > 2 ? std::string("-") + static_cast<char>(piece - 'a' + 'A') : "") : level;
    text += ", " + hero(at[0x11]) + say(" and ", " e ") + hero(at[0x12]);
    if (at[0x13] >= 1 && at[0x13] <= std::size(kLevels)) text += std::string(", ") + kLevels[at[0x13] - 1];
    return text + (save.count(slotName(slot)) && soundSlot(save.at(slotName(slot))) ? "" : say("  [DAMAGED]", "  [ESTRAGADO]"));
}

void show(const Save& save) {
    for (int i = 0; i < kSlots; ++i) std::printf("  %d. %s\n", i + 1, describe(save, i).c_str());
}

Save fromFolder(fs::path folder) {
    std::error_code error;
    if (fs::is_directory(folder / kName, error)) folder /= kName;
    Save save;
    if (!fs::is_regular_file(folder / kName, error)) return save;
    for (const auto& file : fs::directory_iterator(folder, error))
        if (file.is_regular_file(error) && file.file_size(error) < 1 << 20 && file.path().extension() != ".new") save[utf8(file.path().filename())] = readFile(file.path());
    return save;
}

Save fromAnywhere(const fs::path& path) {
    std::error_code error;
    Save save;
    if (fs::is_directory(path, error)) save = fromFolder(path);
    else if (!fs::is_regular_file(path, error)) throw Problem(say("cannot find ", "não achei ") + utf8(path));
    else if (path.filename() == kName) save = fromFolder(path.parent_path());
    else save = Card(readFile(path)).folder(kName);
    if (save.empty()) throw Problem(say("there is no save of Justice League Heroes (USA version, BASLUS-21304) here", "não há save do Justice League Heroes (versão americana, BASLUS-21304) aqui"));
    if (!goodSave(save)) throw Problem(say("the save in here is incomplete", "o save daqui está incompleto"));
    return save;
}

// --- o lado do port -------------------------------------------------------------------------------------------------------------------------------
fs::path programFolder() {
    std::wstring name(32768, 0);
    name.resize(GetModuleFileNameW(nullptr, name.data(), static_cast<DWORD>(name.size())));
    return fs::path(name).parent_path();
}

// A pasta que o jogo ao lado usa, pelo mesmo arquivo de configuração: tudo o que ele grava fica em recompdata. O que uma versão anterior deixou ao
// lado do programa passa para lá antes, como o jogo faz: senão, o que se traz aqui esconderia os saves de antes.
fs::path savesOfTheGame(const fs::path& data = {}) {
    std::error_code error;
    const fs::path here = data.empty() ? jlh::dataFolder(programFolder()) : data;
    if ((data.empty() || fs::equivalent(here, jlh::dataFolder(programFolder()), error)) && !jlh::bringData(programFolder(), jlh::dataFolder(programFolder()))) throw Problem(say("could not copy your files to ", "não consegui copiar os seus arquivos para ") + utf8(here));
    const fs::path file = here / (fs::exists(here / "settings.txt", error) || !fs::exists(here / "configuracao.txt", error) ? "settings.txt" : "configuracao.txt");
    jlh::app::Settings settings;
    if (fs::exists(file, error)) {
        const Bytes data = readFile(file);
        if (const std::string wrong = jlh::app::parseSettings(std::string(data.begin(), data.end()), settings); !wrong.empty()) throw Problem(say("there is an error in ", "há um erro em ") + utf8(file.filename()) + ", " + wrong);
    }
    if (settings.saves.empty()) return here / "saves";
    const fs::path in = here / fs::path(wide(settings.saves)), by = programFolder() / fs::path(wide(settings.saves));
    return !fs::exists(in, error) && fs::exists(by, error) ? by : in;
}

// O jogo guarda a lista de saves na memória e gravaria por cima.
bool gameIsOpen() {
    const HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W item{};
    item.dwSize = sizeof item;
    bool open = false;
    for (BOOL more = Process32FirstW(all, &item); more && !open; more = Process32NextW(all, &item)) {
        if (item.th32ProcessID == GetCurrentProcessId()) continue;
        const HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, item.th32ProcessID);
        if (!process) continue;
        std::wstring name(32768, 0);
        DWORD size = static_cast<DWORD>(name.size());
        std::error_code error;
        if (QueryFullProcessImageNameW(process, 0, name.data(), &size)) {
            name.resize(size);
            open = fs::equivalent(fs::path(name).parent_path(), programFolder(), error);
        }
        CloseHandle(process);
    }
    CloseHandle(all);
    return open;
}

Save blank(const Save& icons) {
    Save save;
    Bytes index(kEntry * kSlots, 0);
    for (int i = 0; i < kSlots; ++i) {
        std::memcpy(&index[kEntry * i], "empty", 5);
        index[kEntry * i + 0x10] = 1;
        save[slotName(i)] = Bytes(kSlotSize, 0);
    }
    save[kName] = index;
    for (const char* name : {"icon.sys", "ps2icon.ico"}) {
        if (!icons.count(name)) throw Problem(std::string(say("this file is missing: ", "falta o arquivo ")) + name + say("", " na origem"));
        save[name] = icons.at(name);
    }
    return save;
}

void backup(const fs::path& root) {
    std::error_code error;
    if (!fs::exists(root / kName, error)) return;
    const std::time_t now = std::time(nullptr);
    char text[64];
    std::strftime(text, sizeof text, "import %Y-%m-%d %Hh%Mm%S", std::localtime(&now));
    fs::path to = root / "backup" / text;
    for (int i = 2; fs::exists(to, error); ++i) to = root / "backup" / (std::string(text) + " " + std::to_string(i));
    fs::create_directories(to, error);
    if (!error) fs::copy(root / kName, to / kName, fs::copy_options::recursive, error);
    if (error) throw Problem(say("cannot make the backup; nothing was changed", "não consegui fazer a cópia de segurança; nada foi mudado"));
    std::printf(say("Backup in %s\n", "Cópia de segurança em %s\n"), utf8(to).c_str());
}

// --- a conversa -----------------------------------------------------------------------------------------------------------------------------------
std::string ask(const char* question) {
    std::printf("%s", question);
    std::fflush(stdout);
    const HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    std::string line;
    if (GetConsoleMode(in, &mode)) {
        wchar_t text[4096];
        DWORD count = 0;
        if (!ReadConsoleW(in, text, 4096, &count, nullptr) || !count) throw Problem(say("cancelled", "cancelado"));
        line = utf8(fs::path(std::wstring(text, count)));
    } else if (!std::getline(std::cin, line)) throw Problem(say("cancelled", "cancelado"));
    while (!line.empty() && std::strchr("\r\n \"", line.back())) line.pop_back();
    line.erase(0, std::min(line.find_first_not_of(" \""), line.size()));
    return line;
}

int askSlot(const char* question) {  // -1: sair
    for (;;) {
        const std::string text = ask(question);
        if (text.empty() || text == "0") return -1;
        if (text.size() == 1 && text[0] >= '1' && text[0] <= '0' + kSlots) return text[0] - '1';
        std::printf(say("Type a number from 1 to %d, or 0 to leave.\n", "Escreva um número de 1 a %d, ou 0 para sair.\n"), kSlots);
    }
}

void talk(const fs::path& given) {
    const fs::path root = savesOfTheGame(), folder = root / kName, usual = jlh::oldSaves();
    std::error_code error;
    fs::path from = given;
    if (from.empty()) {
        const bool other = fs::exists(usual / kName / kName, error) && !fs::equivalent(usual, root, error);
        std::printf("%s", say("Drag the memory card of PCSX2 (.ps2 file) into this window and press Enter.\n", "Arraste para esta janela o cartão de memória do PCSX2 (arquivo .ps2) e aperte Enter.\n"));
        if (other) std::printf(say("Or just press Enter to bring the saves from %s\n", "Ou só aperte Enter para trazer os saves de %s\n"), utf8(usual).c_str());
        const std::string text = ask("> ");
        if (text.empty() && !other) return;
        from = text.empty() ? usual : fs::path(wide(text));
    }
    const Save source = fromAnywhere(from);
    Save mine = fromFolder(folder);
    const bool fresh = mine.empty();
    if (fresh && fs::exists(folder, error) && !fs::is_empty(folder, error)) throw Problem(say("the folder ", "a pasta ") + utf8(folder) + say(" has files, but not the list of the saves; nothing was changed", " tem arquivos, mas não a lista dos saves; nada foi mudado"));
    if (fresh) mine = blank(source);
    if (!goodSave(mine)) throw Problem(say("the saves of the game are incomplete in ", "os saves do jogo estão incompletos em ") + utf8(folder));
    std::printf(say("\nSaves in %s:\n", "\nSaves de %s:\n"), utf8(from).c_str());
    show(source);
    bool any = false, kept = false;
    for (int i = 0; i < kSlots; ++i) any |= !emptySlot(source, i);
    if (!any) return void(std::printf("%s", say("\nAll the slots in here are empty.\n", "\nTodos os espaços daqui estão vazios.\n")));
    for (;;) {
        const int what = askSlot(say("\nWhich one to bring? (0 leaves) ", "\nQual trazer? (0 sai) "));
        if (what < 0) return;
        if (emptySlot(source, what) || !source.count(slotName(what)) || !soundSlot(source.at(slotName(what)))) {
            std::printf("%s", say("That slot is empty or damaged.\n", "Esse espaço está vazio ou estragado.\n"));
            continue;
        }
        std::printf("%s", say("\nYour saves in the game:\n", "\nSeus saves no jogo:\n"));
        show(mine);
        const int where = askSlot(say("\nIn which slot to put it? (0 leaves) ", "\nEm que espaço gravar? (0 sai) "));
        if (where < 0) return;
        if (!emptySlot(mine, where)) {
            const std::string sure = ask(say("That slot already has a save, which will be replaced. Go on? (y/n) ", "Esse espaço já tem um save, que será substituído. Continuar? (s/n) "));
            if (sure.empty() || !std::strchr("sSyY", sure[0])) continue;
        }
        if (gameIsOpen()) {
            std::printf("%s", say("The game is open. Close it and try again.\n", "O jogo está aberto. Feche-o e tente de novo.\n"));
            continue;
        }
        if (!kept) backup(root), kept = true;
        mine[slotName(where)] = source.at(slotName(what));
        std::memcpy(&mine[kName][kEntry * where], entryOf(source, what), kEntry);
        fs::create_directories(folder, error);
        // A lista por último: se algo falhar antes dela, o jogo continua vendo o que via.
        if (!fs::exists(folder / kName, error))
            for (const auto& [name, data] : mine)
                if (name != kName) writeFile(folder / name, data);
        writeFile(folder / slotName(where), mine[slotName(where)]);
        writeFile(folder / kName, mine[kName]);
        std::printf(say("Done: it is in slot %d.\n", "Pronto: gravado no espaço %d.\n"), where + 1);
    }
}

// A etapa de instalação do RecompLauncher (recomplauncher.json, "prepare"): sem janela e sem perguntas, e de novo a cada versão. Os saves do cartão
// entram todos, nos mesmos espaços, e só num jogo que ainda não tem nenhum: o progresso de quem joga não é substituído.
int setup(const fs::path& card, fs::path data) {
    if (data.empty()) {
        const wchar_t* const given = _wgetenv(L"RECOMPLAUNCHER_DATA");
        data = given ? fs::path(given) : jlh::dataFolder(programFolder());
    }
    // O arquivo de "prepare.done" diz ao launcher que a etapa terminou.
    const auto done = [&](const char* text) {
        std::error_code error;
        fs::create_directories(data, error);
        std::ofstream(data / "setup.done") << text << '\n';
        return std::printf("progress 1 %s\n", text), 0;
    };
    if (card.empty()) return done("No memory card to import");
    try {
        const fs::path root = savesOfTheGame(data), folder = root / kName;
        std::error_code error;
        const Save mine = fromFolder(folder);
        bool taken = mine.empty() && fs::exists(folder, error) && !fs::is_empty(folder, error);  // arquivos sem a lista: não é nossa para mexer
        for (int i = 0; !mine.empty() && i < kSlots; ++i) taken |= !emptySlot(mine, i);
        if (taken) return done("Your saves stay as they are");
        const Save source = fromAnywhere(card);
        Save fresh = blank(source);
        int count = 0;
        for (int i = 0; i < kSlots; ++i) {
            if (emptySlot(source, i) || !source.count(slotName(i)) || !soundSlot(source.at(slotName(i)))) continue;
            fresh[slotName(i)] = source.at(slotName(i));
            std::memcpy(&fresh[kName][kEntry * i], entryOf(source, i), kEntry);
            ++count;
        }
        if (!count) return done("No saves on that memory card");
        if (gameIsOpen()) throw Problem("the game is open; close it and try again");
        if (!mine.empty()) backup(root);
        fs::create_directories(folder, error);
        for (const auto& [name, bytes] : fresh)  // a lista por último
            if (name != kName) writeFile(folder / name, bytes);
        writeFile(folder / kName, fresh[kName]);
        return done((std::to_string(count) + " save(s) imported").c_str());
    } catch (const std::exception& error) {
        std::printf("wrong-input memcard %s\n", error.what());
        return 1;
    }
}

}  // namespace

int main() {
    SetConsoleOutputCP(CP_UTF8);
    jlh::g_portuguese = jlh::windowsInPortuguese();
    int count = 0;
    wchar_t** const words = CommandLineToArgvW(GetCommandLineW(), &count);
    int result = 0;
    if (count > 1 && std::wstring(words[1]) == L"--setup") {
        fs::path card, data;
        for (int i = 2; i < count; ++i) {
            const std::wstring word = words[i];
            if (word.starts_with(L"--card=")) card = word.substr(7);
            else if (word.starts_with(L"--data=")) data = word.substr(7);
        }
        return setup(card, data);
    }
    try {
        talk(count > 1 ? fs::path(words[1]) : fs::path());
    } catch (const std::exception& error) {
        std::printf(say("\nIt did not work: %s.\n", "\nNão deu certo: %s.\n"), error.what());
        result = 1;
    }
    DWORD other, mode;
    if (GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode) && GetConsoleProcessList(&other, 1) == 1) {  // aberto com dois cliques: a janela fecharia
        std::printf("%s", say("\nPress Enter to close.\n", "\nAperte Enter para fechar.\n"));
        wchar_t text[8];
        DWORD read;
        ReadConsoleW(GetStdHandle(STD_INPUT_HANDLE), text, 8, &read, nullptr);
    }
    return result;
}
