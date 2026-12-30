#include "achievements.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <deque>
#include <fstream>
#include <iterator>
#include <vector>

#define CJSON_HIDE_SYMBOLS
#include "../../third_party/recomp-achievements/cjson/cJSON.h"
#include "../../third_party/recomp-achievements/include/rl_achievements.h"
#include "console.hpp"
#include "loading.hpp"
#include "video.hpp"

namespace jlh::app {
namespace {

constexpr int kNoticeFrames = 300;

bool g_open = false, g_unsaved = false;
bool g_cheats = false;                            // o RecompLauncher já sabe
bool g_cheated = false;                           // nesta fase
std::string g_stage;                              // a fase do quadro anterior e o relógio dela
int32_t g_clock = 0;
std::filesystem::path g_file;
std::vector<std::string> g_when;                  // de cada uma; vazio: ainda não
cJSON* g_data = nullptr;                          // o arquivo inteiro
bool g_broken = false;                            // havia um que não deu para ler
std::deque<int> g_notices;
int g_shown = 0;                                  // quadros do primeiro aviso

// {"achievements": {"nome": "2026-12-28 14:03", ...}, "counts": {"nome": 3, ...}}. O que o arquivo tem a mais, de outra versão do jogo, continua nele.
cJSON* names() { return cJSON_GetObjectItemCaseSensitive(g_data, "achievements"); }

void load() {
    std::ifstream in(g_file, std::ios::binary);
    const std::string text((std::istreambuf_iterator<char>(in)), {});
    g_data = cJSON_ParseWithLength(text.c_str(), text.size() + 1);
    // Os nomes de antes, em português.
    for (const auto& [old, now] : {std::pair{"conquistas", "achievements"}, std::pair{"contagens", "counts"}})
        if (!cJSON_HasObjectItem(g_data, now))
            if (cJSON* const item = cJSON_DetachItemFromObjectCaseSensitive(g_data, old)) cJSON_AddItemToObject(g_data, now, item);
    if (!cJSON_IsObject(names())) {
        g_broken = !text.empty();
        cJSON_Delete(g_data);
        g_data = cJSON_CreateObject();
        cJSON_AddObjectToObject(g_data, "achievements");
    }
    for (int i = 0; i < kAchievementCount; ++i)
        if (const cJSON* const when = cJSON_GetObjectItemCaseSensitive(names(), kAchievements[i].event)) g_when[i] = cJSON_IsString(when) && *when->valuestring ? when->valuestring : "?";
}

// Grava ao lado e troca: uma falha no meio não estraga o que havia. O que não deu para gravar fica para a próxima vez.
void save() {
    std::error_code error;
    if (g_file.has_parent_path()) std::filesystem::create_directories(g_file.parent_path(), error);
    for (int i = 0; i < kAchievementCount; ++i)
        if (!g_when[i].empty() && !cJSON_HasObjectItem(names(), kAchievements[i].event)) cJSON_AddStringToObject(names(), kAchievements[i].event, g_when[i].c_str());
    char* const text = cJSON_Print(g_data);
    const std::filesystem::path part = std::filesystem::path(g_file) += ".new";
    std::ofstream out(part, std::ios::binary);
    out << text << "\n";
    out.close();
    cJSON_free(text);
    if (out && g_broken) std::filesystem::rename(g_file, std::filesystem::path(g_file) += ".damaged", error);  // não deu para ler: fica guardado ao lado
    if (out && !error) g_broken = false, std::filesystem::rename(part, g_file, error);
    const bool failed = !out || error;
    if (failed && !g_unsaved) std::fprintf(stderr, "achievements: could not write the file\n");
    g_unsaved = failed;
}

}  // namespace

void openAchievements(const std::filesystem::path& file) {
    g_open = true, g_file = file, g_when.assign(kAchievementCount, {});
    load();
    // Sem o launcher a biblioteca não faz nada. O que saiu antes, talvez fora dele, vai como já obtido; ele guarda cada uma uma vez só.
    rl_ach_init("", nullptr, nullptr);
    for (int i = 0; i < kAchievementCount; ++i)
        if (!g_when[i].empty()) rl_ach_event_earlier(kAchievements[i].event);
}

void unlockAchievement(const char* event) {
    if (!g_open || achievementsBlocked()) return;
    const HostFloat host;  // vem de dentro das contas do jogo
    int index = 0;
    while (index < kAchievementCount && std::strcmp(kAchievements[index].event, event)) ++index;
    if (index == kAchievementCount) fail("unknown achievement: %s", event);
    if (!g_when[index].empty()) return;
    char when[32];
    const std::time_t now = std::time(nullptr);
    std::strftime(when, sizeof when, "%Y-%m-%d %H:%M", std::localtime(&now));
    g_when[index] = when;
    g_notices.push_back(index);
    std::printf("achievement: %s\n", event);
    rl_ach_event(event);
    save();
}

void countAchievement(const char* event) {
    uint32_t value, target;
    if (!g_open || achievementsBlocked() || !achievementCount(event, value, target) || value >= target) return;
    const HostFloat host;
    cJSON* all = cJSON_GetObjectItemCaseSensitive(g_data, "counts");
    if (!cJSON_IsObject(all)) cJSON_DeleteItemFromObjectCaseSensitive(g_data, "counts"), all = cJSON_AddObjectToObject(g_data, "counts");
    cJSON_DeleteItemFromObjectCaseSensitive(all, event);
    cJSON_AddNumberToObject(all, event, value + 1);
    if (value + 1 == target) unlockAchievement(event);
    save();
}

bool achievementCount(const char* event, uint32_t& value, uint32_t& target) {
    const Achievement* const found = std::find_if(kAchievements, kAchievements + kAchievementCount, [&](const Achievement& a) { return !std::strcmp(event, a.event); });
    if (found == kAchievements + kAchievementCount || !found->count) return false;
    const HostFloat host;
    const cJSON* const kept = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(g_data, "counts"), event);
    target = static_cast<uint32_t>(found->count), value = cJSON_IsNumber(kept) ? static_cast<uint32_t>(std::clamp(kept->valueint, 0, found->count)) : 0;
    return true;
}

// As trapaças: a marca do jogo (0x4C0120) diz as ligadas.
bool achievementsBlocked() { return g_cheated || cheatsKept || at<uint8_t>(0x004C0120); }

bool cheatsKept = false;

void achievementsFrame() {
    // Desligar logo antes da conquista não adianta: ela só volta na fase seguinte, ou nesta recomeçada (o relógio do jogo volta a zero).
    const int32_t clock = at<int32_t>(0x003F736C);
    const char* const stage = &at<char>(0x00575A21);
    if (at<uint8_t>(0x004C0120)) g_cheated = true;
    else if (g_stage != stage || clock < g_clock) g_cheated = false;
    g_stage = stage, g_clock = clock;
    if (!g_open) return;
    if (achievementsBlocked() && !g_cheats) g_cheats = true, rl_ach_casual("cheats");
    rl_ach_frame();
}

void achievementsSaveLoaded() {
    if (g_open) rl_ach_save_loaded();
}

void closeAchievements() {
    if (!g_open) return;
    if (g_unsaved) save();
    rl_ach_shutdown();
}

AchievementState achievementState(int index) {
    AchievementState out;
    if (!g_open) return out;
    out.when = g_when[index];
    if (out.when.empty() && !achievementProgress(kAchievements[index].event, out.value, out.target)) out.value = out.target = 0;
    return out;
}

int achievementsUnlocked() { return static_cast<int>(std::count_if(g_when.begin(), g_when.end(), [](const std::string& when) { return !when.empty(); })); }

int achievementPoints(bool all) {
    int sum = 0;
    for (int i = 0; i < kAchievementCount; ++i)
        if (all || (g_open && !g_when[i].empty())) sum += kAchievements[i].points;
    return sum;
}

int nextNotice() {
    if (g_notices.empty() || g_video.movie || loadingScreen()) return -1;  // espera a tela voltar a ser do jogo
    if (rl_ach_quiet_toasts()) return g_notices.clear(), -1;               // o launcher mostra o dele
    const int index = g_notices.front();
    if (++g_shown >= kNoticeFrames) g_shown = 0, g_notices.pop_front();
    return index;
}

}  // namespace jlh::app
