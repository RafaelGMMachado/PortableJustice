// Faz de uma pasta com PNGs um pacote de texturas pronto (../README.md): cada imagem vira um DDS em BC7, com os níveis menores, que ocupa na placa de vídeo um
// quarto do que o PNG ocuparia. A pasta de origem só é lida; o pacote sai ao lado dela, e uma segunda vez só refaz o que mudou.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <objbase.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "../../platform/say.hpp"
#include "../../platform/windows_language.hpp"
#include "../packs.hpp"
#include "bc7.hpp"

namespace fs = std::filesystem;
using namespace jlh;

namespace {

constexpr int kDeepest = 6;  // pastas dentro de pastas, como em packs.cpp

struct Problem : std::runtime_error {
    using std::runtime_error::runtime_error;
};

std::string utf8(const std::wstring& text) {
    std::string out(static_cast<size_t>(WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr)), 0);
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), out.data(), static_cast<int>(out.size()), nullptr, nullptr);
    return out;
}

// O arquivo novo só toma o lugar do antigo depois de completo.
void writeFile(const fs::path& file, const std::string& data) {
    const fs::path part = fs::path(file) += L".parte";
    std::error_code error;
    if (!std::ofstream(part, std::ios::binary).write(data.data(), static_cast<std::streamsize>(data.size())).flush()) {
        fs::remove(part, error);
        throw Problem(say("cannot write ", "não consegui gravar ") + utf8(file.native()));
    }
    fs::rename(part, file, error);
    if (error) throw Problem(say("cannot write ", "não consegui gravar ") + utf8(file.native()));
}

std::string compressed(const gs::PictureData& in) {
    std::string out(148, 0);
    const auto word = [&](size_t at, uint32_t value) { std::memcpy(&out[at], &value, 4); };
    out.replace(0, 4, "DDS ");
    word(4, 124), word(8, 0x000A1007), word(12, static_cast<uint32_t>(in.height)), word(16, static_cast<uint32_t>(in.width));  // tem altura, largura, níveis e tamanho
    word(20, static_cast<uint32_t>(gs::PictureData::sizeOf(gs::PictureData::bc7, in.width, in.height))), word(28, static_cast<uint32_t>(in.levels));
    word(76, 32), word(80, 4), out.replace(84, 4, "DX10"), word(108, in.levels > 1 ? 0x00401008 : 0x1000);
    word(128, 98), word(132, 3), word(140, 1);  // BC7, imagem simples
    const uint8_t* from = in.bytes.data();
    for (int level = 0; level < in.levels; ++level) {
        const int width = std::max(in.width >> level, 1), height = std::max(in.height >> level, 1);
        for (int y = 0; y < height; y += 4)
            for (int x = 0; x < width; x += 4) {
                uint8_t block[64], packed[16];
                for (int i = 0; i < 16; ++i)  // nos níveis menores que um bloco, a borda se repete
                    std::memcpy(block + 4 * i, from + size_t{4} * (size_t{1} * std::min(y + i / 4, height - 1) * width + std::min(x + i % 4, width - 1)), 4);
                textures::packBlock(block, packed);
                out.append(reinterpret_cast<const char*>(packed), 16);
            }
        from += size_t{4} * width * height;
    }
    return out;
}

struct Anything final : textures::Room {
    bool take(size_t) override { return true; }
};

struct Job { fs::path from, to; bool dds; };
struct Count { std::atomic<size_t> made{0}, same{0}, plain{0}, bad{0}; };

// O arquivo do pacote fica com a data da imagem de onde veio: qualquer outra data, mais nova ou mais velha, é outra imagem.
bool upToDate(const fs::path& from, const fs::path& to) {
    std::error_code error;
    const auto made = fs::last_write_time(to, error);
    return !error && made == fs::last_write_time(from, error) && !error;
}
void sameDate(const fs::path& from, const fs::path& to) {
    std::error_code error;
    if (const auto date = fs::last_write_time(from, error); !error) fs::last_write_time(to, date, error);
}

// Devolve o que dizer, ou nada.
std::string make(const Job& job, Count& count) {
    fs::path other = job.to;
    if (!job.dds) other.replace_extension(L".png");
    std::error_code error;
    if (upToDate(job.from, job.to) || upToDate(job.from, other)) return ++count.same, "";
    gs::PictureData picture;
    Anything room;
    if (const std::string wrong = textures::readPicture(job.from, job.dds, room, picture); !wrong.empty()) return ++count.bad, wrong;
    fs::create_directories(job.to.parent_path(), error);
    if (job.dds || picture.width % 4 || picture.height % 4) {  // já está pronto, ou o formato não serve: vai como está
        fs::copy_file(job.from, other, fs::copy_options::overwrite_existing, error);
        if (error) return ++count.bad, say("cannot copy it", "não consegui copiar");
        sameDate(job.from, other);
        if (!job.dds) fs::remove(job.to, error);
        return ++count.plain, job.dds ? "" : say("stays a PNG: to be compressed, its sides must be multiples of 4", "vai como PNG: para comprimir, os lados têm de ser múltiplos de 4");
    }
    writeFile(job.to, compressed(picture));
    sameDate(job.from, job.to);
    fs::remove(other, error);
    return ++count.made, "";
}

std::string quoted(const std::string& text) {
    std::string out = "\"";
    for (const char c : text) {
        if (c == '"' || c == '\\') out += '\\';
        out += c;
    }
    return out + "\"";
}

int depthOf(const fs::path& inside) { return static_cast<int>(std::distance(inside.begin(), inside.end())) - 1; }

void talk(fs::path from) {
    std::error_code error;
    from = fs::absolute(from, error).lexically_normal();
    if (!from.has_filename()) from = from.parent_path();
    if (!fs::is_directory(from, error) || !from.has_filename()) throw Problem(say("drag a folder with the images, and not ", "arraste uma pasta com as imagens, e não ") + utf8(from.native()));
    const fs::path to = fs::path(from) += L"-pack";
    if (to.filename().native().size() > 5 && from.filename().native().ends_with(L"-pack")) throw Problem(say("that folder already is a finished pack", "essa pasta já é um pacote pronto"));

    std::vector<Job> jobs;
    size_t strange = 0, deep = 0;
    for (fs::recursive_directory_iterator at(from, fs::directory_options::skip_permission_denied, error), end; !error && at != end; at.increment(error)) {
        if (!at->is_regular_file(error)) continue;
        const fs::path inside = at->path().lexically_relative(from);
        textures::FileName name;
        if (_wcsicmp(inside.c_str(), L"pack.json") == 0) continue;
        if (!textures::parseName(inside.filename().native(), name)) {
            if (++strange <= 10) std::printf(say("Left out, because the name does not begin with the code of a texture: %s\n", "De fora, porque o nome não começa com o código de uma textura: %s\n"), utf8(inside.native()).c_str());
        } else if (depthOf(inside) > kDeepest) {
            if (++deep <= 10) std::printf(say("Left out, because the game does not look that many folders deep: %s\n", "De fora, porque o jogo não olha tantas pastas para dentro: %s\n"), utf8(inside.native()).c_str());
        } else {
            jobs.push_back({at->path(), (to / inside).replace_extension(L".dds"), name.dds});
        }
    }
    if (error) throw Problem(say("cannot read the whole folder: ", "não consegui ler a pasta toda: ") + utf8(from.native()));
    if (strange > 10) std::printf(say("... and %u more.\n", "... e mais %u.\n"), static_cast<unsigned>(strange - 10));
    // A mesma imagem em PNG e em DDS iria para o mesmo lugar: vale a que já está pronta.
    std::sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) { return a.to != b.to ? a.to < b.to : a.dds > b.dds; });
    jobs.erase(std::unique(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) { return a.to == b.to; }), jobs.end());
    if (jobs.empty()) throw Problem(say("there is no image with the name of a texture; they come from \"PortableJustice.exe --extract FOLDER\"", "não há nenhuma imagem com nome de textura; elas vêm de \"PortableJustice.exe --extract PASTA\""));
    fs::create_directories(to, error);
    if (error) throw Problem(say("cannot create ", "não consegui criar ") + utf8(to.native()));

    std::printf(say("%u images. It may take a few minutes.\n", "%u imagens. Pode levar alguns minutos.\n"), static_cast<unsigned>(jobs.size()));
    Count count;
    std::atomic<size_t> next{0}, done{0};
    std::mutex mutex;
    std::string broken;
    std::vector<std::thread> workers;
    // Quatro de cada vez: a maior imagem, aberta, ocupa uns 150 MB.
    for (unsigned i = 0; i < std::clamp(std::thread::hardware_concurrency(), 1u, 4u); ++i)
        workers.emplace_back([&] {
            const bool ready = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
            for (size_t at; (at = next++) < jobs.size();) {
                std::string note;
                try {
                    note = make(jobs[at], count);
                } catch (const std::exception& wrong) {  // disco cheio, por exemplo: não adianta seguir
                    const std::lock_guard lock(mutex);
                    broken = wrong.what(), next = jobs.size();
                    break;
                }
                const std::lock_guard lock(mutex);
                if (!note.empty()) std::printf("%s: %s\n", utf8(jobs[at].from.lexically_relative(from).native()).c_str(), note.c_str());
                if (++done % 100 == 0) std::printf(say("%u of %u\n", "%u de %u\n"), static_cast<unsigned>(done.load()), static_cast<unsigned>(jobs.size())), std::fflush(stdout);
            }
            if (ready) CoUninitialize();
        });
    for (std::thread& worker : workers) worker.join();
    if (!broken.empty()) throw Problem(broken);

    if (const fs::path own = from / L"pack.json"; fs::exists(own, error)) fs::copy_file(own, to / L"pack.json", fs::copy_options::overwrite_existing, error);
    else if (!fs::exists(to / L"pack.json", error))
        writeFile(to / L"pack.json", "{ \"name\": " + quoted(utf8(from.filename().native())) + ", \"author\": \"\", \"version\": \"1.0\" }\n");
    if (error) throw Problem(say("cannot write pack.json", "não consegui gravar pack.json"));

    // O que ficou de uma vez anterior e já não tem de onde vir. Não apaga: pode ser de quem fez o pacote.
    size_t left = 0;
    for (fs::recursive_directory_iterator at(to, error), end; !error && at != end; at.increment(error)) {
        if (!at->is_regular_file(error) || at->path() == to / L"pack.json") continue;
        const fs::path inside = at->path().lexically_relative(to);
        if (!fs::exists(from / inside, error) && !fs::exists((from / inside).replace_extension(L".png"), error) && ++left <= 10)
            std::printf(say("In the pack, but not in your folder (delete it if you do not want it any more): %s\n", "No pacote, mas não na pasta de origem (apague se não quiser mais): %s\n"), utf8(inside.native()).c_str());
    }
    std::printf(say("\nDone: %s\n%u compressed, %u as they were, %u that did not change, %u with a problem.\n", "\nPronto: %s\n%u comprimidas, %u como estavam, %u que não mudaram, %u com problema.\n"), utf8(to.native()).c_str(), static_cast<unsigned>(count.made.load()),
                static_cast<unsigned>(count.plain.load()), static_cast<unsigned>(count.same.load()), static_cast<unsigned>(count.bad.load() + strange + deep));
    std::printf("%s", say("To use it, copy that folder into \"textures\", next to the game. The name and the author are in pack.json.\n"
                          "Before you share it, keep only the images that you changed: the others belong to the game.\n",
                          "Para usar, copie essa pasta para dentro de \"textures\", ao lado do jogo. O nome e o autor ficam em pack.json.\n"
                          "Antes de distribuir, deixe só as imagens que você mudou: as outras são do jogo.\n"));
    if (count.bad) throw Problem(say("some images were left out (see above)", "algumas imagens ficaram de fora (veja acima)"));
}

}  // namespace

int main() {
    SetConsoleOutputCP(CP_UTF8);
    g_portuguese = windowsInPortuguese();
    int words = 0, result = 0;
    wchar_t** const word = CommandLineToArgvW(GetCommandLineW(), &words);
    try {
        if (words < 2) throw Problem(say("drag the folder with the PNG images onto this program", "arraste para cima deste programa a pasta com as imagens PNG"));
        talk(word[1]);
    } catch (const std::exception& error) {
        std::printf(say("\nIt did not work: %s.\n", "\nNão deu certo: %s.\n"), error.what());
        result = 1;
    }
    std::fflush(stdout);
    DWORD other, mode;
    const HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    if (GetConsoleMode(in, &mode) && GetConsoleProcessList(&other, 1) == 1) {  // aberto pelo Explorer: a janela fecharia
        std::printf("%s", say("\nPress Enter to close.\n", "\nAperte Enter para fechar.\n"));
        wchar_t text[8];
        DWORD read;
        ReadConsoleW(in, text, 8, &read, nullptr);
    }
    return result;
}
