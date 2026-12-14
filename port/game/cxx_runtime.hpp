// O que o C de decomp/src espera do runtime do g++ 2.9x e da libc do console.
#pragma once
#include <cstdint>

extern "C" {

// Entrada de vtable do g++ 2.9x: ajuste do this, índice (sem uso) e função.
struct VtableEntry {
    int16_t delta, index;
    void* function;
};

// Nó de RTTI do g++ 2.9x. `name` nulo = ainda não montado.
struct TypeInfo {
    const char* name;
    const void* vtable;
};
struct DerivedTypeInfo {
    TypeInfo type;
    const TypeInfo* base;
};

void FUN_00345c30(TypeInfo* type, const char* name);                                // classe sem base
void FUN_00345c10(DerivedTypeInfo* type, const char* name, const TypeInfo* base);  // classe com uma base
int FUN_00376be0(void (*function)());                                               // atexit
[[noreturn]] void func_00344B28();                                                  // método virtual puro

}
static_assert(sizeof(VtableEntry) == 8 && sizeof(TypeInfo) == 8 && sizeof(DerivedTypeInfo) == 12);
