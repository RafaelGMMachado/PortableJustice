# port/audio

O som do jogo, sem emular o SPU2 nem o programa do processador de entrada e saída.

- `mixer.{hpp,cpp}`: mistura em 48 kHz as 48 vozes ADPCM, as três músicas/falas (em pedaços, como o jogo as entrega) e o som já descomprimido dos vídeos.
- `output.{hpp,cpp}`: a saída do Windows (WASAPI). Sem dispositivo de som, o tempo continua correndo.
- `audio_tool.cpp`: ferramenta de `tests/test_port_audio.py`, que compara cada amostra com um modelo escrito à parte.

Quem liga o jogo a isto é `port/app/sound.cpp`. `game.exe ... --audio ARQUIVO.wav` grava o que sairia nas caixas. O jogo não usa a reverberação do chip: zera o volume dela ao começar (`FUN_001a2820`) e nunca a liga.
