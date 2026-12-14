// Esboço do kernel do PS2 (threads e semáforos), sem escalonador completo e sem executar código.
// Modelo cooperativo e determinístico: quem chama diz qual thread age; o "escalonador" só escolhe a
// próxima thread (menor número de prioridade = mais prioritária, FIFO entre iguais).
// Os códigos de retorno são próprios (Status), NÃO os valores do SDK: mapear quando o código do jogo
// mostrar quais ele testa (HIPÓTESE).
#pragma once

#include <cstdint>
#include <deque>
#include <vector>

namespace jlh::platform {

enum class Status : int8_t {
    Ok = 0,
    Blocked,        // a thread entrou em espera
    WouldBlock,     // PollSema com contador zero
    BadId,
    BadState,
    BadParam,
    NoResource,
    Overflow,       // SignalSema além do máximo
};

enum class ThreadState : uint8_t { Free, Dormant, Ready, Running, Waiting, Suspended, WaitSuspended };

struct ThreadParam {
    uint32_t entry = 0;       // endereço PS2 da função (não é executada aqui)
    uint32_t stack = 0;
    uint32_t stack_size = 0;
    uint32_t gp = 0;
    uint32_t priority = 64;   // 1..127
    uint32_t attr = 0;
};

struct ThreadInfo {
    ThreadState state = ThreadState::Free;
    uint32_t priority = 0;
    uint32_t arg = 0;
    uint32_t wakeup_count = 0;
    int32_t waiting_on = -1;  // semáforo, se Waiting
};

constexpr uint32_t kSemaAttrFifo = 0, kSemaAttrPriority = 1;

struct SemaParam {
    int32_t init_count = 0;
    int32_t max_count = 1;
    uint32_t attr = kSemaAttrFifo;
};

struct SemaInfo {
    int32_t count = 0;
    int32_t max_count = 0;
    uint32_t waiters = 0;
};

class Kernel {
public:
    static constexpr int kMaxThreads = 256;  // limite do kernel real (HIPÓTESE; ajustar com o jogo)
    static constexpr int kMaxSemas = 256;

    // Threads. As funções devolvem o id (>= 0) ou um Status negativo convertido via status_of().
    int32_t create_thread(const ThreadParam& param);
    Status start_thread(int32_t id, uint32_t arg);
    Status terminate_thread(int32_t id);
    Status delete_thread(int32_t id);
    Status change_priority(int32_t id, uint32_t priority);
    Status sleep_thread(int32_t self);       // consome um wakeup pendente ou bloqueia
    Status wakeup_thread(int32_t id);        // acorda ou acumula um wakeup
    Status refer_thread(int32_t id, ThreadInfo& out) const;

    // Semáforos.
    int32_t create_sema(const SemaParam& param);
    Status delete_sema(int32_t id);
    Status signal_sema(int32_t id);          // acorda um waiter ou incrementa
    Status wait_sema(int32_t id, int32_t self);  // Ok, ou Blocked (self passa a Waiting)
    Status poll_sema(int32_t id);            // Ok ou WouldBlock
    Status refer_sema(int32_t id, SemaInfo& out) const;

    // Escolhe a próxima thread: mantém a atual se ainda for a mais prioritária; -1 se não houver.
    int32_t schedule();
    int32_t current() const { return current_; }

    static Status status_of(int32_t result) { return result >= 0 ? Status::Ok : Status(-result); }

private:
    struct Thread {
        ThreadParam param;
        ThreadInfo info;
        uint64_t ready_seq = 0;
    };
    struct Sema {
        bool used = false;
        SemaParam param;
        int32_t count = 0;
        std::deque<int32_t> waiters;
    };
    std::vector<Thread> threads_ = std::vector<Thread>(kMaxThreads);
    std::vector<Sema> semas_ = std::vector<Sema>(kMaxSemas);
    int32_t current_ = -1;
    uint64_t seq_ = 0;

    bool valid_thread(int32_t id) const { return id >= 0 && id < kMaxThreads && threads_[id].info.state != ThreadState::Free; }
    bool valid_sema(int32_t id) const { return id >= 0 && id < kMaxSemas && semas_[id].used; }
    void make_ready(int32_t id);
    void remove_waiter(int32_t thread);
};

}  // namespace jlh::platform
