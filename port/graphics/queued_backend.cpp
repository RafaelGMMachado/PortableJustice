#include "queued_backend.hpp"

#include <algorithm>
#include <array>
#include <condition_variable>
#include <cstring>
#include <exception>
#include <map>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include <utility>

#include "gs_memory.hpp"
#include "gs_mesh.hpp"

namespace jlh::gs {
namespace {

// Each call is a function and its arguments, one after the other in a ring; what they point to is copied along. The ids that the core gets are ours:
// `Names` says which one of the backend each is, and only the thread knows it.
class QueuedBackend final : public Backend {
public:
    explicit QueuedBackend(std::unique_ptr<Backend> backend) : backend_(std::move(backend)), scale_(backend_->scale()), storage_(new uint8_t[kCapacity + 16]) {
        ring_ = storage_.get() + (-reinterpret_cast<intptr_t>(storage_.get()) & 15);
        thread_ = std::thread([this] { work(); });
    }
    ~QueuedBackend() override {
        publish();
        {
            const std::lock_guard lock(mutex_);
            stop_ = true;
        }
        more_.notify_one();
        thread_.join();
    }

    int createTarget(int width, int height, const uint32_t* pixels) override {
        const int id = targets_.take();
        sizes_[id] = {width, height};
        struct Call { int id, width, height; };
        put(Call{id, width, height}, [](QueuedBackend& q, const Call& c, const uint8_t* data) {
            q.targets_.set(c.id, q.backend_->createTarget(c.width, c.height, reinterpret_cast<const uint32_t*>(data)));
        }, Piece{pixels, static_cast<size_t>(width) * height * 4});
        return id;
    }
    void destroyTarget(int id) override {
        put(id, [](QueuedBackend& q, int id, const uint8_t*) { q.backend_->destroyTarget(q.targets_.real(id)); });
        targets_.giveBack(id);
    }
    void readTarget(int id, int x0, int y0, int x1, int y1, uint32_t* out) override {
        wait();
        backend_->readTarget(targets_.real(id), x0, y0, x1, y1, out);
    }
    int createTexture(int width, int height, const uint32_t* rgba) override {
        const int id = textures_.take();
        struct Call { int id, width, height; };
        put(Call{id, width, height}, [](QueuedBackend& q, const Call& c, const uint8_t* data) {
            q.textures_.set(c.id, q.backend_->createTexture(c.width, c.height, reinterpret_cast<const uint32_t*>(data)));
        }, Piece{rgba, static_cast<size_t>(width) * height * 4});
        return id;
    }
    int createTexture(const Blocks& where, const uint8_t* blocks, const uint32_t* palette) override {  // decoded there
        const int id = textures_.take();
        struct Call { int id; Blocks where; uint32_t colors; };
        const uint32_t colors = where.psm == PSMT8 ? 256 : 16;
        put(Call{id, where, colors}, [](QueuedBackend& q, const Call& c, const uint8_t* data) {
            q.textures_.set(c.id, q.backend_->createTexture(c.where, data + c.colors * 4, reinterpret_cast<const uint32_t*>(data)));
        }, Piece{palette, size_t{colors} * 4}, Piece{blocks, Memory::blockCount(where.psm, where.x0, where.y0, where.x1, where.y1) * 256});
        return id;
    }
    void destroyTexture(int id) override {
        put(id, [](QueuedBackend& q, int id, const uint8_t*) { q.backend_->destroyTexture(q.textures_.real(id)); });
        textures_.giveBack(id);
    }
    const Picture* openPicture(const PictureData& data) override { return backend_->openPicture(data); }
    void closePicture(const Picture* picture) override {
        put(picture, [](QueuedBackend& q, const Picture* picture, const uint8_t*) { q.backend_->closePicture(picture); });
    }
    int textureFromTarget(int id, int x, int y, int width, int height, const Alpha& alpha) override {
        const int texture = passing(0, width, height);
        struct Call { int texture, id, x, y, width, height; Alpha alpha; };
        put(Call{texture, id, x, y, width, height, alpha}, [](QueuedBackend& q, const Call& c, const uint8_t*) {
            q.textures_.set(c.texture, q.backend_->textureFromTarget(q.targets_.real(c.id), c.x, c.y, c.width, c.height, c.alpha));
        });
        return texture;
    }
    void copyTarget(int from, int x, int y, int to, int toX, int toY, int width, int height) override {
        struct Call { int from, x, y, to, toX, toY, width, height; };
        put(Call{from, x, y, to, toX, toY, width, height}, [](QueuedBackend& q, const Call& c, const uint8_t*) {
            q.backend_->copyTarget(q.targets_.real(c.from), c.x, c.y, q.targets_.real(c.to), c.toX, c.toY, c.width, c.height);
        });
    }
    void patchTarget(int id, const uint32_t* pixels, const uint32_t* mask) override {
        const auto [width, height] = sizes_.at(id);
        const size_t size = static_cast<size_t>(width) * height * 4;
        struct Call { int id; size_t size; };
        put(Call{id, size}, [](QueuedBackend& q, const Call& c, const uint8_t* data) {
            q.backend_->patchTarget(q.targets_.real(c.id), reinterpret_cast<const uint32_t*>(data), reinterpret_cast<const uint32_t*>(data + c.size));
        }, Piece{pixels, size}, Piece{mask, size});
    }
    int mendedTexture(int width, int height, const uint32_t* pixels, const std::vector<MendSource>& sources, const Texels& texels) override {
        const int texture = passing(1, width, height);
        struct Call {  // rare: it goes in a place of its own
            int texture, width, height;
            std::vector<uint32_t> pixels, palette;
            std::vector<MendSource> sources;
            Texels texels;
        };
        auto call = std::make_unique<Call>(Call{texture, width, height, {pixels, pixels + static_cast<size_t>(width) * height}, {}, sources, texels});
        if (texels.palette) call->palette.assign(texels.palette, texels.palette + (size_t{1} << texels.bits));
        put(call.release(), [](QueuedBackend& q, Call* c, const uint8_t*) {
            const std::unique_ptr<Call> call(c);
            for (MendSource& source : call->sources) source.target = q.targets_.real(source.target);
            if (call->texels.palette) call->texels.palette = call->palette.data();
            q.textures_.set(call->texture, q.backend_->mendedTexture(call->width, call->height, call->pixels.data(), call->sources, call->texels));
        });
        return texture;
    }
    // One picture waits for its turn while the next is made. More than that and the controller would lag behind.
    void present(void* window, int id, int width, int height, Fit fit) override {
        struct Call { void* window; int id, width, height; Fit fit; };
        put(Call{window, id, width, height, fit}, [](QueuedBackend& q, const Call& c, const uint8_t*) {
            q.backend_->present(c.window, q.targets_.real(c.id), c.width, c.height, c.fit);
            {
                const std::lock_guard lock(q.mutex_);
                --q.pictures_;
            }
            q.less_.notify_one();
        });
        {
            const std::lock_guard lock(mutex_);
            ++pictures_;
        }
        publish();
        std::unique_lock lock(mutex_);
        less_.wait(lock, [&] { return pictures_ < 2 || error_; });
        check();
    }
    std::vector<uint32_t> screenshot(int id, int width, int height, int across, int down, Fit fit) override {
        wait();
        return backend_->screenshot(targets_.real(id), width, height, across, down, fit);
    }
    void setSync(Sync sync) override { put(sync, [](QueuedBackend& q, Sync sync, const uint8_t*) { q.backend_->setSync(sync); }); }
    void setSharpness(float sharpness) override { put(sharpness, [](QueuedBackend& q, float sharpness, const uint8_t*) { q.backend_->setSharpness(sharpness); }); }
    int scale() const override { return scale_; }
    void setFullColor(bool on) override { put(on, [](QueuedBackend& q, bool on, const uint8_t*) { q.backend_->setFullColor(on); }); }
    void keep(int from, int before, int to, const uint32_t (&tone)[3], uint32_t alpha) override {
        struct Call { int from, before, to; uint32_t tone[3], alpha; };
        put(Call{from, before, to, {tone[0], tone[1], tone[2]}, alpha}, [](QueuedBackend& q, const Call& c, const uint8_t*) {
            q.backend_->keep(q.targets_.real(c.from), q.targets_.real(c.before), q.targets_.real(c.to), c.tone, c.alpha);
        });
    }
    void light(int color, int depth, const Lens& lens) override {
        struct Call { int color, depth; Lens lens; };
        put(Call{color, depth, lens}, [](QueuedBackend& q, const Call& c, const uint8_t*) { q.backend_->light(q.targets_.real(c.color), q.targets_.real(c.depth), c.lens); });
    }
    std::vector<uint32_t> picture(int id, int width, int height) override {
        wait();
        return backend_->picture(targets_.real(id), width, height);
    }
    void draw(const PixelState& state, int color, int depth, const TextureRef& texture, const GpuVertex* vertices, size_t count, const uint32_t* indices,
              size_t indexCount) override {
        struct Call { PixelState state; int color, depth; TextureRef texture; size_t count, indexCount; };
        put(Call{state, color, depth, texture, count, indexCount}, [](QueuedBackend& q, const Call& c, const uint8_t* data) {
            const auto* const vertices = reinterpret_cast<const GpuVertex*>(data);
            q.backend_->draw(c.state, q.targets_.real(c.color), q.targets_.real(c.depth), q.named(c.texture), vertices, c.count, reinterpret_cast<const uint32_t*>(vertices + c.count), c.indexCount);
        }, Piece{vertices, count * sizeof *vertices}, Piece{indices, indexCount * sizeof *indices});
    }
    bool drawsMeshes() override {
        if (meshes_ < 0) wait(), meshes_ = backend_->drawsMeshes();
        return meshes_ != 0;
    }
    void drawMesh(const PixelState& state, int color, int depth, const TextureRef& texture, const MeshVertex* vertices, size_t count, const MeshRun* runs, size_t runCount,
                  const MeshMatrix* matrices, size_t matrixCount, const uint32_t* indices, size_t indexCount) override {
        struct Call { PixelState state; int color, depth; TextureRef texture; size_t count, runCount, matrixCount, indexCount; };
        put(Call{state, color, depth, texture, count, runCount, matrixCount, indexCount}, [](QueuedBackend& q, const Call& c, const uint8_t* data) {
            const auto* const vertices = reinterpret_cast<const MeshVertex*>(data);
            const auto* const runs = reinterpret_cast<const MeshRun*>(vertices + c.count);
            const auto* const matrices = reinterpret_cast<const MeshMatrix*>(runs + c.runCount);
            q.backend_->drawMesh(c.state, q.targets_.real(c.color), q.targets_.real(c.depth), q.named(c.texture), vertices, c.count, runs, c.runCount, matrices, c.matrixCount,
                                 reinterpret_cast<const uint32_t*>(matrices + c.matrixCount), c.indexCount);
        }, Piece{vertices, count * sizeof *vertices}, Piece{runs, runCount * sizeof *runs}, Piece{matrices, matrixCount * sizeof *matrices}, Piece{indices, indexCount * sizeof *indices});
    }

private:
    static constexpr size_t kCapacity = size_t{32} << 20, kWakeEvery = size_t{32} << 10;
    static_assert(alignof(MeshVertex) <= 4 && alignof(MeshRun) <= 4 && alignof(MeshMatrix) <= 4 && alignof(GpuVertex) <= 4);

    struct Piece {
        const void* data;
        size_t size;
    };
    struct Header {
        void (*run)(QueuedBackend&, const uint8_t*);  // null: nothing here, go on at the start of the ring
        size_t whole;
    };
    // Ours -> of the backend. `take` and `giveBack` are of who calls, `set` and `real` of the thread (or of who calls, while the thread has nothing to do).
    // An id that was given back may be used again at once, because the calls keep their order.
    class Names {
    public:
        int take() {
            if (free_.empty()) return count_++;
            const int id = free_.back();
            free_.pop_back();
            return id;
        }
        void giveBack(int id) { free_.push_back(id); }
        void set(int id, int real) {
            if (static_cast<size_t>(id) >= real_.size()) real_.resize(static_cast<size_t>(id) * 2 + 16, -1);
            real_[static_cast<size_t>(id)] = real;
        }
        int real(int id) const { return id < 0 ? id : real_.at(static_cast<size_t>(id)); }

    private:
        int count_ = 0;
        std::vector<int> free_, real_;
    };

    TextureRef named(TextureRef texture) const {
        texture.id = textures_.real(texture.id);
        return texture;
    }
    // The id of the textures that last until the next one of the same size.
    int passing(int kind, int width, int height) {
        const auto [place, fresh] = passing_.try_emplace({kind, width, height}, 0);
        if (fresh) place->second = textures_.take();
        return place->second;
    }

    template <class Call, class... Pieces>
    void put(const Call& call, void (*run)(QueuedBackend&, std::conditional_t<std::is_class_v<Call>, const Call&, Call>, const uint8_t*), const Pieces&... pieces) {
        static_assert(std::is_trivially_copyable_v<Call> && alignof(Call) <= 16);
        struct Kept {
            decltype(run) function;
            alignas(8) Call call;
        };
        constexpr size_t kFixed = (sizeof(Header) + 15 & ~size_t{15}) + (sizeof(Kept) + 15 & ~size_t{15});
        const size_t whole = (kFixed + (size_t{0} + ... + pieces.size) + 15) & ~size_t{15};
        uint8_t* at = reserve(whole);
        const Header header{[](QueuedBackend& q, const uint8_t* data) {
            const Kept& kept = *reinterpret_cast<const Kept*>(data);
            kept.function(q, kept.call, data + (sizeof(Kept) + 15 & ~size_t{15}));
        }, whole};
        std::memcpy(at, &header, sizeof header);
        const Kept kept{run, call};
        std::memcpy(at + (sizeof(Header) + 15 & ~size_t{15}), &kept, sizeof kept);
        at += kFixed;
        ((pieces.size ? void(std::memcpy(at, pieces.data, pieces.size)) : void(), at += pieces.size), ...);
        written_ += whole;
        if (written_ - announced_ >= kWakeEvery) publish();
    }
    uint8_t* reserve(size_t whole) {
        if (whole > kCapacity / 2) throw std::runtime_error("queue of the graphics card: a request is too large");
        const auto room = [&](size_t bytes) {
            if (written_ + bytes - seen_ <= kCapacity) return;
            publish();
            std::unique_lock lock(mutex_);
            less_.wait(lock, [&] { return written_ + bytes - done_ <= kCapacity || error_; });
            check();
            seen_ = done_;
        };
        if (const size_t left = kCapacity - written_ % kCapacity; left < whole) {
            room(left);
            const Header skip{nullptr, left};
            std::memcpy(ring_ + written_ % kCapacity, &skip, sizeof skip);
            written_ += left;
        }
        room(whole);
        return ring_ + written_ % kCapacity;
    }
    void publish() {
        if (announced_ == written_) return;
        {
            const std::lock_guard lock(mutex_);
            check();
            announced_ = ready_ = written_;
        }
        more_.notify_one();
    }
    void wait() {
        publish();
        std::unique_lock lock(mutex_);
        less_.wait(lock, [&] { return done_ == written_ || error_; });
        check();
        seen_ = done_;
    }
    void check() const {
        if (error_) std::rethrow_exception(error_);
    }

    void work() {
        size_t read = 0;
        for (;;) {
            size_t end;
            {
                std::unique_lock lock(mutex_);
                done_ = read;
                less_.notify_one();
                more_.wait(lock, [&] { return ready_ != read || stop_; });
                if (ready_ == read) return;
                end = ready_;
            }
            try {
                for (size_t told = read; read != end;) {
                    const Header& header = *reinterpret_cast<const Header*>(ring_ + read % kCapacity);
                    if (header.run) header.run(*this, reinterpret_cast<const uint8_t*>(&header) + (sizeof(Header) + 15 & ~size_t{15}));
                    read += header.whole;
                    if (read - told < kCapacity / 16) continue;
                    const std::lock_guard lock(mutex_);  // somebody may be waiting for room
                    done_ = told = read;
                    less_.notify_one();
                }
            } catch (...) {
                const std::lock_guard lock(mutex_);
                error_ = std::current_exception();
                less_.notify_one();
                return;
            }
        }
    }

    const std::unique_ptr<Backend> backend_;
    const int scale_;
    int meshes_ = -1;
    Names targets_, textures_;
    std::map<int, std::pair<int, int>> sizes_;  // of the targets
    std::map<std::array<int, 3>, int> passing_;

    std::unique_ptr<uint8_t[]> storage_;
    uint8_t* ring_ = nullptr;
    size_t written_ = 0, announced_ = 0, seen_ = 0;  // of who calls; `seen_`: the last `done_` it knows
    std::mutex mutex_;
    std::condition_variable more_, less_;
    size_t ready_ = 0, done_ = 0;  // with the mutex, like the rest
    int pictures_ = 0;
    bool stop_ = false;
    std::exception_ptr error_;
    std::thread thread_;
};

}  // namespace

std::unique_ptr<Backend> queued(std::unique_ptr<Backend> backend) { return std::make_unique<QueuedBackend>(std::move(backend)); }

}  // namespace jlh::gs
