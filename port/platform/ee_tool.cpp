// ee_tool: autotestes determinísticos da plataforma (memória, relógio, kernel) e a medida do mapeamento
// em endereços fixos. Uso: ee_tool memory-selftest | clock-selftest | kernel-selftest | memory-probe
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

#include "ee_clock.hpp"
#include "ee_kernel.hpp"
#include "ee_memory.hpp"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

using namespace jlh::platform;

namespace {

int g_failures = 0;

void check(bool ok, const char* name) {
    std::printf("%s %s\n", ok ? "ok" : "FALHOU", name);
    if (!ok) ++g_failures;
}

int finish() {
    std::printf("%s\n", g_failures ? "resultado: FALHA" : "resultado: ok");
    return g_failures ? 1 : 0;
}

int memory_selftest() {
    EeMemory mem;
    check(sizeof(void*) == 4 || sizeof(void*) == 8, "ponteiro do host conhecido");
    std::printf("info pointer_bytes=%u\n", unsigned(sizeof(void*)));

    check(classify(0x00100000u).segment == Segment::Kuseg, "0x00100000 é kuseg");
    check(classify(0x80100000u).segment == Segment::Kseg0, "0x80100000 é kseg0");
    check(classify(0xA0100000u).segment == Segment::Kseg1, "0xA0100000 é kseg1");
    check(classify(0x20100000u).segment == Segment::Uncached, "0x20100000 é uncached");
    check(classify(0x30100000u).segment == Segment::UncachedAccel, "0x30100000 é uncached acelerado");
    check(classify(0x70000000u).segment == Segment::Scratchpad, "0x70000000 é scratchpad");
    check(classify(0x02000000u).segment == Segment::Invalid, "0x02000000 (logo após a RAM) é inválido");
    check(classify(0x10000000u).segment == Segment::Invalid, "0x10000000 (registradores de hardware) é inválido");
    check(classify(0x70004000u).segment == Segment::Invalid, "0x70004000 (após o scratchpad) é inválido");
    check(classify(0xFFFFFFFFu).segment == Segment::Invalid, "0xFFFFFFFF é inválido");

    // Os alias apontam para o mesmo byte.
    check(mem.store<uint32_t>(0x00123450u, 0xA1B2C3D4u), "store 32 bits em kuseg");
    uint32_t v = 0;
    check(mem.load<uint32_t>(0x80123450u, v) && v == 0xA1B2C3D4u, "kseg0 enxerga a escrita");
    v = 0;
    check(mem.load<uint32_t>(0xA0123450u, v) && v == 0xA1B2C3D4u, "kseg1 enxerga a escrita");
    check(mem.load<uint32_t>(0x20123450u, v) && v == 0xA1B2C3D4u, "uncached enxerga a escrita");
    uint8_t b = 0;
    check(mem.load<uint8_t>(0x00123450u, b) && b == 0xD4u, "little-endian: byte baixo primeiro");

    // Limites.
    check(mem.ptr(0x01FFFFFFu, 1) != nullptr, "último byte da RAM");
    check(mem.ptr(0x01FFFFFFu, 2) == nullptr, "acesso que cruza o fim da RAM é recusado");
    check(mem.ptr(0x81FFFFF0u, 0x20) == nullptr, "idem em kseg0");
    check(mem.ptr(0x70003FFCu, 4) != nullptr, "fim do scratchpad");
    check(mem.ptr(0x70003FFCu, 8) == nullptr, "acesso que cruza o fim do scratchpad é recusado");
    check(mem.ptr(0x00100000u, 0) == nullptr, "tamanho zero não dá ponteiro");
    check(mem.ptr(0xFFFFFFF0u, 0x20) == nullptr, "volta de 32 bits não passa");

    // Alinhamento natural.
    check(!mem.store<uint32_t>(0x00100002u, 1u), "store 32 bits desalinhado é recusado");
    uint64_t q = 0;
    check(!mem.load<uint64_t>(0x00100004u, q), "load 64 bits desalinhado é recusado");

    // Scratchpad separado da RAM.
    check(mem.store<uint32_t>(0x70000010u, 0x11223344u), "store no scratchpad");
    check(mem.load<uint32_t>(0x00000010u, v) && v == 0, "scratchpad não vaza para a RAM");

    // Ponteiro -> endereço PS2.
    const uint8_t* p = mem.ptr(0x00200000u, 16);
    check(p && mem.to_ps2(p) == 0x00200000u, "ponteiro da RAM volta ao endereço kuseg");
    p = mem.ptr(0x70000100u, 4);
    check(p && mem.to_ps2(p) == 0x70000100u, "ponteiro do scratchpad volta ao endereço 0x7000xxxx");
    p = mem.ptr(0xA0200000u, 4);
    check(p && mem.to_ps2(p) == 0x00200000u, "kseg1 volta ao endereço canônico");
    uint8_t outside = 0;
    check(mem.to_ps2(&outside) == kInvalidAddress, "ponteiro de fora da arena é inválido");

    // Strings e fill/hash.
    const char text[] = "cdrom0:\\GAME\\X.BIK;1";
    check(mem.write(0x00300000u, text, sizeof(text)), "write de bloco");
    std::vector<char> out;
    check(mem.read_cstring(0x80300000u, 64, out) && std::strcmp(out.data(), text) == 0, "read_cstring");
    check(!mem.read_cstring(0x00300000u, 4, out), "read_cstring sem NUL no limite falha");
    check(mem.fill(0x00400000u, 0xAB, 256), "fill");
    check(mem.hash(0x00400000u, 256) == mem.hash(0xA0400000u, 256), "hash igual por qualquer alias");
    check(mem.hash(0x02000000u, 4) == 0, "hash fora da arena devolve 0");

    // Estado inicial determinístico (zero).
    check(mem.hash(0x00500000u, 4096) == EeMemory().hash(0x00500000u, 4096), "duas arenas novas são idênticas");
    return finish();
}

int clock_selftest() {
    ManualClock manual(1000000000ull);
    EeClock clock(manual);
    check(clock.cpu_cycles() == 0, "começa em zero");
    manual.advance(1000000000ull);  // 1 s
    check(clock.cpu_cycles() == kEeCpuHz, "1 s = 294912000 ciclos de CPU");
    check(clock.bus_cycles() == kEeBusHz, "1 s = 147456000 ciclos do barramento");
    check(clock.microseconds() == 1000000ull, "1 s = 1000000 us");
    manual.advance(1);  // +1 ns
    check(clock.cpu_cycles() == kEeCpuHz, "1 ns não chega a um ciclo (arredonda para baixo)");
    manual.advance(2999999999ull);  // total 4 s
    check(clock.cpu_cycles() == 4 * kEeCpuHz, "4 s");
    check(clock.cop0_count() == uint32_t(4 * kEeCpuHz), "Count do COP0 trunca em 32 bits");
    check(clock.timer_count(TimerPrescale::Bus1) == uint16_t(4 * kEeBusHz), "timer /1 tem 16 bits");
    check(clock.timer_count(TimerPrescale::Bus16) == uint16_t((4 * kEeBusHz) >> 4), "timer /16");
    check(clock.timer_count(TimerPrescale::Bus256) == uint16_t((4 * kEeBusHz) >> 8), "timer /256");

    // Sem estouro em tempos longos: 10 dias.
    ManualClock longrun(1000000000ull);
    EeClock long_clock(longrun);
    longrun.advance(864000ull * 1000000000ull);
    check(long_clock.cpu_cycles() == 864000ull * kEeCpuHz, "10 dias sem estouro");

    // Fonte de 10 MHz (QueryPerformanceFrequency típico).
    ManualClock qpc(10000000ull);
    EeClock qpc_clock(qpc);
    qpc.advance(10000000ull / 60);
    check(qpc_clock.cpu_cycles() == scale_ticks(10000000ull / 60, 10000000ull, kEeCpuHz), "fonte de 10 MHz");

    // Relógio real: só monotonia (valores variam entre execuções, não são impressos).
    HostClock host;
    EeClock real(host);
    uint64_t last = real.cpu_cycles();
    bool monotonic = true;
    for (int i = 0; i < 1000; ++i) {
        const uint64_t now = real.cpu_cycles();
        if (now < last) monotonic = false;
        last = now;
    }
    check(monotonic, "relógio do host é monotônico");
    check(host.hz() >= 1000000ull, "relógio do host tem resolução de pelo menos 1 us");
    return finish();
}

int kernel_selftest() {
    Kernel k;
    ThreadParam low;
    low.entry = 0x00100000u;
    low.priority = 80;
    ThreadParam high = low;
    high.priority = 10;
    ThreadParam bad = low;
    bad.priority = 0;
    check(Kernel::status_of(k.create_thread(bad)) == Status::BadParam, "prioridade 0 é recusada");

    const int32_t a = k.create_thread(low);
    const int32_t b = k.create_thread(high);
    check(a == 0 && b == 1, "ids sequenciais");
    check(k.schedule() == -1, "thread dormente não é escalonada");
    check(k.start_thread(a, 7) == Status::Ok && k.start_thread(a, 7) == Status::BadState, "start só uma vez");
    check(k.schedule() == a && k.current() == a, "a única pronta roda");
    check(k.start_thread(b, 0) == Status::Ok, "start da prioritária");
    check(k.schedule() == b, "menor número de prioridade preempta");

    // Semáforo: b espera, a sinaliza.
    const int32_t sem = k.create_sema({0, 2, kSemaAttrFifo});
    check(sem == 0, "semáforo criado");
    check(k.wait_sema(sem, b) == Status::Blocked, "wait com contador zero bloqueia");
    SemaInfo info;
    check(k.refer_sema(sem, info) == Status::Ok && info.waiters == 1 && info.count == 0, "um waiter");
    check(k.schedule() == a, "com b bloqueada, a roda");
    check(k.signal_sema(sem) == Status::Ok, "signal acorda o waiter");
    check(k.refer_sema(sem, info) == Status::Ok && info.waiters == 0 && info.count == 0, "o signal foi entregue, não acumulado");
    check(k.schedule() == b, "b volta a preemptar");
    check(k.poll_sema(sem) == Status::WouldBlock, "poll com zero");
    check(k.signal_sema(sem) == Status::Ok && k.signal_sema(sem) == Status::Ok, "dois signals acumulam");
    check(k.signal_sema(sem) == Status::Overflow, "além do máximo estoura");
    check(k.wait_sema(sem, b) == Status::Ok && k.poll_sema(sem) == Status::Ok, "wait/poll consomem");

    // Sleep/wakeup.
    check(k.wakeup_thread(b) == Status::Ok, "wakeup antecipado acumula");
    check(k.sleep_thread(b) == Status::Ok, "sleep consome o wakeup pendente");
    check(k.sleep_thread(b) == Status::Blocked, "sleep bloqueia");
    check(k.schedule() == a, "a roda");
    check(k.wakeup_thread(b) == Status::Ok && k.schedule() == b, "wakeup acorda b");

    // Waiters por prioridade.
    const int32_t psem = k.create_sema({0, 4, kSemaAttrPriority});
    check(k.wait_sema(psem, b) == Status::Blocked, "b espera no semáforo por prioridade");
    check(k.schedule() == a, "a roda");
    check(k.change_priority(a, 5) == Status::Ok, "a sobe de prioridade");
    check(k.wait_sema(psem, a) == Status::Blocked, "a espera também");
    check(k.signal_sema(psem) == Status::Ok, "signal");
    ThreadInfo ti;
    check(k.refer_thread(a, ti) == Status::Ok && ti.state == ThreadState::Ready, "acordou a (prioridade 5 < 10)");
    check(k.refer_thread(b, ti) == Status::Ok && ti.state == ThreadState::Waiting, "b continua esperando");

    // Terminate/delete.
    check(k.terminate_thread(b) == Status::Ok, "terminate remove b da fila do semáforo");
    check(k.refer_sema(psem, info) == Status::Ok && info.waiters == 0, "fila do semáforo vazia");
    check(k.delete_thread(b) == Status::Ok && k.delete_thread(b) == Status::BadId, "delete só uma vez");
    check(k.delete_sema(sem) == Status::Ok && k.signal_sema(sem) == Status::BadId, "semáforo removido");
    check(k.refer_thread(99, ti) == Status::BadId, "id inexistente");
    return finish();
}

#ifdef _WIN32
// Tenta reservar [base, base+size) exatamente nesse endereço. Se `mapping` for diferente de nulo, mapeia
// a mesma memória física lá (alias, como KSEG0/KSEG1 precisam).
bool try_fixed(const char* name, uintptr_t base, size_t size, HANDLE mapping) {
    void* got = nullptr;
    if (mapping) {
        got = MapViewOfFileEx(mapping, FILE_MAP_ALL_ACCESS, 0, 0, size, reinterpret_cast<void*>(base));
    } else {
        got = VirtualAlloc(reinterpret_cast<void*>(base), size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    }
    const DWORD error = got ? 0 : GetLastError();
    const bool ok = got == reinterpret_cast<void*>(base);
    std::printf("probe %-34s base=0x%08lX size=0x%08lX %s", name, static_cast<unsigned long>(base),
                static_cast<unsigned long>(size), ok ? "ok" : "falhou");
    if (!ok) std::printf(" (erro %lu)", static_cast<unsigned long>(error));
    std::printf("\n");
    if (got) {
        if (mapping) UnmapViewOfFile(got); else VirtualFree(got, 0, MEM_RELEASE);
    }
    return ok;
}

int memory_probe() {
    // O resultado depende do SO, da imagem do executável e do ASLR: serve para decidir, não para comparar.
    std::printf("info pointer_bytes=%u\n", unsigned(sizeof(void*)));
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    std::printf("info max_app_address=0x%08lX\n", static_cast<unsigned long>(reinterpret_cast<uintptr_t>(si.lpMaximumApplicationAddress)));
    std::printf("info image_base=0x%08lX\n", static_cast<unsigned long>(reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr))));
    // O que já ocupa o espaço de 0 a 32 MB (VirtualQuery): é o que impede o mapeamento fixo.
    {
        uintptr_t addr = 0x00100000u, first_busy = 0;
        uint64_t busy = 0;
        while (addr < kEeRamSize) {
            MEMORY_BASIC_INFORMATION mbi;
            if (VirtualQuery(reinterpret_cast<void*>(addr), &mbi, sizeof(mbi)) == 0) break;
            const uintptr_t end = std::min<uintptr_t>(reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize, kEeRamSize);
            if (mbi.State != MEM_FREE) {
                if (!first_busy) first_busy = addr;
                busy += end - addr;
            }
            if (end <= addr) break;
            addr = end;
        }
        std::printf("info ocupado_em_0x00100000..0x02000000=%lu bytes primeiro_ocupado=0x%08lX\n",
                    static_cast<unsigned long>(busy), static_cast<unsigned long>(first_busy));
    }
    const size_t ram = kEeRamSize;
    try_fixed("ram em 0x00000000 (kuseg inteiro)", 0x00000000u, ram, nullptr);
    try_fixed("ram em 0x00100000 (a partir do ELF)", 0x00100000u, ram - 0x00100000u, nullptr);
    try_fixed("scratchpad em 0x70000000", kScratchpadBase, kScratchpadSize, nullptr);
    try_fixed("ram em 0x80000000 (kseg0)", 0x80000000u, ram, nullptr);
    try_fixed("ram em 0xA0000000 (kseg1)", 0xA0000000u, ram, nullptr);
    HANDLE mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, kEeRamSize, nullptr);
    if (mapping) {
        try_fixed("alias da mesma ram em 0x00100000", 0x00100000u, 0x00100000u, mapping);
        try_fixed("alias da mesma ram em 0x80000000", 0x80000000u, ram, mapping);
        try_fixed("alias da mesma ram em 0xA0000000", 0xA0000000u, ram, mapping);
        CloseHandle(mapping);
    }
    return 0;
}
#else
int memory_probe() {
    std::printf("probe indisponível fora do Windows\n");
    return 0;
}
#endif

}  // namespace

int main(int argc, char** argv) {
    const std::string cmd = argc > 1 ? argv[1] : "";
    if (cmd == "memory-selftest") return memory_selftest();
    if (cmd == "clock-selftest") return clock_selftest();
    if (cmd == "kernel-selftest") return kernel_selftest();
    if (cmd == "memory-probe") return memory_probe();
    std::fprintf(stderr, "uso: ee_tool memory-selftest | clock-selftest | kernel-selftest | memory-probe\n");
    return 2;
}
