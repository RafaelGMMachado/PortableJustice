// Triangula as formas do Flash. O jogo usa o algoritmo de Seidel; aqui cada buraco é ligado ao contorno e as pontas são cortadas uma a uma. Os triângulos
// podem ser outros, mas cobrem a mesma área e são sempre pontos + 2 * buracos - 2, que é o que o jogo conta.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <vector>

namespace {

using Point = double[2];
using Contour = std::vector<int32_t>;  // números dos pontos

double turn(const Point& a, const Point& b, const Point& c) { return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]); }
bool same(const Point& a, const Point& b) { return a[0] == b[0] && a[1] == b[1]; }

double area(const Contour& contour, const Point* p) {
    double sum = 0;
    for (size_t i = 0, last = contour.size() - 1; i < contour.size(); last = i++)
        sum += p[contour[last]][0] * p[contour[i]][1] - p[contour[i]][0] * p[contour[last]][1];
    return sum;
}

bool crosses(const Point& a, const Point& b, const Contour& contour, const Point* p) {
    for (size_t i = 0, last = contour.size() - 1; i < contour.size(); last = i++) {
        const Point &c = p[contour[last]], &d = p[contour[i]];
        if (same(a, c) || same(a, d) || same(b, c) || same(b, d)) continue;
        if ((turn(a, b, c) > 0) != (turn(a, b, d) > 0) && (turn(c, d, a) > 0) != (turn(c, d, b) > 0)) return true;
    }
    return false;
}

// Liga o buraco ao contorno pelo par de pontos mais próximo que se vê.
void join(Contour& outer, const Contour& hole, const std::vector<Contour>& holes, const Point* p) {
    size_t from = 0, to = 0;
    double best = -1;
    for (const bool strict : {true, false}) {
        for (size_t i = 0; i < outer.size(); ++i)
            for (size_t k = 0; k < hole.size(); ++k) {
                const Point &a = p[outer[i]], &b = p[hole[k]];
                const double x = a[0] - b[0], y = a[1] - b[1], distance = x * x + y * y;
                if (best >= 0 && distance >= best) continue;
                if (strict && (crosses(a, b, outer, p) || std::any_of(holes.begin(), holes.end(), [&](const Contour& h) { return crosses(a, b, h, p); }))) continue;
                best = distance, from = i, to = k;
            }
        if (best >= 0) break;
    }
    Contour bridge(hole.begin() + static_cast<std::ptrdiff_t>(to), hole.end());
    bridge.insert(bridge.end(), hole.begin(), hole.begin() + static_cast<std::ptrdiff_t>(to) + 1);
    bridge.push_back(outer[from]);
    outer.insert(outer.begin() + static_cast<std::ptrdiff_t>(from) + 1, bridge.begin(), bridge.end());
}

bool isEar(const Contour& left, size_t i, const Point* p) {
    const size_t n = left.size();
    const Point &a = p[left[(i + n - 1) % n]], &b = p[left[i]], &c = p[left[(i + 1) % n]];
    if (turn(a, b, c) <= 0) return false;
    return std::none_of(left.begin(), left.end(), [&](int32_t k) {
        const Point& q = p[k];
        return !same(q, a) && !same(q, b) && !same(q, c) && turn(a, b, q) >= 0 && turn(b, c, q) >= 0 && turn(c, a, q) >= 0;
    });
}

}  // namespace

// `counts` tem os pontos de cada contorno, o de fora primeiro; os pontos começam no 1.
extern "C" int32_t polygon_triangulate(int32_t contours, const int32_t* counts, const Point* p, int32_t (*triangles)[3]) {
    std::vector<Contour> all;
    for (int32_t i = 0, next = 1; i < contours; ++i) {
        Contour& contour = all.emplace_back();
        for (int32_t k = 0; k < counts[i]; ++k) contour.push_back(next++);
        if (!contour.empty() && (area(contour, p) < 0) == (i == 0)) std::reverse(contour.begin(), contour.end());
    }
    if (all.empty()) return 0;
    Contour left = all[0];
    all.erase(all.begin());
    while (!all.empty()) {
        const Contour hole = all.back();
        if (!hole.empty()) join(left, hole, all, p);
        all.pop_back();
    }
    while (left.size() >= 3) {
        const size_t n = left.size();
        size_t ear = 0;
        while (ear < n && !isEar(left, ear, p)) ++ear;
        // Sem ponta livre, só sobraram pontos em linha ou repetidos: corta o que tiver menos área.
        if (ear == n) {
            const auto size = [&](size_t i) {
                const double t = turn(p[left[(i + n - 1) % n]], p[left[i]], p[left[(i + 1) % n]]);
                return t < 0 ? -t : t;
            };
            ear = 0;
            for (size_t i = 1; i < n; ++i)
                if (size(i) < size(ear)) ear = i;
        }
        int32_t(&out)[3] = *triangles++;
        out[0] = left[(ear + n - 1) % n], out[1] = left[ear], out[2] = left[(ear + 1) % n];
        left.erase(left.begin() + static_cast<std::ptrdiff_t>(ear));
    }
    return 0;
}
