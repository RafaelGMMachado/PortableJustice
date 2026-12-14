#include "ee_clock.hpp"

#include <chrono>

namespace jlh::platform {

uint64_t HostClock::ticks() const {
    return uint64_t(std::chrono::steady_clock::now().time_since_epoch().count());
}

uint64_t HostClock::hz() const {
    using period = std::chrono::steady_clock::period;
    return uint64_t(period::den / period::num);
}

uint64_t scale_ticks(uint64_t ticks, uint64_t from_hz, uint64_t to_hz) {
    return (ticks / from_hz) * to_hz + (ticks % from_hz) * to_hz / from_hz;
}

uint64_t EeClock::cpu_cycles() const { return scale_ticks(elapsed(), source_.hz(), kEeCpuHz); }
uint64_t EeClock::bus_cycles() const { return scale_ticks(elapsed(), source_.hz(), kEeBusHz); }

uint16_t EeClock::timer_count(TimerPrescale prescale) const {
    static const unsigned shift[] = {0, 4, 8};
    return uint16_t(bus_cycles() >> shift[unsigned(prescale)]);
}

uint64_t EeClock::microseconds() const { return scale_ticks(elapsed(), source_.hz(), 1000000ull); }

}  // namespace jlh::platform
