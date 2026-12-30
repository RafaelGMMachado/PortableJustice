#include "between.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace jlh::app {
namespace {

using gs::MeshMatrix;
using gs::MeshRun;
using gs::MeshVertex;

// O desenho tem 1280 x 448 pixels. Num passo de 1/60 de segundo nada que se acompanhe com os olhos anda mais que isto.
constexpr float kFarX = 160, kFarY = 80;
// Um desenho solto da cena anda no máximo metade do próprio tamanho mais isto: além disso é outro igual a ele (o brilho do emblema ao lado).
constexpr float kDrift = 16;

uint64_t mix(uint64_t hash, uint64_t value) {
    hash = (hash ^ value) * 0x9E3779B97F4A7C15ull;
    return hash ^ hash >> 29;
}
uint64_t load64(const uint8_t* at) { uint64_t v; std::memcpy(&v, at, 8); return v; }

struct Mesh {
    const MeshRun* run;
    const MeshMatrix* matrices;
    const MeshVertex* vertices;
    size_t matrixCount, count;
};
Mesh meshOf(const GsCommand& command) {
    Mesh m;
    m.run = reinterpret_cast<const MeshRun*>(command.data());
    m.matrices = reinterpret_cast<const MeshMatrix*>(m.run + 1);
    m.matrixCount = static_cast<size_t>(command.value >> 32), m.count = static_cast<size_t>(command.value & 0xFFFFFFFF);
    m.vertices = reinterpret_cast<const MeshVertex*>(m.matrices + m.matrixCount);
    return m;
}

// Duas malhas iguais viradas para lados diferentes (os dois postes da rua) não são a mesma: no meio do caminho ela se achataria e sumiria. `apart`: quanto
// o lugar de uma está do da outra, para quando o vértice que se olha está atrás da câmera. A linha 2 da matriz, a da profundidade, fica de fora.
bool turnedAlike(const GsCommand& before, const GsCommand& now, float& apart) {
    const Mesh a = meshOf(before), b = meshOf(now);
    const size_t which = b.vertices[b.count / 2].matrix;
    const auto &p = a.matrices[which].column, &q = b.matrices[which].column;
    float turn = 0, size = 0;
    apart = 0;
    for (const int row : {0, 1, 3}) {
        for (int axis = 0; axis < 3; ++axis) turn += std::fabs(p[axis][row] - q[axis][row]), size += std::fabs(q[axis][row]);
        apart += std::fabs(p[3][row] - q[3][row]);
    }
    return turn <= 0.6f * size;
}

uint64_t meshKey(const GsCommand& command, const Mesh& m) { return mix(mix(1, command.value), static_cast<uint64_t>(m.run->prim) << 32 | m.run->reflection); }

// A chave sem os lugares dos vértices, que num pano (as capas) mudam a cada passo.
uint64_t shapeOf(const GsCommand& command) {
    const Mesh m = meshOf(command);
    uint64_t shape = meshKey(command, m);
    for (const size_t i : {size_t{0}, m.count / 3, m.count / 2, m.count - 1})
        shape = mix(mix(shape, static_cast<uint64_t>(m.vertices[i].u) << 16 | m.vertices[i].v), static_cast<uint64_t>(m.vertices[i].matrix) << 32 | m.vertices[i].run);
    return shape;
}

struct Tag {
    uint32_t loops, registers, format;
    uint64_t names;
    explicit Tag(const uint8_t* at) {
        const uint64_t low = load64(at);
        loops = low & 0x7FFF, registers = low >> 60 ? static_cast<uint32_t>(low >> 60) : 16, format = low >> 58 & 3, names = load64(at + 8);
    }
    uint32_t quads() const { return format == 0 ? loops * registers : format == 1 ? (loops * registers + 1) / 2 : loops; }
};

constexpr bool isPlace(uint64_t reg) { return reg == 4 || reg == 5 || reg == 0xC || reg == 0xD; }

bool blendAxis(uint32_t a, uint32_t b, float share, float far, uint32_t& out) {
    const float step = static_cast<float>(static_cast<int32_t>(b) - static_cast<int32_t>(a));
    if (std::fabs(step) > far * 16) return false;
    out = static_cast<uint32_t>(std::lround(static_cast<float>(a) + step * share));
    return true;
}
// O mapa, as barras e os textos têm cada um a sua profundidade, e é por ela que a tela larga os conhece (`Gs::overScene`): o meio do caminho entre
// duas camadas não é camada nenhuma, e a peça seria esticada como se fosse do cenário. Elas ficam com a do quadro novo.
bool isLayer(uint32_t z) { return z == 0 || z == 10 || z == 0xFFFFFFFF; }
// E andam de dois em dois pixels do GS, a partir do lugar do quadro novo: em passos menores (o meio de uma rolagem de 10 pixels é 5) as letras saem
// serrilhadas.
uint32_t wholeSteps(uint32_t made, uint32_t now) { return static_cast<uint32_t>(static_cast<int32_t>(now) - 32 * static_cast<int32_t>(std::lround((static_cast<int32_t>(now) - static_cast<int32_t>(made)) / 32.0))); }
uint32_t blendDepth(uint32_t a, uint32_t b, float share) {
    if (isLayer(a) || isLayer(b)) return b;
    return static_cast<uint32_t>(std::llround(a + (static_cast<double>(b) - a) * share));
}

// Quanto os vértices de um pacote da cena andam: os círculos de uma sombra e o brilho de um emblema giram ou trocam de ordem de um passo ao outro, e
// o meio do caminho entre duas formas não é forma nenhuma (o desenho encolhe num borrão). Vale para qualquer profundidade: a sombra é montada na de fundo.
struct Walk {
    int left = 0x10000, right = -1, top = 0x10000, bottom = -1, dx0 = 0x10000, dx1 = -0x10000, dy0 = 0x10000, dy1 = -0x10000;
    void take(uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by) {
        const int x = static_cast<int>(bx), y = static_cast<int>(by), dx = x - static_cast<int>(ax), dy = y - static_cast<int>(ay);
        left = std::min(left, x), right = std::max(right, x), top = std::min(top, y), bottom = std::max(bottom, y);
        dx0 = std::min(dx0, dx), dx1 = std::max(dx1, dx), dy0 = std::min(dy0, dy), dy1 = std::max(dy1, dy);
    }
    // Mudou de forma: uns vértices andam diferente dos outros em mais de 4 pixels e de um quarto do tamanho.
    bool bent() const {
        const int spread = std::max(dx1 - dx0, dy1 - dy0), size = std::max(right - left, bottom - top);
        return spread > 4 * 16 && spread > (size + 16) / 4;
    }
};

// A caixa dos vértices de um pacote na tela, em pixels do GS: o meio e o tamanho. False se ele não tem vértice.
bool boxOf(const uint8_t* data, size_t size, float& x, float& y, float& width, float& height, bool& flat) {
    uint32_t left = 0xFFFF, right = 0, top = 0xFFFF, bottom = 0;
    flat = true;  // todos os vértices numa camada do HUD
    const auto take = [&](uint32_t a, uint32_t b, uint32_t z, uint64_t reg) { left = std::min(left, a), right = std::max(right, a), top = std::min(top, b), bottom = std::max(bottom, b), flat &= isLayer(reg & 1 ? z : z & 0xFFFFFF); };
    for (size_t at = 0; at + 16 <= size;) {
        const Tag tag(data + at);
        at += 16;
        const size_t end = std::min(size, at + size_t{16} * tag.quads());
        if (tag.format == 0) {
            for (uint32_t i = 0; at < end; at += 16, i = i + 1 == tag.registers ? 0 : i + 1) {
                uint64_t reg = tag.names >> 4 * i & 15;
                const bool named = reg == 0xE;
                if (named) reg = data[at + 8];
                if (!isPlace(reg)) continue;
                const uint64_t low = load64(data + at);
                const uint32_t depth = static_cast<uint32_t>(named ? low >> 32 : load64(data + at + 8));
                take(low & 0xFFFF, (named ? low >> 16 : low >> 32) & 0xFFFF, named || (reg & 1) ? depth : depth >> 4, reg);
            }
        } else if (tag.format == 1) {
            for (uint32_t n = 0; at < end && n < tag.loops * tag.registers; at += 8, ++n)
                if (const uint64_t reg = tag.names >> 4 * (n % tag.registers) & 15; isPlace(reg)) take(load64(data + at) & 0xFFFF, load64(data + at) >> 16 & 0xFFFF, static_cast<uint32_t>(load64(data + at) >> 32), reg);
        }
        at = end;
    }
    if (left > right) return false;
    x = (left + right) / 32.0f, y = (top + bottom) / 32.0f, width = (right - left) / 16.0f, height = (bottom - top) / 16.0f;
    return true;
}

constexpr float kSmall = 24;  // pixels do GS: a altura de uma letra

// A textura que um pacote mostra (TEX0): os ícones de uma lista só se distinguem por ela. O recorte (UV e ST) fica de fora, porque o dos efeitos anda.
uint64_t pictureOf(const uint8_t* data, size_t size, uint64_t key) {
    const auto shows = [](uint64_t reg) { return reg == 6 || reg == 7; };
    for (size_t at = 0; at + 16 <= size;) {
        const Tag tag(data + at);
        at += 16;
        const size_t end = std::min(size, at + size_t{16} * tag.quads());
        if (tag.format == 0) {
            for (uint32_t i = 0; at < end; at += 16, i = i + 1 == tag.registers ? 0 : i + 1) {
                uint64_t reg = tag.names >> 4 * i & 15;
                if (reg == 0xE) reg = data[at + 8];
                if (shows(reg)) key = mix(key, load64(data + at));
            }
        } else if (tag.format == 1) {
            for (uint32_t n = 0; at < end && n < tag.loops * tag.registers; at += 8, ++n)
                if (shows(tag.names >> 4 * (n % tag.registers) & 15)) key = mix(key, load64(data + at));
        }
        at = end;
    }
    return key;
}

// De um passo ao outro o que é a mesma coisa quase não muda de tamanho.
bool sameSize(float a, float b) { return std::fabs(a - b) <= 0.25f * std::max(a, b) + 2; }

}  // namespace

bool blendPacket(const uint8_t* before, const uint8_t* now, size_t size, float share, bool still, uint8_t* out, bool* moved) {
    const auto note = [&](const void* a, const void* b, size_t bytes) { if (moved && !*moved) *moved = std::memcmp(a, b, bytes) != 0; };
    if (out) std::memcpy(out, now, size);
    Walk walk;
    for (size_t at = 0; at + 16 <= size;) {
        if (std::memcmp(before + at, now + at, 16)) return false;
        const Tag tag(now + at);
        at += 16;
        const size_t end = std::min(size, at + size_t{16} * tag.quads());
        if (tag.format == 0) {
            for (uint32_t i = 0; at < end; at += 16, i = i + 1 == tag.registers ? 0 : i + 1) {
                const uint8_t *const a = before + at, *const b = now + at;
                uint64_t reg = tag.names >> 4 * i & 15;
                const bool named = reg == 0xE;  // A+D: o registrador vem com o valor
                if (named) reg = b[8];
                if (named && a[8] != b[8]) return false;
                if (still && reg == 3 && std::memcmp(a, b, 8)) return false;
                if (!isPlace(reg)) continue;
                note(a, b, named ? 8 : 12);
                uint32_t p[4], q[4], x, y;
                std::memcpy(p, a, 16), std::memcpy(q, b, 16);
                if (named) {  // X, Y e Z num valor de 64 bits
                    if (!blendAxis(p[0] & 0xFFFF, q[0] & 0xFFFF, share, kFarX, x) || !blendAxis(p[0] >> 16, q[0] >> 16, share, kFarY, y)) return false;
                    const uint32_t mask = reg & 1 ? 0xFFFFFFFF : 0xFFFFFF;  // com névoa, 24 bits
                    walk.take(p[0] & 0xFFFF, p[0] >> 16, q[0] & 0xFFFF, q[0] >> 16);
                    if (isLayer(q[1] & mask)) x = wholeSteps(x, q[0] & 0xFFFF), y = wholeSteps(y, q[0] >> 16);
                    q[0] = x | y << 16;
                    q[1] = blendDepth(p[1] & mask, q[1] & mask, share) | (q[1] & ~mask);
                } else {
                    if ((p[3] ^ q[3]) & 0x8000) return false;  // o vértice não termina um triângulo
                    if (!blendAxis(p[0] & 0xFFFF, q[0] & 0xFFFF, share, kFarX, x) || !blendAxis(p[1] & 0xFFFF, q[1] & 0xFFFF, share, kFarY, y)) return false;
                    const uint32_t mask = reg & 1 ? 0xFFFFFFFF : 0x0FFFFFF0;
                    const int shift = reg & 1 ? 0 : 4;
                    walk.take(p[0] & 0xFFFF, p[1] & 0xFFFF, q[0] & 0xFFFF, q[1] & 0xFFFF);
                    if (isLayer((q[2] & mask) >> shift)) x = wholeSteps(x, q[0] & 0xFFFF), y = wholeSteps(y, q[1] & 0xFFFF);
                    q[0] = x, q[1] = y;
                    q[2] = (blendDepth((p[2] & mask) >> shift, (q[2] & mask) >> shift, share) << shift) | (q[2] & ~mask);
                }
                if (out) std::memcpy(out + at, q, 16);
            }
        } else if (tag.format == 1) {
            for (uint32_t n = 0; at < end; at += 8) {
                if (n == tag.loops * tag.registers) { at = end; break; }
                const uint64_t reg = tag.names >> 4 * (n++ % tag.registers) & 15, a = load64(before + at), b = load64(now + at);
                if (still && reg == 3 && a != b) return false;
                if (!isPlace(reg)) continue;
                note(&a, &b, 8);
                uint32_t x, y;
                if (!blendAxis(a & 0xFFFF, b & 0xFFFF, share, kFarX, x) || !blendAxis(a >> 16 & 0xFFFF, b >> 16 & 0xFFFF, share, kFarY, y)) return false;
                const uint32_t mask = reg & 1 ? 0xFFFFFFFF : 0xFFFFFF, high = static_cast<uint32_t>(b >> 32);
                walk.take(a & 0xFFFF, a >> 16 & 0xFFFF, b & 0xFFFF, b >> 16 & 0xFFFF);
                if (isLayer(high & mask)) x = wholeSteps(x, b & 0xFFFF), y = wholeSteps(y, b >> 16 & 0xFFFF);
                const uint64_t made = x | y << 16 | static_cast<uint64_t>(blendDepth(static_cast<uint32_t>(a >> 32) & mask, high & mask, share) | (high & ~mask)) << 32;
                if (out) std::memcpy(out + at, &made, 8);
            }
        } else {
            at = end;  // uma imagem
        }
    }
    return !walk.bent();
}

// `left`: quadwords do último pacote do VIF que ainda vêm. False se a peça não pode ter par.
bool Between::describe(const GsCommand& command, uint32_t& left, Piece& out) {
    out.command = &command, out.x = out.y = out.width = out.height = 0, out.placed = out.flat = false;
    if (command.kind == GsCommand::kMesh) {
        const Mesh m = meshOf(command);
        if (!m.count || !m.matrixCount) return false;
        out.key = meshKey(command, m);
        for (const size_t i : {size_t{0}, m.count / 3, m.count / 2, m.count - 1}) {
            const auto* const v = reinterpret_cast<const uint8_t*>(&m.vertices[i]);
            out.key = mix(mix(out.key, load64(v)), load64(v + 8));
        }
        const MeshVertex& v = m.vertices[m.count / 2];
        if (v.matrix >= m.matrixCount) return false;
        const auto& c = m.matrices[v.matrix].column;
        const auto row = [&](int i) { return (c[0][i] * static_cast<float>(v.place[0]) + c[1][i] * static_cast<float>(v.place[1]) + c[2][i] * static_cast<float>(v.place[2])) / 16 + c[3][i]; };
        const float w = row(3);
        if (w > 1e-3f) out.placed = true, out.x = row(0) / w, out.y = row(1) / w;
        return true;
    }
    const uint32_t quads = command.size / 16;
    const bool inside = command.value == 1 && left;
    uint32_t at = inside ? std::min(left, quads) : 0;
    uint32_t rest = inside ? left - at : 0;
    while (at < quads) {
        const uint32_t part = Tag(command.data() + 16 * at).quads();
        ++at;
        rest = part > quads - at ? part - (quads - at) : 0;
        at += std::min(part, quads - at);
    }
    if (command.value == 1) left = rest;
    if (inside || rest) return false;
    out.key = mix(mix(mix(2, command.value), command.size), load64(command.data()) ^ load64(command.data() + 8) << 1);
    // Muitos pacotes são iguais na forma (os círculos de uma sombra): só o lugar e o tamanho dizem qual é qual.
    out.placed = boxOf(command.data(), command.size, out.x, out.y, out.width, out.height, out.flat);
    out.layer = out.placed && out.flat;
    out.flat &= out.placed && command.value == 1;  // uma imagem dos menus ou do painel
    if (out.flat) out.key = pictureOf(command.data(), command.size, out.key);
    return true;
}

// As peças antigas que ainda não têm par, por chave (ou, só as malhas, pela forma) e, dentro de cada uma, na ordem do quadro.
void Between::link(bool byShape) {
    size_t size = 256;
    while (size < 2 * old_.size()) size *= 2;
    first_.assign(size, -1);
    for (int i = static_cast<int>(old_.size()) - 1; i >= 0; --i) {
        Piece& piece = old_[i];
        if (piece.used) continue;
        if (byShape) {
            if (piece.command->kind != GsCommand::kMesh) continue;
            piece.key = shapeOf(*piece.command);
        }
        int& first = first_[piece.key & (size - 1)];
        piece.next = first, first = i;
    }
}

// De várias iguais, a mais parecida em lugar e tamanho; sem lugar na tela, a primeira. `sure`: só com lugar. -1: nenhuma.
int Between::nearest(const Piece& piece, bool sure) const {
    int best = -1, tries = 0;
    float least = 0;
    for (int i = first_[piece.key & (first_.size() - 1)]; i >= 0 && tries < 256; i = old_[i].next) {
        if (old_[i].used || old_[i].key != piece.key) continue;
        ++tries;
        const bool placed = piece.placed && old_[i].placed;
        if (sure && !placed) continue;
        // Um pacote de outro tamanho é outra coisa: melhor desenhá-lo no lugar novo que no meio do caminho entre os dois.
        if (placed && piece.command->kind == GsCommand::kTransfer && !(sameSize(piece.width, old_[i].width) && sameSize(piece.height, old_[i].height))) continue;
        // Há muitos brilhos, faíscas e círculos de sombra iguais, que nascem e somem: o par tem de estar perto em relação ao tamanho.
        if (placed && !piece.layer && piece.command->kind == GsCommand::kTransfer && (std::fabs(piece.x - old_[i].x) > piece.width / 2 + kDrift || std::fabs(piece.y - old_[i].y) > piece.height / 2 + kDrift)) continue;
        // Letras iguais se repetem de linha em linha (o "rank" de uma lista): a da linha que acabou de entrar não é a da vizinha.
        if (placed && piece.command->kind == GsCommand::kTransfer && piece.height > 0 && piece.height < kSmall && std::fabs(piece.y - old_[i].y) > 2 * piece.height) continue;
        // O destaque de uma lista pula de linha: quem anda quase a própria altura num passo não passou pelo meio do caminho.
        if (placed && piece.flat && piece.height >= kSmall && std::fabs(piece.y - old_[i].y) > 0.75f * piece.height) continue;
        float away = placed ? std::fabs(piece.x - old_[i].x) + 2 * std::fabs(piece.y - old_[i].y) + 4 * (std::fabs(piece.width - old_[i].width) + std::fabs(piece.height - old_[i].height)) : 0;
        if (float apart; piece.command->kind == GsCommand::kMesh) {
            if (!turnedAlike(*old_[i].command, *piece.command, apart)) continue;
            if (!placed) away = 1e9f + apart;  // qualquer uma com lugar na tela vem antes
        }
        if (best < 0 || away < least) best = i, least = away;
        if (least == 0) break;
    }
    return best;
}

void Between::match(const CommandList& before, const CommandList& now) {
    pairs_.clear(), left_.clear(), resting_ = 0;
    uint32_t left = 0;
    old_.swap(new_), new_.clear();
    if (last_ != &before) {
        old_.clear();
        before.each([&](const GsCommand& command) {
            Piece piece;
            if (drawable(command) && describe(command, left, piece)) old_.push_back(piece);
        });
    }
    last_ = &now;
    link(false);
    left = 0;
    size_t meshes = 0, lost = 0;
    const auto far = [](const Piece& a, const Piece& b) { return a.placed && b.placed && (std::fabs(a.x - b.x) > kFarX || std::fabs(a.y - b.y) > kFarY); };
    now.each([&](const GsCommand& command) {
        if (!drawable(command)) return;
        pairs_.emplace_back();
        Piece piece;
        if (!describe(command, left, piece)) return;
        new_.push_back(piece);
        const bool mesh = command.kind == GsCommand::kMesh;
        const int best = nearest(piece, false);
        if (best < 0) {
            if (mesh) left_.push_back({pairs_.size() - 1, piece});
            return;
        }
        if (mesh && (++meshes, far(piece, old_[best]))) return void(++lost);
        old_[best].used = true;
        bool moved = mesh;
        if (!mesh && !blendPacket(old_[best].command->data(), command.data(), command.size, 0, command.value == 1, nullptr, &moved)) return;
        if (!moved) return void(++resting_);
        pairs_.back().before = old_[best].command;
    });
    if (!left_.empty()) link(true);
    for (auto& [index, piece] : left_) {
        piece.key = shapeOf(*piece.command);
        const int best = nearest(piece, true);
        if (best < 0 || far(piece, old_[best])) continue;
        old_[best].used = true;
        pairs_[index] = {old_[best].command, true};
    }
    stats.pieces += pairs_.size();
    if (meshes >= 20 && lost * 4 > meshes) {  // a câmera foi para outro lugar
        ++stats.cuts;
        std::fill(pairs_.begin(), pairs_.end(), Pair{});
    }
    stats.paired += static_cast<uint64_t>(std::count_if(pairs_.begin(), pairs_.end(), [](const Pair& p) { return p.before != nullptr; })) + resting_;
}

const gs::MeshVertex* Between::vertices(size_t index, const GsCommand& mesh, float share) {
    const Mesh now = meshOf(mesh);
    if (index >= pairs_.size() || !pairs_[index].soft || share >= 1) return now.vertices;
    const Mesh before = meshOf(*pairs_[index].before);
    vertices_.assign(now.vertices, now.vertices + now.count);
    for (size_t i = 0; i < now.count; ++i)
        for (int axis = 0; axis < 3; ++axis) {
            const auto along = [share](int a, int b) { return static_cast<int16_t>(std::lround(static_cast<float>(a) + static_cast<float>(b - a) * share)); };
            vertices_[i].place[axis] = along(before.vertices[i].place[axis], now.vertices[i].place[axis]);
            vertices_[i].normal[axis] = along(before.vertices[i].normal[axis], now.vertices[i].normal[axis]);
        }
    return vertices_.data();
}

const gs::MeshMatrix* Between::matrices(size_t index, const GsCommand& mesh, float share) {
    const Mesh now = meshOf(mesh);
    if (index >= pairs_.size() || !pairs_[index].before || share >= 1) return now.matrices;
    const Mesh before = meshOf(*pairs_[index].before);
    matrices_.resize(now.matrixCount);
    const float *const a = &before.matrices->column[0][0], *const b = &now.matrices->column[0][0];
    float* const to = &matrices_[0].column[0][0];
    for (size_t i = 0; i < 16 * now.matrixCount; ++i) to[i] = a[i] + (b[i] - a[i]) * share;
    return matrices_.data();
}

const uint8_t* Between::packet(size_t index, const GsCommand& transfer, float share) {
    if (index >= pairs_.size() || !pairs_[index].before || share >= 1) return transfer.data();
    bytes_.resize(transfer.size + 16);
    uint8_t* const to = bytes_.data() + (-reinterpret_cast<intptr_t>(bytes_.data()) & 15);
    return blendPacket(pairs_[index].before->data(), transfer.data(), transfer.size, share, transfer.value == 1, to) ? to : transfer.data();
}

}  // namespace jlh::app
