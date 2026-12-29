#include "gs_thread.hpp"

#include <algorithm>
#include <cstring>
#include <cmath>
#include <exception>

#include "console.hpp"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace jlh::app {

GsThread::GsThread(gs::Gs& gs) : gs_(gs), storage_(new uint8_t[kCapacity + 16]) {
    ring_ = storage_.get() + (-reinterpret_cast<intptr_t>(storage_.get()) & 15);
    thread_ = std::thread([this] {
        try {
            work();
        } catch (const std::exception& error) {
            fail("GS: %s", error.what());
        }
    });
}

GsThread::~GsThread() {
    if (building_) stopSmooth();
    publish();
    {
        const std::lock_guard lock(mutex_);
        stop_ = true;
    }
    more_.notify_one();
    thread_.join();
}

// Espaço para um registro; os dados vão para o endereço devolvido.
uint8_t* GsThread::reserve(Kind kind, uint32_t size, uint64_t value) {
    if (building_) return building_->list.add(kind, size, value);
    const size_t whole = GsCommand{kind, size, value}.whole();
    const auto room = [&](size_t bytes) {
        if (written_ + bytes - done_ <= kCapacity) return;
        publish();
        std::unique_lock lock(mutex_);
        less_.wait(lock, [&] { return written_ + bytes - done_ <= kCapacity; });
    };
    if (const size_t left = kCapacity - written_ % kCapacity; left < whole) {
        room(left);
        const GsCommand skip{GsCommand::kSkip, static_cast<uint32_t>(left - sizeof(GsCommand)), 0};
        std::memcpy(ring_ + written_ % kCapacity, &skip, sizeof skip);
        written_ += left;
    }
    room(whole);
    uint8_t* const at = ring_ + written_ % kCapacity;
    const GsCommand header{kind, size, value};
    std::memcpy(at, &header, sizeof header);
    written_ += whole;
    return at + sizeof header;
}

void GsThread::publish() {
    if (announced_ == written_) return;
    {
        const std::lock_guard lock(mutex_);
        announced_ = written_, ready_ = written_;
    }
    more_.notify_one();
}

void GsThread::transfer(unsigned path, const uint8_t* data, size_t size) {
    while (size) {
        const uint32_t part = static_cast<uint32_t>(std::min<size_t>(size, 1u << 20));
        std::memcpy(reserve(GsCommand::kTransfer, part, path), data, part);
        data += part, size -= part;
        if (written_ - announced_ >= kWakeEvery) publish();
    }
}

void GsThread::mesh(const gs::MeshPiece& piece) {
    const auto& [run, matrices, matrixCount, vertices, count] = piece;
    const size_t second = sizeof run + matrixCount * sizeof *matrices;
    uint8_t* const at = reserve(GsCommand::kMesh, static_cast<uint32_t>(second + count * sizeof *vertices), count | static_cast<uint64_t>(matrixCount) << 32);
    std::memcpy(at, &run, sizeof run), std::memcpy(at + sizeof run, matrices, matrixCount * sizeof *matrices), std::memcpy(at + second, vertices, count * sizeof *vertices);
    if (written_ - announced_ >= kWakeEvery) publish();
}

void GsThread::write(uint32_t address, uint64_t value) { std::memcpy(reserve(GsCommand::kWrite, 4, value), &address, 4); }

void GsThread::flush() {
    reserve(GsCommand::kFlush, 0, 0);
    publish();
}

void GsThread::run(std::function<void(gs::Gs&)> action, bool again) {
    auto kept = std::make_unique<std::function<void(gs::Gs&)>>(std::move(action));
    reserve(GsCommand::kRun, 0, reinterpret_cast<uintptr_t>(kept.get()) | static_cast<uint64_t>(again) << 32);
    if (building_) building_->actions.push_back(std::move(kept));
    else kept.release();  // work() apaga
    publish();
}

void GsThread::wait() {
    if (building_) {
        submit(false, false);
        std::unique_lock lock(mutex_);
        return less_.wait(lock, [&] { return !pending_; });
    }
    publish();
    std::unique_lock lock(mutex_);
    less_.wait(lock, [&] { return done_ == written_; });
}

void GsThread::perform(const GsCommand& command, bool first) {
    const uint8_t* const data = command.data();
    switch (command.kind) {
        case GsCommand::kSkip: break;
        case GsCommand::kTransfer: gs_.transfer(static_cast<unsigned>(command.value), data, command.size); break;
        case GsCommand::kWrite: {
            uint32_t address;
            std::memcpy(&address, data, 4);
            gs_.write(address, command.value);
            break;
        }
        case GsCommand::kFlush: gs_.flush(); break;
        case GsCommand::kMesh: {
            const auto* const run = reinterpret_cast<const gs::MeshRun*>(data);
            const auto* const matrices = reinterpret_cast<const gs::MeshMatrix*>(run + 1);
            const size_t matrixCount = static_cast<size_t>(command.value >> 32);
            gs_.mesh({*run, matrices, matrixCount, reinterpret_cast<const gs::MeshVertex*>(matrices + matrixCount), static_cast<size_t>(command.value & 0xFFFFFFFF)});
            break;
        }
        case GsCommand::kRun:
            if (first || command.value >> 32) (*reinterpret_cast<std::function<void(gs::Gs&)>*>(static_cast<uintptr_t>(command.value & 0xFFFFFFFF)))(gs_);
            break;
    }
}

void GsThread::startSmooth(Smooth smooth) {
    wait();
    setRate(smooth.rate, smooth.byScreen);
    smooth_ = std::move(smooth);
    building_ = std::make_unique<Frame>();
}

void GsThread::stopSmooth() {
    submit(false, true);
    building_.reset();
    std::unique_lock lock(mutex_);
    less_.wait(lock, [&] { return !pending_; });
    free_.clear();
}

void GsThread::endFrame(const gs::Region& shown, gs::Fit fit, int64_t time) {
    building_->shown = shown, building_->fit = fit, building_->time = time;
    submit(true, false);
}

void GsThread::submit(bool whole, bool last) {
    building_->whole = whole, building_->last = last;
    {
        std::unique_lock lock(mutex_);
        less_.wait(lock, [&] { return pending_ < 2; });  // para o controle não ficar para trás
        frames_.push_back(std::move(building_)), ++pending_;
        if (!free_.empty()) building_ = std::move(free_.front()), free_.pop_front();
    }
    more_.notify_one();
    if (!building_) building_ = std::make_unique<Frame>();
}

std::unique_ptr<GsThread::Frame> GsThread::take(bool wait) {
    std::unique_lock lock(mutex_);
    if (wait) more_.wait(lock, [&] { return !frames_.empty(); });
    if (frames_.empty()) return nullptr;
    std::unique_ptr<Frame> frame = std::move(frames_.front());
    frames_.pop_front();
    return frame;
}

void GsThread::giveBack(std::unique_ptr<Frame> frame) {
    if (!frame) return;
    frame->list.clear(), frame->actions.clear();
    const std::lock_guard lock(mutex_);
    free_.push_back(std::move(frame));
}

void GsThread::draw(const Frame& frame, float share, bool first) {
    size_t index = 0;
    frame.list.each([&](const GsCommand& command) {
        if (!Between::drawable(command)) return perform(command, first);
        const size_t mine = index++;
        if (command.kind == GsCommand::kTransfer) return gs_.transfer(static_cast<unsigned>(command.value), between_.packet(mine, command, share), command.size);
        const auto* const run = reinterpret_cast<const gs::MeshRun*>(command.data());
        const size_t matrixCount = static_cast<size_t>(command.value >> 32);
        gs_.mesh({*run, between_.matrices(mine, command, share), matrixCount, between_.vertices(mine, command, share), static_cast<size_t>(command.value & 0xFFFFFFFF)});
    });
    if (!first) return;
    {
        const std::lock_guard lock(mutex_);
        --pending_;
    }
    less_.notify_all();
}

// A imagem fica um passo atrás do jogo: quando ela sai do quadro anterior, o próximo já está pronto. Sem isto ela já ficava, porque a janela mostrava o
// quadro anterior ao recém-desenhado. Cada quadro é desenhado ao menos uma vez, porque leva as texturas que os outros usam.
void GsThread::play() {
    LARGE_INTEGER now;
    static const double second = [] { LARGE_INTEGER r; return QueryPerformanceFrequency(&r), static_cast<double>(r.QuadPart); }();
    const double step = second * 1001 / 60000;
    std::unique_ptr<Frame> before, current;
    bool drawn = true, split = false;
    float shown = 1;
    double tick = 0;
    between_.clear();
    // False no fim. O que veio até uma espera é desenhado já, e nada mais até chegar o resto, que vai por cima. Um quadro partido assim não pode ser
    // desenhado de novo (`split`); o par do próximo continua sendo o último inteiro.
    const auto advance = [&](std::unique_ptr<Frame> next) {
        for (split = false; !next->whole; next = take(true)) {
            const bool last = next->last;
            next->list.each([&](const GsCommand& command) { split |= Between::drawable(command); });
            draw(*next, 1, true);
            giveBack(std::move(next));
            if (!last) continue;
            giveBack(std::move(before)), giveBack(std::move(current)), between_.clear();
            return false;
        }
        giveBack(std::move(before));
        before = std::move(current), current = std::move(next), drawn = false;
        if (before) between_.match(before->list, current->list);
        return true;
    };
    for (;;) {
        if (drawn && (!current || shown >= 1 || !smooth_.shares.empty())) {
            if (!advance(take(true))) return;
        }
        if (!smooth_.shares.empty()) {
            for (const float share : smooth_.shares)
                if (!split || share == smooth_.shares.back()) draw(*current, split ? 1 : share, !drawn), drawn = true;
            continue;
        }
        // A hora desta imagem: a anterior mais um ou mais períodos inteiros da tela, acertando aos poucos com o relógio. O movimento segue a tela, e não as
        // variações do tempo de desenho.
        const double rate = rate_, period = second / std::max(rate, 1.0);
        QueryPerformanceCounter(&now);
        if (!tick) tick = static_cast<double>(now.QuadPart) - (rate ? period : 0);
        ++shownStats_.images;
        if (!rate) {  // sem limite: a hora é a de agora
            const double passed = (static_cast<double>(now.QuadPart) - tick) / second;
            if (passed < 0.5) shownStats_.seconds += passed;
            tick = static_cast<double>(now.QuadPart);
        } else {
            const double periods = std::max(1.0, std::round((static_cast<double>(now.QuadPart) - tick) / period));
            tick += periods * period;
            if (periods < 30) shownStats_.missed += static_cast<uint64_t>(periods) - 1, shownStats_.seconds += periods * period / second;
            if (byScreen_) {
                for (; tick - static_cast<double>(now.QuadPart) > period / 2; QueryPerformanceCounter(&now)) Sleep(1);  // a tela não segurou: janela minimizada
                tick += (static_cast<double>(now.QuadPart) - tick) / 16;
            } else {
                for (; tick > static_cast<double>(now.QuadPart); QueryPerformanceCounter(&now)) Sleep((tick - static_cast<double>(now.QuadPart)) / second > 0.002 ? 1 : 0);
            }
        }
        const double at = tick - step;
        while (drawn && at >= static_cast<double>(current->time)) {
            std::unique_ptr<Frame> next = take(false);
            if (!next) break;
            if (!advance(std::move(next))) return;
        }
        const double from = before ? static_cast<double>(before->time) : 0, to = static_cast<double>(current->time);
        shown = !split && from && to > from ? static_cast<float>(std::clamp((at - from) / (to - from), 0.0, 1.0)) : 1;
        draw(*current, shown, !drawn), drawn = true;
        smooth_.show(gs_, current->shown, current->fit);
        if (from && to > from) QueryPerformanceCounter(&now), shownStats_.age += (static_cast<double>(now.QuadPart) - (from + (to - from) * shown)) / second;
    }
}

void GsThread::work() {
    size_t read = 0;
    for (;;) {
        {
            std::unique_lock lock(mutex_);
            done_ = read;
            less_.notify_all();
            more_.wait(lock, [&] { return ready_ != read || !frames_.empty() || stop_; });
            if (ready_ == read && frames_.empty()) return;
        }
        if (ready_ == read) {
            play();
            continue;
        }
        const size_t end = ready_;
        size_t told = read;
        while (read != end) {
            const GsCommand& command = *reinterpret_cast<const GsCommand*>(ring_ + read % kCapacity);
            perform(command, true);
            if (command.kind == GsCommand::kRun) delete reinterpret_cast<std::function<void(gs::Gs&)>*>(static_cast<uintptr_t>(command.value & 0xFFFFFFFF));
            read += command.whole();
            if (read - told >= kCapacity / 16) {  // o jogo pode estar esperando lugar
                const std::lock_guard lock(mutex_);
                done_ = told = read;
                less_.notify_all();
            }
        }
    }
}

}  // namespace jlh::app
