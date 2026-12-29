// Pacotes de texturas (README.md desta pasta): acha os arquivos, abre as imagens em outra thread, dentro de um limite de memória, e grava as texturas do
// jogo para quem faz um pacote. Os pacotes vêm da internet: nada do que está neles é dado como certo.
#pragma once

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "../graphics/gs_pictures.hpp"

namespace jlh::textures {

struct Pack {
    std::string folder;                 // o nome da pasta, que é a identidade do pacote
    std::filesystem::path place;
    std::string name, author, version;  // de pack.json, só com letras que a fonte do jogo tem
    int order = 0;
    bool on = true;
    size_t files = 0;
};

constexpr int kLargest = 4096;                        // de lado, em pontos
constexpr size_t kLargestFile = size_t{96} << 20;
constexpr size_t kMostPacks = 64, kMostFiles = 50000;  // por pacote, para os arquivos

// O nome de um arquivo: 16 algarismos hexadecimais dos pontos, e depois, se quiser, "-" e 8 da paleta, e "_" ou um espaço e qualquer coisa.
struct FileName {
    uint64_t pixels = 0;
    uint32_t colors = 0;
    bool anyColors = true;
    bool dds = false;
};
bool parseName(const std::wstring& name, FileName& out);
std::string nameOf(const gs::TextureName& name);

// A imagem de um arquivo, com os níveis menores; diz o que há de errado, ou nada. `bytes`: quanto ela ocupa na placa, já conhecido pelo começo do arquivo,
// e `room`, chamada com ele antes de abrir o resto, pode desistir.
struct Room {
    virtual ~Room() = default;
    virtual bool take(size_t bytes) = 0;
};
std::string readPicture(const std::filesystem::path& file, bool dds, Room& room, gs::PictureData& out);
bool writePng(const std::filesystem::path& file, int width, int height, const std::vector<uint32_t>& rgba);  // alfa até 255

class Packs final : public gs::PictureSource {
public:
    Packs(gs::Backend& backend, size_t limit);
    ~Packs() override;

    // Antes de começar. `chosen`: como em chosenText().
    void open(const std::filesystem::path& folder, const std::string& chosen);
    void extractTo(const std::filesystem::path& folder);

    // De quem mostra a lista; não mudam nada no desenho.
    static std::vector<Pack> arrange(std::vector<Pack> packs, const std::string& chosen);  // liga, desliga e põe em ordem
    static std::string chosenText(const std::vector<Pack>& packs);                         // "primeiro | *desligado": a ordem, com o de cima na frente
    const std::vector<Pack>& found() const { return found_; }                              // os que havia ao abrir, em ordem

    // Da thread do desenho.
    void choose(const std::string& chosen);
    bool listening() const override { return !found_.empty() || !extract_.empty(); }
    uint64_t generation() const override { return generation_; }
    Entry* find(const gs::TextureName& name) override;
    const gs::Picture* picture(Entry* entry) override;
    bool wants(const gs::TextureName& name) override;
    void take(const gs::TextureName& name, gs::TextureUse use, int width, int height, std::vector<uint32_t> rgba) override;

    void finish();  // espera o que falta gravar
    struct Stats {
        std::atomic<uint64_t> loaded{0}, bad{0}, closed{0}, written{0};
        std::atomic<size_t> most{0};  // bytes na placa ao mesmo tempo
    };
    const Stats& stats() const { return stats_; }

private:
    struct Files;  // de um pacote
    struct Loading;
    struct Drawing {  // a gravar
        std::filesystem::path file;
        int width, height;
        std::vector<uint32_t> rgba;
    };
    void scan(const std::filesystem::path& folder, int depth, Files& to, size_t& seen);
    void work();
    void load(Entry& entry);
    void trim(uint64_t now);
    void close(Entry& entry);

    gs::Backend& backend_;
    const size_t limit_;
    std::vector<Pack> found_;
    std::vector<std::unique_ptr<Files>> files_;    // de cada um de found_
    std::vector<Files*> active_;                   // os ligados, em ordem
    uint64_t generation_ = 0, changes_ = 0;
    std::filesystem::path extract_;
    std::unordered_set<std::string> taken_;
    uint64_t trimmed_ = 0;
    bool told_ = false;  // que a memória não basta

    std::mutex mutex_;  // do que segue e do estado de cada imagem
    std::condition_variable more_, less_;
    std::deque<Entry*> asked_;
    std::deque<Drawing> drawings_;
    size_t used_ = 0, wanted_ = 0;  // bytes na placa, e os que não couberam
    bool closing_ = false, busy_ = false;
    Stats stats_;
    std::thread thread_;
};

}  // namespace jlh::textures
