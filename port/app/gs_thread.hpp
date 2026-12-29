// O GS numa thread própria: o jogo deixa os pacotes numa fila e segue. A ordem é a mesma; só quem lê a imagem espera.
#pragma once

#include <atomic>
#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#include "../graphics/gs_core.hpp"
#include "between.hpp"
#include "gs_commands.hpp"

namespace jlh::app {

class GsThread {
public:
    explicit GsThread(gs::Gs& gs);
    ~GsThread();

    // Como em gs::Gs, mas só copia os dados para a fila.
    void transfer(unsigned path, const uint8_t* data, size_t size);
    void mesh(const gs::MeshPiece& piece);
    void write(uint32_t address, uint64_t value);
    void flush();
    // Roda `action` na thread do GS, depois do que já está na fila. `again`: também quando o mesmo quadro é desenhado de novo.
    void run(std::function<void(gs::Gs&)> action, bool again = false);
    // Espera a fila esvaziar; depois disso a memória de vídeo pode ser lida aqui.
    void wait();

    // Mais quadros do que passos do jogo: cada quadro fica guardado inteiro e é desenhado de novo, com tudo no caminho entre o anterior e ele.
    struct Smooth {
        double rate = 0;                            // imagens por segundo, na janela; 0: sem limite
        std::function<void(gs::Gs&, const gs::Region&, gs::Fit)> show;
        std::vector<float> shares;                  // sem janela: desenha cada quadro uma vez para cada um destes pontos, e não mostra
        bool byScreen = true;                       // `show` espera a tela, que tem esse ritmo; senão a espera é aqui
    };
    void startSmooth(Smooth smooth);
    void stopSmooth();
    bool smooth() const { return building_ != nullptr; }
    // O jogo acabou de desenhar um quadro, em `shown`. `time`: no relógio do Windows, quando ele termina (o começo do próximo). Só com startSmooth.
    void endFrame(const gs::Region& shown, gs::Fit fit, int64_t time);
    void setRate(double rate, bool byScreen) { rate_ = rate, byScreen_ = byScreen; }

    // Depois de wait().
    const Between::Stats& betweenStats() const { return between_.stats; }
    struct Shown {
        uint64_t images = 0, missed = 0;  // e as vezes em que a tela mudou sem uma nova
        double seconds = 0;
        double age = 0;                   // segundos, somados: quanto tempo antes de aparecer o jogo passou por aquele ponto
    };
    const Shown& shownStats() const { return shownStats_; }
    void* handle() { return thread_.native_handle(); }

private:
    using Kind = GsCommand::Kind;
    struct Frame {
        CommandList list;
        std::vector<std::unique_ptr<std::function<void(gs::Gs&)>>> actions;  // as da lista
        gs::Region shown{};
        gs::Fit fit;
        int64_t time = 0;
        bool whole = false;  // senão é só o que veio até uma espera
        bool last = false;   // stopSmooth
    };
    static constexpr size_t kCapacity = 16u << 20, kWakeEvery = 32u << 10;

    uint8_t* reserve(Kind kind, uint32_t size, uint64_t value);
    void publish();
    void work();
    void submit(bool whole, bool last);
    std::unique_ptr<Frame> take(bool wait);
    void giveBack(std::unique_ptr<Frame> frame);
    void draw(const Frame& frame, float share, bool first);
    void play();
    void perform(const GsCommand& command, bool first);

    gs::Gs& gs_;
    std::unique_ptr<uint8_t[]> storage_;
    uint8_t* ring_;
    // Bytes escritos e lidos desde o começo; a posição é o resto pela capacidade.
    size_t written_ = 0, announced_ = 0;
    alignas(64) std::atomic<size_t> ready_{0};
    alignas(64) std::atomic<size_t> done_{0};
    std::atomic<bool> stop_{false};
    std::unique_ptr<Frame> building_;               // só da thread do jogo
    Smooth smooth_;
    std::atomic<double> rate_{0};
    std::atomic<bool> byScreen_{true};
    Between between_;
    Shown shownStats_;
    std::deque<std::unique_ptr<Frame>> frames_, free_;  // prontos e para reutilizar
    size_t pending_ = 0;                                // quadros que ainda não foram desenhados nenhuma vez
    std::mutex mutex_;
    std::condition_variable more_, less_;
    std::thread thread_;
};

}  // namespace jlh::app
