#include "cxx_runtime.hpp"

#include <cstdio>
#include <cstdlib>

extern "C" {

// Só o typeid e o dynamic_cast do g++ usam a vtable do nó, e nada do que foi portado os usa: fica nula.
void FUN_00345c30(TypeInfo* type, const char* name) {
    if (type) *type = {name, nullptr};
}

void FUN_00345c10(DerivedTypeInfo* type, const char* name, const TypeInfo* base) {
    if (type) *type = {{name, nullptr}, base};
}

int FUN_00376be0(void (*function)()) { return std::atexit(function); }

void func_00344B28() {
    std::fputs("chamada de método virtual puro\n", stderr);
    std::abort();
}

}
