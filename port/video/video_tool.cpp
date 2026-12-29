// Ferramenta de teste (tests/test_port_video.py): decodifica um .BIK. A imagem sai em YUV 4:2:0 e o som em 16 bits, como o ffmpeg os escreve.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <exception>
#include <fstream>
#include <iterator>

#include "bink.hpp"

int main(int argc, char** argv) try {
    if (argc < 5) return std::fprintf(stderr, "uso: video_tool ARQUIVO.BIK QUADROS IMAGEM SOM [RGB]\n"), 2;
    std::ifstream file(argv[1], std::ios::binary);
    jlh::video::BinkMovie movie({std::istreambuf_iterator<char>(file), {}});
    std::FILE *const video = std::fopen(argv[3], "wb"), *const audio = std::fopen(argv[4], "wb");
    if (!video || !audio) return 2;
    std::vector<int16_t> sound;
    std::chrono::duration<double> spent{};
    for (int i = 0; i < std::atoi(argv[2]) && movie.next() < movie.frames(); ++i) {
        const auto start = std::chrono::steady_clock::now();
        movie.advance(sound);
        spent += std::chrono::steady_clock::now() - start;
        for (int p = 0; p < 3; ++p)
            for (int y = 0; y < movie.plane(p).height; ++y) std::fwrite(&movie.plane(p).pixels[static_cast<size_t>(y * movie.plane(p).stride)], 1, static_cast<size_t>(movie.plane(p).width), video);
    }
    std::fwrite(sound.data(), 2, sound.size(), audio);
    if (argc > 5) {
        std::vector<uint32_t> picture(static_cast<size_t>(movie.width() * movie.height()));
        movie.picture(picture.data());
        std::FILE* const rgb = std::fopen(argv[5], "wb");
        std::fwrite(picture.data(), 4, picture.size(), rgb);
        std::fclose(rgb);
    }
    std::fclose(video), std::fclose(audio);
    std::printf("%d %d %d %g %d %d\n", movie.width(), movie.height(), movie.frames(), movie.rate(), movie.audioRate(), movie.channels());
    std::fprintf(stderr, "%.2f ms por quadro\n", 1000 * spent.count() / std::max(1, movie.next()));
    return 0;
} catch (const std::exception& error) {
    std::fprintf(stderr, "%s\n", error.what());
    return 1;
}
