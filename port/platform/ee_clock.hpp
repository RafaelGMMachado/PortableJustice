// Relógio de alta resolução com a visão dos contadores do EE.
// FATO (documentação pública do R5900/EE): CPU a 294,912 MHz; barramento a 147,456 MHz; os timers do
// EE contam o clock do barramento dividido por 1, 16 ou 256 e têm 16 bits. O ajuste fino fica para
// quando o código do jogo mostrar quais contadores usa (HIPÓTESE: Count do COP0 e timers 0..3).
#pragma once

#include <cstdint>

namespace jlh::platform {

constexpr uint64_t kEeCpuHz = 294912000ull;
constexpr uint64_t kEeBusHz = 147456000ull;

// Fonte de ticks monotônica. A fonte manual existe para os testes serem determinísticos.
class ClockSource {
public:
    virtual ~ClockSource() = default;
    virtual uint64_t ticks() const = 0;
    virtual uint64_t hz() const = 0;
};

class HostClock final : public ClockSource {  // std::chrono::steady_clock (QueryPerformanceCounter no Windows)
public:
    uint64_t ticks() const override;
    uint64_t hz() const override;
};

class ManualClock final : public ClockSource {
public:
    explicit ManualClock(uint64_t hz = 1000000000ull) : hz_(hz) {}
    void advance(uint64_t ticks) { now_ += ticks; }
    uint64_t ticks() const override { return now_; }
    uint64_t hz() const override { return hz_; }

private:
    uint64_t now_ = 0;
    uint64_t hz_;
};

// ticks * to_hz / from_hz sem estourar 64 bits enquanto from_hz * to_hz < 2^64 (cobre fontes de até
// ~6e10 Hz para destino de 294,912 MHz).
uint64_t scale_ticks(uint64_t ticks, uint64_t from_hz, uint64_t to_hz);

enum class TimerPrescale : uint8_t { Bus1 = 0, Bus16 = 1, Bus256 = 2 };

class EeClock {
public:
    explicit EeClock(const ClockSource& source) : source_(source), origin_(source.ticks()) {}

    uint64_t cpu_cycles() const;   // ciclos da CPU desde a construção (64 bits: não dá a volta)
    uint64_t bus_cycles() const;   // ciclos do barramento desde a construção
    uint32_t cop0_count() const { return uint32_t(cpu_cycles()); }  // Count do COP0: 32 bits, dá a volta
    uint16_t timer_count(TimerPrescale prescale) const;             // timers do EE: 16 bits
    uint64_t microseconds() const;

private:
    const ClockSource& source_;
    uint64_t origin_;
    uint64_t elapsed() const { return source_.ticks() - origin_; }
};

}  // namespace jlh::platform
