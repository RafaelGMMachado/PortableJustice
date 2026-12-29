#include "bc7.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace jlh::textures {
namespace {

constexpr int kSixteen[16] = {0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64}, kFour[4] = {0, 21, 43, 64};

// O que uma reta guarda: de que canal a que canal, quantos passos e como cada ponta é arredondada.
struct Kind {
    int first, last, steps;
    const int* weights;
    enum { shared, seven, eight } ends;  // sete bits e um oitavo comum aos canais da ponta; sete; oito
};
constexpr Kind kAll{0, 4, 16, kSixteen, Kind::shared}, kColor{0, 3, 4, kFour, Kind::seven}, kAlpha{3, 4, 4, kFour, Kind::eight};

struct Line {
    int ends[2][4] = {}, low[2] = {};
    uint8_t which[16] = {};
    int error = 1 << 30;  // o pior bloco soma 2^28
};

int whole(const Kind& kind, int end, int low) { return kind.ends == Kind::eight ? end : end << 1 | (kind.ends == Kind::shared ? low : end >> 6); }

// O passo mais perto de cada ponto, com as pontas já arredondadas.
void choose(const uint8_t* rgba, const Kind& kind, Line& line) {
    int steps[16][4];
    for (int i = 0; i < kind.steps; ++i)
        for (int c = kind.first; c < kind.last; ++c)
            steps[i][c] = ((64 - kind.weights[i]) * whole(kind, line.ends[0][c], line.low[0]) + kind.weights[i] * whole(kind, line.ends[1][c], line.low[1]) + 32) >> 6;
    line.error = 0;
    for (int p = 0; p < 16; ++p) {
        int best = 1 << 30;
        for (int i = 0; i < kind.steps; ++i) {
            int error = 0;
            for (int c = kind.first; c < kind.last; ++c) {
                const int is = rgba[4 * p + c], off = is - steps[i][c];
                // O vazio que deixa de ser vazio desenha a grade dos blocos na tela, e o opaco deixa ver o que está atrás: isso custa bem mais.
                error += off * off * (c == 3 && (is == 0 || is == 255) ? 256 : 1);
            }
            if (error < best) best = error, line.which[p] = static_cast<uint8_t>(i);
        }
        line.error += best;
    }
}

void tryEnds(const uint8_t* rgba, const Kind& kind, const float ends[2][4], Line& best) {
    for (int low = 0; low < (kind.ends == Kind::shared ? 4 : 1); ++low) {
        Line line;
        for (int e = 0; e < 2; ++e) {
            line.low[e] = low >> e & 1;
            for (int c = kind.first; c < kind.last; ++c) {
                const float to = ends[e][c];
                const float scaled = kind.ends == Kind::eight ? to : kind.ends == Kind::seven ? to * 127 / 255 : (to - static_cast<float>(line.low[e])) / 2;
                line.ends[e][c] = std::clamp(static_cast<int>(std::floor(scaled + 0.5f)), 0, kind.ends == Kind::eight ? 255 : 127);
            }
        }
        choose(rgba, kind, line);
        if (line.error < best.error) best = line;
    }
}

Line fit(const uint8_t* rgba, const Kind& kind) {
    const int from = kind.first, to = kind.last;
    float mean[4] = {}, spread[4][4] = {}, axis[4] = {}, ends[2][4] = {};
    for (int p = 0; p < 16; ++p)
        for (int c = from; c < to; ++c) mean[c] += static_cast<float>(rgba[4 * p + c]) / 16;
    for (int p = 0; p < 16; ++p)
        for (int a = from; a < to; ++a)
            for (int b = from; b < to; ++b) spread[a][b] += (static_cast<float>(rgba[4 * p + a]) - mean[a]) * (static_cast<float>(rgba[4 * p + b]) - mean[b]);
    // A direção em que as cores mais variam. Começa pelo canal que mais varia: um começo igual para todos poderia ser perpendicular a ela.
    int widest = from;
    for (int c = from; c < to; ++c)
        if (spread[c][c] > spread[widest][widest]) widest = c;
    std::copy(spread[widest], spread[widest] + 4, axis);
    for (int turn = 0; turn < 8; ++turn) {
        float next[4] = {}, most = 0;
        for (int a = from; a < to; ++a)
            for (int b = from; b < to; ++b) next[a] += spread[a][b] * axis[b];
        for (const float v : next) most = std::max(most, std::fabs(v));
        if (most == 0) break;
        for (int c = from; c < to; ++c) axis[c] = next[c] / most;
    }
    float length = 0, least = 0, most = 0;
    for (const float v : axis) length += v * v;
    for (int p = 0; p < 16 && length > 0; ++p) {
        float along = 0;
        for (int c = from; c < to; ++c) along += (static_cast<float>(rgba[4 * p + c]) - mean[c]) * axis[c] / length;
        least = std::min(least, along), most = std::max(most, along);
    }
    for (int c = from; c < to; ++c) ends[0][c] = mean[c] + least * axis[c], ends[1][c] = mean[c] + most * axis[c];

    Line best;
    tryEnds(rgba, kind, ends, best);
    // Com cada ponto já num dos passos, as pontas que dão o menor erro (mínimos quadrados); e outra vez, enquanto melhora.
    for (int turn = 0; turn < 3 && best.error; ++turn) {
        float aa = 0, ab = 0, bb = 0, a[4] = {}, b[4] = {};
        for (int p = 0; p < 16; ++p) {
            const float right = static_cast<float>(kind.weights[best.which[p]]) / 64, left = 1 - right;
            aa += left * left, ab += left * right, bb += right * right;
            for (int c = from; c < to; ++c) a[c] += left * static_cast<float>(rgba[4 * p + c]), b[c] += right * static_cast<float>(rgba[4 * p + c]);
        }
        const float all = aa * bb - ab * ab;
        if (all < 1e-4f) break;
        for (int c = from; c < to; ++c) ends[0][c] = (a[c] * bb - b[c] * ab) / all, ends[1][c] = (b[c] * aa - a[c] * ab) / all;
        const int before = best.error;
        tryEnds(rgba, kind, ends, best);
        if (best.error == before) break;
    }
    if (best.which[0] >= kind.steps / 2) {  // o bit mais alto do primeiro ponto não é gravado: tem de ser 0
        std::swap(best.ends[0], best.ends[1]), std::swap(best.low[0], best.low[1]);
        for (uint8_t& i : best.which) i = static_cast<uint8_t>(kind.steps - 1 - i);
    }
    return best;
}

}  // namespace

void packBlock(const uint8_t rgba[64], uint8_t out[16]) {
    std::memset(out, 0, 16);
    int at = 0;
    const auto put = [&](int value, int bits) {
        for (int i = 0; i < bits; ++i, ++at) out[at / 8] |= static_cast<uint8_t>((value >> i & 1) << at % 8);
    };
    const auto points = [&](const Line& line, int bits) {
        for (int p = 0; p < 16; ++p) put(line.which[p], p ? bits : bits - 1);
    };
    const Line all = fit(rgba, kAll);
    bool even = true;  // o mesmo alfa no bloco todo
    for (int p = 1; p < 16; ++p) even &= rgba[4 * p + 3] == rgba[3];
    if (all.error > 16 && !even) {
        const Line color = fit(rgba, kColor), alpha = fit(rgba, kAlpha);
        if (color.error + alpha.error < all.error) {
            put(1 << 5, 6), put(0, 2);
            for (int c = 0; c < 3; ++c) put(color.ends[0][c], 7), put(color.ends[1][c], 7);
            put(alpha.ends[0][3], 8), put(alpha.ends[1][3], 8);
            points(color, 2), points(alpha, 2);
            return;
        }
    }
    put(1 << 6, 7);
    for (int c = 0; c < 4; ++c) put(all.ends[0][c], 7), put(all.ends[1][c], 7);
    put(all.low[0], 1), put(all.low[1], 1);
    points(all, 4);
}

}  // namespace jlh::textures
