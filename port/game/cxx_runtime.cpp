#include "../../decomp/include/function_names.h"
#include "cxx_runtime.hpp"

#include <cstdio>
#include <cstdlib>

extern "C" {

// Só o typeid e o dynamic_cast do g++ usam a vtable do nó, e nada do que foi portado os usa: fica nula.
void __user_type_info_construct(TypeInfo* type, const char* name) {
    if (type) *type = {name, nullptr};
}

void __si_type_info_construct(DerivedTypeInfo* type, const char* name, const TypeInfo* base) {
    if (type) *type = {{name, nullptr}, base};
}

int lib_atexit(void (*function)()) { return std::atexit(function); }

// new. O do jogo só zera o que vem do heap geral; aqui, tudo. Provisório: o free do port ainda é o do jogo, que não
// conhece este bloco, e até agora ninguém solta o que é criado aqui.
void* heap_alloc(uint32_t size, const char*, int32_t) { return size ? std::calloc(1, size) : nullptr; }

void func_00344B28() {
    std::fputs("chamada de método virtual puro\n", stderr);
    std::abort();
}

}
