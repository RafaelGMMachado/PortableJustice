# port/game

Código do jogo no PC, por subsistema fechado: o C vem de `decomp/src` sem alterações e aqui fica só o que não
tem forma em C.

## Água

A tarefa "runwater" (`FUN_001bb850`) tem quatro funções. Três vêm de `decomp/src`: `FUN_001bb850`,
`FUN_001b8988` e `FUN_00162de0`. A quarta, `FUN_00100000`, é assembly à mão (MMI) e foi reescrita em
[`water.cpp`](water.cpp), sem emular os registradores: uma grade de 32 x 32 alturas e velocidades de 16 bits, em
que cada ponto é puxado para a média dos 8 vizinhos, perde 1/128 da velocidade por passo e fica parado onde a
máscara diz que não há água.

```
python tools/build_port.py water_tool
local-data/build/port/water_tool.exe selftest            # a tarefa inteira: pausa, gotas, bordas, desligamento
python -m unittest tests.test_port_water                 # FUN_00100000 contra o código original
```

O teste executa as instruções da `FUN_00100000` lidas do `SLUS_213.04` local e exige o mesmo resultado, bit a
bit, em grades aleatórias (inclusive nos valores que saturam). Sem o executável, confere só o resumo gravado.

Pendências:

- **Gotas (`FUN_001b8988`):** usam `float` do PC, que arredonda para o mais próximo; o EE trunca. A altura
  inicial de uma gota pode diferir em 1 do console. Não foi medido.
- A água ainda não é desenhada nem ligada ao laço do jogo. As globais vivem no `water_tool`.

## Script

A tarefa "Script" (`FUN_00171f18`, prioridade 125) é o agendador dos scripts de fase: 22 vagas, cada uma com um
script, o número da função, o tempo em quadros e uma espera. A cada quadro sem pausa, quem tem espera 2 ou mais
desce 1; quem tem 0 ou 1 roda, e o retorno vira a nova espera (-1 encerra). Se alguém terminou, as vagas são
compactadas. O RTTI do jogo dá os nomes: `LevelScriptThreads`, um `ThreadSystem<LevelScriptFunction, 22>`.

As 35 funções vêm de `decomp/src` sem alterações. As 4 do runtime são nativas, em
[`cxx_runtime.cpp`](cxx_runtime.cpp): `atexit`, os dois construtores de RTTI do g++ 2.9x e o método virtual puro.

```
python tools/build_port.py script_tool
local-data/build/port/script_tool.exe selftest           # registro, pausa, espera, término, destruição
python -m unittest tests.test_port_script                # contra o código original
```

O teste executa o código original do `SLUS_213.04` local (`tests/ee_interp.py`) e compara, com os mesmos casos e
os mesmos retornos de script: as vagas a cada quadro, as listas dos heaps a cada `free`, os destrutores, o RTTI e
as vtables. Os casos são aleatórios e, havendo savestates locais, também partem do estado real do jogo. Sem o
executável, roda só o selftest.

Pendências:

- **Interpretador de scripts:** não faz parte do fechamento, porque só é alcançado pelo objeto do script em tempo
  de execução. É o AMX (linguagem Small/Pawn). Das 12 funções que faltavam, restam `FUN_0019cd88` e
  `FUN_00325d98`; depois vêm as funções do jogo que os scripts chamam, ainda não medidas. Nos testes ele é um
  script falso, e um script que inicia outro no meio do quadro não foi testado.
- **Hipóteses:** a identificação dos construtores de RTTI e do método virtual puro, pela forma do código. A
  vtable dos nós de RTTI fica nula: só `typeid` e `dynamic_cast` a usam, e nada do que foi portado os chama.
- O `free` trabalha sobre os heaps do jogo; a alocação ainda não foi portada. As globais vivem no `script_tool`.

## Objetos

Três tarefas por quadro: "gameSetObjectVis" (`FUN_00160310`, prioridade 0) guarda a posição dos jogadores;
"runObjects" (`FUN_00183a58`, 10) destrói os objetos marcados, descarta os distantes quando há pouca memória e
atualiza três listas (todo quadro, a cada 15 e a cada 60); "drawObjects" (`func_001831D8`, 21) divide o mapa de
120 x 120 células, corta o que está fora da câmera, ordena e manda desenhar, com os transparentes no fim.

As 35 funções vêm de `decomp/src` sem alterações. São nativas, em [`libc.cpp`](libc.cpp), o `memset` e o `qsort`:
este segue o da newlib porque a ordem dos empates decide a ordem de desenho. [`ee_float.hpp`](ee_float.hpp) faz o
`float` do PC cortar em direção ao zero, como o do console.

```
python tools/build_port.py objects_tool
local-data/build/port/objects_tool.exe selftest          # listas, remoção no meio do laço, corte e ordem
python -m unittest tests.test_port_objects               # contra o código original
```

O teste executa o código original e compara, quadro a quadro, as chamadas aos objetos, a fila de desenho, as
posições, o tremor de câmera, a vibração e as listas, em casos aleatórios e a partir de savestates locais.

Pendências:

- **Os objetos são falsos:** atualizar, destruir e desenhar são métodos de cada classe do jogo, ainda não ligados.
  Aqui eles só registram a chamada. Criar objetos e pôr nas listas também fica fora.
- **Globais:** vivem no `objects_tool`, como nas outras duas ferramentas. O laço do jogo, com as três tarefas e o
  script no mesmo programa, ainda não existe.
- **Float (hipótese):** o interpretador do teste corta o resultado exato. O somador do console tem poucos bits de
  guarda e pode diferir no último bit; não foi medido em hardware.
- Nenhum savestate tem tremor de câmera em andamento: essa parte só foi comparada em casos inventados.
