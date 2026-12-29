// A triangulação das formas dos filmes Flash (FUN_00344540): a biblioteca de domínio público de Atul Narkhede e Dinesh Manocha,
// "Fast Polygon Triangulation based on Seidel's Algorithm" (Graphics Gems V). O jogo a traz pronta (0x00340258 a 0x003446C0).
// Aqui ela é escrita de novo, e não trocada por outra, porque a ordem dos triângulos e dos cantos deles faz parte do resultado.
//
// 1. Os lados do polígono entram um a um, numa ordem sorteada, e dividem o plano em trapézios.
// 2. Os trapézios de dentro do polígono o dividem em polígonos monótonos.
// 3. Cada um deles é cortado em triângulos.
// Os pontos, os lados, os trapézios e os nós começam em 1; 0 e -1 são "nenhum".
#include "../../decomp/include/function_names.h"
#include "triangulate.hpp"

#include <cfenv>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "case_io.hpp"

namespace jlh::game {
namespace {

constexpr int kSegments = 256, kTraps = 1024, kNodes = 2048;  // os limites do original
constexpr double kNear = 1.0e-7, kFar = 1 << 30;

struct Point {
    double x, y;
};
struct Segment {
    Point v0, v1;
    bool inserted;
    int root0, root1;  // por onde procurar cada ponta
    int next, prev;
};
struct Trap {
    int left, right;  // os lados que o limitam
    Point high, low;
    int up[2], down[2];  // os vizinhos
    int sink;
    int saved, saved_side;  // o terceiro vizinho de cima, enquanto um lado é inserido
    bool valid;
};
enum class NodeKind { None, X, Y, Sink };
struct Node {
    NodeKind kind;
    int segment;
    Point point;
    int trap, parent, left, right;
};
struct Link {  // um canto de um polígono monótono
    int vertex, next, prev;
    bool marked;
};
struct Vertex {
    Point point;
    int next[4], place[4], used;
};
enum Side { kLeft = 1, kRight = 2 };
enum From { kFromUp = 1, kFromDown = 2 };

Segment g_segments[kSegments];
Trap g_traps[kTraps];
Node g_nodes[kNodes];
Link g_links[kTraps];
Vertex g_vertices[kSegments];
int g_polygons[kSegments], g_order[kSegments];
bool g_visited[kTraps];
int g_node_count, g_trap_count, g_link_count, g_polygon_count, g_chosen;
int32_t (*g_triangles)[3];
int g_triangle_count;

[[noreturn]] void stop(const char* why) {
    std::fprintf(stderr, "triangulação: %s\n", why);
    std::abort();
}

// --- comparações -------------------------------------------------------------------------------------------------

bool near(double a, double b) { return std::fabs(a - b) <= kNear; }
bool same(const Point& a, const Point& b) { return near(a.y, b.y) && near(a.x, b.x); }
bool above(const Point& a, const Point& b) {
    if (a.y > b.y + kNear) return true;
    if (a.y < b.y - kNear) return false;
    return a.x > b.x;
}
bool above_or_same(const Point& a, const Point& b) {
    if (a.y > b.y + kNear) return true;
    if (a.y < b.y - kNear) return false;
    return a.x >= b.x;
}
bool below(const Point& a, const Point& b) {
    if (a.y < b.y - kNear) return true;
    if (a.y > b.y + kNear) return false;
    return a.x < b.x;
}
Point highest(const Point& a, const Point& b) {
    if (a.y > b.y + kNear) return a;
    if (near(a.y, b.y) && a.x > b.x + kNear) return a;
    return b;
}
Point lowest(const Point& a, const Point& b) {
    if (a.y < b.y - kNear) return a;
    if (near(a.y, b.y) && a.x < b.x) return a;
    return b;
}
double cross(const Point& a, const Point& b, const Point& c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); }

bool is_left_of(int segment, const Point& p) {
    const Segment& s = g_segments[segment];
    if (near(s.v1.y, p.y)) return p.x < s.v1.x;
    if (near(s.v0.y, p.y)) return p.x < s.v0.x;
    return (above(s.v1, s.v0) ? cross(s.v0, s.v1, p) : cross(s.v1, s.v0, p)) > 0;
}

// --- a ordem dos lados -------------------------------------------------------------------------------------------

// A semente é sempre a mesma, e a ordem só depende do número de lados.
void shuffle_segments(int count) {
    int waiting[kSegments];
    g_chosen = 1;
    lib_srand(8);
    for (int i = 0; i <= count; ++i) waiting[i] = i;
    int* first = waiting;
    for (int i = 1; i <= count; ++i, ++first) {
        const int picked = lib_rand() % (count + 1 - i) + 1;
        g_order[i] = first[picked];
        if (picked != 1) first[picked] = first[1];
    }
}
int choose_segment() { return g_order[g_chosen++]; }

int log_star(int count) {
    int steps = 0;
    for (double v = count; v >= 1; ++steps) v = std::log(v) / 0.69314718055994530942;
    return steps - 1;
}
int inserted_by(int count, int phase) {
    double v = count;
    for (int i = 0; i < phase; ++i) v = std::log(v) / 0.69314718055994530942;
    return static_cast<int>(std::ceil(count / v));
}

// --- trapézios ---------------------------------------------------------------------------------------------------

int new_node(NodeKind kind, int parent) {
    if (g_node_count >= kNodes) stop("nós demais");
    g_nodes[g_node_count].kind = kind;
    g_nodes[g_node_count].parent = parent;
    return g_node_count++;
}
int new_trap() {
    if (g_trap_count >= kTraps) stop("trapézios demais");
    Trap& t = g_traps[g_trap_count];
    t.left = t.right = -1;
    t.valid = true;
    return g_trap_count++;
}
int new_sink(int parent, int trap) {
    const int node = new_node(NodeKind::Sink, parent);
    g_nodes[node].trap = trap;
    g_traps[trap].sink = node;
    return node;
}

// O primeiro lado: um trapézio de cada lado dele, um acima e um abaixo.
int first_segment(int segment) {
    Segment& s = g_segments[segment];
    std::memset(g_traps, 0, sizeof g_traps);
    std::memset(g_nodes, 0, sizeof g_nodes);
    g_node_count = g_trap_count = 1;
    const int left = new_trap(), right = new_trap(), bottom = new_trap(), top = new_trap();
    const int root = new_node(NodeKind::Y, 0);
    g_nodes[root].point = highest(s.v0, s.v1);
    g_nodes[root].right = new_sink(root, top);
    const int low = g_nodes[root].left = new_node(NodeKind::Y, root);
    g_nodes[low].point = lowest(s.v0, s.v1);
    g_nodes[low].left = new_sink(low, bottom);
    const int side = g_nodes[low].right = new_node(NodeKind::X, low);
    g_nodes[side].segment = segment;
    g_nodes[side].left = new_sink(side, left);
    g_nodes[side].right = new_sink(side, right);

    for (const int t : {left, right}) {
        g_traps[t].high = g_nodes[root].point;
        g_traps[t].low = g_nodes[low].point;
        g_traps[t].up[0] = top;
        g_traps[t].down[0] = bottom;
    }
    g_traps[top].low = g_nodes[root].point;
    g_traps[top].high = {kFar, kFar};
    g_traps[bottom].high = g_nodes[low].point;
    g_traps[bottom].low = {-kFar, -kFar};
    g_traps[left].right = g_traps[right].left = segment;
    g_traps[top].down[0] = g_traps[bottom].up[0] = left;
    g_traps[top].down[1] = g_traps[bottom].up[1] = right;
    s.inserted = true;
    return root;
}

// O trapézio em que está o ponto `v`, começo de um lado que vai para `other`.
int locate(const Point& v, const Point& other, int at) {
    while (true) {
        const Node& node = g_nodes[at];
        bool right;
        switch (node.kind) {
            case NodeKind::Sink: return node.trap;
            case NodeKind::Y: right = above(v, node.point) || (same(v, node.point) && above(other, node.point)); break;
            case NodeKind::X: {
                const Segment& s = g_segments[node.segment];
                if (!same(v, s.v0) && !same(v, s.v1)) right = !is_left_of(node.segment, v);
                else if (near(v.y, other.y)) right = !(other.x < v.x);
                else right = !is_left_of(node.segment, other);
                break;
            }
            default: stop("nó sem tipo");
        }
        at = right ? node.right : node.left;
    }
}

// Junta os trapézios seguidos, de um lado do lado novo, que têm os mesmos limites.
void merge_traps(int segment, int first, int last, Side side) {
    const auto touches = [&](int t) { return t > 0 && (side == kLeft ? g_traps[t].right : g_traps[t].left) == segment; };
    int at = first;
    while (at > 0 && above_or_same(g_traps[at].low, g_traps[last].low)) {
        Trap& t = g_traps[at];
        int below_it = t.down[0];
        bool found = touches(below_it);
        if (!found) below_it = t.down[1], found = touches(below_it);
        Trap& n = g_traps[below_it];
        if (!found || t.left != n.left || t.right != n.right) {
            at = below_it;
            continue;
        }
        Node& parent = g_nodes[g_nodes[n.sink].parent];
        (parent.left == n.sink ? parent.left : parent.right) = t.sink;
        for (int k = 0; k < 2; ++k) {
            t.down[k] = n.down[k];
            if (t.down[k] <= 0) continue;
            for (int& up : g_traps[t.down[k]].up)
                if (up == below_it) {
                    up = at;
                    break;
                }
        }
        t.low = n.low;
        n.valid = false;
    }
}

// Divide em dois o trapézio em que está a ponta `v` e devolve o de cima.
int split_at(const Point& v, const Point& other, int root, int segment) {
    const int upper = locate(v, other, root), lower = new_trap();
    Trap &u = g_traps[upper], &l = g_traps[lower];
    l = u;
    u.low = l.high = v;
    u.down[0] = lower;
    u.down[1] = 0;
    l.up[0] = upper;
    l.up[1] = 0;
    for (const int down : l.down)
        if (down > 0)
            for (int& up : g_traps[down].up)
                if (up == upper) up = lower;
    const int node = u.sink;
    g_nodes[node].kind = NodeKind::Y;
    g_nodes[node].point = v;
    g_nodes[node].segment = segment;
    g_nodes[node].right = new_sink(node, upper);
    g_nodes[node].left = new_sink(node, lower);
    return upper;
}

// Reparte os vizinhos de cima entre o trapézio `at` e o novo, à direita dele.
void split_upper(int at, int made, const Point& end) {
    Trap &t = g_traps[at], &n = g_traps[made];
    if (t.up[0] > 0 && t.up[1] > 0) {
        if (t.saved <= 0) {
            n.up[0] = t.up[1];
            t.up[1] = n.up[1] = -1;
            g_traps[n.up[0]].down[0] = made;
            return;
        }
        if (t.saved_side == kLeft) {
            n.up[0] = t.up[1];
            t.up[1] = -1;
            n.up[1] = t.saved;
            g_traps[t.up[0]].down[0] = at;
            g_traps[n.up[0]].down[0] = made;
            g_traps[n.up[1]].down[0] = made;
        } else {
            n.up[1] = -1;
            n.up[0] = t.up[1];
            t.up[1] = t.up[0];
            t.up[0] = t.saved;
            g_traps[t.up[0]].down[0] = at;
            g_traps[t.up[1]].down[0] = at;
            g_traps[n.up[0]].down[0] = made;
        }
        t.saved = n.saved = 0;
        return;
    }
    Trap& up = g_traps[t.up[0]];
    if (up.down[0] <= 0 || up.down[1] <= 0) {  // começo do lado
        up.down[0] = at;
        up.down[1] = made;
    } else if (g_traps[up.down[0]].right > 0 && !is_left_of(g_traps[up.down[0]].right, end)) {  // um bico para cima
        t.up[0] = t.up[1] = n.up[1] = -1;
        g_traps[n.up[0]].down[1] = made;
    } else {
        n.up[0] = n.up[1] = t.up[1] = -1;
        g_traps[t.up[0]].down[0] = at;
    }
}

void add_segment(int segment) {
    Segment s = g_segments[segment];
    const bool swapped = above(s.v1, s.v0);
    if (swapped) std::swap(s.v0, s.v1), std::swap(s.root0, s.root1);
    const Segment& own = g_segments[segment];
    const int upper_segment = swapped ? own.next : own.prev, lower_segment = swapped ? own.prev : own.next;

    int first, last;
    if (!g_segments[upper_segment].inserted) first = g_traps[split_at(s.v0, s.v1, s.root0, segment)].down[0];
    else first = locate(s.v0, s.v1, s.root0);
    const bool closes = g_segments[lower_segment].inserted;  // a ponta de baixo já estava lá
    if (!closes) last = split_at(s.v1, s.v0, s.root1, segment);
    else last = locate(s.v1, s.v0, s.root1);

    int first_right = 0, last_right = 0;
    int at = first;
    while (at > 0 && above_or_same(g_traps[at].low, g_traps[last].low)) {
        const int here = at, node = g_traps[at].sink, made = new_trap();
        Trap &t = g_traps[at], &n = g_traps[made];
        if (at == first) first_right = made;
        const bool at_end = same(t.low, g_traps[last].low);
        if (at_end) last_right = made;
        n = t;
        g_nodes[node].kind = NodeKind::X;
        g_nodes[node].segment = segment;
        g_nodes[node].left = new_sink(node, at);
        g_nodes[node].right = new_sink(node, made);

        if (t.down[0] <= 0 && t.down[1] <= 0) {
            std::fprintf(stderr, "triangulação: trapézio sem vizinho de baixo\n");
            break;
        }
        if (t.down[0] <= 0 || t.down[1] <= 0) {
            const int only = t.down[0] > 0 ? 0 : 1, down = t.down[only];
            Trap& d = g_traps[down];
            split_upper(at, made, s.v1);
            if (at_end && closes) {
                if (lower_segment > 0 && is_left_of(lower_segment, s.v0)) {
                    d.up[0] = at;
                    n.down[0] = n.down[1] = -1;
                } else {
                    d.up[1] = made;
                    t.down[0] = t.down[1] = -1;
                }
            } else {
                if (d.up[0] > 0 && d.up[1] > 0) {
                    const bool left = d.up[0] == at;
                    d.saved = left ? d.up[1] : d.up[0];
                    d.saved_side = left ? kLeft : kRight;
                }
                d.up[0] = at;
                d.up[1] = made;
            }
            at = t.down[only];
        } else {
            bool goes_first;
            if (near(t.low.y, s.v0.y)) {
                goes_first = t.low.x > s.v0.x;
            } else {
                Point p;
                p.y = t.low.y;
                p.x = s.v0.x + (p.y - s.v0.y) / (s.v1.y - s.v0.y) * (s.v1.x - s.v0.x);
                goes_first = below(p, t.low);
            }
            split_upper(at, made, s.v1);
            Trap &a = g_traps[t.down[0]], &b = g_traps[t.down[1]];
            a.up[0] = at;
            if (at_end && closes) {
                a.up[1] = -1;
                b.up[0] = made;
                b.up[1] = -1;
                n.down[0] = t.down[1];
                t.down[1] = n.down[1] = -1;
                at = t.down[1];
            } else if (goes_first) {
                a.up[1] = made;
                b.up[0] = made;
                b.up[1] = -1;
                t.down[1] = -1;
                at = t.down[0];
            } else {
                a.up[1] = -1;
                b.up[0] = at;
                b.up[1] = made;
                n.down[0] = t.down[1];
                n.down[1] = -1;
                at = t.down[1];
            }
        }
        g_traps[here].right = g_traps[made].left = segment;
    }
    merge_traps(segment, first, last, kLeft);
    merge_traps(segment, first_right, last_right, kRight);
    g_segments[segment].inserted = true;
}

void build_traps(int count) {
    const int root = first_segment(choose_segment());
    for (int i = 1; i <= count; ++i) g_segments[i].root0 = g_segments[i].root1 = root;
    const int phases = log_star(count);
    for (int phase = 1; phase <= phases; ++phase) {
        for (int i = inserted_by(count, phase - 1) + 1; i <= inserted_by(count, phase); ++i) add_segment(choose_segment());
        for (int i = 1; i <= count; ++i) {
            Segment& s = g_segments[i];
            if (s.inserted) continue;
            s.root0 = g_traps[locate(s.v0, s.v1, s.root0)].sink;
            s.root1 = g_traps[locate(s.v1, s.v0, s.root1)].sink;
        }
    }
    for (int i = inserted_by(count, phases) + 1; i <= count; ++i) add_segment(choose_segment());
}

// --- polígonos monótonos -----------------------------------------------------------------------------------------

bool starts_inside(const Trap& t) {
    if (!t.valid || t.left <= 0 || t.right <= 0) return false;
    if ((t.up[0] > 0 || t.up[1] > 0) && (t.down[0] > 0 || t.down[1] > 0)) return false;
    return above(g_segments[t.right].v1, g_segments[t.right].v0);
}

// Cresce com o ângulo entre os dois lados que saem de `from`.
double angle_order(const Point& from, const Point& next, const Point& to) {
    const Point a{next.x - from.x, next.y - from.y}, b{to.x - from.x, to.y - from.y};
    const double cosine = (a.x * b.x + a.y * b.y) / std::sqrt(a.x * a.x + a.y * a.y) / std::sqrt(b.x * b.x + b.y * b.y);
    return a.x * b.y - b.x * a.y >= 0 ? cosine : -1.0 * cosine - 2;
}
int position(const Vertex& from, const Vertex& to) {
    double best = -4;
    int found = 0;
    for (int i = 0; i < 4; ++i) {
        if (from.next[i] <= 0) continue;
        const double angle = angle_order(from.point, g_vertices[from.next[i]].point, to.point);
        if (angle > best) best = angle, found = i;
    }
    return found;
}

// Corta o polígono `current` pela diagonal de `v0` a `v1` e devolve o novo.
int cut(int current, int v0, int v1) {
    const int made = ++g_polygon_count;
    Vertex &a = g_vertices[v0], &b = g_vertices[v1];
    const int ia = position(a, b), ib = position(b, a), p = a.place[ia], q = b.place[ib];
    const int i = ++g_link_count, j = ++g_link_count;
    if (j >= kTraps || made >= kSegments) stop("diagonais demais");
    g_links[i].vertex = v0;
    g_links[j].vertex = v1;
    g_links[i].next = g_links[p].next;
    g_links[g_links[p].next].prev = i;
    g_links[i].prev = j;
    g_links[j].next = i;
    g_links[j].prev = g_links[q].prev;
    g_links[g_links[q].prev].next = j;
    g_links[p].next = q;
    g_links[q].prev = p;
    if (a.used > 3 || b.used > 3) stop("diagonais demais num canto");
    a.next[ia] = v1;
    a.place[a.used] = i;
    a.next[a.used++] = g_links[g_links[i].next].vertex;
    b.place[b.used] = j;
    b.next[b.used++] = v0;
    g_polygons[current] = p;
    g_polygons[made] = i;
    return made;
}

void visit(int current, int trap, int from, From way) {
    if (trap <= 0 || g_visited[trap]) return;
    g_visited[trap] = true;
    const Trap& t = g_traps[trap];
    const auto up = [&](int polygon, int k) { visit(polygon, t.up[k], trap, kFromDown); };
    const auto down = [&](int polygon, int k) { visit(polygon, t.down[k], trap, kFromUp); };
    const auto lower = [&] { return g_traps[t.down[1]].left; };   // o canto entre os dois vizinhos de baixo
    const auto upper = [&] { return g_traps[t.up[0]].right; };    // e entre os dois de cima
    const bool two_up = t.up[0] > 0 && t.up[1] > 0, two_down = t.down[0] > 0 && t.down[1] > 0;
    const bool any_up = t.up[0] > 0 || t.up[1] > 0, any_down = t.down[0] > 0 || t.down[1] > 0;

    if (!any_up) {
        if (!two_down) {
            up(current, 0), up(current, 1), down(current, 0), down(current, 1);
        } else if (from == t.down[1]) {
            const int made = cut(current, t.left, lower());
            down(current, 1), down(made, 0);
        } else {
            const int made = cut(current, lower(), t.left);
            down(current, 0), down(made, 1);
        }
    } else if (!any_down) {
        if (!two_up) {
            up(current, 0), up(current, 1), down(current, 0), down(current, 1);
        } else if (from == t.up[1]) {
            const int made = cut(current, upper(), t.right);
            up(current, 1), up(made, 0);
        } else {
            const int made = cut(current, t.right, upper());
            up(current, 0), up(made, 1);
        }
    } else if (two_up && two_down) {
        if ((way == kFromDown && t.down[1] == from) || (way == kFromUp && t.up[1] == from)) {
            const int made = cut(current, upper(), lower());
            up(current, 1), down(current, 1), up(made, 0), down(made, 0);
        } else {
            const int made = cut(current, lower(), upper());
            up(current, 0), down(current, 0), up(made, 1), down(made, 1);
        }
    } else if (two_up) {
        if (same(t.low, g_segments[t.left].v1)) {
            const int other = g_segments[t.left].next;
            if (way == kFromUp && t.up[0] == from) {
                const int made = cut(current, other, upper());
                up(current, 0), down(made, 0), up(made, 1), down(made, 1);
            } else {
                const int made = cut(current, upper(), other);
                up(current, 1), down(current, 0), down(current, 1), up(made, 0);
            }
        } else if (way == kFromUp && t.up[1] == from) {
            const int made = cut(current, upper(), t.right);
            up(current, 1), down(made, 1), down(made, 0), up(made, 0);
        } else {
            const int made = cut(current, t.right, upper());
            up(current, 0), down(current, 0), down(current, 1), up(made, 1);
        }
    } else if (two_down) {
        if (same(t.high, g_segments[t.left].v0)) {
            if (!(way == kFromDown && t.down[0] == from)) {
                const int made = cut(current, t.left, lower());
                up(current, 1), down(current, 1), up(current, 0), down(made, 0);
            } else {
                const int made = cut(current, lower(), t.left);
                down(current, 0), up(made, 0), up(made, 1), down(made, 1);
            }
        } else {
            const int other = g_segments[t.right].next;
            if (way == kFromDown && t.down[1] == from) {
                const int made = cut(current, other, lower());
                down(current, 1), up(made, 1), up(made, 0), down(made, 0);
            } else {
                const int made = cut(current, lower(), other);
                up(current, 0), down(current, 0), up(current, 1), down(made, 1);
            }
        }
    } else {
        int v0, v1;
        if (same(t.high, g_segments[t.left].v0) && same(t.low, g_segments[t.right].v0)) {
            v0 = t.right, v1 = t.left;
        } else if (same(t.high, g_segments[t.right].v1) && same(t.low, g_segments[t.left].v1)) {
            v0 = g_segments[t.right].next, v1 = g_segments[t.left].next;
        } else {
            up(current, 0), down(current, 0), up(current, 1), down(current, 1);
            return;
        }
        if (way == kFromUp) {
            const int made = cut(current, v1, v0);
            up(current, 0), up(current, 1), down(made, 1), down(made, 0);
        } else {
            const int made = cut(current, v0, v1);
            down(current, 1), down(current, 0), up(made, 0), up(made, 1);
        }
    }
}

int split_monotone(int count) {
    std::memset(g_vertices, 0, sizeof g_vertices);
    std::memset(g_visited, 0, sizeof g_visited);
    std::memset(g_links, 0, sizeof g_links);
    std::memset(g_polygons, 0, sizeof g_polygons);
    int start = 0;
    while (start < kTraps && !starts_inside(g_traps[start])) ++start;
    if (start == kTraps) stop("nenhum trapézio dentro do polígono");
    for (int i = 1; i <= count; ++i) {
        const Segment& s = g_segments[i];
        g_links[i] = {i, s.next, s.prev, false};
        g_vertices[i].point = s.v0;
        g_vertices[i].next[0] = s.next;
        g_vertices[i].place[0] = i;
        g_vertices[i].used = 1;
    }
    g_link_count = count;
    g_polygon_count = 0;
    g_polygons[0] = 1;
    const Trap& t = g_traps[start];
    if (t.up[0] > 0) visit(0, start, t.up[0], kFromUp);
    else if (t.down[0] > 0) visit(0, start, t.down[0], kFromDown);
    return ++g_polygon_count;
}

// --- triângulos --------------------------------------------------------------------------------------------------

void add_triangle(int a, int b, int c) {
    int32_t* triangle = g_triangles[g_triangle_count++];
    triangle[0] = a, triangle[1] = b, triangle[2] = c;
}

void cut_monotone(int count, int top, Side side) {
    int waiting[kSegments], last = 1;
    int at = g_links[top].next, end;
    if (side == kRight) {
        waiting[0] = g_links[top].vertex;
        end = g_links[g_links[top].prev].vertex;
        if (end == 0) end = count;
    } else {
        waiting[0] = g_links[at].vertex;
        at = g_links[at].next;
        end = g_links[top].vertex;
    }
    waiting[1] = g_links[at].vertex;
    at = g_links[at].next;
    int v = g_links[at].vertex;
    while (v != end || last > 1) {
        if (last > 0 && cross(g_vertices[v].point, g_vertices[waiting[last - 1]].point, g_vertices[waiting[last]].point) > 0) {
            add_triangle(waiting[last - 1], waiting[last], v);
            --last;
        } else {
            if (last + 1 >= kSegments) stop("cantos demais");
            waiting[++last] = v;
            at = g_links[at].next;
            v = g_links[at].vertex;
        }
    }
    add_triangle(waiting[last - 1], waiting[last], v);
}

void cut_all(int count, int polygons) {
    g_triangle_count = 0;
    for (int i = 0; i < polygons; ++i) {
        const int start = g_polygons[i], first = g_links[start].vertex;
        Point high = g_vertices[first].point, low = high;
        int corners = 1, top = start, at = g_links[start].next, v;
        bool done = false;
        g_links[start].marked = true;
        while ((v = g_links[at].vertex) != first) {
            if (g_links[at].marked) {
                done = true;
                break;
            }
            g_links[at].marked = true;
            if (above(g_vertices[v].point, high)) high = g_vertices[v].point, top = at;
            if (below(g_vertices[v].point, low)) low = g_vertices[v].point;
            at = g_links[at].next;
            ++corners;
        }
        if (done) continue;
        if (corners == 3) add_triangle(g_links[at].vertex, g_links[g_links[at].next].vertex, g_links[g_links[at].prev].vertex);
        else cut_monotone(count, top, same(g_vertices[g_links[g_links[top].next].vertex].point, low) ? kLeft : kRight);
    }
}

}  // namespace

// Polígonos sorteados pelo teste: a contagem de cantos de cada contorno e os pontos.
int run_triangles() {
    static double points[kSegments][2];
    static int32_t triangles[kTraps][3];
    for (int32_t cases = next(1, 1 << 20); g_ok && cases > 0; --cases) {
        int32_t counts[16]{}, total = 0;
        const int32_t contours = next(1, 16);
        for (int32_t i = 0; i < contours; ++i) total += counts[i] = next(3, kSegments);
        if (total >= kSegments) g_ok = false;
        for (int32_t i = 1; g_ok && i <= total; ++i)
            for (double& value : points[i]) value = __builtin_bit_cast(double, next_wide());
        if (!g_ok) break;
        polygon_triangulate(contours, counts, points, triangles);
        std::printf("%d", g_triangle_count);
        for (int i = 0; i < g_triangle_count; ++i) std::printf(" %d,%d,%d", triangles[i][0], triangles[i][1], triangles[i][2]);
        std::printf("\n");
    }
    return g_ok ? 0 : 2;
}

}  // namespace jlh::game

extern "C" {

// srand e rand da newlib. A triangulação recomeça a sequência do jogo inteiro a cada forma, como no console.
uint32_t g_random = 1;
void lib_srand(uint32_t seed) { g_random = seed; }
int32_t lib_rand() { return static_cast<int32_t>((g_random = g_random * 0x41C64E6D + 12345) & 0x7FFFFFFF); }

int32_t polygon_triangulate(int32_t contours, const int32_t* counts, double (*points)[2], int32_t (*triangles)[3]) {
    using namespace jlh::game;
    // As contas em double do console são por software e arredondam para o mais próximo; o port corta.
    const int mode = std::fegetround();
    std::fesetround(FE_TONEAREST);
    std::memset(g_segments, 0, sizeof g_segments);
    int at = 1;
    for (int32_t contour = 0; contour < contours; ++contour) {
        const int first = at, last = at + counts[contour] - 1;
        if (last >= kSegments) stop("cantos demais");
        for (; at <= last; ++at) {
            Segment& s = g_segments[at];
            s.v0 = {points[at][0], points[at][1]};
            s.next = at == last ? first : at + 1;
            s.prev = at == first ? last : at - 1;
        }
        for (int i = first; i <= last; ++i) g_segments[i].v1 = g_segments[g_segments[i].next].v0;
    }
    const int count = at - 1;
    g_triangles = triangles;
    shuffle_segments(count);
    build_traps(count);
    cut_all(count, split_monotone(count));
    std::fesetround(mode);
    return 0;
}

}
