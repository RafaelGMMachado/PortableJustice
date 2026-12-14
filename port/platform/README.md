# port/platform

Equivalente ao kernel/hardware do PS2 por baixo do código do jogo. Não depende do código decompilado.

| Arquivo | O que é |
|---|---|
| `ee_memory.{hpp,cpp}` | arena do EE: 32 MB de RAM + 16 KB de scratchpad, tradução endereço PS2 -> ponteiro, limites, alinhamento |
| `ee_clock.{hpp,cpp}` | relógio de alta resolução com a visão dos contadores do EE (CPU 294,912 MHz, barramento 147,456 MHz, timers de 16 bits) |
| `ee_kernel.{hpp,cpp}` | esboço do kernel: threads e semáforos, cooperativo e determinístico (não executa código) |
| `ee_tool.cpp` | autotestes (`memory-selftest`, `clock-selftest`, `kernel-selftest`) e a medida (`memory-probe`) |

Compilar: `python tools/build_port.py ee_tool` (i386, `zig c++`). Testes: `python -m unittest tests.test_port_platform`.

## Decisão de memória: base + deslocamento (não mapear nos mesmos endereços)

O código do jogo usa endereços virtuais do EE (o ELF carrega em `0x00100000`; o SDK usa KSEG0/KSEG1 `0x80000000`/`0xA0000000`
e o scratchpad em `0x70000000`). Duas opções: (A) reservar a memória do host exatamente nesses endereços e usar ponteiro
direto; (B) uma arena de 32 MB do host e traduzir `endereço -> base + deslocamento` (`EeMemory::ptr`).

**Escolhida: B.** Medida (`ee_tool memory-probe`, i386, `x86-windows-gnu`, Windows 11 de 64 bits, 3 execuções seguidas):

| Tentativa | Resultado |
|---|---|
| RAM de 32 MB em `0x00000000` | falha (a página zero nunca é reservável) |
| RAM em `0x00100000..0x02000000` | **falha nas 3 execuções** (erro 487: o intervalo já está ocupado) |
| alias da mesma RAM (`CreateFileMapping`) em `0x00100000`, só 1 MB | ok em 2 de 3 execuções |
| scratchpad em `0x70000000` | ok |
| RAM em `0x80000000` (KSEG0) / `0xA0000000` (KSEG1) | falha: sem *large address aware* o processo só vai até `0x7FFEFFFF`; o `zig` desta máquina recusa a opção do linker (`--large-address-aware`), então não deu para medir com ela |

O loader do Windows já ocupa de 21 a 30 MB dos 31 MB de `0x00100000..0x02000000` (heap, DLLs, a própria imagem, tudo com ASLR e
mudando a cada execução; mudar a base da imagem para `0x40000000` não resolveu). Só seria viável com um *pre-loader* que reserve
a faixa antes de tudo, mais um executável *large address aware* para KSEG0/KSEG1: frágil, específico do Windows, e inútil no
port de 64 bits previsto. Com B tudo funciona em qualquer SO, os alias (kuseg, uncached, KSEG0, KSEG1) viram o mesmo deslocamento
(`classify`), e os acessos fora da arena ou que cruzam o fim da região são recusados (`nullptr`/`false`) em vez de derrubar o processo.

Consequência para o código portado: ponteiros do jogo guardados em estruturas continuam sendo `u32` do EE e passam por
`EeMemory::ptr(...)`; o custo é uma soma e duas comparações por acesso. Quando o código decompilado for ligado, medir o
custo real: se pesar em laços quentes, o laço pode resolver o ponteiro uma vez por bloco.

## O que falta

- Escalonador do kernel (preempção por interrupção de vsync/timer), `iWakeupThread`/`iSignalSema` de contexto de interrupção, alarmes, event flags, `RotateThreadReadyQueue`, DMA/INTC/SIF.
- Os códigos de retorno do SDK (hoje é um `Status` próprio) e os limites reais de threads/semáforos (HIPÓTESE: 256).
- Aliasing de escrita em KSEG1 (sem cache): como a arena não tem cache, é a mesma memória; isso só importa se o jogo depender da incoerência de cache.
- Registradores de hardware (`0x10000000...`), BIOS e IOP: tratados como inválidos por ora.
- Timers do EE como dispositivos (interrupção de comparação); hoje só a leitura do contador.

## Depende de decisão da pessoa

- Confirmar a opção B (base + deslocamento) ou investir no pre-loader.
- Se o port de 32 bits seguirá com `std::vector` de 32 MB zerados na criação (determinismo) ou com `VirtualAlloc`.
