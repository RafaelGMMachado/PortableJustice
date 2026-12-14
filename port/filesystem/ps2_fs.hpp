// Sistema de arquivos do port: caminhos do PS2 (cdrom0:, cdrom:, host0:, mc0:) -> pastas do disco
// extraído, sem diferenciar maiúsculas, com sufixo ";1" opcional, barras '\' e '/'. Somente leitura.
// As raízes vêm de variáveis de ambiente (JLH_DISC_ROOT, JLH_HOST_ROOT, JLH_MC_ROOT); nenhum caminho
// absoluto fica no código nem na documentação.
#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace jlh::filesystem {

constexpr uint32_t kSectorSize = 2048;  // setor de dados do CD/DVD (modo 1)

enum class Device : uint8_t { Cdrom, Host, MemoryCard0, MemoryCard1, Unknown };

enum class FsError : uint8_t {
    Ok = 0,
    BadPath,        // vazio, sem dispositivo, caractere inválido
    BadDevice,      // dispositivo que o port não trata (rom0:, pfs0:...)
    NoRoot,         // a raiz do dispositivo não está configurada ou não existe
    Escape,         // ".." tentando sair da raiz
    NotFound,
    IsDirectory,
    IoError,
    OutOfRange,     // setor/offset além do arquivo ou LSN sem arquivo
};

const char* error_name(FsError error);

struct ParsedPath {
    Device device = Device::Unknown;
    std::vector<std::string> parts;  // componentes sem ';versão', sem "." e sem vazios
};

// Separa dispositivo e componentes. Não toca no disco.
FsError parse_path(const std::string& ps2_path, ParsedPath& out);

// Tira o sufixo ";N" (N dígitos) de um nome.
std::string strip_version(const std::string& name);
std::string ascii_lower(std::string text);

struct FsConfig {
    std::string disc_root;  // cdrom0:/cdrom:     (padrão "local-data/extracted-run1", relativo ao diretório atual)
    std::string host_root;  // host0:             (padrão "." = diretório atual)
    std::string mc_root;    // mc0:/mc1:          (sem padrão: vazio = cartão indisponível)
    std::string lsn_map;    // arquivo TSV opcional lsn<TAB>tamanho<TAB>caminho (JLH_LSN_MAP)
    static FsConfig from_environment();
};

struct LsnEntry {
    uint32_t lsn = 0;
    uint64_t size = 0;
    std::string path;  // normalizado: minúsculas, '/', sem ';versão'
    uint32_t sectors() const { return uint32_t((size + kSectorSize - 1) / kSectorSize); }
};

class Ps2Fs {
public:
    explicit Ps2Fs(FsConfig config = FsConfig::from_environment()) : config_(std::move(config)) {}

    struct Resolved {
        std::filesystem::path full;
        std::string relative;  // caminho abaixo da raiz, com '/', nos nomes reais do disco
        bool is_directory = false;
        uint64_t size = 0;
    };
    FsError resolve(const std::string& ps2_path, Resolved& out) const;

    // Leitura por arquivo.
    FsError file_size(const std::string& ps2_path, uint64_t& size) const;
    FsError read_file(const std::string& ps2_path, uint64_t offset, uint64_t length, std::vector<uint8_t>& out) const;

    // Leitura por setor, relativa ao arquivo: setor 0 = primeiros 2048 bytes. O último setor é
    // completado com zeros (como o CD, que entrega o setor inteiro).
    FsError read_sectors(const std::string& ps2_path, uint32_t first_sector, uint32_t count,
                         std::vector<uint8_t>& out) const;

    // Leitura por LSN absoluto (o jogo lê assim em alguns pontos; HIPÓTESE, ver README). Usa o mapa de
    // LSN: o arquivo TSV de config.lsn_map, ou um layout SINTÉTICO (não é o do disco real).
    FsError load_lsn_map() const;                        // carrega o TSV ou gera o sintético
    const std::vector<LsnEntry>& lsn_entries() const;
    FsError search_file(const std::string& ps2_path, LsnEntry& out) const;  // sceCdSearchFile
    FsError read_lsn(uint32_t lsn, uint32_t count, std::vector<uint8_t>& out) const;

    static constexpr uint32_t kSyntheticFirstLsn = 256;

private:
    FsConfig config_;
    mutable std::vector<LsnEntry> lsn_entries_;  // ordenado por lsn; carregado sob demanda
    mutable bool lsn_loaded_ = false;
    FsError root_of(Device device, std::filesystem::path& root) const;
    FsError read_range(const std::filesystem::path& file, uint64_t offset, uint64_t length, uint64_t pad_to,
                       std::vector<uint8_t>& out) const;
};

}  // namespace jlh::filesystem
