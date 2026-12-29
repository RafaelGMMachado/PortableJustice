// Ferramenta de teste do misturador (tests/test_port_audio.py): lê os pedidos, um por linha, e escreve as amostras; "status" e "ended" vão para a saída.
#include <cstdio>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "mixer.hpp"

using jlh::audio::Mixer;

int main(int argc, char** argv) {
    if (argc != 4) return std::fprintf(stderr, "uso: audio_tool MEMORIA PEDIDOS SAIDA\n"), 2;
    std::ifstream file(argv[1], std::ios::binary);
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(file), {}};
    std::ifstream script(argv[2]);
    std::FILE* const out = std::fopen(argv[3], "wb");
    if (data.empty() || !script || !out) return 2;
    Mixer mixer;
    mixer.upload(0, data.data(), data.size());
    for (std::string line; std::getline(script, line);) {
        std::istringstream words(line);
        std::string what;
        int32_t a = 0, b = 0, c = 0, d = 0;
        words >> what >> a >> b >> c >> d;
        if (what == "volume") mixer.setVolume(a, b, false, c), mixer.setVolume(a, b, true, d);
        else if (what == "pitch") mixer.setPitch(a, b, c);
        else if (what == "start") mixer.setStart(a, b, static_cast<uint32_t>(c)), mixer.setLoop(a, b, static_cast<uint32_t>(d));
        else if (what == "on") mixer.keyOn(a, static_cast<uint32_t>(b));
        else if (what == "off") mixer.keyOff(a, static_cast<uint32_t>(b));
        else if (what == "master") mixer.setMaster(a, false, b), mixer.setMaster(a, true, c);
        else if (what == "open") mixer.openStream(a, &data.at(static_cast<size_t>(b)), static_cast<uint32_t>(c));
        else if (what == "queue") mixer.queueStream(a, b, c != 0, d != 0);
        else if (what == "stop") mixer.stopStream(a);
        else if (what == "target") mixer.setStreamVolume(a, b);
        else if (what == "level") mixer.setStreamLevel(a, b);
        else if (what == "scales") mixer.setStreamScales(a != 0, {b, c, d});
        else if (what == "clip") mixer.startClip(a, b), mixer.setClipVolume(a, static_cast<float>(c) / 32768);
        else if (what == "push") mixer.pushClip(a, reinterpret_cast<const int16_t*>(&data.at(static_cast<size_t>(b))), static_cast<size_t>(c), d);
        else if (what == "silence") mixer.stopClip(a);
        else if (what == "clock") std::printf("%llu %d\n", static_cast<unsigned long long>(mixer.clipClock(a)), mixer.clipEnded(a));
        else if (what == "ended") std::printf("%x %x\n", mixer.ended(0), mixer.ended(1));
        else if (what == "status") {
            const Mixer::Status s = mixer.status(a);
            std::printf("%d %d %d %d\n", s.written, s.read, s.volume, s.played);
        } else if (what == "render") {
            std::vector<int16_t> samples(static_cast<size_t>(a) * 2);
            mixer.render(static_cast<size_t>(a), samples.data());
            std::fwrite(samples.data(), 4, static_cast<size_t>(a), out);
        } else return std::fprintf(stderr, "pedido desconhecido: %s\n", what.c_str()), 2;
    }
    std::fclose(out);
    return 0;
}
