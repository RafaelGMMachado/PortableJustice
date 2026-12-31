// As malhas do Xbox são listas comuns: vértices e uma tira de índices. As texturas têm 256 cores e um byte por ponto.
#include "xbox.hpp"

#include <algorithm>
#include <atomic>
#include <bit>
#include <cctype>
#include <cmath>
#include <cstring>
#include <exception>
#include <future>
#include <iterator>
#include <map>
#include <set>
#include <thread>

#include "ps2_files.hpp"

namespace jlh::app {
using namespace ps2;
namespace {

uint8_t alpha(uint8_t value) { return value ? static_cast<uint8_t>(value / 2 + 1) : 0; }
int8_t small(int16_t value) { return static_cast<int8_t>(std::clamp<long>(std::lrint(value / 256.0), -128, 127)); }  // uma normal

// Os pontos da textura vêm em frações da imagem arredondada para uma potência de dois; no PS2, em 1/16 de ponto.
int16_t spot(int16_t value, int size) { return static_cast<int16_t>(std::lrint(value * double(std::bit_ceil(unsigned(size))) / 2048)); }

// Corta a tira onde ela pula de um lugar para outro e põe os pedaços vizinhos juntos: num bloco da VU1 cada vértice vai uma vez só, e assim cabem mais triângulos.
std::vector<Strip> near(const Strip& strip) {
    constexpr size_t kLongest = 10, kVertices = 38, kPlaces = 70;  // pedaços curtos se encaixam melhor; e mais ou menos o que cabe num bloco
    const auto same = [&](size_t a, size_t b) { return strip[a].vertex.position == strip[b].vertex.position; };
    std::vector<Strip> parts;
    std::vector<std::vector<int>> corners;
    std::map<Vertex, int> known;
    for (size_t i = 2; i < strip.size(); ++i) {
        if (same(i - 2, i - 1) || same(i - 1, i) || same(i - 2, i)) continue;
        Strip part{strip[i - 2], strip[i - 1], strip[i]};
        while (part.size() < kLongest && i + 1 < strip.size() && !same(i - 1, i + 1) && !same(i, i + 1)) part.push_back(strip[++i]);
        std::set<int> own;
        for (const Slot& slot : part) own.insert(known.emplace(slot.vertex, static_cast<int>(known.size())).first->second);
        parts.push_back(std::move(part)), corners.emplace_back(own.begin(), own.end());
    }
    std::vector<std::vector<int>> users(known.size());
    for (size_t i = 0; i < parts.size(); ++i)
        for (const int corner : corners[i]) users[corner].push_back(static_cast<int>(i));

    std::vector<Strip> out;
    std::vector<bool> used(parts.size()), here(known.size());
    std::vector<int> block;
    size_t places = 0, first = 0;
    while (out.size() < parts.size()) {
        int best = -1;
        double cost = 1e9;
        for (const int corner : block)
            for (const int i : users[corner]) {
                if (used[i]) continue;
                const auto fresh = std::count_if(corners[i].begin(), corners[i].end(), [&](int c) { return !here[c]; });
                if (const double now = (double(fresh) + 0.3) / double(parts[i].size() - 2); now < cost) cost = now, best = i;
            }
        if (best < 0) {
            while (used[first]) ++first;
            best = static_cast<int>(first);
        }
        const auto fresh = std::count_if(corners[best].begin(), corners[best].end(), [&](int c) { return !here[c]; });
        if (block.size() + fresh > kVertices || places + parts[best].size() > kPlaces) {  // o próximo bloco começa deste pedaço
            for (const int corner : block) here[corner] = false;
            block.clear(), places = 0;
        }
        for (const int corner : corners[best])
            if (!here[corner]) here[corner] = true, block.push_back(corner);
        places += parts[best].size(), used[best] = true;
        out.push_back(parts[best]);
    }
    return out;
}

struct Scenery { uint32_t vertices, count, indices, total; };
Scenery scenery(const Bytes& in, uint32_t at) { return {get<uint32_t>(in, at), get<uint32_t>(in, at + 4), get<uint32_t>(in, at + 8), get<uint32_t>(in, at + 12)}; }

std::vector<Strip> strips(const Bytes& in, uint32_t at, Size size) {
    const Scenery mesh = scenery(in, at);
    if (get<uint32_t>(in, mesh.vertices) != 16 * mesh.count || mesh.total > 1 << 20) bad("unknown scenery mesh");
    Strip out;
    for (uint32_t i = 0; i < mesh.total; ++i) {
        const uint32_t index = get<uint16_t>(in, mesh.indices + 2 * size_t{i});
        if (index >= mesh.count) bad("scenery corner outside the list");
        const size_t vertex = mesh.vertices + 4 + size_t{16} * index;
        const auto value = [&](int j) { return get<int16_t>(in, vertex + 2 * j); };
        out.push_back({{{value(0), value(1), value(2)}, {small(value(3)), small(value(4)), small(value(5))}, {}}, {spot(value(6), size.w), spot(value(7), size.h)}, false});
    }
    return near(out);
}

}  // namespace

// As que o jogo usa como tela: a do reflexo, com 32 bits por ponto, e os espaços vazios em que ele desenha as sombras, com 16.
static Bytes screenFromXbox(const Bytes& in, int w, int h, size_t colors, uint32_t flags) {
    const bool deep = flags & 0x20;
    const uint64_t bw = std::max(1, w / 64);
    Bytes data;
    if (deep) {
        gifTag(data, 4, 0, 1);
        gsWrite(data, 0x50, bw << 48), gsWrite(data, 0x51, 0), gsWrite(data, 0x52, w | uint64_t(h) << 32), gsWrite(data, 0x53, 0);
        gifTag(data, w * h / 4, 2, 0);
        for (int i = 0; i < w * h; ++i) put(data, get<uint32_t>(in, colors + 4 * size_t{in[colors + 1024 + i]}));
    } else gifTag(data, 0, 0, 1);
    const int blocks = w * h / (deep ? 64 : 128) + (flags & 0x200 ? 32 : 0);
    const auto log = [](int size) { return uint32_t(std::bit_width(unsigned(size) - 1)); };
    Bytes out;
    for (const size_t value : {size_t(w), size_t(h), size_t(blocks), data.size() / 16, size_t(flags), size_t{0}}) put(out, static_cast<uint16_t>(value));
    put(out, static_cast<uint32_t>(bw | (deep ? 0 : 2) << 6 | log(w) << 12 | log(h) << 16 | (deep ? 1 : 0) << 20));
    put<uint32_t>(out, 128);
    out.resize(128);
    append(out, data);
    if (!deep) out.resize(1616);
    return out;
}

// Num bloco da memória de vídeo, onde fica cada um dos 16x16 pontos de 8 bits: em que ponto de 32 bits, e em que byte dele.
struct Stored { uint8_t across, down, byte; };
static constexpr auto kStored = [] {
    std::array<std::array<Stored, 16>, 16> out{};
    for (int y = 0; y < 16; ++y)
        for (int x = 0; x < 16; ++x) {
            const int column = y / 4, turn = (y / 2 ^ column) & 1;
            const int word = column * 16 + ((x & 1) | (x & 2) << 1 | ((x >> 2 ^ turn) & 1) << 3 | (y & 1) << 1);
            out[y][x] = {static_cast<uint8_t>((word & 1) | (word >> 2 & 3) << 1), static_cast<uint8_t>((word >> 1 & 1) | (word >> 4 & 3) << 1), static_cast<uint8_t>((x >> 3 & 1) << 1 | (y >> 1 & 1))};
        }
    return out;
}();

Bytes pictureFromXbox(const Bytes& in, const std::string& name, bool effect) {
    const int w = get<uint16_t>(in, 0), h = get<uint16_t>(in, 2);
    const uint32_t kind = get<uint8_t>(in, 4), more = get<uint8_t>(in, 5);
    const size_t colors = get<uint8_t>(in, 8), pixels = colors + 1024;
    if ((kind & 0x0F) != 4 || !(more & 0x40) || !w || !h || w > 2048 || h > 2048 || pixels + size_t(w) * h > in.size()) bad("texture in another format");
    if ((!name.empty() && !(kind & 0x50) && name != "greenwater.tex") || name == "shadowblob.tex") {  // o mapa pequeno das fases, sem nome, tem o mesmo sinal e é comum
        if (w % 32 || h % 32) bad("texture in another format");
        const bool deep = kind & 0x40 || more & 4;
        return screenFromXbox(in, w, h, colors, (kind & 0x40) | (deep ? 0x20 : 0x80) | (more & 0x17) << 8);
    }
    const bool model = kind & 0x10, lines = kind & 0x40 && !model && !(more & 4) && !effect;  // modelos: a transparência é ao contrário; telas: as linhas pares na metade de cima
    // As metades das telas têm o mesmo número de linhas: o jogo acha a segunda na metade da altura. O retrato do Xbox tem 45 e o do PS2, 46; a que falta vai vazia.
    const int tall = lines ? (h + 1) / 2 * 2 : h;
    const int rw = (w + 15) / 16 * 16, rh = (tall + 3) / 4 * 4, pages = (rw + 127) / 128;
    const uint64_t bw = pages * 2;

    Bytes data;
    gifTag(data, 4, 0, 1);
    gsWrite(data, 0x50, uint64_t{1} << 48), gsWrite(data, 0x51, 0), gsWrite(data, 0x52, 16 | uint64_t{16} << 32), gsWrite(data, 0x53, 0);
    gifTag(data, 64, 2, 0);
    const size_t palette = data.size();
    data.resize(palette + 1024);
    for (size_t i = 0; i < 256; ++i) {
        uint8_t* const to = &data[palette + 4 * ((i & ~size_t{24}) | (i & 8) << 1 | (i & 16) >> 1)];
        std::copy_n(&in[colors + 4 * i], 3, to);
        const uint8_t a = in[colors + 4 * i + 3];
        to[3] = alpha(model && !(kind & 0x40) ? 255 - a : a);  // os anéis dos itens têm os dois sinais, e a comum
    }
    // Como no PS2, os pontos vão já na ordem em que a memória de vídeo os guarda, com o envio de 32 bits: um ponto dele são quatro daqui, e a imagem tem metade da
    // largura e da altura. Um a um, o envio custava ao jogo várias vezes mais.
    gifTag(data, 3, 0, 1);
    gsWrite(data, 0x50, bw / 2 << 48), gsWrite(data, 0x52, rw / 2 | uint64_t(rh / 2) << 32), gsWrite(data, 0x53, 0);
    gifTag(data, rw * rh / 16, 2, 0);
    const size_t start = data.size();
    data.resize(start + size_t(rw) * rh);
    int empty = -1;  // uma cor transparente, para a linha que falta; sem ela, repete a última
    for (int i = 255; i >= 0; --i)
        if (!in[colors + 4 * size_t(i) + 3]) empty = i;
    for (int y = 0; y < tall; ++y) {
        const int row = lines ? y / 2 + tall / 2 * (y % 2) : y;
        for (int x = 0; x < w; ++x) {
            const auto [across, down, byte] = kStored[row % 16][x % 16];
            data[start + 4 * (size_t(rw / 2) * (row / 16 * 8 + down) + x / 16 * 8 + across) + byte] = y >= h && empty >= 0 ? uint8_t(empty) : in[pixels + size_t(w) * std::min(y, h - 1) + x];
        }
    }

    static constexpr int kOrder[4][8] = {{0, 1, 4, 5, 16, 17, 20, 21}, {2, 3, 6, 7, 18, 19, 22, 23}, {8, 9, 12, 13, 24, 25, 28, 29}, {10, 11, 14, 15, 26, 27, 30, 31}};
    int last = 0;
    for (int y = 0; y < (rh + 15) / 16; ++y)
        for (int x = 0; x < rw / 16; ++x) last = std::max(last, (y / 4 * pages + x / 8) * 32 + kOrder[y % 4][x % 8]);
    const auto log = [](int size) { return uint32_t(std::bit_width(unsigned(size) - 1)); };
    Bytes out;
    for (const size_t value : {size_t(w), size_t(tall), size_t(last + 5), data.size() / 16, size_t(kind | (more & 0x17) << 8), size_t{0}}) put(out, static_cast<uint16_t>(value));
    put(out, static_cast<uint32_t>(bw | 0x13 << 6 | log(w) << 12 | log(h) << 16 | (model ? 7 : 1) << 20));
    put<uint32_t>(out, 128);
    out.resize(128);
    append(out, data);
    return out;
}

// O cabeçalho é o do PS2 com alguns campos mais adiante, e os ossos vêm por duas listas de 64. A capa e outros panos têm frente e verso; o PS2 só tem a frente.
Bytes modelFromXbox(const Bytes& in, const Bytes& picture, const std::string& name) {
    if (in.size() < 0xF0 || std::memcmp(&in[8], "XBOX", 4) || get<uint32_t>(in, 0x10) != 0xF0 || get<uint8_t>(in, 0xE6) != 1) bad("model in another format");
    const bool cape = name.starts_with("cape") || name.starts_with("ldcloth");
    const uint32_t vertices = get<uint32_t>(in, 0x50), indices = get<uint32_t>(in, 0x54), count = get<uint32_t>(in, 0x58);
    const int parts = get<int8_t>(in, 0x4A);
    if (parts < 1 || parts > 64 || indices > vertices || vertices > in.size()) bad("unknown model header");
    const auto bone = [&](int list, int slot) { const uint8_t own = slot >= 0 && slot < 64 ? in[0x5C + 64 * list + slot] : 0xFF; return own == 0xFF ? 0 : int(own); };

    const size_t table = 0xF0 + 8 * size_t(parts + 1), middle = (table + 15) / 16 * 16, ours = 0x68 + 4 * size_t(parts + 1), start = (ours + 15) / 16 * 16;
    const size_t shadow = get<uint16_t>(in, 0xE2) * size_t{16};
    Bytes out(in.begin(), in.begin() + 0x50);
    std::memcpy(&out[0], "1.30", 4), std::memcpy(&out[8], "PS2", 4);
    set<uint32_t>(out, 0x10, 0x68), set<uint32_t>(out, 0x30, 0);
    out.resize(0x68);
    const bool glow = name == "pcomboring.vif" || name == "penergyring.vif" || name == "phealthring.vif";  // o Xbox não diz isso no arquivo
    const bool halfway = get<uint16_t>(in, 0x48) & 0x10;
    set<uint64_t>(out, 0x50, glow ? 0x48 : halfway ? 9 : 1), set<uint64_t>(out, 0x58, halfway ? 0x80 : 0);
    size_t end = shadow ? shadow : indices;
    for (size_t field = 0x5A; field < 0x64; field += 2) {
        const size_t at = get<uint16_t>(in, field + 0x82) * size_t{16};
        if (at && (at < middle || at > end)) bad("model table out of place");
        set(out, field, static_cast<uint16_t>(at ? (at - middle + start) / 16 : 0));
    }
    out[0x64] = 1;
    out.resize(ours);
    out.insert(out.end(), in.begin() + table, in.begin() + end);
    // O que vem antes da primeira tabela começa logo depois da lista de partes; as tabelas, no múltiplo de 16 seguinte.
    if (const size_t extra = (middle - table) - (start - ours); middle - table != start - ours) {
        size_t first = end;
        for (size_t field = 0x5A; field < 0x64; field += 2)
            if (const size_t at = get<uint16_t>(in, field + 0x82) * size_t{16}) first = std::min(first, at);
        const auto to = out.begin() + ours + (first - table);
        if (middle - table > start - ours) {
            if (std::any_of(to - extra, to, [](uint8_t byte) { return byte; })) bad("model tables do not fit");
            out.erase(to - extra, to);
        } else out.insert(to, (start - ours) - (middle - table), 0);
    }
    if (shadow) {
        std::map<int, std::vector<Ball>> groups;
        size_t at = shadow + 12;  // antes, quantas esferas são de cada lista de ossos
        for (int list = 0; list < 2; ++list) {
            const size_t own = get<uint16_t>(in, 0x30 + 2 * list) * size_t{16};
            if (list && !own) break;
            const uint32_t total = get<uint32_t>(in, shadow + 4 * list);
            std::vector<Ball> all = balls(in, at, total);
            for (Ball& ball : all) ball.bone = 4 * bone(list, ball.bone / 4);
            const int pieces = own ? get<uint8_t>(in, own) : 1;
            for (int i = 0; i < pieces; ++i) {  // aqui a tabela diz onde cada grupo começa
                const auto from = [&](int piece) { return own ? get<uint16_t>(in, own + 3 + 4 * piece) : 0; };
                const uint32_t first = from(i), last = i + 1 < pieces ? from(i + 1) : total;
                if (first > last || last > total) bad("unknown shadow parts");
                auto& group = groups[own ? get<int8_t>(in, own + 1 + 4 * i) : -1];
                group.insert(group.end(), all.begin() + first, all.begin() + last);
            }
            at += 10 * size_t{total};
        }
        std::erase_if(groups, [](const auto& group) { return group.second.empty(); });
        if (groups.empty()) set<uint16_t>(out, 0x60, 0);
        else putShadow(out, {groups.begin(), groups.end()});
    }

    const Size size{get<uint16_t>(picture, 0), get<uint16_t>(picture, 2)};
    const auto corner = [&](uint32_t index, int list) {
        if (index >= count) bad("model corner outside the list");
        const size_t vertex = vertices + 4 + size_t{32} * index;
        const auto value = [&](int j) { return get<int16_t>(in, vertex + 2 * j); };
        const auto normal = [&](int j) { return small(cape ? static_cast<int16_t>(-value(j)) : value(j)); };
        Weights raw;
        for (int j = 0; j < 2; ++j)
            if (const int weight = static_cast<int>(std::lrint(get<float>(in, vertex + 20 + 8 * j) * 255)); weight > 0) raw.emplace_back(bone(list, static_cast<int>(get<float>(in, vertex + 16 + 8 * j)) / 4), weight);
        if (raw.empty()) raw.emplace_back(0, 255);
        return Slot{{{value(0), value(1), value(2)}, {normal(3), normal(4), normal(5)}, normalized(raw)}, {spot(value(6), size.w), spot(value(7), size.h)}, false};
    };
    return model(std::move(out), [&](size_t part) {
        std::vector<Strip> all;
        std::set<std::array<std::array<int16_t, 3>, 3>> seen;  // o verso do pano repete os mesmos triângulos
        for (int list = 0; list < 2; ++list) {
            const auto limit = [&](size_t i) { return get<uint32_t>(in, 0xF0 + 4 * (list * size_t(parts + 1) + i)) & 0x3FFFFFFF; };
            Strip strip;
            for (uint32_t i = limit(part); i < limit(part + 1); ++i) strip.push_back(corner(get<uint16_t>(in, indices + 2 * size_t{i}), list));
            if (!cape) {
                std::vector<Strip> own = near(strip);
                std::move(own.begin(), own.end(), std::back_inserter(all));
                continue;
            }
            Strip row;
            const auto close = [&] { if (row.size() > 2) all.push_back(row); row.clear(); };
            for (size_t i = 2; i < strip.size(); ++i) {
                std::array<std::array<int16_t, 3>, 3> corners{strip[i - 2].vertex.position, strip[i - 1].vertex.position, strip[i].vertex.position};
                std::sort(corners.begin(), corners.end());
                if (corners[0] == corners[1] || corners[1] == corners[2] || !seen.insert(corners).second) { close(); continue; }
                if (row.empty()) row = {strip[i - 2], strip[i - 1]};
                row.push_back(strip[i]);
            }
            close();
        }
        return all;
    }, [&](size_t part) { return (get<uint32_t>(in, 0xF0 + 4 * part) & 0x40000000) != 0; }, cape);
}

// Um filme Flash em que as peças 49 são texturas soltas. Antes de cada uma há um enchimento que a deixa num múltiplo de 16.
Bytes filmFromXbox(const Bytes& in) {
    constexpr uint32_t kPicture = 49, kLong = 63;
    if ((get<uint32_t>(in, 0) & 0xFFFFFF) != 0x535746) bad("unknown menu");  // "FWS"
    size_t at = 8 + (5 + 4 * (get<uint8_t>(in, 8) >> 3) + 7) / 8 + 4;
    Bytes out(in.begin(), in.begin() + std::min(at, in.size()));
    for (uint32_t code = 1; code;) {
        const size_t start = at;
        const uint32_t head = get<uint16_t>(in, at);
        code = head >> 6, at += 2;
        size_t size = head & 63;
        if (size == kLong) size = get<uint32_t>(in, at), at += 4;
        if (size > in.size() - at) bad("menu cut short");
        const size_t end = at + size;
        if (code != kPicture) {
            out.insert(out.end(), in.begin() + start, in.begin() + end);
            at = end;
            continue;
        }
        const size_t picture = at + 3 + get<uint8_t>(in, at + 2);  // o número da peça e o tamanho do enchimento
        if (picture > end) bad("menu cut short");
        const Bytes made = pictureFromXbox(Bytes(in.begin() + picture, in.begin() + end), "menu", true);  // nos menus as linhas ficam em ordem
        const size_t fill = (16 - (out.size() + 6 + 3) % 16) % 16;
        put(out, static_cast<uint16_t>(kPicture << 6 | kLong)), put(out, static_cast<uint32_t>(3 + fill + made.size()));
        put(out, get<uint16_t>(in, at)), put(out, static_cast<uint8_t>(fill));
        out.resize(out.size() + fill);
        append(out, made);
        at = end;
    }
    out.insert(out.end(), in.begin() + at, in.end());
    set(out, 4, static_cast<uint32_t>(out.size()));
    return out;
}

Bytes fontFromXbox(const Bytes& in) {
    const size_t picture = get<uint32_t>(in, 16);  // as letras e as distâncias entre elas vêm antes, iguais às do PS2 no formato
    if (picture > in.size()) bad("font cut short");
    Bytes out(in.begin(), in.begin() + picture);
    append(out, pictureFromXbox(Bytes(in.begin() + picture, in.end()), "font"));
    return out;
}

Bytes lumpFromXbox(const std::string& pack, const Bytes& lump, Bytes* sounds) {
    if (!get<uint32_t>(lump, 0)) return lump;  // três pacotes são vazios
    const Files theirs = unpackLump(lump);
    Files out(theirs.size());
    const auto convert = [&](size_t i) {
        const auto& [name, data] = theirs[i];
        const auto keep = [&](const std::string& as, Bytes&& made) { out[i] = {as, std::move(made)}; };
        try {
            if (name.ends_with(".wav")) {
                const std::string own = name.substr(0, name.size() - 4) + ".vag";
                keep(own, soundFromXbox(data, own));
            } else if (sounds && name == "dialog.bin") {
                Bytes list = data;
                *sounds = streamsFromXbox(*sounds, list);
                keep(name, std::move(list));
            } else if (name.ends_with(".swb")) keep(name, filmFromXbox(data));
            else if (name.ends_with(".fnt")) keep(name, fontFromXbox(data));
            else if (name.ends_with(".tex") || name.ends_with(".etex")) {  // a de "busy" está no formato do PS2 nos dois discos
                keep(name == "xbx_legl.tex" ? "lgl_ps2.tex" : name, (get<uint8_t>(data, 4) & 0x0F) == 4 ? pictureFromXbox(data, name == "envtex.etex" ? "envtex.tex" : name, pack == "ENGINE.LMP" || (pack == "FX.LMP" && name != "particletex.tex")) : Bytes(data));
            } else if (name.ends_with(".vif") && get<uint32_t>(data, 0x10) == 0xF0) {  // os de DOME.LMP são de um formato antigo, que o jogo não abre
                const std::string skin = name.substr(0, name.size() - 4) + ".tex";
                const auto picture = std::find_if(theirs.begin(), theirs.end(), [&](const auto& file) { return std::equal(file.first.begin(), file.first.end(), skin.begin(), skin.end(), [](char a, char b) { return std::tolower(a) == std::tolower(b); }); });
                if (picture == theirs.end()) bad("model without a texture");
                keep(name, modelFromXbox(data, picture->second, name));
            } else keep(name, Bytes(data));  // o resto é igual, ou está no mesmo formato, como as animações
        } catch (const std::runtime_error& error) {
            bad(name + ": " + error.what());
        }
    };
    // Cada arquivo do pacote é independente: vão ao mesmo tempo, porque o jogo espera por eles.
    std::atomic<size_t> next = 0;
    std::vector<std::future<void>> workers;
    for (size_t count = std::min<size_t>({theirs.size(), 8, std::max(1u, std::thread::hardware_concurrency())}); count; --count)
        workers.push_back(std::async(std::launch::async, [&] { for (size_t i; (i = next++) < theirs.size();) convert(i); }));
    std::exception_ptr wrong;
    for (std::future<void>& worker : workers) {
        try {
            worker.get();
        } catch (...) {
            wrong = std::current_exception();
        }
    }
    if (wrong) std::rethrow_exception(wrong);
    return packLump(out);
}

XboxLevel levelFromXbox(const Bytes& xboxGob, const Bytes& xboxTextures, const Bytes& xboxSounds) {
    XboxLevel out;
    Images images;
    out.textures = levelTextures(xboxTextures, images, alpha);
    Files files = unpackLevel(xboxGob);
    const Files theirs = unpackLump(files.at(0).second);
    Files ours = theirs;
    const auto scene = [](const Files& from) { return std::find_if(from.begin(), from.end(), [](const auto& file) { return file.first.ends_with(".world"); }) - from.begin(); };
    if (size_t(scene(theirs)) == theirs.size()) bad("level without scenery");
    const Bytes& in = theirs[scene(theirs)].second;
    ours[scene(theirs)].second = world(in, images, {[&](uint32_t at, Size size) { return strips(in, at, size); },
        [&](uint32_t at) {
            const Scenery mesh = scenery(in, at);
            // A ficha tem 16 bytes; no resto dos 128 o arquivo às vezes guarda outra coisa, como os dados de uma água.
            const bool empty = in.size() >= size_t{at} + 128 && std::all_of(in.begin() + at + 16, in.begin() + at + 128, [](uint8_t byte) { return !byte; });
            return std::vector<std::pair<size_t, size_t>>{{at, at + (empty ? 128 : 16)}, {mesh.vertices, mesh.vertices + 4 + size_t{16} * mesh.count}, {mesh.indices, mesh.indices + size_t{2} * mesh.total}};
        }, false, [](const Bytes& map) { return get<uint8_t>(map, 4) == 0x45 ? map : pictureFromXbox(map); }});  // o de FINDIS está no formato do PSP nos dois discos
    if (!xboxSounds.empty()) {  // uma lista para cada sistema de TV, com o mesmo conteúdo
        Bytes before, after;
        for (auto& [name, data] : ours) {
            if (!name.ends_with("_dialog.bin")) continue;
            if (!before.empty() && data != before) bad("unknown list of sounds");
            if (before.empty()) before = after = data, out.sounds = streamsFromXbox(xboxSounds, after);
            data = after;
        }
        if (before.empty()) bad("no list of sounds");
    }
    files[0].second = packLump(ours);
    for (size_t i = 1; i < files.size(); ++i) {  // os reflexos
        if (files[i].first.ends_with(".lmp")) files[i].second = lumpFromXbox(files[i].first, files[i].second);
    }
    out.gob = packLevel(files);
    return out;
}

}  // namespace jlh::app
