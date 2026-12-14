// fs_tool: consulta o sistema de arquivos do port. Nunca imprime bytes do jogo: só tamanhos e um hash
// FNV-1a de 64 bits. Nunca imprime caminho absoluto (o caminho é relativo à raiz do dispositivo).
// Uso:
//   fs_tool resolve <caminho-ps2>
//   fs_tool read <caminho-ps2> <offset> <tamanho>
//   fs_tool sectors <caminho-ps2> <setor-inicial> <quantidade>
//   fs_tool search <caminho-ps2>            (equivalente a sceCdSearchFile)
//   fs_tool lsn <lsn> <quantidade>
//   fs_tool map                             (lista o mapa de LSN: sintético ou do TSV)
// Raízes: JLH_DISC_ROOT, JLH_HOST_ROOT, JLH_MC_ROOT; mapa de LSN opcional: JLH_LSN_MAP.
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <string>

#include "ps2_fs.hpp"

using namespace jlh::filesystem;

namespace {

uint64_t fnv1a(const std::vector<uint8_t>& data) {
    uint64_t h = 1469598103934665603ull;
    for (uint8_t b : data) h = (h ^ b) * 1099511628211ull;
    return h;
}

int fail(FsError e) {
    std::printf("erro %s\n", error_name(e));
    return 1;
}

int report(const std::vector<uint8_t>& data) {
    std::printf("ok bytes=%zu fnv1a=%016" PRIx64 "\n", data.size(), fnv1a(data));
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    const std::string cmd = argc > 1 ? argv[1] : "";
    Ps2Fs fs;
    std::vector<uint8_t> data;
    if (cmd == "resolve" && argc == 3) {
        Ps2Fs::Resolved r;
        if (FsError e = fs.resolve(argv[2], r); e != FsError::Ok) return fail(e);
        std::printf("ok %s %s size=%" PRIu64 "\n", r.is_directory ? "dir" : "file", r.relative.c_str(), r.size);
        return 0;
    }
    if (cmd == "read" && argc == 5) {
        if (FsError e = fs.read_file(argv[2], std::strtoull(argv[3], nullptr, 0), std::strtoull(argv[4], nullptr, 0), data);
            e != FsError::Ok)
            return fail(e);
        return report(data);
    }
    if (cmd == "sectors" && argc == 5) {
        if (FsError e = fs.read_sectors(argv[2], uint32_t(std::strtoul(argv[3], nullptr, 0)),
                                        uint32_t(std::strtoul(argv[4], nullptr, 0)), data);
            e != FsError::Ok)
            return fail(e);
        return report(data);
    }
    if (cmd == "search" && argc == 3) {
        LsnEntry entry;
        if (FsError e = fs.search_file(argv[2], entry); e != FsError::Ok) return fail(e);
        std::printf("ok lsn=%u size=%" PRIu64 " sectors=%u\n", entry.lsn, entry.size, entry.sectors());
        return 0;
    }
    if (cmd == "lsn" && argc == 4) {
        if (FsError e = fs.read_lsn(uint32_t(std::strtoul(argv[2], nullptr, 0)), uint32_t(std::strtoul(argv[3], nullptr, 0)), data);
            e != FsError::Ok)
            return fail(e);
        return report(data);
    }
    if (cmd == "map" && argc == 2) {
        if (FsError e = fs.load_lsn_map(); e != FsError::Ok) return fail(e);
        for (const LsnEntry& e : fs.lsn_entries()) std::printf("%u\t%" PRIu64 "\t%s\n", e.lsn, e.size, e.path.c_str());
        return 0;
    }
    std::fprintf(stderr, "uso: fs_tool resolve|read|sectors|search|lsn|map ... (ver o cabeçalho de fs_tool.cpp)\n");
    return 2;
}
