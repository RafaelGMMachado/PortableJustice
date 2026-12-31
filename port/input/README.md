# port/input

Pad do PS2 (formato do buffer do `scePad`) alimentado por teclado e controle. Núcleo portável em `pad.{hpp,cpp}`; leitura do teclado e de todos
os controles (Xbox, PlayStation e os outros que o SDL conhece) pelo SDL3 em `pad_sources.cpp`, com `controllers.hpp`;
consulta por linha de comando em `pad_tool.cpp`. `players.{hpp,cpp}` decide de quem é cada controle. O SDL3 vem de `tools/sdl3.py`.
Os nomes `xinput` no arquivo de controles e no código são só a numeração dos botões: valem para qualquer controle.

Compilar: `python tools/build_port.py pad_tool`. Testes: `python -m unittest tests.test_port_input tests.test_port_two_controllers`.

```
pad_tool check-config port/input/pad_default.cfg
pad_tool encode port/input/pad_default.cfg dualshock2 keys=W,K xbuttons=A lt=200 lx=20000
pad_tool live port/input/pad_default.cfg dualshock2 frames=120    # lê o teclado e o controle 0 ao vivo
pad_tool controllers 10                                                # os controles ligados e o que está apertado neles
pad_tool virtual ds5 b0 a4=32767                                       # um controle de mentira, com os números do SDL
```

## Formato do buffer (32 bytes; conhecimento do SDK público, a confirmar contra o uso do jogo)

| Byte | Conteúdo |
|---|---|
| 0 | `0x00` dados válidos, `0xFF` sem pad |
| 1 | `(id << 4) \| meias-palavras`: `0x41` digital, `0x73` analógico, `0x79` DualShock 2 (com pressão) |
| 2 | SELECT b0, L3 b1, R3 b2, START b3, UP b4, RIGHT b5, DOWN b6, LEFT b7 (0 = apertado) |
| 3 | L2 b0, R2 b1, L1 b2, R1 b3, TRIÂNGULO b4, BOLA b5, CRUZ b6, QUADRADO b7 (0 = apertado) |
| 4..7 | stick direito X, Y, esquerdo X, Y (0..255, centro 128, cima = 0) |
| 8..19 | pressão 0..255: direita, esquerda, cima, baixo, triângulo, bola, cruz, quadrado, L1, R1, L2, R2 |

Teclas dão deflexão total (0 ou 255; esquerda+direita se anulam) e pressão 255. No XInput, os sticks passam por zona morta com
reescala, o Y é invertido, e os gatilhos viram a pressão de L2/R2 (botão apertado a partir de `trigger_threshold`).
Teclado e controle se somam; no stick vale o de maior deflexão.

## Mapeamento (decisão da pessoa) — `pad_default.cfg` é só uma PROPOSTA

A tabela é um arquivo de texto editável (`key <TECLA> = <DESTINO>`, `xinput <BOTÃO> = <DESTINO>`, `deadzone`, `trigger_threshold`;
o cabeçalho do arquivo lista todos os nomes). Erros saem com número de linha. Padrão proposto:

| PS2 | Teclado | XInput |
|---|---|---|
| Stick esquerdo | W A S D | stick esquerdo |
| Stick direito | teclado numérico 8 4 5 6 | stick direito |
| Direcional | setas | direcional |
| Triângulo / Quadrado / Cruz / Bola | I / J / K / L | Y / X / A / B |
| L1 / R1 | Q / E | LB / RB |
| L2 / R2 | Shift esquerdo / Espaço | gatilhos (analógicos) |
| L3 / R3 | F / G | apertar os sticks |
| Start / Select | Enter / Backspace | Start / Back |

## O que falta

- Ligação com o código do jogo: `scePadInit/PortOpen/Read/GetState`, `scePadSetMainMode` (qual modo o jogo pede é HIPÓTESE; o port deve entregar o modo pedido), troca de pad ligado/desligado.
- Uma configuração de botões para cada jogador.
- A pressão dos botões digitais é fixa em 255; sticks de controle XInput geram deflexão contínua mas não pressão nos botões do direcional.

## Depende de decisão da pessoa

- O mapeamento padrão acima (teclas e botões); a zona morta (0,25) e o limiar dos gatilhos (30).
