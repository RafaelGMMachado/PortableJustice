// As palavras START e SELECT que alguns avisos trazem escritas viram a tecla ou o botão de quem o aviso é, na hora de medir e de desenhar: as tabelas ficam
// como são, e a largura, o meio e a quebra de linha saem certos em qualquer idioma. Só em maiúsculas e inteiras: é assim que os textos chamam os dois
// botões, e em nenhum outro lugar ("Start New Game", "Select Hero").
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#include "buttons.hpp"

extern "C" int port_word_player();  // menus.cpp

namespace {

std::string g_words[2][2];  // de cada jogador, no lugar de START e de SELECT; vazio: fica a palavra
constexpr const char* kNames[2] = {"START", "SELECT"};

bool letter(uint32_t c) { return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_' || c >= 0xC0; }

// Qual das duas começa aqui; -1: nenhuma. Quem mede palavra por palavra passa pedaços: o que vem depois está no texto, além do comprimento pedido.
template <class C> int wordAt(const C* text, size_t at) {
    if (at && letter(text[at - 1])) return -1;
    for (int which = 0; which < 2; ++which) {
        size_t i = 0;
        while (kNames[which][i] && text[at + i] == static_cast<C>(kNames[which][i])) ++i;
        if (!kNames[which][i] && !letter(text[at + i])) return which;
    }
    return -1;
}

// O texto com a troca, ou ele mesmo. `length` é o que o jogo conta: as letras que valem, ou um número grande.
template <class C> const C* swapped(const C* text, int32_t& length) {
    if (!length || (g_words[0][0].empty() && g_words[0][1].empty() && g_words[1][0].empty() && g_words[1][1].empty())) return text;
    static std::vector<C> out;
    bool found = false;
    const size_t end = length < 0 ? SIZE_MAX : static_cast<size_t>(length);
    size_t kept = 0;  // até onde o texto já está em `out`
    for (size_t i = 0; i < end && text[i]; ++i) {
        if (text[i] != 'S') continue;
        const int which = wordAt(text, i);
        if (which < 0) continue;
        const std::string& word = g_words[port_word_player()][which];
        if (word.empty()) continue;
        if (!found) out.clear();
        found = true;
        out.insert(out.end(), text + kept, text + i);
        // Cortada no meio (uma palavra que se mede letra por letra), aparece a mesma parte da nova.
        const size_t whole = which ? 6 : 5, part = std::min(whole, end - i);
        for (size_t k = 0; k < word.size() * part / whole; ++k) out.push_back(static_cast<C>(static_cast<uint8_t>(word[k])));
        i += part - 1, kept = i + 1;
    }
    if (!found) return text;
    for (size_t i = kept; i < end && text[i]; ++i) out.push_back(text[i]);
    length = static_cast<int32_t>(out.size());
    out.push_back(0);
    return out.data();
}

}  // namespace

void jlh::app::showWords(int player, const std::string& start, const std::string& select) { g_words[player][0] = start, g_words[player][1] = select; }

extern "C" {

int32_t port_text_width(void* font, const uint8_t* text, int32_t length);
int32_t port_text_width_wide(void* font, const uint16_t* text, int32_t length);
void port_text_glyphs(int32_t x, int32_t y, const uint16_t* text, int32_t length);

int32_t FUN_0014d410(void* font, const uint8_t* text, int32_t length) {
    text = swapped(text, length);
    return port_text_width(font, text, length);
}

int32_t FUN_0014ddb0(void* font, const uint16_t* text, int32_t length) {
    text = swapped(text, length);
    return port_text_width_wide(font, text, length);
}

void FUN_0014e0b0(int32_t x, int32_t y, const uint16_t* text, int32_t length) {
    text = swapped(text, length);
    port_text_glyphs(x, y, text, length);
}

}
