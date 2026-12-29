// O que o jogo manda ao GS num quadro, guardado em ordem: dá para desenhar o mesmo quadro mais de uma vez.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <malloc.h>
#include <new>

namespace jlh::app {

struct GsCommand {
    enum Kind : uint32_t { kSkip, kTransfer, kWrite, kFlush, kRun, kMesh };
    Kind kind;
    uint32_t size;  // dos dados que seguem
    uint64_t value;

    const uint8_t* data() const { return reinterpret_cast<const uint8_t*>(this + 1); }
    size_t whole() const { return sizeof *this + ((size + 15) & ~size_t{15}); }
};
static_assert(sizeof(GsCommand) == 16);

class CommandList {
public:
    CommandList() = default;
    CommandList(const CommandList&) = delete;
    CommandList& operator=(const CommandList&) = delete;
    ~CommandList() { _aligned_free(bytes_); }

    // Espaço para os dados de um comando; vale até o próximo.
    uint8_t* add(GsCommand::Kind kind, uint32_t size, uint64_t value) {
        const GsCommand command{kind, size, value};
        const size_t whole = command.whole();
        if (used_ + whole > room_) {
            const size_t more = (used_ + whole) * 3 / 2 + (1 << 20);
            void* const bigger = _aligned_realloc(bytes_, more, 16);
            if (!bigger) throw std::bad_alloc();
            bytes_ = static_cast<uint8_t*>(bigger), room_ = more;
        }
        uint8_t* const at = bytes_ + used_;
        std::memcpy(at, &command, sizeof command);
        used_ += whole;
        return at + sizeof command;
    }
    void clear() { used_ = 0; }
    bool empty() const { return !used_; }
    template <class Visit> void each(Visit visit) const {
        for (size_t at = 0; at < used_;) {
            const GsCommand& command = *reinterpret_cast<const GsCommand*>(bytes_ + at);
            visit(command);
            at += command.whole();
        }
    }

private:
    uint8_t* bytes_ = nullptr;
    size_t used_ = 0, room_ = 0;
};

}  // namespace jlh::app
