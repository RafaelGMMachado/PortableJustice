// Os relatórios HID do DualShock 4 e do DualSense, por USB e Bluetooth. Só o formato, público (o driver hid-playstation do Linux, por exemplo); quem
// fala com o aparelho é playstation_sources.cpp. Os botões saem no lugar que têm no controle de Xbox, e o arquivo de controles vale para os dois.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "pad.hpp"

namespace jlh::input {

enum class SonyModel : uint8_t { none, dualshock4, dualsense };

SonyModel sony_model(uint32_t vendor, uint32_t product);
// Falso: não é um relatório dos botões, e `out` fica como estava.
bool read_sony_report(SonyModel model, bool bluetooth, const uint8_t* report, size_t size, XInputPad& out);
// O relatório que põe os motores nesta força, sem mexer na luz. `sequence`: um a mais a cada envio.
std::vector<uint8_t> sony_rumble(SonyModel model, bool bluetooth, bool small, uint8_t big, uint8_t sequence);

}  // namespace jlh::input
