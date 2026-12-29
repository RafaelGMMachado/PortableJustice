#pragma once

#include <functional>
#include <string>

#include "../audio/mixer.hpp"

namespace jlh::app {

void openSound();                         // toca na placa de som; sem isto, o som anda um quadro por vez com soundFrame
void soundFrame();                        // 1/60 de segundo
void recordSound(const std::string& path);  // o que soundFrame produz também vai para um WAV
void closeSound();
void adoptSound(const std::string& state);  // o som de um savestate, se estiver guardado ao lado dele (ESTADO.sound)

void setVoiceVolume(int percent);           // só as falas durante o jogo; as dos vídeos já vêm misturadas

void withMixer(const std::function<void(audio::Mixer&)>& use);  // sem a thread do som no meio

}  // namespace jlh::app
