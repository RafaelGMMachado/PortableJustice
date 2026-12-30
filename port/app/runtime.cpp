// Apoio que o jogo traz pronto do compilador e do interpretador de scripts (AMX).
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>

#include "console.hpp"

using namespace jlh::app;

namespace {

struct Amx {  // os campos usados aqui
    uint8_t *base, *data;
    int32_t unused[4], heap, unusedToo, stack, top;
};
static_assert(offsetof(Amx, heap) == 0x18 && offsetof(Amx, stack) == 0x20 && offsetof(Amx, top) == 0x24);

struct VirtualEntry {
    int16_t offset, unused;
    uint32_t function;
};
struct BaseType;
struct TypeInfo {
    const char* name;
    const VirtualEntry* table;
    const BaseType* bases;  // só nas classes com mais de uma base
    uint32_t baseCount;
};
struct BaseType {
    const TypeInfo* type;
    uint32_t offset : 29, isVirtual : 1, access : 2;  // access 1: herança pública
};

void* convert(const TypeInfo* type, const TypeInfo* target, int32_t isPublic, void* object, const TypeInfo* sub, void* subObject) {
    const VirtualEntry& method = type->table[2];
    return call<void*>(method.function, reinterpret_cast<const char*>(type) + method.offset, target, isPublic, object, sub, subObject);
}

struct File {  // o FILE da newlib
    char* next;
    int32_t unused, room;
    uint16_t flags;
};

int32_t print(File* file, const char* format, va_list values) {
    const HostFloat host;
    va_list again;
    va_copy(again, values);
    std::string text(static_cast<size_t>(std::vsnprintf(nullptr, 0, format, again)), 0);
    va_end(again);
    std::vsnprintf(text.data(), text.size() + 1, format, values);
    const int32_t size = static_cast<int32_t>(text.size());
    if (file->flags & 0x200) {  // escreve num texto
        const int32_t fits = std::clamp(size, 0, std::max(file->room, 0));
        std::memcpy(file->next, text.data(), static_cast<size_t>(fits));
        file->next += fits, file->room -= fits;
    } else {
        std::fwrite(text.data(), 1, text.size(), stdout);
    }
    return size;
}

struct HeapBlock {
    uint8_t unused[8];
    int32_t size;
    HeapBlock* next;
    uint32_t unusedToo;
    const char* name;
};
bool contains(const char* text, const char* part) {  // sem diferenciar maiúsculas; como no jogo, não volta atrás
    const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; };
    const char* wanted = part;
    for (; *text && *wanted; ++text) {
        wanted = lower(*text) == lower(*wanted) ? wanted + 1 : part;
        if (!*wanted && wanted != part) return true;
    }
    return false;
}

}  // namespace

extern "C" {

int32_t lib_vfprintf_r(void*, File* file, const char* format, va_list values) { return print(file, format, values); }  // _vfprintf_r
int32_t lib_vfiprintf_r(void*, File* file, const char* format, va_list values) { return print(file, format, values); }  // _vfiprintf_r
int32_t lib_vsnprintf(char* to, uint32_t size, const char* format, va_list values) {                                  // vsnprintf
    const HostFloat host;
    return std::vsnprintf(to, size, format, values);
}
char* lib_itoa(int32_t value, char* to, uint32_t base) {  // itoa
    uint32_t left = value < 0 && base == 10 ? 0u - static_cast<uint32_t>(value) : static_cast<uint32_t>(value);
    char* end = to;
    do *end++ = "0123456789abcdefghijklmnopqrstuvwxyz"[left % base];
    while (left /= base);
    if (value < 0) *end++ = '-';
    *end = 0;
    std::reverse(to, end);
    return to;
}
int32_t lib_sscanf(const char* text, const char* format, ...) {  // sscanf
    const HostFloat host;
    va_list values;
    va_start(values, format);
    const int32_t read = std::vsscanf(text, format, values);
    va_end(values);
    return read;
}

// amx_BrowseRelocate: troca cada instrução do script pelo endereço de quem a executa, e cada desvio pelo endereço de destino.
int32_t amx_BrowseRelocate(uint8_t* amx) {
    const auto field = [&](int offset) -> int32_t& { return *reinterpret_cast<int32_t*>(amx + offset); };
    int32_t& flags = field(0x28);
    uint8_t* const base = *reinterpret_cast<uint8_t**>(amx);
    const int32_t start = *reinterpret_cast<int32_t*>(base + 0xC), size = *reinterpret_cast<int32_t*>(base + 0x10) - start;
    uint8_t* const code = base + start;
    field(0x34) = 0;
    flags = 0x4000;
    if (!call<int32_t>(static_cast<uint32_t>(field(0xC)), amx)) fail("script with the debugger on");
    field(0x88) = 0;
    const int32_t* handlers = nullptr;
    call(0x00323C80, amx, &handlers, 0, 0);
    field(0x88) = handlers[0x21C / 4];
    const int32_t origin = static_cast<int32_t>(reinterpret_cast<uint32_t>(code));
    for (int32_t at = 0; at < size;) {
        int32_t* const cell = reinterpret_cast<int32_t*>(code + at);
        const int32_t instruction = cell[0];
        if (instruction < 1 || instruction > 136) {
            flags &= ~0x4000;
            return 6;  // AMX_ERR_INVINSTR
        }
        cell[0] = handlers[instruction];
        at += 4;
        switch (instruction) {
            case 9: case 23: case 25: case 27: case 33: case 34: case 35: case 36: case 37: case 42: case 43: case 46: case 47: case 48: case 50:
            case 65: case 66: case 67: case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 82: case 83:
            case 84: case 85: case 86: case 89: case 90: case 93: case 94: case 95: case 96: case 97: case 98: case 99: case 100: case 101:
            case 102: case 103: case 104: case 107: case 108: case 111: case 112: case 113: case 116: case 122: case 128: case 131: case 132:
            case 134:
                break;  // sem operando
            case 49: case 51: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 129:
                cell[1] += origin, at += 4;  // desvio
                break;
            case 124:  // arquivo de origem
                field(0x30) = cell[2], *reinterpret_cast<int32_t**>(amx + 0x40) = cell + 3;
                at += 4 + cell[1];
                break;
            case 125:  // linha
                field(0x2C) = cell[1], field(0x30) = cell[2];
                at += 8;
                break;
            case 126:  // símbolo
                field(0x38) = cell[2], field(0x3C) = cell[3], *reinterpret_cast<int32_t**>(amx + 0x40) = cell + 4;
                at += 4 + cell[1];
                break;
            case 127:
                field(0x38) = cell[1], field(0x3C) = cell[2];
                at += 8;
                break;
            case 136:
                field(0x3C) = cell[1];
                at += 4;
                break;
            case 130:  // tabela de desvios: o de fora e um por valor
                for (int32_t i = 0; i <= cell[1]; ++i) cell[2 + 2 * i] += origin;
                at += 4 + (cell[1] * 8 | 4);
                break;
            default: at += 4;
        }
    }
    flags = (flags & ~0x4000) | 0x8000;
    return 0;
}

// Do cabeçalho do script: o tamanho dos nomes e as funções do jogo que ele usa.
int32_t amx_NameLength(uint8_t* const* amx, int32_t* length) {
    const uint8_t* const header = *amx;
    const int16_t entry = *reinterpret_cast<const int16_t*>(header + 0xA);
    *length = entry == 8 ? *reinterpret_cast<const uint16_t*>(header + *reinterpret_cast<const int32_t*>(header + 0x34)) : entry - 4;
    return 0;
}
int32_t amx_NumNatives(uint8_t* const* amx, int32_t* count) {
    const uint8_t* const header = *amx;
    *count = (*reinterpret_cast<const int32_t*>(header + 0x28) - *reinterpret_cast<const int32_t*>(header + 0x24)) / *reinterpret_cast<const int16_t*>(header + 0xA);
    return 0;
}
int32_t amx_GetNative(uint8_t* const* amx, int32_t index, char* name) {
    int32_t count;
    amx_NumNatives(amx, &count);
    if (index >= count) return 20;  // AMX_ERR_INDEX
    const uint8_t* const header = *amx;
    const int16_t size = *reinterpret_cast<const int16_t*>(header + 0xA);
    const uint8_t* const entry = header + *reinterpret_cast<const int32_t*>(header + 0x24) + index * size;
    std::strcpy(name, reinterpret_cast<const char*>(size == 8 ? header + *reinterpret_cast<const int32_t*>(entry + 4) : entry + 4));
    return 0;
}

// Uso da memória do jogo: blocos com `part` no nome, todos os ocupados e, com os livres, o total.
void heap_stats(HeapBlock* const* heap, const char* part, int32_t* use) {
    std::fill(use, use + 6, 0);
    for (const HeapBlock* b = heap[0]; b; b = b->next) ++use[4], use[5] += b->size;
    for (const HeapBlock* b = heap[1]; b; b = b->next) {
        if (b->name && part && contains(b->name, part)) ++use[0], use[1] += b->size;
        ++use[2], use[3] += b->size, ++use[4], use[5] += b->size;
    }
}

// amx_GetAddr: endereço do script -> ponteiro; 5 (AMX_ERR_MEMACCESS) fora dos dados.
int32_t amx_GetAddr(const Amx* amx, int32_t address, uint8_t** to) {
    uint8_t* const data = amx->data ? amx->data : amx->base + *reinterpret_cast<const int32_t*>(amx->base + 0x10);
    const bool free = address >= amx->heap && address < amx->stack;
    const bool bad = free || address < 0 || address >= amx->top;
    *to = bad ? nullptr : data + address;
    return bad ? 5 : 0;
}

// amx_GetString: copia um texto do script, com quatro letras por célula ou uma.
int32_t amx_GetString(void* to, const int32_t* from, int32_t wide) {
    char* const text = static_cast<char*>(to);
    int32_t* const cells = static_cast<int32_t*>(to);
    int32_t length = 0;
    if (*from > 0xFFFFFF) {
        int32_t cell = 0, place = 3;
        do {
            if (place == 3) cell = *from++;
            const char letter = static_cast<char>(cell >> (8 * place));
            if (wide) cells[length] = letter;
            else text[length] = letter;
            ++length;
            place = (place + 3) & 3;
        } while (text[length - 1]);
    } else {
        for (; *from; ++from, ++length)
            if (wide) cells[length] = *from;
            else text[length] = static_cast<char>(*from);
    }
    text[length] = 0;
    return 0;
}

// __dynamic_cast da libgcc antiga: os três tipos vêm de funções, e quem converte é um método do type_info de origem.
void* lib_dynamic_cast(const TypeInfo* (*from)(), const TypeInfo* (*target)(), int32_t isPublic, void* object, const TypeInfo* (*sub)(), void* subObject) {
    return convert(from(), target(), isPublic, object, sub(), subObject);
}

int32_t lib_type_info_equal(const TypeInfo* a, const TypeInfo* b);

// __class_type_info::dcast: procura o tipo pedido em cada base; se duas servem, vale a que contém o objeto de partida.
void* __class_type_info_v2(const TypeInfo* self, const TypeInfo* target, int32_t isPublic, void* object, const TypeInfo* sub, void* subObject) {
    if (lib_type_info_equal(self, target)) return object;
    void* found = nullptr;
    for (uint32_t i = 0; i < self->baseCount; ++i) {
        const BaseType& base = self->bases[i];
        if (isPublic && base.access != 1) continue;
        void* place = static_cast<uint8_t*>(object) + base.offset;
        if (base.isVirtual) place = *static_cast<void**>(place);
        void* const other = convert(base.type, target, isPublic, place, sub, subObject);
        if (!other || other == found) continue;
        if (!found) {
            found = other;
            continue;
        }
        if (!sub) return nullptr;
        void* const first = convert(target, sub, 1, found, nullptr, nullptr);
        void* const second = convert(target, sub, 1, other, nullptr, nullptr);
        if (first == second) return nullptr;
        if (first == subObject) continue;
        if (second != subObject) return nullptr;
        found = other;
    }
    return found;
}

// __user_type_info::dcast e __si_type_info::dcast: classe sem base e classe com uma só.
void* lib_user_type_dcast(const TypeInfo* self, const TypeInfo* target, int32_t, void* object) { return lib_type_info_equal(self, target) ? object : nullptr; }

void* lib_si_type_dcast(const TypeInfo* self, const TypeInfo* target, int32_t isPublic, void* object, const TypeInfo* sub, void* subObject) {
    if (lib_type_info_equal(self, target)) return object;
    return convert(reinterpret_cast<const TypeInfo*>(self->bases), target, isPublic, object, sub, subObject);  // aqui o campo é a própria base
}

// Construtor de __class_type_info: nome, bases e quantas são.
void __class_type_info_construct(uint32_t* self, uint32_t name, uint32_t bases, uint32_t count) {
    if (self) self[0] = name, self[1] = 0x003EF460, self[2] = bases, self[3] = count;
}

// Um método que devolve o campo 0x90, no fim do código do jogo; a decomp não tem o nome dele.
int32_t FUN_0039ffc8(const int32_t* self) { return self[0x90 / 4]; }

int32_t lib_strncasecmp(const char* a, const char* b, uint32_t count) { return _strnicmp(a, b, count); }  // strncasecmp

// O relógio do console, no formato dele (dois dígitos por byte): 1 segundo, 2 minuto, 3 hora, 5 dia, 6 mês, 7 ano.
int32_t sceCdReadClock(uint8_t* clock) {
    const std::time_t now = std::time(nullptr);
    const std::tm& t = *std::localtime(&now);
    const auto digits = [](int value) { return static_cast<uint8_t>(value / 10 * 16 + value % 10); };
    clock[0] = clock[4] = 0;
    clock[1] = digits(t.tm_sec), clock[2] = digits(t.tm_min), clock[3] = digits(t.tm_hour);
    clock[5] = digits(t.tm_mday), clock[6] = digits(t.tm_mon + 1), clock[7] = digits(t.tm_year % 100);
    return 1;
}

double lib_fmod(double x, double y) { return std::fmod(x, y); }

// rand da newlib: o estado fica na estrutura de reentrância do jogo.
int32_t lib_rand() {
    uint32_t& state = *reinterpret_cast<uint32_t*>(*reinterpret_cast<uint32_t*>(0x003B073C) + 0x58);
    state = state * 0x41C64E6D + 0x3039;
    return static_cast<int32_t>(state & 0x7FFFFFFF);
}

int64_t lib_fixsfdi(float value) { return static_cast<int64_t>(value); }  // __fixsfdi

// Memória livre do processador de entrada e saída, só para as mensagens do jogo.
int32_t FUN_00352f10() { return 0x100000; }
int32_t FUN_00352f80() { return 0x100000; }

void lib_kputs(const char* text) { std::fputs(text, stderr); }  // kputs

}  // extern "C"
