#include "ee_kernel.hpp"

#include <algorithm>
#include <tuple>

namespace jlh::platform {

namespace {
int32_t neg(Status s) { return -int32_t(s); }
}

void Kernel::make_ready(int32_t id) {
    Thread& t = threads_[id];
    t.info.state = ThreadState::Ready;
    t.info.waiting_on = -1;
    t.ready_seq = ++seq_;
}

void Kernel::remove_waiter(int32_t thread) {
    const int32_t sema = threads_[thread].info.waiting_on;
    if (sema >= 0 && sema < kMaxSemas) {
        auto& w = semas_[sema].waiters;
        w.erase(std::remove(w.begin(), w.end(), thread), w.end());
    }
    threads_[thread].info.waiting_on = -1;
}

int32_t Kernel::create_thread(const ThreadParam& param) {
    if (param.priority < 1 || param.priority > 127 || param.entry == 0) return neg(Status::BadParam);
    for (int32_t i = 0; i < kMaxThreads; ++i) {
        if (threads_[i].info.state == ThreadState::Free) {
            threads_[i] = Thread{};
            threads_[i].param = param;
            threads_[i].info.state = ThreadState::Dormant;
            threads_[i].info.priority = param.priority;
            return i;
        }
    }
    return neg(Status::NoResource);
}

Status Kernel::start_thread(int32_t id, uint32_t arg) {
    if (!valid_thread(id)) return Status::BadId;
    Thread& t = threads_[id];
    if (t.info.state != ThreadState::Dormant) return Status::BadState;
    t.info.arg = arg;
    t.info.wakeup_count = 0;
    make_ready(id);
    return Status::Ok;
}

Status Kernel::terminate_thread(int32_t id) {
    if (!valid_thread(id)) return Status::BadId;
    Thread& t = threads_[id];
    if (t.info.state == ThreadState::Dormant) return Status::BadState;
    remove_waiter(id);
    t.info.state = ThreadState::Dormant;
    if (current_ == id) current_ = -1;
    return Status::Ok;
}

Status Kernel::delete_thread(int32_t id) {
    if (!valid_thread(id)) return Status::BadId;
    if (threads_[id].info.state != ThreadState::Dormant) return Status::BadState;
    threads_[id] = Thread{};
    return Status::Ok;
}

Status Kernel::change_priority(int32_t id, uint32_t priority) {
    if (!valid_thread(id)) return Status::BadId;
    if (priority < 1 || priority > 127) return Status::BadParam;
    threads_[id].info.priority = priority;
    return Status::Ok;
}

Status Kernel::sleep_thread(int32_t self) {
    if (!valid_thread(self)) return Status::BadId;
    Thread& t = threads_[self];
    if (t.info.state != ThreadState::Running) return Status::BadState;
    if (t.info.wakeup_count > 0) {
        --t.info.wakeup_count;
        return Status::Ok;
    }
    t.info.state = ThreadState::Waiting;
    t.info.waiting_on = -1;
    current_ = -1;
    return Status::Blocked;
}

Status Kernel::wakeup_thread(int32_t id) {
    if (!valid_thread(id)) return Status::BadId;
    Thread& t = threads_[id];
    if (t.info.state == ThreadState::Waiting && t.info.waiting_on < 0) {
        make_ready(id);
    } else if (t.info.state == ThreadState::Dormant) {
        return Status::BadState;
    } else {
        ++t.info.wakeup_count;
    }
    return Status::Ok;
}

Status Kernel::refer_thread(int32_t id, ThreadInfo& out) const {
    if (!valid_thread(id)) return Status::BadId;
    out = threads_[id].info;
    return Status::Ok;
}

int32_t Kernel::create_sema(const SemaParam& param) {
    if (param.max_count < 1 || param.init_count < 0 || param.init_count > param.max_count) return neg(Status::BadParam);
    for (int32_t i = 0; i < kMaxSemas; ++i) {
        if (!semas_[i].used) {
            semas_[i] = Sema{};
            semas_[i].used = true;
            semas_[i].param = param;
            semas_[i].count = param.init_count;
            return i;
        }
    }
    return neg(Status::NoResource);
}

Status Kernel::delete_sema(int32_t id) {
    if (!valid_sema(id)) return Status::BadId;
    // Os waiters voltam a Ready (no SDK real a espera termina com erro de semáforo removido).
    for (int32_t w : semas_[id].waiters) make_ready(w);
    semas_[id] = Sema{};
    return Status::Ok;
}

Status Kernel::signal_sema(int32_t id) {
    if (!valid_sema(id)) return Status::BadId;
    Sema& s = semas_[id];
    if (!s.waiters.empty()) {
        auto it = s.waiters.begin();
        if (s.param.attr & kSemaAttrPriority) {
            it = std::min_element(s.waiters.begin(), s.waiters.end(), [&](int32_t a, int32_t b) {
                return threads_[a].info.priority < threads_[b].info.priority;  // min_element: o primeiro dos iguais
            });
        }
        const int32_t thread = *it;
        s.waiters.erase(it);
        make_ready(thread);
        return Status::Ok;
    }
    if (s.count >= s.param.max_count) return Status::Overflow;
    ++s.count;
    return Status::Ok;
}

Status Kernel::wait_sema(int32_t id, int32_t self) {
    if (!valid_sema(id)) return Status::BadId;
    if (!valid_thread(self)) return Status::BadId;
    Sema& s = semas_[id];
    Thread& t = threads_[self];
    if (t.info.state != ThreadState::Running) return Status::BadState;
    if (s.count > 0) {
        --s.count;
        return Status::Ok;
    }
    t.info.state = ThreadState::Waiting;
    t.info.waiting_on = id;
    s.waiters.push_back(self);
    current_ = -1;
    return Status::Blocked;
}

Status Kernel::poll_sema(int32_t id) {
    if (!valid_sema(id)) return Status::BadId;
    if (semas_[id].count > 0) {
        --semas_[id].count;
        return Status::Ok;
    }
    return Status::WouldBlock;
}

Status Kernel::refer_sema(int32_t id, SemaInfo& out) const {
    if (!valid_sema(id)) return Status::BadId;
    out.count = semas_[id].count;
    out.max_count = semas_[id].param.max_count;
    out.waiters = uint32_t(semas_[id].waiters.size());
    return Status::Ok;
}

int32_t Kernel::schedule() {
    int32_t best = -1;
    for (int32_t i = 0; i < kMaxThreads; ++i) {
        const ThreadState st = threads_[i].info.state;
        if (st != ThreadState::Ready && st != ThreadState::Running) continue;
        if (best < 0) {
            best = i;
            continue;
        }
        const Thread& a = threads_[i];
        const Thread& b = threads_[best];
        // chave: prioridade, depois quem já está rodando, depois quem ficou pronto primeiro
        const auto key = [](const Thread& t) {
            return std::tuple<uint32_t, int, uint64_t>(t.info.priority, t.info.state == ThreadState::Running ? 0 : 1,
                                                       t.ready_seq);
        };
        const bool better = key(a) < key(b);
        if (better) best = i;
    }
    if (best >= 0 && best != current_) {
        if (current_ >= 0 && threads_[current_].info.state == ThreadState::Running) make_ready(current_);
        threads_[best].info.state = ThreadState::Running;
        current_ = best;
    }
    if (best < 0) current_ = -1;
    return best;
}

}  // namespace jlh::platform
