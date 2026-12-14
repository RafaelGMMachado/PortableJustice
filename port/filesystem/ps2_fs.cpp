#include "ps2_fs.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace jlh::filesystem {

const char* error_name(FsError error) {
    switch (error) {
        case FsError::Ok: return "ok";
        case FsError::BadPath: return "caminho-invalido";
        case FsError::BadDevice: return "dispositivo-nao-tratado";
        case FsError::NoRoot: return "raiz-nao-configurada";
        case FsError::Escape: return "sai-da-raiz";
        case FsError::NotFound: return "nao-encontrado";
        case FsError::IsDirectory: return "e-diretorio";
        case FsError::IoError: return "erro-de-io";
        case FsError::OutOfRange: return "fora-do-intervalo";
    }
    return "?";
}

std::string ascii_lower(std::string text) {
    for (char& c : text)
        if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
    return text;
}

std::string strip_version(const std::string& name) {
    const size_t semi = name.rfind(';');
    if (semi == std::string::npos || semi + 1 >= name.size()) return name;
    for (size_t i = semi + 1; i < name.size(); ++i)
        if (name[i] < '0' || name[i] > '9') return name;
    return name.substr(0, semi);
}

FsError parse_path(const std::string& path, ParsedPath& out) {
    out = ParsedPath{};
    const size_t colon = path.find(':');
    if (colon == std::string::npos || colon == 0) return FsError::BadPath;
    const std::string dev = ascii_lower(path.substr(0, colon));
    if (dev == "cdrom0" || dev == "cdrom") out.device = Device::Cdrom;
    else if (dev == "host0" || dev == "host") out.device = Device::Host;
    else if (dev == "mc0") out.device = Device::MemoryCard0;
    else if (dev == "mc1") out.device = Device::MemoryCard1;
    else return FsError::BadDevice;

    std::string part;
    auto flush = [&]() -> FsError {
        if (part.empty() || part == ".") {
            part.clear();
            return FsError::Ok;
        }
        if (part == "..") {
            if (out.parts.empty()) return FsError::Escape;
            out.parts.pop_back();
        } else {
            out.parts.push_back(strip_version(part));
        }
        part.clear();
        return FsError::Ok;
    };
    for (size_t i = colon + 1; i < path.size(); ++i) {
        const char c = path[i];
        if (c == '\\' || c == '/') {
            if (FsError e = flush(); e != FsError::Ok) return e;
        } else if (c == '\0' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') {
            return FsError::BadPath;
        } else {
            part.push_back(c);
        }
    }
    if (FsError e = flush(); e != FsError::Ok) return e;
    return FsError::Ok;
}

FsConfig FsConfig::from_environment() {
    auto get = [](const char* name, const char* fallback) {
        const char* v = std::getenv(name);
        return std::string(v && *v ? v : fallback);
    };
    FsConfig c;
    c.disc_root = get("JLH_DISC_ROOT", "local-data/extracted-run1");
    c.host_root = get("JLH_HOST_ROOT", ".");
    c.mc_root = get("JLH_MC_ROOT", "");
    c.lsn_map = get("JLH_LSN_MAP", "");
    return c;
}

FsError Ps2Fs::root_of(Device device, fs::path& root) const {
    std::string text;
    switch (device) {
        case Device::Cdrom: text = config_.disc_root; break;
        case Device::Host: text = config_.host_root; break;
        case Device::MemoryCard0:
        case Device::MemoryCard1: text = config_.mc_root; break;
        case Device::Unknown: return FsError::BadDevice;
    }
    if (text.empty()) return FsError::NoRoot;
    root = fs::path(text);
    if (device == Device::MemoryCard0) root /= "mc0";
    if (device == Device::MemoryCard1) root /= "mc1";
    std::error_code ec;
    if (!fs::is_directory(root, ec)) return FsError::NoRoot;
    return FsError::Ok;
}

FsError Ps2Fs::resolve(const std::string& ps2_path, Resolved& out) const {
    out = Resolved{};
    ParsedPath parsed;
    if (FsError e = parse_path(ps2_path, parsed); e != FsError::Ok) return e;
    fs::path current;
    if (FsError e = root_of(parsed.device, current); e != FsError::Ok) return e;
    std::string relative;
    for (size_t i = 0; i < parsed.parts.size(); ++i) {
        const std::string wanted = ascii_lower(parsed.parts[i]);
        std::error_code ec;
        if (!fs::is_directory(current, ec)) return FsError::NotFound;
        std::string exact, folded;  // exact: nome idêntico (sem versão); folded: primeiro igual ignorando caixa
        std::vector<std::string> names;
        for (fs::directory_iterator it(current, ec), end; !ec && it != end; it.increment(ec))
            names.push_back(it->path().filename().string());
        if (ec) return FsError::IoError;
        std::sort(names.begin(), names.end());  // determinismo: a ordem do SO não vale
        for (const std::string& name : names) {
            const std::string bare = strip_version(name);
            if (bare == parsed.parts[i] && exact.empty()) exact = name;
            if (ascii_lower(bare) == wanted && folded.empty()) folded = name;
        }
        const std::string& chosen = !exact.empty() ? exact : folded;
        if (chosen.empty()) return FsError::NotFound;
        current /= chosen;
        relative += (relative.empty() ? "" : "/") + chosen;
    }
    std::error_code ec;
    out.full = current;
    out.relative = relative;
    out.is_directory = fs::is_directory(current, ec);
    if (!out.is_directory) {
        const auto sz = fs::file_size(current, ec);
        if (ec) return FsError::IoError;
        out.size = sz;
    }
    return FsError::Ok;
}

FsError Ps2Fs::file_size(const std::string& ps2_path, uint64_t& size) const {
    Resolved r;
    if (FsError e = resolve(ps2_path, r); e != FsError::Ok) return e;
    if (r.is_directory) return FsError::IsDirectory;
    size = r.size;
    return FsError::Ok;
}

FsError Ps2Fs::read_range(const fs::path& file, uint64_t offset, uint64_t length, uint64_t pad_to,
                          std::vector<uint8_t>& out) const {
    out.clear();
    std::ifstream in(file, std::ios::binary);
    if (!in) return FsError::IoError;
    in.seekg(0, std::ios::end);
    const uint64_t size = uint64_t(in.tellg());
    if (offset > size) return FsError::OutOfRange;
    const uint64_t n = std::min<uint64_t>(length, size - offset);
    out.resize(size_t(std::max(n, pad_to)), 0);
    in.seekg(std::streamoff(offset));
    if (n && !in.read(reinterpret_cast<char*>(out.data()), std::streamsize(n))) return FsError::IoError;
    return FsError::Ok;
}

FsError Ps2Fs::read_file(const std::string& ps2_path, uint64_t offset, uint64_t length,
                         std::vector<uint8_t>& out) const {
    out.clear();
    Resolved r;
    if (FsError e = resolve(ps2_path, r); e != FsError::Ok) return e;
    if (r.is_directory) return FsError::IsDirectory;
    return read_range(r.full, offset, length, 0, out);  // leitura curta no fim do arquivo: devolve o que existe
}

FsError Ps2Fs::read_sectors(const std::string& ps2_path, uint32_t first_sector, uint32_t count,
                            std::vector<uint8_t>& out) const {
    out.clear();
    Resolved r;
    if (FsError e = resolve(ps2_path, r); e != FsError::Ok) return e;
    if (r.is_directory) return FsError::IsDirectory;
    const uint64_t offset = uint64_t(first_sector) * kSectorSize;
    if (offset >= r.size && count > 0) return FsError::OutOfRange;
    return read_range(r.full, offset, uint64_t(count) * kSectorSize, uint64_t(count) * kSectorSize, out);
}

namespace {
std::string normalize(const std::vector<std::string>& parts) {
    std::string joined;
    for (const std::string& p : parts) joined += (joined.empty() ? "" : "/") + ascii_lower(p);
    return joined;
}
}  // namespace

FsError Ps2Fs::load_lsn_map() const {
    lsn_entries_.clear();
    lsn_loaded_ = false;
    if (!config_.lsn_map.empty()) {
        std::ifstream in(config_.lsn_map);
        if (!in) return FsError::IoError;
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty() || line[0] == '#') continue;
            std::istringstream fields(line);
            std::string lsn, size, path;
            if (!std::getline(fields, lsn, '\t') || !std::getline(fields, size, '\t') || !std::getline(fields, path))
                return FsError::BadPath;
            ParsedPath parsed;
            if (FsError e = parse_path("cdrom0:" + path, parsed); e != FsError::Ok) return e;
            LsnEntry entry;
            entry.lsn = uint32_t(std::strtoul(lsn.c_str(), nullptr, 0));
            entry.size = std::strtoull(size.c_str(), nullptr, 0);
            entry.path = normalize(parsed.parts);
            lsn_entries_.push_back(entry);
        }
    } else {
        fs::path root;
        if (FsError e = root_of(Device::Cdrom, root); e != FsError::Ok) return e;
        std::vector<std::pair<std::string, uint64_t>> files;
        std::error_code ec;
        for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
            if (!it->is_regular_file(ec)) continue;
            std::vector<std::string> parts;
            for (const auto& part : fs::relative(it->path(), root, ec)) parts.push_back(strip_version(part.string()));
            files.emplace_back(normalize(parts), it->file_size(ec));
        }
        if (ec) return FsError::IoError;
        std::sort(files.begin(), files.end());
        uint32_t lsn = kSyntheticFirstLsn;
        for (const auto& f : files) {
            LsnEntry entry;
            entry.lsn = lsn;
            entry.size = f.second;
            entry.path = f.first;
            lsn += std::max<uint32_t>(entry.sectors(), 1);
            lsn_entries_.push_back(entry);
        }
    }
    std::sort(lsn_entries_.begin(), lsn_entries_.end(), [](const LsnEntry& a, const LsnEntry& b) { return a.lsn < b.lsn; });
    lsn_loaded_ = true;
    return FsError::Ok;
}

const std::vector<LsnEntry>& Ps2Fs::lsn_entries() const {
    if (!lsn_loaded_) load_lsn_map();
    return lsn_entries_;
}

FsError Ps2Fs::search_file(const std::string& ps2_path, LsnEntry& out) const {
    ParsedPath parsed;
    if (FsError e = parse_path(ps2_path, parsed); e != FsError::Ok) return e;
    if (parsed.device != Device::Cdrom) return FsError::BadDevice;
    if (!lsn_loaded_)
        if (FsError e = load_lsn_map(); e != FsError::Ok) return e;
    const std::string wanted = normalize(parsed.parts);
    for (const LsnEntry& entry : lsn_entries_) {
        if (entry.path == wanted) {
            out = entry;
            return FsError::Ok;
        }
    }
    return FsError::NotFound;
}

FsError Ps2Fs::read_lsn(uint32_t lsn, uint32_t count, std::vector<uint8_t>& out) const {
    out.clear();
    if (!lsn_loaded_)
        if (FsError e = load_lsn_map(); e != FsError::Ok) return e;
    for (uint32_t i = 0; i < count; ++i) {
        const uint64_t sector = uint64_t(lsn) + i;
        // último arquivo que começa em <= sector
        auto it = std::upper_bound(lsn_entries_.begin(), lsn_entries_.end(), sector,
                                   [](uint64_t s, const LsnEntry& e) { return s < e.lsn; });
        if (it == lsn_entries_.begin()) return FsError::OutOfRange;
        const LsnEntry& entry = *(it - 1);
        const uint64_t within = sector - entry.lsn;
        if (within >= std::max<uint32_t>(entry.sectors(), 1)) return FsError::OutOfRange;  // buraco entre arquivos
        std::vector<uint8_t> data;
        if (FsError e = read_sectors("cdrom0:" + entry.path, uint32_t(within), 1, data); e != FsError::Ok) {
            // arquivo vazio: o setor reservado vem zerado
            if (entry.size != 0) return e;
            data.assign(kSectorSize, 0);
        }
        out.insert(out.end(), data.begin(), data.end());
    }
    return FsError::Ok;
}

}  // namespace jlh::filesystem
