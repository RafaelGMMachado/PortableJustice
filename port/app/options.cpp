#include "options.hpp"
#include "achievements.hpp"
#include "translation.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace jlh::app {
namespace {

using input::PadConfig;
using input::Target;

// Os botões do controle como o XInput os numera, mais os dois gatilhos.
constexpr uint32_t kLeftTrigger = 0x10000, kRightTrigger = 0x20000;

struct Action {
    const char* label;
    Target target;
    bool stick = false;  // no controle é sempre o analógico
};
const Action kHero[] = {
    {"Move Up", Target::LStickUp, true}, {"Move Down", Target::LStickDown, true}, {"Move Left", Target::LStickLeft, true}, {"Move Right", Target::LStickRight, true},
    {"Jump", Target::Triangle}, {"Grab / Throw", Target::Square}, {"Quick Attack", Target::Cross}, {"Strong Attack", Target::Circle}, {"Block", Target::R1},
    {"Power (hold)", Target::L1}, {"Switch Hero", Target::Up}, {"Partner Order 1", Target::Left}, {"Partner Order 2", Target::Down}, {"Partner Order 3", Target::Right},
    {"Camera Up", Target::RStickUp, true}, {"Camera Down", Target::RStickDown, true}, {"Camera Left", Target::RStickLeft, true}, {"Camera Right", Target::RStickRight, true},
    {"Center Camera", Target::L3}, {"Map", Target::R3}};
const Action kMenus[] = {
    {"Up", Target::Up}, {"Down", Target::Down}, {"Left", Target::Left}, {"Right", Target::Right}, {"Select", Target::Cross}, {"Back", Target::Triangle},
    {"Square", Target::Square}, {"Circle", Target::Circle}, {"L1", Target::L1}, {"R1", Target::R1}, {"L2", Target::L2}, {"R2", Target::R2},
    {"Pause", Target::Start}, {"Hero Screen", Target::Select}};

struct Key { const char* name; const char* label; };
const Key kKeys[] = {
    {"BACKSPACE", "Backspace"}, {"TAB", "Tab"}, {"ENTER", "Enter"}, {"SPACE", "Space"}, {"PAGEUP", "Page Up"}, {"PAGEDOWN", "Page Down"}, {"END", "End"}, {"HOME", "Home"},
    {"LEFT", "Left Arrow"}, {"UP", "Up Arrow"}, {"RIGHT", "Right Arrow"}, {"DOWN", "Down Arrow"}, {"INSERT", "Insert"}, {"DELETE", "Delete"}, {"LSHIFT", "Left Shift"},
    {"RSHIFT", "Right Shift"}, {"LCTRL", "Left Ctrl"}, {"RCTRL", "Right Ctrl"}, {"LALT", "Left Alt"}, {"RALT", "Right Alt"}, {"ESC", "Esc"}};

// O nome da tecla no arquivo de controles e na tela; vazio: o arquivo não a conhece.
std::string keyName(int key, std::string* label = nullptr) {
    char name[16] = {};
    if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9')) name[0] = static_cast<char>(key);
    else if (key >= VK_F1 && key <= VK_F12) std::snprintf(name, sizeof name, "F%d", key - VK_F1 + 1);
    else if (key >= VK_NUMPAD0 && key <= VK_NUMPAD9) std::snprintf(name, sizeof name, "NUMPAD%d", key - VK_NUMPAD0);
    for (const Key& known : kKeys)
        if (!name[0] && input::vk_from_name(known.name) == key) {
            if (label) *label = ours(known.label);
            return known.name;
        }
    if (label) *label = key >= VK_NUMPAD0 && key <= VK_NUMPAD9 ? "Num " + std::to_string(key - VK_NUMPAD0) : std::string(name);
    return name;
}

struct Button { uint32_t mask; const char *name, *label, *sony; };
const Button kButtons[] = {
    {0x1000, "A", "A", "Cross"}, {0x2000, "B", "B", "Circle"}, {0x4000, "X", "X", "Square"}, {0x8000, "Y", "Y", "Triangle"}, {0x0100, "LB", "LB", "L1"}, {0x0200, "RB", "RB", "R1"},
    {0x0020, "BACK", "Back", "Share"}, {0x0010, "START", "Start", "Options"}, {0x0040, "LTHUMB", "Left Stick", "L3"}, {0x0080, "RTHUMB", "Right Stick", "R3"},
    {0x0001, "DPAD_UP", "D-Pad Up", "D-Pad Up"}, {0x0002, "DPAD_DOWN", "D-Pad Down", "D-Pad Down"}, {0x0004, "DPAD_LEFT", "D-Pad Left", "D-Pad Left"},
    {0x0008, "DPAD_RIGHT", "D-Pad Right", "D-Pad Right"}, {kLeftTrigger, "LTRIGGER", "LT", "L2"}, {kRightTrigger, "RTRIGGER", "RT", "R2"}};

int keyOf(const PadConfig& config, Target target) {
    for (const auto& key : config.keys)
        if (key.target == target) return key.vk;
    return 0;
}
uint32_t buttonOf(const PadConfig& config, Target target) {
    if (config.left_trigger == target) return kLeftTrigger;
    if (config.right_trigger == target) return kRightTrigger;
    for (const auto& button : config.xinput_buttons)
        if (button.target == target) return button.mask;
    return 0;
}
// O gatilho vira a pressão do botão, que estes não têm (PadConfig::parse).
bool withoutPressure(Target t) { return t == Target::Start || t == Target::Select || t == Target::L3 || t == Target::R3 || t >= Target::LStickUp; }

const char* const kStyles[] = {"Auto", "PS2", "Keyboard", "Xbox", "PlayStation"};
struct Shape { double widest; const char *label, *text; };
const Shape kShapes[] = {{0, "Screen", "auto"}, {4.0 / 3, "4:3", "4:3"}, {16.0 / 10, "16:10", "16:10"}, {16.0 / 9, "16:9", "16:9"}, {21.0 / 9, "21:9", "21:9"}, {32.0 / 9, "32:9", "32:9"}};
constexpr int kShapeCount = static_cast<int>(std::size(kShapes)), kRateCount = static_cast<int>(std::size(kRates));
int shapeOf(double widest) {
    for (int i = 0; i < kShapeCount; ++i)
        if (std::fabs(kShapes[i].widest - widest) < 0.01) return i;
    return -1;
}
constexpr int kScales[] = {0, 1, 2, 4, 8};
int scaleOf(int scale) { return static_cast<int>(std::find(kScales, std::end(kScales), scale) - kScales) % 5; }

int rateOf(int rate) { return static_cast<int>(std::find(kRates, std::end(kRates), rate) - kRates) % kRateCount; }
std::string onOff(bool on) { return ours(on ? "On" : "Off"); }

enum SectionLine { toGraphics, toSound, toGameplay, toControls, toAchievements, words, more, films };
enum GraphicsLine { bright, mode, shape, scale, rate, vsync, sharpness, trail, heat, lighting, looks };
enum SoundLine { music, effects, voice };
enum GameplayLine { split, damage, codes, jump };  // `codes` só na pausa; `jump` só com a história terminada

// As trapaças. `bit`: a marca do jogo enquanto está ligada. As de `kept` dão algo que o save guarda, e não há como desligar.
struct Cheat { const char* label; int code; uint32_t bit; bool kept; };
const Cheat kCheats[] = {{"Invincibility", 9, 0x02, false}, {"Unlimited Energy", 10, 0x04, false}, {"One-Hit Kills", 8, 0x01, false}, {"Double Damage", 0, 0x10, false}, {"Take Less Damage", 3, 0x40, false},
                         {"250 Shields", 4, 0, true}, {"36 Boosts", 5, 0, true}, {"Max Abilities", 6, 0x80, true}, {"All Heroes", 1, 0x08, true}, {"All Costumes", 2, 0x20, true}, {"All Cinematics", 7, 0, true}};
enum ControlsLine { change, style, alone, vibration };
enum ButtonsLine { whose, device, kHead };  // antes da lista de ações

}  // namespace

std::string buttonWord(Target target, ButtonStyle style, const PadConfig& config) {
    std::string label;
    if (style == ButtonStyle::keys) {
        if (const int key = keyOf(config, target)) keyName(key, &label);
    } else if (style == ButtonStyle::xbox || style == ButtonStyle::playstation) {
        const uint32_t mask = buttonOf(config, target);
        const bool sony = style == ButtonStyle::playstation;
        if (!sony && mask == 0x0010) return "Menu";  // como está escrito nos controles de hoje
        if (!sony && mask == 0x0020) return "View";
        for (const Button& known : kButtons)
            if (known.mask == mask) label = mask == 0x0020 ? known.sony : ours(sony ? known.sony : known.label);
    }
    return label;
}

Options::Options(Page page, const Settings& s, const PadConfig& heroNow, const PadConfig& menusNow, const PadConfig& heroUsual, const PadConfig& menusUsual)
    : settings(s), configs{menusNow, heroNow}, usual_{menusUsual, heroUsual}, page_(page) {}

std::string Options::title() const {
    if (page_ == achievements) return ours("Achievements") + " " + std::to_string(achievementsUnlocked()) + "/" + std::to_string(kAchievementCount) + (cheated ? " - " + ours("Off") : "");
    switch (page_) {
        case sections: return names[kOptions];
        case graphics: return ours("Graphics");
        case sound: return ours("Sound");
        case gameplay: return ours("Gameplay");
        case controls: return ours("Controls");
        case buttons: return ours("Change Buttons");
        case textures: return ours("Texture Packs");
        case levels: return ours("Level Select");
        case cheats: return ours("Cheats");
        default: return ours("Quit to Windows");
    }
}

std::vector<Options::Row> Options::rows() const {
    std::vector<Row> out;
    if (page_ == levels) return places;
    if (page_ == quit) return {{ours("No"), ""}, {ours("Yes"), ""}};
    if (page_ == sections) {
        out = {{ours("Graphics"), ""}, {ours("Sound"), ""}, {ours("Gameplay"), ""}, {ours("Controls"), ""}, {ours("Achievements"), ""},
                {ours("Language"), g_languages[settings.language].label, true}, {ours("PSP Extras"), ours(extras || !settings.extras.empty() ? "Added" : "Add")},
                {ours("Xbox Movies"), ours(movies || !settings.movies.empty() ? "Added" : "Add")}};
        if (!achievementsOn) out.erase(out.begin() + toAchievements);
        return out;
    }
    if (page_ == graphics)
        return {{names[kBrightness], std::to_string(game.brightness), true},
                {ours("Screen Mode"), ours(settings.fullScreen ? "Borderless" : "Window"), true},
                {ours("Aspect Ratio"), ours(shapeOf(settings.widest) < 0 ? "Custom" : kShapes[shapeOf(settings.widest)].label), true},
                {ours("Resolution"), settings.scale ? std::to_string(settings.scale) + "x" : ours("Auto"), true},
                {ours("Frame Rate"), !settings.rate ? ours("Screen") : settings.rate < 0 ? ours("No Limit") : std::to_string(settings.rate), true},
                {ours("V-Sync"), onOff(settings.vsync), true},
                {ours("Sharpness"), std::to_string(std::lround(settings.sharpness * 100)), true},
                {ours("Motion Trail"), onOff(settings.trail), true},
                {ours("Heat Haze"), onOff(settings.heat), true},
                {ours("Enhanced Lighting"), onOff(settings.lighting), true},
                {ours("Texture Packs"), ""}};
    if (page_ == sound)
        return {{names[kMusic], std::to_string(game.music), true}, {names[kEffects], std::to_string(game.effects), true}, {ours("Voice Volume"), std::to_string(settings.voice), true}};
    if (page_ == gameplay) {
        out = {{names[kSplit], std::to_string(game.split), true}, {names[kDamage], onOff(game.damage), true}};
        if (canCheat) out.push_back({ours("Cheats"), onOff(cheating)});
        if (!places.empty()) out.push_back({ours("Level Select"), ""});
        return out;
    }
    if (page_ == cheats) {
        for (const Cheat& one : kCheats) {
            const bool on = cheating & one.bit;
            if (one.kept) out.push_back({ours(one.label), ours(on ? "Used" : "Use"), false, !on});
            else out.push_back({ours(one.label), onOff(on), true, !on});
        }
        return out;
    }
    if (page_ == controls)
        return {{ours("Change Buttons"), ""},
                {ours("Button Icons"), ours(kStyles[static_cast<int>(settings.buttons)]), true},
                {ours("One Controller"), ours(settings.padSecond ? "Player 2" : "Player 1"), true},
                {names[kVibration], onOff(game.vibration), true}};
    if (page_ == achievements) {
        for (int i = 0; i < kAchievementCount; ++i) {
            const AchievementState state = achievementState(i);
            const bool counted = state.when.empty() && state.target;
            std::string value = counted ? std::to_string(state.value) + "/" + std::to_string(state.target) : std::to_string(kAchievements[i].points);
            const std::string name = ours(kAchievements[i].title);
            if (textWidth(name) + textWidth(value) > 244) value = " ";  // não cabe; está embaixo, com o resto
            out.push_back({name, value, false, state.when.empty()});
        }
        return out;
    }
    if (page_ == textures) {
        for (const auto& pack : packs) {
            std::string name = (moving_ && static_cast<int>(out.size()) == line_ ? "> " : "") + pack.name;
            while (textWidth(name) > 184) name.pop_back();  // o resto da linha é do "< Off >"
            out.push_back({name, onOff(pack.on), !moving_, !pack.on});
        }
        if (packs.empty()) out.push_back({ours("No packs found"), ""});
        return out;
    }
    out = {{ours("Buttons for"), ours(hero_ ? "Characters" : "Menus"), true}, {ours("Device"), ours(pad_ ? "Controller" : "Keyboard"), true}};
    const PadConfig& config = configs[hero_];
    const auto add = [&](const Action& action) {
        std::string label;
        if (pad_ && action.stick) label = ours("Stick");
        else if (pad_) {
            for (const Button& known : kButtons)
                if (known.mask == buttonOf(config, action.target)) label = known.mask == 0x0020 ? (sony ? known.sony : known.label) : ours(sony ? known.sony : known.label);  // "Back" é também a ação
        } else if (const int key = keyOf(config, action.target)) keyName(key, &label);
        const bool here = waiting_ && static_cast<int>(out.size()) == line_;
        out.push_back({ours(action.label), here ? ours("Press...") : label.empty() ? "-" : label});
    };
    if (hero_) for (const Action& action : kHero) add(action);
    else for (const Action& action : kMenus) add(action);
    out.push_back({ours("Restore Defaults"), ""});
    return out;
}

void Options::update(const std::vector<int>& keys, const input::XInputPad& pad, uint32_t menu, uint32_t menuHeld) {
    const uint32_t buttons = pad.connected ? pad.buttons | (pad.lt > 100 ? kLeftTrigger : 0) | (pad.rt > 100 ? kRightTrigger : 0) : 0;
    int key = 0;
    for (const int k : keys)
        if (started_ && !key && std::find(keys_.begin(), keys_.end(), k) == keys_.end()) key = k;
    const uint32_t fresh = started_ ? buttons & ~buttons_ : 0, button = fresh & (0u - fresh);
    started_ = true, keys_ = keys, buttons_ = buttons;
    if (waiting_) {
        held_ = true;  // a resposta não vale também como um comando do menu
        if (key == VK_ESCAPE) waiting_ = false, note_.clear();
        else if (pad_ ? button != 0 : key != 0) assign(pad_ ? 0 : key, pad_ ? button : 0);
        return;
    }
    if (picking) return void(held_ = true);
    if (held_ && (menuHeld || !keys.empty() || buttons)) return;
    held_ = false;
    if (!menu) return;
    note_.clear();
    const bool sure = std::exchange(sure_, false);
    const int count = static_cast<int>(rows().size());
    if (page_ == textures) return look(menu, count);
    if (menu & kMenuUp) line_ = (line_ + count - 1) % count;
    else if (menu & kMenuDown) line_ = (line_ + 1) % count;
    else if (page_ == cheats && menu & (kMenuLeft | kMenuRight | kMenuCross)) trick(menu & kMenuCross, sure);
    else if (menu & kMenuLeft) choose(-1);
    else if (menu & kMenuRight) choose(1);
    else if (menu & kMenuCross) choose(0);
    else if (menu & kMenuTriangle) {
        back();
    }
}

void Options::open(Page page) {
    back_.push_back({page_, line_});
    page_ = page, line_ = 0;
}

void Options::back() {
    if (back_.empty()) return void(closed = true);
    page_ = back_.back().first, line_ = back_.back().second;
    back_.pop_back();
}

// A página dos pacotes de texturas: os lados ligam e desligam; confirmar pega o pacote, que anda com o cursor até confirmar outra vez.
void Options::look(uint32_t menu, int count) {
    const int step = menu & kMenuUp ? -1 : menu & kMenuDown ? 1 : 0;
    if (step && moving_) {
        const int to = line_ + step;
        if (to >= 0 && to < count) std::swap(packs[line_], packs[to]), line_ = to;
    } else if (step) {
        line_ = (line_ + step + count) % count;
    } else if (menu & kMenuTriangle) {
        if (moving_) moving_ = false;
        else back();
    } else if (!packs.empty()) {
        if (menu & kMenuCross) moving_ = !moving_;
        else if (!moving_) packs[line_].on = !packs[line_].on;
    }
    if (!packs.empty()) settings.packs = jlh::textures::Packs::chosenText(packs);
    tellPack();
}

// A página das trapaças. Os lados só mexem nas que ligam e desligam.
void Options::trick(bool confirmed, bool sure) {
    const Cheat& one = kCheats[line_];
    if (!one.kept) {
        cheat = one.code, cheatOn = !(cheating & one.bit);
        if (achievementsOn) note_ = ours(cheatsKept ? "This save has no achievements." : cheatOn ? "Achievements are off." : "Achievements return in the next level.");
    } else if (confirmed && !(cheating & one.bit)) {
        if (sure) cheat = one.code, cheatOn = true, note_ = achievementsOn ? ours("Done. No achievements in this save.") : "";
        else sure_ = true, note_ = ours(cheatsKept || !achievementsOn ? "The save keeps it. Confirm again." : "No achievements in this save. Sure?");
    }
}

void Options::tellPack() {
    if (page_ != textures) return;
    if (packs.empty()) return void(note_ = ours("Put them in the textures folder."));
    if (moving_) return void(note_ = ours("Up or down moves it. The top one wins."));
    const auto& pack = packs[line_];
    note_ = pack.author.empty() ? "" : ours("By") + " " + pack.author + ".";
    const std::string version = (note_.empty() ? "" : " ") + ours("Version") + " " + pack.version + ".";
    if (!pack.version.empty() && textWidth(note_ + version) < 300) note_ += version;
    if (note_.empty()) note_ = std::to_string(pack.files) + " " + ours("textures") + ".";
}

// Confirmar (0) ou os lados (-1 e 1) na linha atual.
void Options::choose(int side) {
    const int step = side ? side : 1;
    const auto slide = [&](int& value, int least = 0) {  // de cinco em cinco, sem dar a volta
        value = std::clamp(side > 0 ? value / 5 * 5 + 5 : side < 0 ? (value + 4) / 5 * 5 - 5 : value, least, 100);
    };
    const auto turn = [&](int now, int count) { return ((now < 0 ? 0 : now + step) + count) % count; };
    if (page_ == achievements) {
        line_ = std::clamp(line_ + 5 * side, 0, kAchievementCount - 1);  // os lados andam mais depressa na lista
    } else if (page_ == levels) {
        if (!side) closed = true, place = line_;
        line_ = std::clamp(line_ + 5 * side, 0, static_cast<int>(places.size()) - 1);
    } else if (page_ == quit) {
        if (!side) closed = true, leave = line_ == 1;
    } else if (page_ == buttons) {
        const int last = static_cast<int>(rows().size()) - 1;
        if (line_ == whose) hero_ = !hero_;
        else if (line_ == device) pad_ = !pad_;
        else if (side) return;
        else if (line_ == last) configs[hero_] = usual_[hero_], note_ = ours("Defaults restored.");
        else if (pad_ && hero_ && kHero[line_ - kHead].stick) note_ = ours("The stick can't be changed.");
        else waiting_ = true, note_ = ours(pad_ ? "Press a button. Esc cancels." : "Press a key. Esc cancels.");
    } else if (page_ == graphics) switch (line_) {
        case bright: slide(game.brightness); break;
        case mode: settings.fullScreen = !settings.fullScreen; break;
        case shape: settings.widest = kShapes[turn(shapeOf(settings.widest), kShapeCount)].widest; break;
        case scale: settings.scale = kScales[turn(scaleOf(settings.scale), 5)], note_ = ours("Used the next time you play."); break;
        case rate: settings.rate = kRates[turn(rateOf(settings.rate), kRateCount)]; break;
        case vsync: settings.vsync = !settings.vsync; break;
        case sharpness: settings.sharpness = static_cast<float>(turn(static_cast<int>(std::lround(settings.sharpness * 10)), 11)) / 10; break;
        case trail: settings.trail = !settings.trail; break;
        case heat: settings.heat = !settings.heat; break;
        case lighting: settings.lighting = !settings.lighting; break;
        case looks:
            if (side) break;
            open(textures), tellPack();
            if (packs.size() > 1) note_ = ours("Confirm picks one up to move.");
            break;
        default: break;
    } else if (page_ == sound) {
        slide(line_ == music ? game.music : line_ == effects ? game.effects : settings.voice);
    } else if (page_ == gameplay) switch (line_ + (line_ >= codes && !canCheat)) {
        case split: slide(game.split, 50); break;
        case damage: game.damage = !game.damage; break;
        case codes: if (!side) open(cheats), note_ = achievementsOn ? ours(cheatsKept ? "This save has no achievements." : "With a cheat on, no achievements.") : ""; break;
        case jump: if (!side) open(levels), line_ = here, note_ = ours("The save goes on from there."); break;
        default: break;
    } else if (page_ == controls) switch (line_) {
        case change: if (!side) open(buttons); break;
        case style: settings.buttons = static_cast<ButtonStyle>(turn(static_cast<int>(settings.buttons), 5)); break;
        case alone: settings.padSecond = !settings.padSecond, note_ = ours(settings.padSecond ? "Player 1 stays on the keyboard." : "Player 1 has it and the keyboard."); break;
        case vibration: game.vibration = !game.vibration; break;
        default: break;
    } else switch (line_ + (line_ >= toAchievements && !achievementsOn)) {
        case toGraphics: if (!side) open(graphics); break;
        case toSound: if (!side) open(sound); break;
        case words: settings.language = turn(settings.language, static_cast<int>(g_languages.size())), note_ = ours("Used the next time you play."); break;
        case toGameplay: if (!side) open(gameplay); break;
        case toControls: if (!side) open(controls); break;
        case toAchievements: if (!side) open(achievements); break;
        case more:
            if (side) break;
            if (extras) note_ = ours("The game already has them.");
            else picking = true, xbox = false, note_ = ours("Pick your PSP disc image (.iso).");
            break;
        case films:
            if (side) break;
            if (movies) note_ = ours("The game already has them.");
            else picking = true, xbox = true, note_ = ours("Pick your Xbox disc image (.iso).");
            break;
        default: break;
    }
}

void Options::picked(const std::string& disc, bool good) {
    picking = false;
    note_ = disc.empty() ? "" : ours(good ? "Used the next time you play." : xbox ? "Not the Xbox disc of this game." : "Not the PSP disc of this game.");
    if (good && !disc.empty()) (xbox ? settings.movies : settings.extras) = disc;
}

// A tecla nova fica com esta ação. Se era de outra, da mesma lista, a outra fica com a tecla antiga desta.
void Options::assign(int key, uint32_t button) {
    PadConfig& config = configs[hero_];
    const Target target = (hero_ ? kHero : kMenus)[line_ - kHead].target;
    Target loser = Target::None;
    std::string label;
    // Pausar e a tela do herói valem também com o jogo andando: a tecla deles não pode ser de um comando do personagem.
    for (const Target always : {Target::Start, Target::Select}) {
        const PadConfig& other = configs[!hero_];
        bool taken = hero_ && (key ? keyOf(other, always) == key : buttonOf(other, always) == button);
        for (const Action& row : kHero) taken |= !hero_ && target == always && (key ? keyOf(other, row.target) == key : buttonOf(other, row.target) == button);
        if (taken) return void(note_ = ours(hero_ ? "It pauses the game. Try another." : "A character uses it. Try another."));
    }
    if (key) {
        if (keyName(key, &label).empty()) return void(note_ = ours("That key can't be used. Try another."));
        const int old = keyOf(config, target);
        if (old == key) return void((waiting_ = false, note_.clear()));
        for (const auto& other : config.keys)
            if (other.vk == key && other.target != target) loser = other.target;
        std::erase_if(config.keys, [&](const auto& k) { return k.vk == key || k.target == target; });
        config.keys.push_back({key, target});
        if (loser != Target::None && old && !keyOf(config, loser)) config.keys.push_back({old, loser});
    } else {
        const uint32_t old = buttonOf(config, target);
        if (old == button) return void((waiting_ = false, note_.clear()));
        for (const Button& known : kButtons)
            if (known.mask == button) label = known.label;
        if (label.empty()) return;
        const auto trigger = [&](uint32_t which) -> Target* { return which == kLeftTrigger ? &config.left_trigger : which == kRightTrigger ? &config.right_trigger : nullptr; };
        if (Target* const place = trigger(button)) loser = *place;
        for (const auto& other : config.xinput_buttons)
            if (other.mask == button) loser = other.target;
        if ((trigger(button) && withoutPressure(target)) || (trigger(old) && loser != Target::None && withoutPressure(loser)))
            return void(note_ = ours("LT and RT can't do this. Try another."));
        std::erase_if(config.xinput_buttons, [&](const auto& b) { return b.mask == button || b.target == target; });
        const auto put = [&](uint32_t which, Target to) {
            if (Target* const place = trigger(which)) *place = to;
            else if (which && to != Target::None) config.xinput_buttons.push_back({static_cast<uint16_t>(which), to});
        };
        // Um gatilho não fica sem função: sem outra, faz a do lado dele no PS2, que o personagem não usa.
        put(old, loser == Target::None ? (old == kLeftTrigger ? Target::L2 : Target::R2) : loser);
        put(button, target);
    }
    waiting_ = false, note_.clear();
    const auto tell = [&](const Action& action) {
        if (loser != Target::None && action.target == loser) note_ = ours("Swapped with") + " " + ours(action.label) + ".";
    };
    if (hero_) for (const Action& action : kHero) tell(action);
    else for (const Action& action : kMenus) tell(action);
}

std::string controlsText(const PadConfig& hero, const PadConfig& menus) {
    std::string out =
        "# Keyboard and controller, written by the options of the game (Options, Controls, Change Buttons). It can be edited by hand; delete it to go back to the usual ones.\n"
        "# key <KEY> = <PS2 BUTTON> and xinput <CONTROLLER BUTTON> = <PS2 BUTTON>. The names are listed in port/input/pad_default.cfg, in the source code.\n";
    for (const PadConfig* config : {&hero, &menus}) {
        out += config == &hero ? "\n[heroes]\n" : "\n[menus]\n";
        char line[96];
        std::snprintf(line, sizeof line, "deadzone = 0.%03d\ntrigger_threshold = %d\n", static_cast<int>(std::lround(config->deadzone * 1000)), config->trigger_threshold);
        out += line;
        for (const auto& key : config->keys) out += "key " + keyName(key.vk) + " = " + input::target_name(key.target) + "\n";
        for (const auto& button : config->xinput_buttons)
            for (const Button& known : kButtons)
                if (known.mask == button.mask) out += std::string("xinput ") + known.name + " = " + input::target_name(button.target) + "\n";
        out += std::string("xinput LTRIGGER = ") + input::target_name(config->left_trigger) + "\nxinput RTRIGGER = " + input::target_name(config->right_trigger) + "\n";
    }
    return out;
}

// As linhas do arquivo com estes valores novos; uma que falta vai para o fim.
static std::string withValues(std::string text, const std::vector<std::pair<std::string, std::string>>& values) {
    for (const auto& [name, value] : values) {
        bool found = false;
        for (size_t at = 0; at < text.size();) {
            const size_t end = std::min(text.find('\n', at), text.size());
            std::string line = text.substr(at, end - at);
            const size_t from = line.find_first_not_of(" \t");
            const size_t equal = line.find('=');
            std::string left = equal == std::string::npos || from == std::string::npos ? "" : line.substr(from, equal - from);
            left = left.substr(0, left.find_last_not_of(" \t") + 1);
            if (nameNow(left) == name) {
                line = name + (value.empty() ? " =" : " = ") + value + (!line.empty() && line.back() == '\r' ? "\r" : "");
                text.replace(at, end - at, line), found = true;
            }
            at += line.size() + 1;
        }
        if (!found) text += (text.empty() || text.back() == '\n' ? "" : "\n") + name + " = " + value + "\n";
    }
    return text;
}

std::string placeText(std::string text, const Settings& s) {
    return withValues(std::move(text), {{"window", std::to_string(s.width) + "x" + std::to_string(s.height) + (s.maximized ? " maximized" : "")}, {"position", std::to_string(s.left) + "," + std::to_string(s.top)}});
}

std::string settingsNow(const std::string& old) {
    std::vector<std::pair<std::string, std::string>> values;
    std::string rest;
    const auto trim = [](const std::string& s) {
        const size_t first = s.find_first_not_of(" \t\r");
        return first == std::string::npos ? std::string() : s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
    };
    for (size_t at = old.starts_with("\xEF\xBB\xBF") ? 3 : 0, end; at < old.size(); at = end + 1) {
        end = std::min(old.find('\n', at), old.size());
        const std::string line = trim(old.substr(at, end - at));
        const size_t equal = line.find('=');
        if (line.empty() || line[0] == '#') continue;
        if (equal == std::string::npos) {
            rest += line + "\n";  // o erro que ela dá continua aparecendo
            continue;
        }
        const std::string name = nameNow(trim(line.substr(0, equal)));
        values.emplace_back(name, valueNow(name, trim(line.substr(equal + 1))));
    }
    return withValues(kSettingsText, values) + rest;
}

std::string settingsText(std::string text, const Settings& s) {
    char sharp[16];
    const int hundredths = static_cast<int>(std::lround(s.sharpness * 100));  // em inteiros: no meio do jogo as contas arredondam para baixo
    std::snprintf(sharp, sizeof sharp, "%d.%02d", hundredths / 100, hundredths % 100);
    static const char* const kNames[] = {"auto", "ps2", "keyboard", "xbox", "playstation"};
    const auto yes = [](bool on) { return on ? "yes" : "no"; };
    std::vector<std::pair<std::string, std::string>> values = {{"fullscreen", yes(s.fullScreen)}, {"scale", s.scale ? std::to_string(s.scale) : "auto"},
                                                               {"sharpness", sharp}, {"framerate", rateText(s.rate)}, {"vsync", yes(s.vsync)}, {"motion_trail", yes(s.trail)},
                                                               {"heat_haze", yes(s.heat)}, {"lighting", yes(s.lighting)}, {"voice_volume", std::to_string(s.voice)}, {"button_icons", kNames[static_cast<int>(s.buttons)]},
                                                               {"one_controller", s.padSecond ? "player2" : "player1"}, {"language", g_languages[s.language].setting}};
    if (shapeOf(s.widest) >= 0) values.push_back({"aspect", kShapes[shapeOf(s.widest)].text});
    if (!s.packs.empty()) values.push_back({"texture_packs", s.packs});
    if (!s.extras.empty()) values.push_back({"psp", s.extras});
    if (!s.movies.empty()) values.push_back({"xbox", s.movies});
    return withValues(std::move(text), values);
}

}  // namespace jlh::app
