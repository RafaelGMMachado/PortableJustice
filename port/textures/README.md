# Pacotes de texturas

Um pacote troca imagens do jogo (cenário, personagens, HUD e menus) por outras, de qualquer tamanho, sem mexer nos arquivos do disco. Apagar a pasta do pacote desfaz tudo.

## Instalar

Ponha a pasta do pacote dentro de `textures`, ao lado do programa (com o RecompLauncher, na pasta de dados), e abra o jogo:

```
textures/
  Ruas em alta/
    pack.json
    scenery/0a1b2c3d4e5f6071-8899aabb.png
```

Ele já vem ligado. Em "Options", "Graphics", "Texture Packs": para os lados liga e desliga; confirmar pega o pacote, para cima e para baixo o move, confirmar solta. Ligar, desligar e mudar a ordem vale na hora; uma pasta nova, na próxima vez que o jogo abrir.

**Dois pacotes com a mesma textura: vale o que está mais acima na lista.** O resto dos dois aparece junto. Um pacote que ainda não está na sua lista entra acima dos outros.

## Fazer um pacote

1. Abra o jogo com `game.exe --extract PASTA` e passe pelos lugares que quer mudar. Cada textura que aparece é gravada uma vez, em `hud`, `scenery`, `characters` ou `effects`. É só uma arrumação aproximada (o corpo de alguns heróis cai em `scenery`): o jogo não olha a pasta.
2. Edite os PNG **sem mudar o começo do nome**. Dá para acrescentar algo depois de `_` ou de um espaço: `0a1b2c3d4e5f6071-8899aabb_parede.png`.
3. Deixe só as imagens que você mudou, numa pasta dentro de `textures`. Subpastas valem, até 6 níveis. Já dá para jogar assim.
4. Para distribuir, arraste essa pasta para cima de `CreateTexturePack.exe`, que vem com o jogo. Ao lado dela aparece outra, com `-pack` no fim do nome: as mesmas imagens comprimidas (DDS em BC7), que ocupam um quarto da memória da placa e entram mais depressa. A sua pasta não é alterada, e da segunda vez só entra o que mudou. Quem instala usa uma das duas, não as duas.

As imagens gravadas são do jogo: não distribua as que você não mudou. Repetir o `--extract` na mesma pasta não passa por cima do que já está lá.

**Tamanho**: qualquer um, até 4096 de lado; a imagem é esticada para o lugar da original. Mantenha a proporção, e cada coisa no mesmo lugar: quase toda textura junta pedaços de várias peças.

**Mosaicos**: algumas texturas são muitas pecinhas encostadas, como as do mapa da fase, de 10 x 10 pontos. Amplie cada peça sozinha: se a ampliação mistura a borda de uma com a vizinha, aparece uma grade fina no jogo.

**Transparência**: a comum do PNG, 255 opaco e 0 transparente. No PS2 opaco é 128, e em boa parte do cenário é o contrário; o jogo faz a conta sozinho. Partes do cenário que somam brilho usam a transparência como máscara: na dúvida, deixe a da original.

**Formato**: PNG, ou DDS com o começo DX10 em BC7 (ou BC3, ou BC1), com lados múltiplos de 4 e, de preferência, com os níveis menores. É o que `CreateTexturePack.exe` faz; o que tem outros lados vai como PNG.

**`pack.json`** é opcional, em UTF-8. O jogo mostra até 24 letras do nome e do autor, menos se não couberem na linha, e põe `?` no lugar das que têm acento. `order` só decide entre pacotes que o jogador ainda não ordenou: o menor fica acima.

```json
{ "name": "Ruas em alta", "author": "Fulano", "version": "1.0", "order": 0 }
```

## O nome de cada textura

`PONTOS-PALETA.png`: 16 algarismos que saem dos pontos da imagem e 8 que saem das cores. O nome vem do conteúdo, e não do arquivo do disco: a mesma imagem em dez fases tem um nome só, uma versão futura do jogo não o muda, e não há lista para manter.

- A mesma imagem com outras cores tem o mesmo começo e outro fim. `PONTOS-PALETA.png` troca só aquela; `PONTOS.png`, sem o fim, troca todas. Se o pacote tem os dois, o completo vale onde serve.
- No cenário a luz já está pintada em muitas texturas. Por isso o mesmo piso aparece várias vezes, um pouco diferente, cada um com seu nome.

A conta, para quem for escrever uma ferramenta (FNV-1a de 64 bits; ela não muda mais, porque os pacotes dependem dela):

- pontos: para cada retângulo que o jogo envia, x, y, largura e altura (2 bytes cada, o menor primeiro) e um byte por ponto, o número da cor, linha por linha;
- paleta: para cada cor usada, em ordem, 5 bytes: número, vermelho, verde, azul e alfa do PS2; os 8 algarismos são as duas metades do resultado em xor.

## O que o jogo recusa

Nada num pacote é executado, e nada fora da pasta dele é lido: atalhos do Windows dentro dela são pulados. Um arquivo estragado, cortado, com mais de 96 MB ou de 4096 de lado é ignorado, com uma linha em `jogo.log`, e vale a textura do pacote de baixo ou a do jogo. O limite é de 64 pacotes e 50 mil arquivos em cada.

## Limites de hoje

- Só trocam as texturas com paleta (4 e 8 bits), que são quase todas. Ficam de fora os vídeos, o fundo da tela de carregamento e o que o jogo desenha na hora (reflexos, água, sombras).
- As imagens entram enquanto o jogo roda: a original aparece por um instante.
- A memória tem limite: um terço da placa de vídeo, entre 128 MB e 1 GB. Passando dele, saem as que não aparecem há mais tempo; se nem as da tela cabem, as que sobram ficam como no jogo, e `jogo.log` avisa.

## Como funciona

- `packs.cpp` lê as pastas ao abrir, só os nomes. `Gs::pictured` (`port/graphics/gs_core.cpp`) dá o nome a cada textura desenhada, guarda o resultado e pergunta se há uma imagem. Sem pacote e sem `--extract`, nada disso roda.
- `images.cpp` abre os arquivos numa thread de prioridade baixa: PNG pelo Windows (WIC), DDS direto.
- O shader (`PICTURED`, em `d3d11_backend.cpp`) filtra a imagem com a placa. Onde o console pega um ponto só, sem filtro, a leitura não sai do pedaço que cada retângulo pediu (`FENCED`): sem isso, as peças de um mosaico se misturariam quando a imagem aparece menor do que é. Nas imagens da HUD, o console guarda as linhas pares numa metade da textura e as ímpares na outra; `--extract` as grava juntas, e o shader refaz a conta.
- `tool/` é o `CreateTexturePack.exe` (`python tools/build_port.py pack_tool`): abre as imagens com o mesmo `images.cpp` do jogo e comprime em `bc7.cpp`.
- Testes: `tests/test_port_textures.py` e `tests/test_port_texture_tool.py`. Para eles, `game.exe ESTADO|- --textures PASTA --packs "A | *B" --textures-limit MB --extract PASTA` (`*`: desligado).
