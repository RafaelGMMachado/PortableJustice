# port/video

Os vídeos do jogo (Bink versão "i"): cenas, logos, fundo do menu principal e os sons dos menus, que também são arquivos `.BIK`.

- `bink.{hpp,cpp}`, `bink_tables.hpp`: o decodificador, reescrito a partir do FFmpeg (LGPL 2.1 ou posterior; autores no topo dos arquivos), só com o que os 60 arquivos do jogo usam. As seis faixas de som dos vídeos do Xbox saem misturadas em duas.
- `video_tool.cpp`: ferramenta de `tests/test_port_video.py`, que compara com o `ffmpeg`: a imagem sai idêntica e o som a até 4 unidades em 32768.

Quem liga o jogo a isto é `port/app/movies.cpp`. O relógio dos quadros é o som. O teste precisa dos arquivos do disco e do `ffmpeg`.
