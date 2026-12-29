#include "gs_mesh.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "vu_ops.hpp"

#pragma clang attribute push(__attribute__((target("sse4.1"))), apply_to = function)
namespace jlh::gs {

using vu::V;

MeshPoint transform(const MeshRun& run, const MeshMatrix& matrix, const MeshVertex& vertex) {
    const auto row = [](const float (&v)[4]) { return _mm_loadu_ps(v); };
    const V one = _mm_set1_ps(1), x = _mm_set1_ps(vertex.place[0] / 16.0f), y = _mm_set1_ps(vertex.place[1] / 16.0f), z = _mm_set1_ps(vertex.place[2] / 16.0f);
    const V clip = vu::madd<15>(vu::madd<15>(vu::madd<15>(vu::mul<15>(row(matrix.column[0]), x), row(matrix.column[1]), y), row(matrix.column[2]), z), row(matrix.column[3]), one);
    const V q = vu::constant(vu::divide(0x3F800000, vu::field<3>(clip)));
    const V middle = vu::asFloat(_mm_setr_epi32(0x49008000, 0x49008000, 0x60000000, 0));  // the picture's center, where a float's last bit is 1/16 of a pixel
    const V flat = vu::mul<7>(clip, q), place = vu::add<7>(flat, middle);
    const auto part = [&](int i) { return _mm_set1_ps(vertex.normal[i] / 32768.0f); };
    const auto turned = [&] { return vu::madd<7>(vu::madd<7>(vu::mul<7>(row(matrix.column[0]), part(0)), row(matrix.column[1]), part(1)), row(matrix.column[2]), part(2)); };

    MeshPoint point{};
    alignas(16) uint32_t words[4];
    _mm_store_si128(reinterpret_cast<__m128i*>(words), vu::asInt(place));
    std::memcpy(point.place, words, sizeof point.place);
    alignas(16) float away[4];
    _mm_store_ps(away, vu::sub<7>(place, middle));
    point.outside = run.guarded && (away[0] > 1000 || away[0] < -1000 || away[1] > 1000 || away[1] < -1000 || away[2] < -1000);

    V color = row(run.ambient);
    const auto lit = [&](V light) {
        const V sum = vu::madd<15>(vu::madd<15>(vu::madd<15>(vu::mul<15>(row(run.lampColor[0]), vu::splat<0>(light)), row(run.lampColor[1]), vu::splat<1>(light)),
                                                row(run.lampColor[2]), vu::splat<2>(light)), row(run.lampColor[3]), vu::splat<3>(light));
        color = vu::add<15>(sum, color);
    };
    if (run.light == kSuns) {
        const V normal = turned();
        lit(vu::maximum(vu::madd<15>(vu::madd<15>(vu::mul<15>(row(run.lampX), vu::splat<0>(normal)), row(run.lampY), vu::splat<1>(normal)), row(run.lampZ), vu::splat<2>(normal)),
                        _mm_setzero_ps()));
        color = vu::minimum(color, vu::constant(0x4B0000FF));
    } else if (run.light == kLamps) {
        const V toX = vu::sub<15>(row(run.lampX), x), toY = vu::sub<15>(row(run.lampY), y), toZ = vu::sub<15>(row(run.lampZ), z);
        const V distance = vu::madd<15>(vu::madd<15>(vu::mul<15>(toX, toX), toY, toY), toZ, toZ), past = vu::sub<15>(distance, row(run.reach));
        V light = vu::maximum(vu::mul<15>(past, row(run.falloff)), _mm_setzero_ps());
        const bool normal = (vu::flags<15>(past) & run.facing) != 0 || run.mayBeNegative;
        if (normal) {
            const auto inverse = [](uint32_t squared) { return static_cast<int>(vu::inverseRoot(0x437F0000, squared)); };  // 255 / distance
            const V scale = vu::asFloat(_mm_setr_epi32(inverse(vu::field<0>(distance)), inverse(vu::field<1>(distance)), inverse(vu::field<2>(distance)), inverse(vu::field<3>(distance))));
            const V facing = vu::madd<15>(vu::madd<15>(vu::mul<15>(vu::mul<15>(toX, scale), part(0)), vu::mul<15>(toY, scale), part(1)), vu::mul<15>(toZ, scale), part(2));
            light = vu::mul<15>(light, vu::minimum(vu::maximum(facing, row(run.leastLight)), one));
        }
        lit(vu::minimum(light, one));
        if (normal && !run.unfloored) color = vu::maximum(color, vu::constant(0x4B000000));
        color = vu::minimum(color, vu::constant(0x4B0000FF));
    }
    _mm_storeu_si128(reinterpret_cast<__m128i*>(point.color), vu::asInt(color));

    point.texel[0] = vertex.u, point.texel[1] = vertex.v;
    if (run.reflection == kSheen) {
        const V at = vu::add<3>(vu::mul<3>(turned(), row(run.reflect[0])), vu::constant(0x49000C00));  // 192 texels, and the last bit is 1/16 of one
        point.texel[0] = vu::field<0>(at) & 0x3FFF, point.texel[1] = vu::field<1>(at) & 0x3FFF;
    } else if (run.reflection == kGlaze) {
        const auto along = [&](int i) { return _mm_set1_ps(vertex.normal[i] / 16.0f); };
        const V a = row(run.reflect[0]), b = row(run.reflect[1]);
        const V facing = vu::madd<3>(vu::madd<3>(vu::madd<3>(_mm_movehl_ps(b, b), a, along(0)), b, along(2)), _mm_movehl_ps(a, a), along(1));
        const V at = vu::toInt<4>(vu::add<3>(facing, vu::mul<3>(flat, vu::constant(0x3D8F5C29))));  // 0.07
        point.texel[0] = vu::field<0>(at) & 0x3FFF, point.texel[1] = vu::field<1>(at) & 0x3FFF;
    }
    return point;
}

std::vector<MeshVertex> keepGuarded(const MeshPiece& piece) {
    const auto& [run, matrices, matrixCount, vertices, count] = piece;
    std::vector<MeshVertex> all;
    if (!run.guarded) return all;
    struct Corner {
        float value[8];  // place, normal, u, v
        float inside[4];  // how far from each side; a negative one is out
        bool dropped;
    };
    constexpr float kSide = 960;  // less than 1000: the new places are rounded to 1/16
    const auto measured = [](Corner& corner, const MeshMatrix& matrix) {
        const auto along = [&](int i) { return matrix.column[0][i] * corner.value[0] + matrix.column[1][i] * corner.value[1] + matrix.column[2][i] * corner.value[2] + matrix.column[3][i]; };
        const float x = along(0), y = along(1), w = along(3), side = w * kSide;
        corner.inside[0] = side - x, corner.inside[1] = side + x, corner.inside[2] = side - y, corner.inside[3] = side + y;
        corner.dropped = std::max(std::fabs(x), std::fabs(y)) > 1000 * w;
    };
    std::vector<Corner> corners(count);
    for (size_t i = 0; i < count; ++i) {
        const MeshVertex& from = vertices[i];
        corners[i] = {{from.place[0] / 16.0f, from.place[1] / 16.0f, from.place[2] / 16.0f, float(from.normal[0]), float(from.normal[1]), float(from.normal[2]), float(from.u), float(from.v)}, {}, false};
        measured(corners[i], matrices[from.matrix]);
    }
    std::vector<Corner> shape, next;
    for (size_t i = 2; i < count; ++i) {
        if (vertices[i].run & kNoTriangle || !(corners[i - 2].dropped || corners[i - 1].dropped || corners[i].dropped)) continue;
        const uint32_t own = vertices[i].matrix;
        const auto other = [&, matrices = matrices](uint32_t one) { return one != own && std::memcmp(&matrices[one], &matrices[own], sizeof *matrices); };
        if (other(vertices[i - 2].matrix) || other(vertices[i - 1].matrix)) continue;
        shape.assign(corners.begin() + static_cast<ptrdiff_t>(i) - 2, corners.begin() + static_cast<ptrdiff_t>(i) + 1);
        for (int side = 0; side < 4 && !shape.empty(); ++side) {
            next.clear();
            for (size_t j = 0; j < shape.size(); ++j) {
                const Corner &a = shape[j], &b = shape[(j + 1) % shape.size()];
                if (a.inside[side] >= 0) next.push_back(a);
                if ((a.inside[side] >= 0) == (b.inside[side] >= 0)) continue;
                const float part = a.inside[side] / (a.inside[side] - b.inside[side]);
                Corner cut;
                for (int k = 0; k < 8; ++k) cut.value[k] = a.value[k] + (b.value[k] - a.value[k]) * part;
                measured(cut, matrices[own]), next.push_back(cut);
            }
            shape.swap(next);
        }
        if (shape.size() > 2 && all.empty()) all.assign(vertices, vertices + count);
        // A convex polygon as a strip: from one side to the other.
        for (size_t j = 0, low = 0, high = shape.size(); shape.size() > 2 && j < shape.size(); ++j) {
            const Corner& corner = shape[j % 2 ? --high : low++];
            const auto whole = [&](int k) { return static_cast<int16_t>(std::lround(k < 3 ? corner.value[k] * 16 : corner.value[k])); };
            all.push_back({{whole(0), whole(1), whole(2)}, static_cast<uint16_t>(whole(6)), {whole(3), whole(4), whole(5)}, static_cast<uint16_t>(whole(7)), j < 2 ? kNoTriangle : 0, own});
        }
    }
    return all;
}

std::vector<uint8_t> meshPacket(const MeshPiece& piece) {
    const auto& [run, matrices, matrixCount, vertices, count] = piece;
    const vu::Rounding rounding;
    std::vector<uint8_t> packet(16 + 48 * count);
    const uint64_t tag[2] = {count | 1u << 15 | 1ull << 46 | static_cast<uint64_t>(run.prim) << 47 | 3ull << 60, 0x413};  // UV, RGBAQ, XYZF2
    std::memcpy(packet.data(), tag, sizeof tag);
    uint32_t outside = 0;  // the last vertices, one bit each
    for (size_t i = 0; i < count; ++i) {
        const MeshPoint point = transform(run, matrices[vertices[i].matrix], vertices[i]);
        outside = (outside << 1 | point.outside) & 7;
        const uint32_t words[12] = {point.texel[0], point.texel[1], 0, 0, point.color[0], point.color[1], point.color[2], point.color[3],
                                    point.place[0], point.place[1], point.place[2], (vertices[i].run & kNoTriangle) || outside ? 0x8000u : 0u};
        std::memcpy(&packet[16 + 48 * i], words, sizeof words);
    }
    return packet;
}

}  // namespace jlh::gs
#pragma clang attribute pop
