// Só para os testes: as regras do RetroAchievements sobre a memória, conferidas a cada quadro, para comparar com os avisos de achievement_hooks.cpp;
// e os passos que um teste manda o jogo dar.
#include <cstdio>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "../../third_party/recomp-achievements/rcheevos/include/rc_runtime.h"
#include "achievements.hpp"
#include "console.hpp"

namespace jlh::app {
namespace {

rc_runtime_t g_rules;
std::vector<std::string> g_names;
std::multimap<int, std::string> g_steps;

uint32_t readMemory(uint32_t address, uint8_t* out, uint32_t count, void*) {
    std::memset(out, 0, count);
    if ((address >= kRam && address + count <= kRamEnd) || (isExtra(address) && isExtra(address + count - 1)) ||
        (isReserve(address) && isReserve(address + count - 1))) std::memcpy(out, reinterpret_cast<const void*>(address), count);
    return count;
}

void onRule(const rc_runtime_event_t* event) {
    if (event->type == RC_RUNTIME_EVENT_ACHIEVEMENT_TRIGGERED) std::printf("rule: %s\n", g_names[event->id].c_str());
}

}  // namespace

void openRules(const std::filesystem::path& file) {  // uma por linha: o nome, um espaço e a regra
    rc_runtime_init(&g_rules);
    std::ifstream in(file);
    for (std::string name, rule; in >> name && std::getline(in >> std::ws, rule); g_names.push_back(name))
        if (const int wrong = rc_runtime_activate_achievement(&g_rules, static_cast<uint32_t>(g_names.size()), rule.c_str(), nullptr, 0)) fail("%s: wrong rule (%d)", name.c_str(), wrong);
}

void rulesFrame() {
    if (!g_names.empty()) rc_runtime_do_frame(&g_rules, onRule, readMemory, nullptr, nullptr);
}

bool testing = false;

void openSteps(const char* list) {
    testing = true;
    std::istringstream in(list);
    for (std::string step; in >> step;) g_steps.emplace(std::atoi(step.c_str()), step.substr(step.find(':') + 1));
}

// "ENDEREÇO=VALOR" escreve (com .b, um byte só; com 'texto, o texto); "ENDEREÇO(a,b)" chama a função. Tudo em hexadecimal.
void stepsFrame(int frame) {
    for (auto [step, end] = g_steps.equal_range(frame); step != end; ++step) {
        char* rest = nullptr;
        const uint32_t address = std::strtoul(step->second.c_str(), &rest, 16);
        if (*rest == '(') {
            uint32_t values[9] = {};
            for (int i = 0; i < 9 && *rest != ')'; ++i) values[i] = std::strtoul(rest + 1, &rest, 16);
            call(address, values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7], values[8]);
        } else if (!std::strncmp(rest, "='", 2)) std::strcpy(&at<char>(address), rest + 2);
        else if (!std::strncmp(rest, ".b=", 3)) at<uint8_t>(address) = static_cast<uint8_t>(std::strtoul(rest + 3, nullptr, 16));
        else if (*rest == '=') at<uint32_t>(address) = std::strtoul(rest + 1, nullptr, 16);
        else fail("--do: this is not clear: %s", step->second.c_str());
    }
}

}  // namespace jlh::app
