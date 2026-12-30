// O que o jogo diz do cartão de memória, do DUALSHOCK 2, do console e do disco rígido do Xbox, dito para o PC: os saves são arquivos e o controle é qualquer um.
// Vale para o texto inglês das tabelas, que é o que o jogo mostra; o disco não tem os do cartão em outro idioma. As marcas ($...(...)) são as dele, e START fica
// escrito porque button_words.cpp põe no lugar a tecla ou o botão de quem joga. A tradução de fora do disco (port/languages) traz os seus.
#pragma once

#include <map>
#include <string>
#include <utility>

namespace jlh::app {

using Texts = std::map<std::pair<std::string, std::string>, std::u16string>;

inline Texts pcTexts(const std::string& language) {
    Texts out;
    const auto say = [&](std::u16string text, std::initializer_list<const char*> rows) { for (const char* const row : rows) out[{"uistrings", row}] = text; };
    const auto controllers = [&](const std::u16string& before, const std::u16string& after) {
        for (char number = '1'; number <= '4'; ++number) {
            const std::u16string text = before + static_cast<char16_t>(number) + after;
            out[{"uistrings", std::string("gsNoController") + number}] = text;
            if (number <= '2') out[{"uistrings", std::string("gsNoControllerPS2") + number}] = text;
        }
    };
    if (language == "spanish") controllers(u"Vuelve a conectar el mando ", u" y pulsa el botón START para continuar.");
    if (language == "german") controllers(u"Bitte Controller ", u" wieder anschließen und START drücken, um fortzufahren.");
    if (language == "italian") controllers(u"Ricollegare il controller ", u" e premere il pulsante START per continuare.");
    if (language == "french") {
        controllers(u"Veuillez reconnecter la manette ", u" et appuyer sur START pour continuer.");
        out[{"gamestrings", "tip1"}] = u"$btn(lu) pour changer de personnage";
        out[{"gamestrings", "tip2"}] = u"$btn(ll), $btn(ld) et $btn(lr) pour contrôler l'état de l'IA";
    }
    if (language != "english") return out;
    controllers(u"Controller ", u" is not connected.  Please connect it and press the START button to continue.");
    say(u"Saves Found", {"gs168e"});
    say(u"Please do not close the game.", {"gs183ps", "gs183xb"});
    say(u"Checking for JLH saves.  $sref(\"gs183xb\")", {"gs183a"});
    say(u"No JLH saves found.  Would you like to create JLH saves?", {"gs183b", "gs184b"});
    say(u"Error reading the saves.", {"gs183e"});
    say(u"Reading the saves.  $sref(\"gs183xb\")", {"gs184a1"});
    say(u"Reading the saves.  $sref(\"gs183ps\")", {"gs184a2"});
    say(u"Please check that the saves folder has JLH saves.", {"gs184d"});
    say(u"The saves folder was not found.", {"gs184e"});
    say(u"JLH saves found.", {"gs185a", "gs185b"});
    say(u"No JLH saves found.", {"gs185d", "gs185e"});
    say(u"JLH save file not found.", {"gs185e1", "gs185e2"});
    say(u"Corrupted JLH saves found.", {"gs185f"});
    say(u"Load failed!  Please try again.", {"gs187d"});
    say(u"Not enough free space on the disk to save the game.", {"gs188a", "gs188a2"});
    say(u"Not enough free space on the disk to create JLH saves.", {"gs188a1"});
    say(u"Not enough free space on the disk.  At least $memreq(\"total\") KB are needed to create JLH saves.", {"gs188b"});
    say(u"Not enough free space on the disk.  Additional space needed to create JLH saves: $blockreq(\"add\")KB", {"gs188b1"});
    say(u"Not enough free space on the disk to save the game.  Additional space needed:  $blockreq(\"add\")KB", {"gs188b2"});
    say(u"Would you like to free up more space?  Press the $btn(\"rl\")button to exit.  Press the $btn(\"ru\")button to continue without saving.", {"gs188c"});
    say(u"The saves folder cannot be used.", {"gs189a"});
    say(u"The saves folder has changed.  It is ready to use.", {"gs189a2"});
    say(u"Are you sure you want to erase all saves?", {"gs189b"});
    say(u"Erasing the saves… $sref(\"gs183ps\")", {"gs189c"});
    say(u"All saves have been erased.", {"gs189d"});
    say(u"Error encountered while erasing the saves.", {"gs189e"});
    say(u"The saves folder was found.", {"gs189f"});
    say(u"Press the $btn(\"rl\")button to erase all saves.  Press the $btn(\"rd\")button to continue without saving.  ", {"gs189h"});
    say(u"Error encountered while autosaving game data.", {"gs189j2", "gs189jx"});
    say(u"Please check that the game can write to the saves folder and press the $btn(\"rd\")button to continue.", {"gs189k"});
    say(u"Your game progress is saved upon reaching checkpoints throughout the game. During this save process (indicated by the icon displayed below) please do not close the game.", {"gs189m"});
    say(u"Progress is saving. While the below icon is on the screen, do not close the game.", {"gs189n", "gsProgressSaving"});
    out[{"MemoryUnit", "muBootText"}] = u"Not enough free space on the disk.  This game requires at least $memreq(\"total\") KB to save game data.  Do you want to continue without saving?";
    return out;
}

}  // namespace jlh::app
