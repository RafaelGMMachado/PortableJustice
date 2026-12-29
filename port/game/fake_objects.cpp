#include "../../decomp/include/function_names.h"
#include "fake_objects.hpp"

extern "C" {  // de decomp/src: os métodos de posição e de altura do herói
char* GameObject_v1(char* object);
float GameObject_v7(char* object);
}

namespace jlh::game {

std::vector<Object> g_objects;

namespace {

int32_t g_draw_cost;  // quanto cada desenho ocupa do buffer

int id(const Object* object) { return object ? static_cast<int>(object - g_objects.data()) + 1 : 0; }

void event(char kind, const Object* object) {
    g_log += ' ';
    g_log += kind + std::to_string(id(object));
}

void unlink(Object& object) {
    for (ObjectNode* node : object.nodes) {
        if (node->previous) *node->previous = node->next;
        if (node->next) node->next->previous = node->previous;
        node->next = nullptr;
        node->previous = nullptr;
    }
}

void object_destroy(Object* object, int32_t) {
    event('x', object);
    unlink(*object);
}
void object_update(Object* object) {
    event('u', object);
    if (object->target) unlink(g_objects[object->target - 1]);
}
void object_draw(Object* object) {
    event('d', object);
    g_log += ':' + std::to_string(D_003F7D24);
    D_003FAA68 += 8 * g_draw_cost;
}
float object_reach(Object* object) { return object->reach; }
void* object_model(Object* object) { return &object->model_vtable; }
Object* from_model(void* model) {
    return reinterpret_cast<Object*>(static_cast<uint8_t*>(model) - offsetof(Object, model_vtable));
}
uint32_t model_key(void* model) { return from_model(model)->key; }
uint32_t model_colour(void* model) { return from_model(model)->colour; }

struct Vtables {
    VtableEntry object[40] = {}, model[11] = {};
    Vtables() {
        object[1].function = reinterpret_cast<void*>(GameObject_v1);
        object[5].function = reinterpret_cast<void*>(object_reach);
        object[7].function = reinterpret_cast<void*>(GameObject_v7);
        object[21].function = reinterpret_cast<void*>(object_destroy);
        object[23].function = reinterpret_cast<void*>(object_update);
        object[24].function = reinterpret_cast<void*>(object_draw);
        object[39].function = reinterpret_cast<void*>(object_model);
        model[2].function = reinterpret_cast<void*>(model_key);
        model[10].function = reinterpret_cast<void*>(model_colour);
    }
} const g_vtables;

FreeHooks g_hooks = {nullptr, nullptr, [](void*) { g_log += " free"; }};
Camera g_camera;
Shake g_shake;

// As listas de um caso, pelo número usado nele.
struct ListTable {
    ObjectNode** heads;
    int count;
} const kLists[] = {{&D_003FAF40, 1}, {D_005CE840, 15}, {D_005CE880, 60}, {&D_005CE970[0][0], kGrid * kGrid},
                    {&D_005DCA70[0][0], kGrid * kGrid}, {&D_003FAF50, 1}, {&D_003FAF58, 1}};

}  // namespace

void start_objects(size_t count) {
    g_objects.assign(count, Object{});
    for (Object& object : g_objects) {
        object.vtable = g_vtables.object;
        object.model_vtable = g_vtables.model;
    }
    D_003FABF8 = &g_camera;
    D_003FAEEC = &g_hooks;
}

void append(ObjectNode** head, Object& object) {  // no fim da lista
    while (*head) head = &(*head)->next;
    ObjectNode* node = new ObjectNode{nullptr, head, nullptr, &object};
    *head = node;
    object.nodes.push_back(node);
}

namespace {

void read_volume(Plane* planes, int8_t (*corners)[3]) {
    for (int i = 0; i < 6; ++i) {
        planes[i].x = next_float();
        planes[i].y = next_float();
        planes[i].z = next_float();
        planes[i].w = next_float();
    }
    for (int i = 0; i < 18; ++i) corners[i / 3][i % 3] = static_cast<int8_t>(next(0, 1));
}

}  // namespace

void read_objects() {
    D_003F736C = next();
    D_003F7D9C = next();
    D_003F7C90 = next();
    D_003F7D52 = static_cast<int8_t>(next());
    D_003F7D88 = next_wide();
    D_003F786C = next();
    D_003F6ECC = next();
    D_003F798C = next();
    D_006BC900 = next_vec3();
    D_006BC8F8[0] = next_float();
    D_003F7D90 = static_cast<int8_t>(next());
    D_003F7318 = next();
    D_003FAA68 = D_003FAA64 + 8 * next();
    g_draw_cost = next();
    const int32_t mode = next();
    read_volume(D_006BEF60, D_006C1DC8);
    read_volume(D_006BF008, D_006C1DE0);
    const int32_t objects = next(0, 20000);
    start_objects(objects);
    g_camera.mode = mode;
    for (Object& object : g_objects) {
        object.position = next_vec3();
        object.flags = next_wide();
        object.radius = static_cast<uint8_t>(next());
        object.height = static_cast<uint8_t>(next());
        object.key = static_cast<uint32_t>(next());
        object.colour = static_cast<uint32_t>(next());
        object.target = next(0, objects);
    }
    for (int32_t lists = next(); g_ok && lists > 0; --lists) {
        const ListTable& table = kLists[next(0, 6)];
        ObjectNode** head = table.heads + next(0, table.count - 1);
        for (int32_t count = next(); g_ok && count > 0; --count) {
            const int32_t object = next(1, objects);
            if (g_ok) append(head, g_objects[object - 1]);
        }
    }
    D_003F85F8 = next(0, kPlayers);
    for (int i = 0; i < D_003F85F8; ++i) {
        const int32_t actor = next(0, objects);
        D_006C2D60[i].actor = actor ? &g_objects[actor - 1] : nullptr;
        D_006C2D60[i].health = next_float();
        D_006C2D60[i].busy = next();
    }
    D_003FABF4 = next(0, 2);
    for (int32_t& player : D_003FABE8) player = next(0, kPlayers - 1);
    for (int8_t& pad : D_003FB1C8) pad = static_cast<int8_t>(next(0, kPads - 1));
    D_003F7DF8 = next();
    for (Pad& rumble : D_005ECA50) {
        rumble.connected = next();
        rumble.rumble_frames = next();
        rumble.rumble_strength = next_float();
        rumble.rumble_step = next_float();
    }
    D_003FAC08 = next_float();
    if (next()) {
        D_003F7EE0 = &g_shake;
        g_shake.camera = next();
        g_shake.seconds = next_float();
        g_shake.base = next_float();
        g_shake.delta = next_float();
        g_shake.strength = next_float();
        g_shake.frame = next();
        g_shake.attack_end = next();
        g_shake.peak_end = next();
    }
}

void print_objects() {
    std::printf("eventos%s\n", g_log.c_str());
    std::printf("estado %d %d %d %d %d", D_003F7D91, D_003FAF64, D_003F7D9C, D_003F7D24, D_003F7DA0);
    for (int i = 0; i < D_003FAF64; ++i)
        std::printf(" %u,%u,%u", bits(D_005CE810[i].x), bits(D_005CE810[i].y), bits(D_005CE810[i].z));
    std::printf("\nfila");
    for (int i = 0; i < D_003FAF70; ++i) {
        const DrawEntry& entry = D_005EAE70[i];
        std::printf(" %d:%u,%d,%d", D_005EAD70[i], entry.key, id(entry.object), entry.layer);
    }
    std::printf("\ntremor %u", bits(D_003FAC08));
    if (D_003F7EE0)
        std::printf(" %u,%u,%d", bits(D_003F7EE0->delta), bits(D_003F7EE0->strength), D_003F7EE0->frame);
    for (const Pad& rumble : D_005ECA50)
        std::printf(" %d,%u,%u", rumble.rumble_frames, bits(rumble.rumble_strength), bits(rumble.rumble_step));
    std::printf("\n");
}

void print_object_lists() {
    for (int table = 0; table < 7; ++table)
        for (int i = 0; i < kLists[table].count; ++i) {
            ObjectNode** link = &kLists[table].heads[i];
            if (!*link) continue;
            std::printf("lista %d,%d", table, i);
            for (; *link; link = &(*link)->next)
                std::printf(" %d%s", id((*link)->object), (*link)->previous == link ? "" : "!");
            std::printf("\n");
        }
}

}  // namespace jlh::game
