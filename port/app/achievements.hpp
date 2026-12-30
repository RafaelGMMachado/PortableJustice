// As conquistas. Quem as libera são as funções do jogo (achievement_hooks.cpp). O jogo guarda sozinho o que saiu e, aberto pelo RecompLauncher,
// avisa por um evento com o nome da conquista.
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

namespace jlh::app {

struct Achievement {
    uint32_t id;
    const char *event, *title, *description;
    int points, icon, count;  // count: quantas vezes, nas que vão somando de uma partida para outra
};
extern const Achievement kAchievements[];  // achievements_list.cpp
extern const int kAchievementCount;
extern const uint32_t kAchievementIcons[][1280];  // 64 x 64: a paleta e os pontos

// Quem joga não as tem nesta versão: há avisos na hora errada. Os testes as ligam com --achievements.
inline bool achievementsOn = true;
void openAchievements(const std::filesystem::path& file);  // onde fica o que já saiu; sem chamar isto não há conquistas
void unlockAchievement(const char* event);                 // de novo não faz nada
void countAchievement(const char* event);                  // mais uma vez; na última, libera
bool achievementCount(const char* event, uint32_t& value, uint32_t& target);  // falso nas que não somam
bool achievementsBlocked();                                // há trapaça ligada, ou houve nesta fase: nada é liberado nem contado
extern bool cheatsKept;                                    // usaram neste save uma que ele guarda: bloqueadas nele para sempre
void achievementsFrame();                                  // no fim de cada quadro
void achievementsSaveLoaded();                             // um save acaba de ser lido
void closeAchievements();

struct AchievementState {
    std::string when;               // "2026-12-28 14:03"; vazio: ainda não
    uint32_t value = 0, target = 0;  // o quanto falta, nas que contam
};
AchievementState achievementState(int index);
bool achievementProgress(const char* event, uint32_t& value, uint32_t& target);  // falso nas que não contam
int achievementsUnlocked();
int achievementPoints(bool all);

// Desenham com o que o jogo usa na HUD; só dentro da tarefa de desenho dos menus.
int textWidth(const std::string& text);  // na fonte das linhas dos menus
int nextNotice();  // a conquista do aviso, ou -1; conta um quadro mostrado
void drawNotice(int index);
void drawAchievement(int index, int x, int y);  // o ícone e, ao lado, o que ela pede

// Para os testes (achievement_rules.cpp).
void openRules(const std::filesystem::path& file);
void rulesFrame();
extern bool testing;  // com --do: diz também cada inimigo derrotado
void openSteps(const char* list);
void stepsFrame(int frame);

}  // namespace jlh::app
