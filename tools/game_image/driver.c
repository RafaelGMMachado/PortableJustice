/* Roda uma função do jogo com a memória do console nos endereços dela (ver tools/game_image/build.py). Uso: game.exe PEDIDO RESPOSTA, ou
   game.exe --serve MEMORIA, que fica no ar e responde um pedido por vez, sempre a partir da mesma memória (probe.py). */
#include <fcntl.h>
#include <fenv.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <xmmintrin.h>
typedef unsigned u32; typedef unsigned char u8; typedef unsigned long long u64;
extern const u32 g_natives[][2];
enum { BASE = 0x00100000, END = 0x02000000, TEXT = 0x0039FFD8, PAD = 0x70000000 };
static const u32 MIRROR[2] = {0x20000000, 0x30000000};
static FILE *g_out; static const char *g_name;
typedef struct Hook { u32 at, kind, lo, hi, writes; } Hook; /* kind: 0 inteiro, 1 float, 2 double; depois, `writes` vezes (endereço, tamanho, bytes) */
static u8 *g_log, *g_log_end; int g_float; double g_value;
static void finish(int code, const char *why, u32 at) {
    if (g_out) { u32 h[4] = {code, at, 0, 0}; fseek(g_out, 0, SEEK_SET); fwrite(h, 4, 4, g_out); fclose(g_out); }
    fprintf(stderr, "%s %08x\n", why, at); fflush(stderr); TerminateProcess(GetCurrentProcess(), code);
}
u64 hook_c(u32 back) {
    u32 at = back - 5; Hook h;
    if (g_log >= g_log_end) finish(3, "fronteira a mais", at);
    memcpy(&h, g_log, sizeof h);
    if (h.at != at) { fprintf(stderr, "esperada %08x: ", h.at); finish(3, "fronteira fora de ordem", at); }
    g_log += sizeof h;
    for (u32 i = 0; i < h.writes; i++) { u32 w[2]; memcpy(w, g_log, 8); memcpy((void *)w[0], g_log + 8, w[1]); g_log += 8 + w[1]; }
    g_float = h.kind; if (h.kind == 1) { float f; memcpy(&f, &h.lo, 4); g_value = f; } if (h.kind == 2) memcpy(&g_value, &h.lo, 8);
    return (u64)h.hi << 32 | h.lo;
}
void missing(u32 back) { finish(4, "sem nativa", back - 5); }
extern u8 hook_entry[], miss_entry[];
__asm__(".globl _hook_entry\n_hook_entry:\n call _hook_c\n addl $4,%esp\n cmpl $0,_g_float\n je 1f\n fldl _g_value\n1: ret\n"
        ".globl _miss_entry\n_miss_entry:\n call _missing\n");
static u32 g_eax, g_edx, g_esp; static double g_st0;
static void invoke(u32 f, const u32 *args, int n, int fp) {
    __asm__ volatile("pushl %%ebp\n pushl %%ebx\n pushl %%esi\n pushl %%edi\n movl %%esp,%3\n movl %5,%%ecx\n movl %4,%%esi\n movl %6,%%edi\n subl $4096,%%esp\n andl $-16,%%esp\n leal (,%%ecx,4),%%eax\n addl $15,%%eax\n andl $-16,%%eax\n subl %%eax,%%esp\n"
                     "1: decl %%ecx\n js 2f\n movl (%%esi,%%ecx,4),%%eax\n movl %%eax,(%%esp,%%ecx,4)\n jmp 1b\n2: call *%%edi\n movl %3,%%esp\n popl %%edi\n popl %%esi\n popl %%ebx\n popl %%ebp\n movl %%eax,%0\n movl %%edx,%1\n"
                     : "=m"(g_eax), "=m"(g_edx), "=m"(g_st0) : "m"(g_esp), "m"(*(u32 *)&(u32){(u32)args}), "m"(*(int *)&(int){n}), "m"(*(u32 *)&(u32){f})
                     : "eax", "ecx", "edx", "memory", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7");
    if (fp) __asm__ volatile("fstpl %0" : "=m"(g_st0));
}
static void thunk(u32 at, u32 to, u8 op) { *(u8 *)at = op; *(u32 *)(at + 1) = to - (at + 5); }
static LONG WINAPI crash(EXCEPTION_POINTERS *p) {
    u32 *s = (u32 *)p->ContextRecord->Esp; fprintf(stderr, "queda %lx acesso %lx pilha", p->ContextRecord->Eip, (u32)p->ExceptionRecord->ExceptionInformation[1]);
    for (int i = 0, n = 0; i < 600 && n < 12; i++) if (s[i] > 0x02101000 && s[i] < 0x03000000) { fprintf(stderr, " %x", s[i]); n++; }
    finish(5, "", p->ContextRecord->Eip); return 0;
}
static u8 g_first[END - BASE], g_first_pad[0x4000];
static void put(const void *data, u32 size) { fwrite(data, 1, size, stdout); }
static int changed(const u8 *now, const u8 *before, u32 at, u32 size) { /* manda e desfaz as páginas mudadas */
    int count = 0;
    for (u32 k = 0; k < size; k += 4096) {
        u32 n = size - k < 4096 ? size - k : 4096, head[2] = {at + k, n};
        if (!memcmp(now + k, before + k, n)) continue;
        put(head, 8); put(now + k, n); memcpy((u8 *)now + k, before + k, n); count++;
    }
    return count;
}
static void rounding(int on) {
    fesetround(on ? FE_TOWARDZERO : FE_TONEAREST);
    _mm_setcsr(on ? (_mm_getcsr() & ~0x6000u) | 0x6000 | 0x8040 : _mm_getcsr() & ~0xE040u);
}
/* Entrada: quantas funções interceptadas e quais. Por pedido: função, argumentos, tipo do retorno, bytes do registro, os argumentos e o
   registro. Resposta: eax, edx (ou o float), bytes do registro não usados, e as páginas mudadas (endereço, tamanho, bytes) até um par zero. */
static int serve(const char *memory) {
    u32 count, head[4], args[64], zero[2] = {0, 0};
    _setmode(_fileno(stdin), _O_BINARY); _setmode(_fileno(stdout), _O_BINARY);
    FILE *in = fopen(memory, "rb");
    VirtualAlloc((void *)PAD, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    fread((void *)BASE, 1, END - BASE, in); fread((void *)PAD, 1, 0x4000, in); fclose(in);
    for (u32 at = BASE; at + 5 <= TEXT; at += 8) thunk(at, (u32)miss_entry, 0xE8);
    for (int i = 0; g_natives[i][0]; i++) thunk(g_natives[i][0], g_natives[i][1], 0xE9);
    fread(&count, 4, 1, stdin);
    for (u32 at; count--;) { fread(&at, 4, 1, stdin); thunk(at, (u32)hook_entry, 0xE8); }
    memcpy(g_first, (void *)BASE, END - BASE); memcpy(g_first_pad, (void *)PAD, 0x4000);
    u8 *log = malloc(1 << 24);
    while (fread(head, 4, 4, stdin) == 4) {
        fread(args, 4, head[1], stdin); fread(log, 1, head[3], stdin);
        g_log = log; g_log_end = log + head[3];
        rounding(1); invoke(head[0], args, head[1], head[2]); rounding(0);
        u32 answer[3] = {g_eax, g_edx, (u32)(g_log_end - g_log)};
        if (head[2] == 1) { float f = (float)g_st0; memcpy(answer, &f, 4); }
        if (head[2] == 2) memcpy(answer, &g_st0, 8);
        put(answer, 12); changed((u8 *)BASE, g_first, BASE, END - BASE); changed((u8 *)PAD, g_first_pad, PAD, 0x4000); put(zero, 8); fflush(stdout);
    }
    return 0;
}
int main(int argc, char **argv) {
    u32 head[16], args[32]; g_name = argv[1]; if (argc < 3) return 1;
    if (!strcmp(argv[1], "--serve")) { SetUnhandledExceptionFilter(crash); SetErrorMode(3); return serve(argv[2]); }
    FILE *in = fopen(argv[1], "rb"); g_out = fopen(argv[2], "wb"); SetUnhandledExceptionFilter(crash); SetErrorMode(3);
    /* função, quantos argumentos, tipo do retorno (0, 1 float, 2 double), funções interceptadas, bytes do registro */
    fread(head, 4, 5, in); fread(args, 4, head[1], in);
    u32 *hooked = malloc(4 * head[3] + 4); fread(hooked, 4, head[3], in);
    g_log = malloc(head[4] + 1); g_log_end = g_log + head[4]; fread(g_log, 1, head[4], in);
    VirtualAlloc((void *)PAD, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    fread((void *)BASE, 1, END - BASE, in); fread((void *)PAD, 1, 0x4000, in); fclose(in);
    /* Os espelhos da memória: o que a função mudar neles volta para o lugar. */
    for (int i = 0; i < 2; i++) { VirtualAlloc((void *)MIRROR[i], END, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE); memcpy((u8 *)MIRROR[i] + TEXT, (void *)TEXT, END - TEXT); }
    u8 *first = malloc(END - TEXT); memcpy(first, (void *)TEXT, END - TEXT);
    for (u32 at = BASE; at + 5 <= TEXT; at += 8) thunk(at, (u32)miss_entry, 0xE8);
    for (int i = 0; g_natives[i][0]; i++) thunk(g_natives[i][0], g_natives[i][1], 0xE9);
    for (u32 i = 0; i < head[3]; i++) thunk(hooked[i], (u32)hook_entry, 0xE8);
    fesetround(FE_TOWARDZERO); _mm_setcsr((_mm_getcsr() & ~0x6000u) | 0x6000 | 0x8040);
    invoke(head[0], args, head[1], head[2]);
    fesetround(FE_TONEAREST);
    for (int i = 0; i < 2; i++) for (u32 k = 0; k < END - TEXT; k += 4096) { u32 n = END - TEXT - k < 4096 ? END - TEXT - k : 4096; u8 *m = (u8 *)MIRROR[i] + TEXT + k; if (memcmp(m, first + k, n)) for (u32 j = 0; j < n; j++) if (m[j] != first[k + j]) ((u8 *)TEXT)[k + j] = m[j]; }
    u32 h[4] = {0, g_eax, g_edx, 0}; if (head[2] == 1) { float f = (float)g_st0; memcpy(&h[1], &f, 4); } if (head[2] == 2) memcpy(&h[1], &g_st0, 8);
    h[3] = (u32)(g_log_end - g_log);
    fwrite(h, 4, 4, g_out); fwrite((void *)TEXT, 1, END - TEXT, g_out); fwrite((void *)PAD, 1, 0x4000, g_out); fclose(g_out);
    TerminateProcess(GetCurrentProcess(), 0); return 0;
}
void system_call(const char *name) { finish(4, name, 0); }

/* Os contadores ficam parados dos dois lados. */
unsigned frame_timer(void) { return 0; }
unsigned port_cpu_count(void) { return 0; }
