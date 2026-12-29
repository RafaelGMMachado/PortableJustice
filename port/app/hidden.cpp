// Funções que só as tabelas virtuais do jogo apontam. O desmontador as juntou ao código morto que vem antes de cada uma, e por isso a decomp não as tem.
#include "console.hpp"

using namespace jlh::app;

namespace {

// A identificação de uma classe, montada no primeiro uso; antes dela, a da classe de que deriva.
uint32_t typeOf(uint32_t type, uint32_t makeBase, uint32_t name, uint32_t base) {
    if (!word(type)) call(makeBase), call(0x00345C10, type, name, base);
    return type;
}

// Destrutores de tarefas: `flags` 1 também libera a memória.
void endTask(uint32_t task, uint32_t flags) {
    call(0x0011B3B8, task, 0);
    if (flags & 1) call(0x0017B3B0, task);
}

}  // namespace

extern "C" {

uint32_t FUN_0038e148() { return typeOf(0x006EB350, 0x0038E010, 0x003D8C78, 0x006EB310); }
uint32_t FUN_00395be8() { return typeOf(0x006EBFE8, 0x00390638, 0x003E4A28, 0x003FC200); }
uint32_t FUN_0039a8d8() { return typeOf(0x006EC660, 0x0039A480, 0x003E6AC0, 0x006EC640); }
uint32_t FUN_0039a938() { return typeOf(0x006EC670, 0x0039A218, 0x003E6D88, 0x006EC5E0); }
uint32_t FUN_0039ab98() { return typeOf(0x006EC6B0, 0x0039A480, 0x003E7CA0, 0x006EC640); }
uint32_t FUN_0039ac18() { return typeOf(0x006EC6C0, 0x00398370, 0x003E7F48, 0x006EC348); }
uint32_t FUN_0039ae38() { return typeOf(0x006EC710, 0x0039A480, 0x003E8568, 0x006EC640); }
uint32_t FUN_0039aef8() { return typeOf(0x006EC720, 0x0039A480, 0x003E8A88, 0x006EC640); }
uint32_t FUN_0039af60() { return typeOf(0x006EC730, 0x0039A480, 0x003E8F40, 0x006EC640); }
uint32_t FUN_0039ebf0() { return typeOf(0x006ECA70, 0x003949C0, 0x003EB858, 0x006EBE50); }
uint32_t FUN_0039fb18() { return typeOf(0x006ECB28, 0x0039FBD0, 0x003ECC40, 0x003FC290); }

void FUN_00384278() {}
void FUN_00384198() {}
void FUN_003840e8() {}
void FUN_003840c0() {}
void FUN_003840a0() {}
void FUN_0039fc48() {}

uint32_t FUN_0039eb60(uint32_t self) { return self + 0x27C; }
uint32_t FUN_0039ece0(uint32_t self) { return self + 0x214; }
int32_t FUN_0038eab8() { return call<int32_t>(0x00279030, 0x006C7400); }

void FUN_003842c0(uint32_t self, uint32_t flags) {
    word(self + 8) = 0x003B2C78;
    endTask(self, flags);
}
void FUN_0039cc78(uint32_t self, uint32_t flags) {
    word(self + 8) = 0x003C6198;
    call(0x00174B78, self + 0x1C), call(0x00174B78, self + 0x18);
    endTask(self, flags);
}

}  // extern "C"
