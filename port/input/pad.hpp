// Pad do PS2: formato do buffer do scePad (32 bytes) e o mapeamento teclado/controle -> pad.
// O núcleo (este cabeçalho e pad.cpp) não depende de biblioteca nenhuma; a leitura do teclado e dos controles, pelo SDL3, fica em
// pad_sources.cpp. O mapeamento padrão é uma PROPOSTA (decisão da pessoa): fica em pad_default.cfg.
//
// Formato do buffer (conhecimento do SDK público do PS2, a confirmar contra o uso real no jogo):
//   [0] 0x00 = dados válidos, 0xFF = sem pad        [1] (id << 4) | (comprimento em meias-palavras)
//   [2] SELECT bit0, L3 bit1, R3 bit2, START bit3, UP bit4, RIGHT bit5, DOWN bit6, LEFT bit7   (0 = apertado)
//   [3] L2 bit0, R2 bit1, L1 bit2, R1 bit3, TRIANGLE bit4, CIRCLE bit5, CROSS bit6, SQUARE bit7 (0 = apertado)
//   [4] stick direito X  [5] direito Y  [6] esquerdo X  [7] esquerdo Y   (0..255, centro 128; cima = 0)
//   [8..19] pressão (0..255): RIGHT LEFT UP DOWN TRIANGLE CIRCLE CROSS SQUARE L1 R1 L2 R2
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace jlh::input {

// Posição do botão na palavra de 16 bits [3]<<8 | [2] (1 = apertado no PadState; invertido no buffer).
enum PadButton : uint16_t {
    kSelect = 1 << 0, kL3 = 1 << 1, kR3 = 1 << 2, kStart = 1 << 3, kUp = 1 << 4, kRight = 1 << 5, kDown = 1 << 6, kLeft = 1 << 7,
    kL2 = 1 << 8, kR2 = 1 << 9, kL1 = 1 << 10, kR1 = 1 << 11, kTriangle = 1 << 12, kCircle = 1 << 13, kCross = 1 << 14, kSquare = 1 << 15,
};

// Índices dos bytes de pressão (buffer[8 + i]).
enum PressureIndex : int {
    kPressRight, kPressLeft, kPressUp, kPressDown, kPressTriangle, kPressCircle, kPressCross, kPressSquare,
    kPressL1, kPressR1, kPressL2, kPressR2, kPressCount
};

struct PadState {
    uint16_t buttons = 0;  // bits de PadButton, 1 = apertado
    uint8_t rx = 128, ry = 128, lx = 128, ly = 128;
    uint8_t pressure[kPressCount] = {};
    bool operator==(const PadState& o) const;
};

enum class PadMode : uint8_t { Digital, Analog, DualShock2 };  // ids 0x41, 0x73, 0x79
constexpr int kPadBufferSize = 32;

// Escreve o buffer de 32 bytes do scePad. No modo digital os sticks e a pressão não aparecem; no
// analógico só os sticks; no DualShock2 também a pressão.
void encode_pad(const PadState& state, PadMode mode, uint8_t out[kPadBufferSize]);
void encode_no_pad(uint8_t out[kPadBufferSize]);  // controle desconectado
// Inverso, para testes e para checar o buffer: devolve false se o id não for conhecido.
bool decode_pad(const uint8_t in[kPadBufferSize], PadState& state, PadMode& mode);

// Destinos de uma entrada: botões do pad ou direção de um stick.
enum class Target : uint8_t {
    None,
    Select, L3, R3, Start, Up, Right, Down, Left, L2, R2, L1, R1, Triangle, Circle, Cross, Square,
    LStickUp, LStickDown, LStickLeft, LStickRight, RStickUp, RStickDown, RStickLeft, RStickRight,
};
Target target_from_name(const std::string& name);
const char* target_name(Target target);

// Estado de um controle, na forma do XInput (os bits de buttons são os de XINPUT_GAMEPAD_*).
struct XInputPad {
    bool connected = false;
    uint16_t buttons = 0;
    uint8_t lt = 0, rt = 0;
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;
};

struct PadConfig {
    struct KeyBinding { int vk; Target target; };
    struct ButtonBinding { uint16_t mask; Target target; };
    std::vector<KeyBinding> keys;
    std::vector<ButtonBinding> xinput_buttons;
    Target left_trigger = Target::L2;
    Target right_trigger = Target::R2;
    double deadzone = 0.25;          // 0..1, dos sticks do XInput (rescala o resto da faixa)
    int trigger_threshold = 30;      // 0..255: a partir daqui o gatilho vale como botão apertado

    // Lê o texto de configuração; as mensagens de erro (com número de linha) vão para errors.
    bool parse(const std::string& text, std::vector<std::string>& errors);
};

// Nome de tecla -> código virtual do Windows (VK_*); -1 se desconhecido. Sem diferenciar maiúsculas.
int vk_from_name(const std::string& name);

// Combina teclado (códigos VK apertados) e controle (pode ser nulo) em um PadState.
PadState map_inputs(const PadConfig& config, const std::vector<int>& keys_down, const XInputPad* pad);

// Leitura do hardware (SDL3). Só com uma janela do programa em foco, e como estava na última vez que os eventos foram tratados.
constexpr int kKeyEnter = 0x0D, kKeyTab = 0x09, kKeyEscape = 0x1B;
constexpr int kUnnamedKey = 0x100;                                // daqui em diante: teclas que o arquivo de controles não conhece
void poll_keyboard(std::vector<int>& keys_down);                  // VKs apertados, em ordem crescente

}  // namespace jlh::input
