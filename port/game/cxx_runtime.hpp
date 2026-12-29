// O que o C de decomp/src espera do runtime do g++ 2.9x e da libc do console.
#include "../../decomp/include/function_names.h"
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

void __user_type_info_construct(TypeInfo* type, const char* name);                                // classe sem base
void __si_type_info_construct(DerivedTypeInfo* type, const char* name, const TypeInfo* base);  // classe com uma base
int lib_atexit(void (*function)());                                               // atexit
[[noreturn]] void func_00344B28();                                                  // método virtual puro

}
static_assert(sizeof(VtableEntry) == 8 && sizeof(TypeInfo) == 8 && sizeof(DerivedTypeInfo) == 12);
