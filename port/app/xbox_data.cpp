// O que falta na receita do disco de Xbox (port/README.md). Cada linha é uma ligação entre dois lados que o port já tem ou um valor escolhido por nós, com a
// origem no comentário; uns poucos nomes de textos e de campos foram conferidos no programa do PS2, e isso está dito neles. "Xbox": o código ou os dados do default.xbe; "código": o C do jogo em decomp/src.
#include "xbox_data.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <utility>

#include "console.hpp"

extern "C" const uint32_t g_constructors[];  // gerada por tools/game_image/build.py

namespace jlh::app {
namespace {

class Image {
public:
    explicit Image(XboxProgram from) : bytes(std::move(from.bytes)), known_(std::move(from.known)) {}

    // O que a receita já traz não muda; se a solução não combinar com ele, uma das duas está errada.
    void put(uint32_t at, const void* from, uint32_t size) {
        const uint8_t* const wanted = static_cast<const uint8_t*>(from);
        for (uint32_t i = 0; i < size; ++i) {
            uint8_t &byte = bytes.at(at - kRam + i), &known = known_.at(at - kRam + i);
            if (known && byte != wanted[i]) fail("the data of the Xbox disc do not agree at %X", at);
            byte = wanted[i], known = 1;
        }
    }
    void words(uint32_t at, std::initializer_list<uint32_t> values) { put(at, values.begin(), static_cast<uint32_t>(4 * values.size())); }
    void floats(uint32_t at, std::initializer_list<float> values) { put(at, values.begin(), static_cast<uint32_t>(4 * values.size())); }
    void shorts(uint32_t at, std::initializer_list<int> values) {
        for (const int value : values) {
            const int16_t one = static_cast<int16_t>(value);
            put(at, &one, 2), at += 2;
        }
    }
    void text(uint32_t at, const char* value) { put(at, value, static_cast<uint32_t>(std::strlen(value)) + 1); }
    // Onde está um texto que a receita trouxe.
    uint32_t find(const char* text) const {
        const size_t size = std::strlen(text) + 1;
        for (size_t i = 0x003C9000 - kRam; i + size <= bytes.size(); i += 4)
            if (known_[i] && !std::memcmp(&bytes[i], text, size)) return kRam + static_cast<uint32_t>(i);
        fail("the data of the Xbox disc do not have the text %s", text);
    }
    // Valores nossos, que podem ser diferentes também onde a receita sabia um zero.
    void own(uint32_t at, const void* from, uint32_t size) { std::memset(&known_.at(at - kRam), 0, size), put(at, from, size); }
    // Tabelas de métodos do g++ 2.95: recuo do objeto e função, a partir da posição pedida.
    void methods(uint32_t table, int first, int back, std::initializer_list<uint32_t> functions) {
        for (const uint32_t function : functions) words(table + 8 * static_cast<uint32_t>(first++), {static_cast<uint16_t>(-back), function});
    }
    // Toda palavra que falta num trecho.
    void rest(uint32_t from, uint32_t to, uint32_t value) {
        for (uint32_t at = from; at < to; at += 4)
            if (!known_.at(at - kRam) || !known_.at(at - kRam + 1)) words(at, {value});
    }

    std::vector<uint8_t> bytes;

private:
    std::vector<uint8_t> known_;
};

constexpr uint32_t kPublic = 0x40000000;  // __class_type_info da libgcc antiga: recuo da base nos bits 0 a 28, acesso nos dois de cima (1 = pública)
constexpr uint32_t kEmptyText = 0x003F7AC4;  // um zero que a receita traz
constexpr uint32_t kCreature[] = {0x00394F78, 0x00394F90, 0x00394F98, 0x00394FA0, 0x00394FA8, 0x00394FB0, 0x00394FB8, 0x00394FC0, 0x00394FC8, 0x00394FD0, 0x00394FD8, 0x00394FE0, 0x00394FE8, 0x00394FF0, 0x00395008};  // Creature_v1 a v15
constexpr uint32_t kPlayer[] = {0x001CC720, 0x001CC740, 0x001CC760, 0x001CC790};  // Player_v8 a v11, os que Player troca

// Listas e textos: quem usa está no código, e a ordem, no Xbox.
void lists(Image& to) {
    to.words(0x003A4D00, {0x003FC960, 0x003FC9B8, 0x003FCA10});  // código: FUN_00103230 compara com os três tipos de partícula do script
    to.words(0x003A9EF0, {0x006C7A60, 0x006C7AB8, 0x006C7B10});  // código: os três tipos montados por PowerUpProp, na ordem deles
    to.words(0x003F7E9C, {0x005ECC60});                          // código: começo da lista livre de FUN_0018ad50
    to.words(0x003D4428, {0x003D3A30, 0x003D3A40, 0x003D3A50});  // Xbox: uistrings, gamestrings, scriptstrings
    to.words(0x003D5E20, {0x003D5DC0, 0x003D5DD8, 0x003D5DF0, 0x003D5E08});
    to.words(0x003D5EC0, {0x003D5E90, 0x003D5EA0, 0x003D5EB0, 0x003D5EB0});  // Xbox: os dois combos usam o mesmo texto
    to.words(0x003D5FF0, {0x003F85C0, 0x003D5F80, 0x003D5F90, 0x003D5FA0, 0x003D5FB0, 0x003D5FC0, 0x003D5FD0, 0x003D5FE0});
    to.words(0x003E7B58, {0x003E7A58, 0x003E7960, 0x003E7B48});  // Xbox: soldado e demônio; o demônio grande é o texto que sobra na função
    to.words(0x003E7EA0, {0x003E7E70, 0x003E7E80, 0x003E7E90});
    to.words(0x003E8CB0, {0x003E8C70, 0x003E8C80, 0x003E8C90, 0x003E8CA0});
    to.words(0x003EA700, {0x003EA6D0, 0x003EA6E0, 0x003EA6F0});
    to.words(0x003EAC78, {0x003EAC48, 0x003EAC58, 0x003EAC68});
    to.words(0x003F9C40, {0x003E8B88});
    to.words(0x003F9CE8, {0x003E9728, 0x003E9738});  // Xbox 1E6A14: AI_Shroom e AI_WBiter
    to.words(0x003F9CF8, {0x003E9728, 0x003F9CF0});  // Xbox 1E6A48: AI_Shroom e AI_Pac
    to.words(0x003F9730, {0x003F96F8, 0x003F9700});
    to.words(0x003FA190, {0x003FA180, 0x003FA188});
    to.rest(0x003A55A8, 0x003A56D8, kEmptyText), to.rest(0x003D51A8, 0x003D5400, kEmptyText);  // Xbox: entradas que apontam para um texto vazio
    to.words(0x003A5590, {0});  // Xbox: a lista acaba nos 14 nomes

    // Código: FUN_0019f968 monta os 79 poderes, e o número de cada um está no construtor dele. Os do 1 ao 75 vão em ordem.
    constexpr uint32_t kPowers = 0x003A5B20, kFirst = 0x00685510, kPowerSize = 0x380;
    for (uint32_t i = 0; i < 75; ++i) to.words(kPowers + 4 * (i + 1), {kFirst + kPowerSize * i});
    to.words(kPowers + 4 * 76, {0x00695F10, 0x00696610, 0x00696290, 0x00695B90});
    // Código: FUN_001c0498 pega a ficha do herói, e a primeira palavra dela é o nome dos arquivos dele. Xbox: a tabela em 1E35B8 e os nomes, nesta ordem.
    static const char* const heroes[] = {"superman", "mmhunter", "batman", "wwoman", "flash", "glantern", "zatanna", "gl_kyle", "gl_hal", "garrow", "aquaman", "hawkgirl", "huntress", "supergrl", "bcanary"};
    for (uint32_t i = 0; i < 15; ++i) {
        const uint32_t sheet = 0x003A6940 + 0x360 * i;
        to.words(0x003A9BE0 + 4 * i, {sheet}), to.words(sheet, {to.find((std::string(heroes[i]) + ".lmp").c_str())});
    }

    static const struct { uint32_t at; const char* text; } texts[] = {
        // Xbox: extensões dentro dos pacotes, na ordem em que a função as compara.
        {0x003F7760, "vif"}, {0x003F7B38, "vif"}, {0x003F7B40, "tex"}, {0x003F7B48, "fnt"}, {0x003F7B58, "vag"}, {0x003F7B68, "etex"}, {0x003F7B70, "gdt"}, {0x003F7B80, "raw"}, {0x003F8018, "anm"},
        {0x003F84F0, "w"}, {0x003F84F8, "h"}, {0x003F8500, "t"}, {0x003F9440, "Door"},  // Xbox: campos dos gatilhos e das peças do cenário
        {0x003FA140, "%f"}, {0x003FA260, "/"}, {0x003FA268, "%g"}, {0x003FA270, "%f"}, {0x003FA290, "%i"}, {0x003FA2B8, "%i"},
        {0x003CBAB8, "lgl_ps2.lmp"}, {0x003CBAC8, "lgl_ps2.tex"},  // disco: o único pacote com uma imagem de tela inteira só
        {0x003F7310, "vu.lmp"}, {0x003F73E8, "vu.lmp"}, {0x003F7C48, "vu.lmp"}, {0x003F7EB0, "vu.lmp"},  // disco: nomes de dentro do VU.LMP
        // Xbox: os atributos dos poderes e as extensões que os scripts trocam, cada grupo na ordem em que o arquivo os guarda.
        {0x003F8968, "cost"}, {0x003F8970, "speed"}, {0x003F89B8, "scale"},
        {0x003F9208, ".lmp"}, {0x003F9210, ".anm"}, {0x003F9218, ".tex"}, {0x003F9220, ".vif"}, {0x003F9228, ".amx"}, {0x003F9230, ".anm"},
        {0x003D1F50, "blank.tex"}, {0x003D1A90, "bigblank.tex"},  // disco: as que sobram em engine.lmp com esses tamanhos
        {0x003F7F28, "a"}, {0x003F6E38, "e1l1a"}, {0x003F7448, "e1l1a"}, {0x003F7F10, "e1l1a"},  // disco: a primeira fase, e a letra da primeira parte
        {0x003EE388, "~~U:missionstrings,"},                     // a tabela dos textos das missões, no mesmo formato das vizinhas
        {0x003C9FC0, "ps2tip%d"},                                // Xbox 1B4FA4: xboxtip%d
        {0x003CEA58, "gsNoControllerPS2%d"},                     // Xbox 1B8EAC: gsNoController%d; no disco, os avisos do PS2 são os que têm PS2 no nome
        {0x003F8278, "cost"}, {0x003F8270, "%d"},                // Xbox 1BBE00 e o número da qualidade
        {0x003F7FD0, "_lp"}, {0x003F8080, "amb_"},               // Xbox 1BAA94 e 1BAAC4: o som que repete e o ambiente da fase
        {0x003F7FC8, "_lp.vag"},                                    // o fim do nome dos sons que se repetem; sem ele, todo som se repetiria. Conferido no programa do PS2
        {0x003F99B8, "buddy"},                                   // disco: o campo que liga duas armadilhas de kryptonita, na e5l2
        {0x003F9268, "name"},                                    // disco: o campo de quatro letras que vários objetos têm igual; conferido no programa do PS2
        {0x003EE728, "CONT1_MISSING"},                           // disco: o comando do menu inicial que o código ainda não tinha
        // As chaves dos avisos do save: textos do disco, e qual vai em cada caso foi conferido no programa do PS2.
        {0x003FA680, "gs183g"}, {0x003FA6B0, "gs184i"}, {0x003FA6C0, "gs184d"}, {0x003FA6D0, "gs187d"}, {0x003FA6D8, "gs185e"}, {0x003FA6E8, "gs188b"},
        // Cartão: os nomes de arquivo que port/app/saves.cpp confere, o título do jogo e, no disco, os avisos que sobram na tabela MemoryUnit.
        {0x003EBC80, "/BASLUS-21304"}, {0x003EBC90, "BASLUS-21304"}, {0x003EBCB0, "icon.sys"}, {0x003F9EE0, "*"},
        {0x003EBC10, "ps2icon.ico"}, {0x003EBCA0, "slot%d.bin"}, {0x003EBBF8, "Justice League Heroes"}, {0x003F9ED0, "mc%c"}, {0x003F9EE8, "empty"},
        {0x003EBCF8, "muSaveNew"}, {0x003F9EF8, "muSave"}, {0x003FA6F0, "gs184b"}, {0x003FA6F8, "gs184"},
        {0x003CBCE8, "muBootTitle"}, {0x003CBCF8, "muBootText"}, {0x003F7450, "gs184a2"}, {0x003D2440, "gsProgressSavingTitle"}, {0x003D2458, "gsProgressSaving"},
        {0x003FA0A8, ".lmp"},                                    // código: SoundEntity_construct põe a extensão no nome do pacote que vem sem ela
        {0x003CE380, "gameDrawAutoMap"},                         // Xbox 1B8DA4: o nome da tarefa, sem o aviso que o segue
        {0x003CBBE8, "vu1floor.bin"}, {0x003D0800, "vu1map.bin"}, {0x003D1F20, "vu1swoosh.bin"},
    };
    for (const auto& one : texts) to.text(one.at, one.text);
    // Mensagens para o console de quem fez o jogo, que o jogador não vê: ficam vazias.
    for (const uint32_t at : {0x003C82B8, 0x003CA4A8, 0x003CDDB8, 0x003CDEA8, 0x003CDF10, 0x003CDF78, 0x003CE078, 0x003CE0F0, 0x003CE250, 0x003D02F8, 0x003D0330, 0x003D0360, 0x003D0400, 0x003D04A0, 0x003D0548,
                              0x003D0560, 0x003D10F8, 0x003D5748, 0x003D5798, 0x003D74E0, 0x003EB958, 0x003EB970, 0x003EB998, 0x003EBD38, 0x003F7648, 0x003F7650, 0x003F7658, 0x003F7668, 0x003F7670, 0x003F7678,
                              0x003F7698, 0x003F76A8, 0x003F76E0, 0x003F76E8, 0x003F76F0, 0x003F76F8, 0x003F7700, 0x003F7708, 0x003F7710, 0x003F7718, 0x003F7720, 0x003F7728, 0x003F9E80})
        to.text(at, "");
    // Xbox 7F762: os três nomes que faltam na lista de heróis, e os dos dois jogadores.
    to.words(0x003D7620 + 4 * 7, {to.find("glanternk"), to.find("glanternh"), to.find("garrow")});
    to.words(0x003F87F8, {to.find("player1"), to.find("player2")});
}

// Ponteiros para o nome de uma animação, com o som dela, ou de uma textura, dos poderes, dos efeitos e dos chefes. O Xbox põe o nome direto no código, na
// função correspondente; na ordem em que o C declara os ponteiros, os nomes seguem a dos textos.
void names(Image& to) {
    static const struct { uint32_t at; std::initializer_list<const char*> texts; } all[] = {
        {0x003F7210, {"ww_block.anm"}}, {0x003F7230, {"aqu_whirl_end.anm"}}, {0x003F7240, {"ww_lasso_cap_lp.anm"}},
        {0x003F8A28, {"fla_spdbst_strt.anm", "fla_spdbst_lp.anm", "fla_spdbst_end.anm", "zat_trnsfm_stp.anm", "zat_protect_lp.anm", "gl_dome_lp.anm", "gl_frcfield_end.anm"}},
        {0x003F8A60, {"gl_hammer_throw.anm", "gl_hammer_hit.anm", "panting.anm", "flashevade_cast.anm", "flashevade_end.anm", "fla_sprsnc_evad.anm", "zat_timestp_lp.anm", "zat_spell_end.anm"}},
        {0x003F8AB0, {"sup_breath_end.anm"}}, {0x003F8ACC, {"sup_flystrk_imp.anm"}},
        {0x003F8B0C, {"superpunch_cast.anm", "superpunch_loop.anm", "fly_superpunch_cast.anm"}}, {0x003F8B20, {"sup_spunch_lp.anm", "sup_spunch_rls.anm"}},
        {0x003F8B50, {"flashbang.anm"}}, {0x003F8B64, {"grapple_ground_kick_land.anm"}}, {0x003F8B8C, {"takedown_c.anm"}}, {0x003F8BA8, {"lasso_cast.anm"}},
        {0x003F8BC0, {"lasso_cast.anm", "lasso_swing.anm"}}, {0x003F8BCC, {"fly_lasso_swing.anm"}}, {0x003F8BD4, {"ww_lasso_spn_lp.anm"}},
        {0x003F8BE8, {"lasso_cast.anm", "lasso_yank.anm", "lasso_kick.anm"}}, {0x003F8BF8, {"fly_lasso_yank.anm", "fly_lasso_kick.anm"}},
        {0x003F8C04, {"ww_lasso_yank.anm"}}, {0x003F8C68, {"phasecharge.anm"}}, {0x003F8C70, {"phase_evade.anm"}}, {0x003F8C78, {"psychic_pulse.anm"}},
        {0x003F8C98, {"zat_fireblst_st.anm"}},
        {0x003F8CC8, {"mirrorimage_a.anm", "fly_mirrorimage_a.anm", "mirrorimage_b.anm", "fly_mirrorimage_b.anm", "zat_mirimag_st.anm"}},
        {0x003F8D04, {"zat_trnsfm.anm", "protect.anm", "fly_protect.anm"}}, {0x003F8D58, {"flashstep_cast.anm"}},
        {0x003F8D78, {"flashstep_cast.anm", "flashstep_end.anm", "fla_flash_step.anm"}}, {0x003F8DAC, {"whirlwind_loop.anm"}},
        {0x003F8DB8, {"fla_whrlwnd_lp.anm", "fla_whrlwnd_end.anm"}}, {0x003F8E50, {"gl_grinder_end.anm"}},
        {0x003F8E8C, {"arrow_normal_loop.anm", "arrow_norm_shoot.anm"}},
        {0x003F8E98, {"arrow_seeker_loop.anm", "arrow_seeker_shoot.anm", "foot_shuffle_norm.anm", "foot_shuffle_seeker.anm"}},
        {0x003F8EAC, {"gar_arrow_rls.anm"}}, {0x003F8ECC, {"arrow_normal_loop.anm", "arrow_norm_shoot.anm"}},
        {0x003F8ED8, {"arrow_seeker_loop.anm", "arrow_seeker_shoot.anm", "foot_shuffle_norm.anm", "foot_shuffle_seeker.anm"}},
        {0x003F8EEC, {"gar_arrow_rls.anm"}}, {0x003F8EFC, {"arrow_normal_loop.anm", "arrow_norm_shoot.anm"}},
        {0x003F8F08, {"arrow_seeker_loop.anm", "arrow_seeker_shoot.anm", "foot_shuffle_norm.anm"}}, {0x003F8F18, {"arrow_xplode.tex"}},
        {0x003F8F20, {"gar_arrow_rls.anm", "gar_fire_start.anm", "gar_fire_lp.anm"}}, {0x003F8F34, {"rain_of_fire_loop.anm"}},
        {0x003F8F40, {"arrow_norm.tex"}}, {0x003F8F4C, {"gar_bar_trgt_lp.anm"}}, {0x003F8F5C, {"arrow_normal_loop.anm", "arrow_norm_shoot.anm"}},
        {0x003F8F68, {"arrow_seeker_loop.anm", "arrow_seeker_shoot.anm", "foot_shuffle_norm.anm"}}, {0x003F8F80, {"gar_arrow_rls.anm", "gar_elec_lp.anm"}},
        {0x003F8F90, {"aqu_geysr_rls.anm", "aqu_wet_imp.anm"}}, {0x003F8FE8, {"fly_dark_age.anm"}}, {0x003F8FFC, {"war_cry_loop.anm"}},
        {0x003F9004, {"fly_war_cry_loop.anm", "foot_shuffle_war_cry.anm", "haw_warcry_st.anm", "haw_warcry_lp.anm"}},
        {0x003F902C, {"grapplebolt_kick.anm", "grapplebolt_land.anm", "hun_xbow_fire.anm", "hun_bpyarw_fly.anm", "hun_arrow_imp.anm", "hun_xbow_ret.anm"}},
        {0x003F9050, {"flashbolt_shoot.anm", "flashbolt_shoot_loop.anm"}}, {0x003F905C, {"foot_shuffle_flashbolt_shoot.anm"}},
        {0x003F908C, {"rapidfire_shoot_loop.anm"}}, {0x003F9094, {"foot_shuffle_rapidfire.anm"}}, {0x003F90D8, {"canary_cry_foot_shuffle.anm"}},
        {0x003F90F4, {"spg_flystrk_imp.anm"}}, {0x003F9128, {"superpunch_cast.anm", "superpunch_loop.anm", "fly_superpunch_cast.anm"}},
        {0x003F913C, {"spg_spunch_lp.anm", "spg_spunch_rls.anm"}}, {0x003F9800, {"gar_power_fly.anm"}}, {0x003F9810, {"gar_explod_fly.anm"}},
        {0x003F981C, {"gar_fire_fly.anm"}}, {0x003F9824, {"gar_elec_fly.anm"}}, {0x003F9830, {"aqu_whirl_lp.anm"}}, {0x003F9838, {"aqu_whirl_end.anm"}},
        {0x003F9874, {"gen_explo_m.anm"}}, {0x003F9884, {"gen_explo_l.anm", "gen_explo_s.anm", "gen_explo_m.anm"}}, {0x003F9B04, {"gen_explo_l.anm"}},
        {0x003F9BD0, {"kf_redlight.anm"}}, {0x003F9CD4, {"key_ptl_entexit.anm", "key_ptl_disappr.anm"}}, {0x003FA1D8, {"gen_texttip_dac.anm"}},
    };
    for (const auto& one : all) {
        uint32_t at = one.at;
        for (const char* text : one.texts) to.words(at, {to.find(text)}), at += 4;
    }
}

// Tabelas de métodos e de tipos que no Xbox têm outra forma. X_vN é a posição N da tabela da classe X (decomp/include/function_names.h).
void classes(Image& to) {
    // Efeitos: o método que falta é o de Effect, que está na mesma posição em todas as outras tabelas.
    static const struct { uint32_t table; int slot; } inherited[] = {{0x003B1B38, 7}, {0x003B2828, 16}, {0x003B28E0, 17}, {0x003B1BF0, 10}, {0x003B1BF0, 20}, {0x003B2268, 13}, {0x003B2268, 18}, {0x003B2268, 20}, {0x003B2320, 12}, {0x003B2490, 20},
        {0x003B2548, 18}, {0x003B2548, 20}, {0x003B4F38, 13}, {0x003B50A8, 9}, {0x003B50A8, 10}, {0x003B5668, 20}, {0x003C3E20, 20}};
    for (const auto& one : inherited) to.methods(one.table, one.slot, 0, {0x00383830 + 8 * static_cast<uint32_t>(one.slot - 5)});
    to.methods(0x003B57D8, 0, 0, {0x00381CE0, 0x00383808});  // BehaviorFunction_type e BehaviorFunction_destroy
    to.methods(0x003B67D8, 22, 0, {0x00394F78}), to.methods(0x003BD430, 22, 0, {0x00394F78});  // Creature_v1

    // A segunda tabela de quem tem duas bases: os mesmos métodos, com o recuo da segunda base.
    to.methods(0x003BD3A8, 0, 0x58, {0x00394D30});  // Creature
    to.methods(0x003B6750, 0, 0x58, {0x00386E40});  // Player
    for (int i = 1; i < 16; ++i) {
        const uint32_t creature = kCreature[i - 1];
        to.methods(0x003BD3A8, i, 0x58, {creature});
        to.methods(0x003B6750, i, 0x58, {i >= 8 && i <= 11 ? kPlayer[i - 8] : creature});
    }
    to.words(0x003BD3A8 + 8 * 16, {0, 0});
    to.methods(0x003C0498, 0, 0x118, {0x00398E98, 0x002B4448, 0x002B47E0, 0x00399A00});  // APCSpawnerCar
    to.methods(0x003C1780, 0, 0x118, {0x00398770, 0x002A9758, 0x002AB990, 0x002ABA60});  // ScientificTank

    // O pano do PS2 (Cloth_PS2) e o que é carregado de arquivo (Cloth_Load), que vem dele.
    to.methods(0x003C6F48, 0, 0, {0x0039ED10, 0x0031BC90, 0x0039ECF0, 0x00112F88, 0x00319DD0, 0x00319DC8});
    to.methods(0x003B1B00, 1, 0, {0x0031BC90}), to.methods(0x003B1B00, 5, 0, {0x00319DC8});

    // Os tipos da linguagem C++: as funções são as de port/app/runtime.cpp e as que a decomp tem ao lado delas.
    to.methods(0x003EF460, 0, 0, {0x00345F10, 0x00345F60, 0x00345D18});
    to.methods(0x003EF478, 0, 0, {0x00345FA0, 0x00345FF0, 0x00345C80});
    to.methods(0x003EF490, 0, 0, {0x00346028, 0x00346078, 0x00345C50});
    to.methods(0x003EF4D8, 0, 0, {0x00346208, 0x00345B78});

    // As bases de cada classe: tipo, recuo e acesso. Quem tem duas começa pela que fica no começo do objeto.
    constexpr uint32_t kGameObject = 0x006E9C88, kBreakable = 0x006EBE50;
    to.words(0x003F7D70, {0x006EA3D0, kPublic});                                  // Player: Creature
    to.words(0x003E3DD0, {kGameObject, kPublic, 0x003FC150, kPublic | 0x58});     // Creature: GameObject, ICreature
    to.words(0x003E5D98, {kBreakable, kPublic, 0x003FC238, kPublic | 0x118});     // APCSpawnerCar e ScientificTank: Breakable, SpawnEffectInterface
    to.words(0x003E9128, {kGameObject, kPublic, 0x003FC248, kPublic | 0x58});     // boss_TheKey: GameObject, StateManager
    to.words(0x003EA578, {kGameObject, kPublic, 0x003FC278, kPublic | 0x58});     // boss_WMLeader: GameObject, StateManager

    // newWorld e newWorldAlways. Xbox: os dois usam a função vazia, a mesma de newWorldPost; no código, a vazia que sobra entre as vizinhas é esta.
    to.words(0x003A4D54, {0x00102168}), to.words(0x003A4D5C, {0x00102168});

    // Objetos globais: a contagem vem de percorrer a lista, que build.py tira do C.
    to.words(0x003B0F40, {0xFFFFFFFF});
    uint32_t place = 0x003B0F44;
    for (const uint32_t* one = g_constructors; *one; ++one, place += 4) to.words(place, {*one});
    to.own(place, "\0\0\0", 4);
}

// Números. Os que o código grava depois, ou de que depende, estão com a função; os outros são escolha nossa.
void values(Image& to) {
    to.words(0x003F7E04, {0x40}), to.words(0x003F7E00, {0x10});     // código: FUN_00161ea8
    static const uint8_t off = 0;
    to.put(0x003F7D52, &off, 1);                                    // código: o jogo em rede, que só core_main liga; com ele a pausa não funciona
    to.words(0x003F7CD8, {kScratch});                               // código: endereço que scratchpad_save copia
    to.words(0x003F7BB4, {0x005AE470});                             // código: a área onde a lista do disco é montada
    to.words(0x003F7FB4, {0xFFFFFFFF}), to.floats(0x003F7FB8, {1}); // código: FUN_001a4888 põe os dois assim depois de cada som
    to.words(0x003F73F8, {0xFFFFFFFF, 0xFFFFFFFF});                 // código: -1 é o "sem cor própria" de FUN_0014d788
    to.words(0x003D1F98, {0xFFFFFFFF, 0, 1, 1, 1, 0, 0xFFFFFFFF, 0xFFFFFFFF});           // os oito vizinhos de uma casa, em volta,
    to.words(0x003D1FB8, {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1, 1, 1, 0});           // na mesma ordem da tabela 3D2110, que vem do Xbox
    static const int8_t neighbours[] = {-1, -16, -17, -15, -2};     // linhas de 16 pixels: esquerda, cima, os dois lados de cima e o segundo da esquerda
    to.put(0x003F8478, neighbours, sizeof neighbours);
    static const uint8_t on = 1;
    to.put(0x003F84A0, &on, 1), to.put(0x003F7FB0, &on, 1), to.words(0x003F7288, {1});  // código: world_textures.cpp, sound.cpp e system.cpp os põem assim
    to.words(0x003F72E8, {0xFFFFFFFF});                             // código: a última lista enviada; no começo, nenhuma
    // A biblioteca C do jogo: o estado dela, com a localidade "C" e a semente que a norma manda (1).
    to.words(0x003B073C, {0x003B0450}), to.words(0x003B0450 + 0x34, {0x003F5B88}), to.words(0x003B0450 + 0x58, {1, 0}), to.text(0x003F5B88, "C");

    // Norma do Shift-JIS: os sinais de largura inteira, na ordem do ASCII, e o primeiro algarismo, a primeira maiúscula e a primeira minúscula.
    static const uint16_t signs[] = {0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196, 0x817B, 0x8143, 0x817C, 0x8144, 0x815E, 0x8146,
        0x8147, 0x8183, 0x8181, 0x8184, 0x8148, 0x8197, 0x816D, 0x815F, 0x816E, 0x814F, 0x8151, 0x814D, 0x816F, 0x8162, 0x8170, 0x8150};
    for (uint32_t i = 0; i < std::size(signs); ++i) to.put(0x003A5A88 + 4 * i, &signs[i], 2);
    to.shorts(0x003A5B10, {0x824F, '0', 0x8260, 'A', 0x8281, 'a'});

    // Escolhas nossas.
    // Sombras: dois envios vazios à VU1. No PS2 seguram a troca de buffer quando uma parte do modelo é pulada; o port desenha cada parte na hora.
    static const uint8_t nothing[96] = {};
    to.own(0x003A5780, nothing, sizeof nothing);
    to.floats(0x003A5CD0, {1, 1, 1});                               // volume cheio nas três músicas
    static const uint32_t buffers[] = {0x10000, 0x10000, 0x10000};  // pouco mais de um segundo de música cada; o port repõe metade por vez
    to.own(0x003A5CC0, buffers, sizeof buffers);
    uint8_t voices[43][2];                                          // núcleo e voz: o misturador tem 2 x 24, e as músicas não usam nenhuma
    for (int i = 0; i < 43; ++i) voices[i][0] = static_cast<uint8_t>(i / 24), voices[i][1] = static_cast<uint8_t>(i % 24);
    to.own(0x003A5C68, voices, sizeof voices);
    static const float brightness[] = {0.89f, 0.8f, 0.595f};        // menus, vídeos e fases: abaixo de 1 clareia; medido em imagens dos dois jogos, lado a lado
    to.own(0x003CE768, brightness, sizeof brightness);
    // Para o registro da partida e os testes: o programa do Xbox não tem as mensagens dos desenvolvedores.
    static constexpr char loaded[] = "Level loaded %s:  %d free, %d biggest\n";
    to.own(0x003CE250, loaded, sizeof loaded);
    for (const uint32_t color : {0x003F85B0, 0x003F6E78, 0x003F7758}) to.shorts(color, {128, 128, 128, 0});  // a cor neutra do GS, que multiplica por um; no Xbox é 255
    to.shorts(0x003F97C8, {50, 50, 50, 0});                         // Xbox E5F80: 100, na escala em que o neutro é 255
    // Cores somadas (FUN_00172608), que têm a mesma escala nas duas versões. Xbox ACFEF, BEEE0, FBE71 e FDDF9.
    to.shorts(0x003F8E80, {50, 200, 50, 0}), to.shorts(0x003F8F50, {45, 255, 14, 0}), to.shorts(0x003F9998, {16, 16, 16, 0}), to.shorts(0x003F99C8, {0, 100, 255, 220});
    to.words(0x003D9B6C, {1, 2, 3, 4, 5, 6});                       // dez ossos, do 0 ao 9: a receita traz o primeiro e os três últimos
    to.shorts(0x003F7930, {128, 128}), to.shorts(0x003F7938, {-3, -3});                  // pouca vida: o código pisca entre 32 e 128; o passo dá um segundo
    to.words(0x003CEA28, {102, 55, 9, 55, 9});                      // altura dos cinco poderes na roda: baixo, direita, cima, esquerda e o quinto; como no PS2
    to.floats(0x003CE804, {0.5f});                                  // o segundo modo do mapa, entre o primeiro (0,9) e o terceiro (0)
    to.text(0x003F7AC0, "A"), to.text(0x003A6608, " ");             // a letra que mede a altura da linha e o texto de um nome que não existe
    to.text(0x003FA7F0, "cr");                                      // código: o prefixo dos textos dos créditos; HIPÓTESE
    to.text(0x003F85B8, "~~"), to.text(0x003E3AD0, "~~");           // Xbox: o prefixo das tabelas de cada herói e inimigo
    to.words(0x003E2050, {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF});     // nenhum osso: o código troca os que usa
    to.floats(0x003F9768, {0}), to.floats(0x003F9C30, {0});         // Xbox: um zero nas duas chamadas correspondentes
    // Ossos e tipos que o Xbox monta dentro da função: 117FDA, 1174E9, 120D43 e 121D79.
    to.words(0x003F9B60, {7, 8}), to.words(0x003F9B68, {2, 3}), to.words(0x003F9C50, {1, 2}), to.words(0x003E8DD0, {1, 2, 3, 4, 5});
    to.words(0x003A9EB8, {0x20, 0x10, 0x80, 0x40});                 // código: um botão por ícone, do 7B ao 7E, que na fonte do disco são círculo, triângulo, quadrado e xis (buttons.cpp)
    to.shorts(0x003F6E20, {-10500, -21000});                        // Xbox 1B810 e código (FUN_00110400): o giro de cada personagem na escolha
    to.shorts(0x003F8060, {-18900, -12650});                        // código: FUN_001a6068
    to.words(0x003F6E10, {8});                                      // código: o dobro dos personagens por jogador, e as listas têm quatro lugares
    to.shorts(0x003F6E5C, {0xF000});                                // código: FUN_001113a8 junta quatro botões com L1 apertado; os direcionais são HIPÓTESE
    to.words(0x003F7414, {0xFFFFFFFF}), to.words(0x003F8070, {0xFFFFFFFF});              // código: FUN_0014fec0 e FUN_001a7138 voltam a -1
    to.words(0x003CB950, {1, 2});                                   // o eixo seguinte de cada um, na conta conhecida de matriz para quatérnio
    to.words(0x003F7C10, {54 * 108});                               // código: quantos bytes FUN_00177378 grava no save
    to.words(0x003F7D9C, {100000}), to.words(0x003F7F9C, {0x1FFBFF}), to.words(0x003F9B98, {1});  // código: FUN_00181cb8, FUN_001a5a10 e FUN_002e8508
    to.floats(0x003F8594, {1024}), to.floats(0x003F8560, {0.0046875f}), to.floats(0x003F8564, {0});  // código: FUN_001bbdd0 (50 graus), FUN_001b9188 e FUN_001bd680
    to.floats(0x003F7F88, {1}), to.words(0x003F7FA0, {1}), to.words(0x003F7AF8, {1});    // código: FUN_001a2540 leva o volume a 1; FUN_001a2cc8 e FUN_00172060
    static const uint8_t one[] = {1, 1};
    to.put(0x003F8534, one, 1), to.put(0x003F857C, one, 1), to.put(0x003F9EB0, one, 2);  // código: FUN_00110808 e FUN_001bd5b8; um controle por entrada
    to.put(0x003F789D, &off, 1);                                    // código: os dois ramos de FUN_00161b60 são iguais
    to.words(0x003E3548, {0});                                      // código: regravado antes do uso
}

}  // namespace

std::vector<uint8_t> xboxImage(const std::vector<uint8_t>& xbe) {
    Image image(readXboxProgram(xbe));
    lists(image), names(image), classes(image), values(image);
    return std::move(image.bytes);
}

}  // namespace jlh::app
