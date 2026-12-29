// Os arquivos de imagem: PNG pelo WIC do Windows, e DDS com blocos comprimidos, lido aqui.
#include "packs.hpp"
#include "../platform/say.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <wincodec.h>

namespace jlh::textures {
namespace {

using gs::PictureData;

template <class T>
struct Held {
    T* it = nullptr;
    Held() = default;
    Held(const Held&) = delete;
    Held& operator=(const Held&) = delete;
    ~Held() {
        if (it) it->Release();
    }
    T* operator->() const { return it; }
};

// Uma por thread, que já chamou CoInitializeEx.
bool factory(Held<IWICImagingFactory>& out) {
    return SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory, reinterpret_cast<void**>(&out.it)));
}

int hexadecimal(wchar_t c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; }

struct File {
    HANDLE handle;
    explicit File(const std::filesystem::path& path)
        : handle(CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr)) {}
    ~File() {
        if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle);
    }
    bool read(uint8_t* to, size_t size) const {
        DWORD done = 0;
        return ReadFile(handle, to, static_cast<DWORD>(size), &done, nullptr) && done == size;
    }
};

uint32_t little(const uint8_t* at) { return at[0] | at[1] << 8 | at[2] << 16 | static_cast<uint32_t>(at[3]) << 24; }
uint32_t big(const uint8_t* at) { return static_cast<uint32_t>(at[0]) << 24 | at[1] << 16 | at[2] << 8 | at[3]; }

int levelsOf(int width, int height) {
    int levels = 1;
    while (std::max(width, height) >> levels) ++levels;
    return levels;
}
size_t sizeOfAll(const PictureData& p) {
    size_t sum = 0;
    for (int i = 0; i < p.levels; ++i) sum += PictureData::sizeOf(p.format, std::max(p.width >> i, 1), std::max(p.height >> i, 1));
    return sum;
}

// Cada nível tem metade do anterior: a média de quatro pontos, ou de dois quando um lado já é 1. Num lado ímpar o último ponto fica de fora.
void addLevels(PictureData& p) {
    size_t from = 0;
    for (int i = 1, w = p.width, h = p.height; i < p.levels; ++i) {
        const int across = std::max(w / 2, 1), down = std::max(h / 2, 1), right = w > 1 ? 4 : 0;
        const size_t to = from + size_t{4} * w * h, below = h > 1 ? size_t{4} * w : 0;
        for (int y = 0; y < down; ++y) {
            const uint8_t* a = &p.bytes[from + size_t{8} * w * y];
            uint8_t* out = &p.bytes[to + size_t{4} * across * y];
            for (int x = 0; x < across; ++x, a += 8, out += 4)
                for (int c = 0; c < 4; ++c) out[c] = static_cast<uint8_t>((a[c] + a[c + right] + a[c + below] + a[c + right + below] + 2) / 4);
        }
        from = to, w = across, h = down;
    }
}

std::string badSize(uint32_t width, uint32_t height) {
    return width && height && width <= kLargest && height <= kLargest ? "" : say("size ", "tamanho ") + std::to_string(width) + " x " + std::to_string(height) + say("; the largest is ", "; o maior é ") + std::to_string(kLargest) + say(" on each side", " de lado");
}

// O decodificador do Windows não reclama de um arquivo cortado: a imagem sai com um pedaço vazio.
bool isWhole(const std::vector<uint8_t>& png) {
    static const std::array<uint32_t, 256> table = [] {
        std::array<uint32_t, 256> made;
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t v = i;
            for (int k = 0; k < 8; ++k) v = v & 1 ? 0xEDB88320 ^ v >> 1 : v >> 1;
            made[i] = v;
        }
        return made;
    }();
    for (size_t at = 8; png.size() - at >= 12;) {  // tamanho, nome, conteúdo e soma
        const uint32_t size = big(&png[at]);
        if (size > png.size() - at - 12) return false;
        uint32_t sum = ~0u;
        for (size_t i = at + 4; i < at + 8 + size; ++i) sum = table[(sum ^ png[i]) & 255] ^ sum >> 8;
        if (~sum != big(&png[at + 8 + size])) return false;
        if (!std::memcmp(&png[at + 4], "IEND", 4)) return true;
        at += 12 + size;
    }
    return false;
}

std::string readPng(std::vector<uint8_t>& file, PictureData& out) {
    if (!isWhole(file)) return say("PNG cut short or damaged", "PNG cortado ou estragado");
    Held<IWICImagingFactory> wic;
    Held<IWICStream> stream;
    Held<IWICBitmapDecoder> decoder;
    Held<IWICBitmapFrameDecode> frame;
    Held<IWICFormatConverter> converter;
    UINT width = 0, height = 0;
    // O decodificador de PNG pelo nome: o do Windows escolheria pelo conteúdo entre todos os formatos instalados.
    const bool good = factory(wic) && SUCCEEDED(wic->CreateStream(&stream.it)) && SUCCEEDED(stream->InitializeFromMemory(file.data(), static_cast<DWORD>(file.size()))) &&
                      SUCCEEDED(CoCreateInstance(CLSID_WICPngDecoder, nullptr, CLSCTX_INPROC_SERVER, IID_IWICBitmapDecoder, reinterpret_cast<void**>(&decoder.it))) &&
                      SUCCEEDED(decoder->Initialize(stream.it, WICDecodeMetadataCacheOnDemand)) && SUCCEEDED(decoder->GetFrame(0, &frame.it)) &&
                      SUCCEEDED(frame->GetSize(&width, &height)) && static_cast<int>(width) == out.width && static_cast<int>(height) == out.height &&
                      SUCCEEDED(wic->CreateFormatConverter(&converter.it)) &&
                      SUCCEEDED(converter->Initialize(frame.it, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom));
    if (!good) return say("damaged PNG", "PNG estragado");
    out.bytes.resize(sizeOfAll(out));
    const UINT row = 4 * width;
    if (FAILED(converter->CopyPixels(nullptr, row, row * height, out.bytes.data()))) return say("damaged PNG", "PNG estragado");
    addLevels(out);
    return "";
}

}  // namespace

bool parseName(const std::wstring& name, FileName& out) {
    out = {};
    const size_t dot = name.rfind(L'.');
    if (dot == std::wstring::npos || dot < 16) return false;
    const std::wstring kind = name.substr(dot + 1);
    if (!_wcsicmp(kind.c_str(), L"dds")) out.dds = true;
    else if (_wcsicmp(kind.c_str(), L"png")) return false;
    size_t at = 0;
    for (; at < 16; ++at) {
        const int digit = hexadecimal(name[at]);
        if (digit < 0) return false;
        out.pixels = out.pixels << 4 | static_cast<uint64_t>(digit);
    }
    if (name[at] == L'-') {
        for (const size_t end = ++at + 8; at < end; ++at) {
            const int digit = at < dot ? hexadecimal(name[at]) : -1;
            if (digit < 0) return false;
            out.colors = out.colors << 4 | static_cast<uint32_t>(digit);
        }
        out.anyColors = false;
    }
    return at == dot || name[at] == L'_' || name[at] == L' ';
}

std::string readPicture(const std::filesystem::path& path, bool dds, Room& room, PictureData& out) {
    const File file(path);
    LARGE_INTEGER length{};
    if (file.handle == INVALID_HANDLE_VALUE || !GetFileSizeEx(file.handle, &length)) return say("cannot open it", "não abre");
    const size_t size = static_cast<size_t>(std::min<int64_t>(length.QuadPart, int64_t{kLargestFile} + 1));
    if (size > kLargestFile) return say("the file is too large", "arquivo grande demais");
    uint8_t head[148];
    const size_t start = dds ? sizeof head : 33;
    if (size < start || !file.read(head, start)) return say("the file was cut short", "arquivo cortado");
    if (!dds) {
        if (std::memcmp(head, "\x89PNG\r\n\x1A\n\0\0\0\rIHDR", 16)) return say("it is not a PNG", "não é um PNG");
        const uint32_t width = big(head + 16), height = big(head + 20);
        if (const std::string wrong = badSize(width, height); !wrong.empty()) return wrong;
        out.format = PictureData::rgba8, out.width = static_cast<int>(width), out.height = static_cast<int>(height), out.levels = levelsOf(out.width, out.height);
        if (!room.take(sizeOfAll(out))) return "";
        std::vector<uint8_t> all(size);
        std::memcpy(all.data(), head, start);
        if (!file.read(all.data() + start, size - start)) return say("cannot read it", "não consegui ler");
        return readPng(all, out);
    }
    // DDS: 4 bytes de marca, 124 do começo e 20 do começo DX10.
    if (std::memcmp(head, "DDS ", 4) || little(head + 4) != 124 || std::memcmp(head + 84, "DX10", 4)) return say("it is not a DDS with the DX10 header", "não é um DDS com o começo DX10");
    switch (little(head + 128)) {  // DXGI_FORMAT, com ou sem _SRGB
        case 71: case 72: out.format = PictureData::bc1; break;
        case 77: case 78: out.format = PictureData::bc3; break;
        case 98: case 99: out.format = PictureData::bc7; break;
        default: return say("DDS in another format; use BC7, BC3 or BC1", "DDS em outro formato; use BC7, BC3 ou BC1");
    }
    if (little(head + 132) != 3 || (little(head + 136) & 4) || little(head + 140) != 1) return say("the DDS is not a plain image", "o DDS não é uma imagem simples");
    const uint32_t width = little(head + 16), height = little(head + 12), levels = std::max(little(head + 28), 1u);
    if (const std::string wrong = badSize(width, height); !wrong.empty()) return wrong;
    if (width % 4 || height % 4) return say("the sides of a DDS are multiples of 4", "num DDS os lados são múltiplos de 4");
    out.width = static_cast<int>(width), out.height = static_cast<int>(height);
    if (levels > static_cast<uint32_t>(levelsOf(out.width, out.height))) return say("DDS with too many levels", "DDS com níveis demais");
    out.levels = static_cast<int>(levels);
    const size_t needed = sizeOfAll(out);
    if (size - start < needed) return say("the file was cut short", "arquivo cortado");
    if (!room.take(needed)) return "";
    out.bytes.resize(needed);
    return file.read(out.bytes.data(), needed) ? "" : say("cannot read it", "não consegui ler");
}

bool writePng(const std::filesystem::path& file, int width, int height, const std::vector<uint32_t>& rgba) {
    std::vector<uint32_t> bgra(rgba.size());
    for (size_t i = 0; i < rgba.size(); ++i) bgra[i] = (rgba[i] & 0xFF00FF00) | (rgba[i] & 0xFF) << 16 | (rgba[i] >> 16 & 0xFF);
    const std::filesystem::path part = std::filesystem::path(file) += L".novo";
    bool good = false;
    {
        Held<IWICImagingFactory> wic;
        Held<IWICStream> stream;
        Held<IWICBitmapEncoder> encoder;
        Held<IWICBitmapFrameEncode> frame;
        WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
        const UINT row = 4 * static_cast<UINT>(width), down = static_cast<UINT>(height);
        good = factory(wic) && SUCCEEDED(wic->CreateStream(&stream.it)) && SUCCEEDED(stream->InitializeFromFilename(part.c_str(), GENERIC_WRITE)) &&
               SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder.it)) && SUCCEEDED(encoder->Initialize(stream.it, WICBitmapEncoderNoCache)) &&
               SUCCEEDED(encoder->CreateNewFrame(&frame.it, nullptr)) && SUCCEEDED(frame->Initialize(nullptr)) && SUCCEEDED(frame->SetSize(static_cast<UINT>(width), down)) &&
               SUCCEEDED(frame->SetPixelFormat(&format)) && format == GUID_WICPixelFormat32bppBGRA &&
               SUCCEEDED(frame->WritePixels(down, row, row * down, reinterpret_cast<BYTE*>(bgra.data()))) && SUCCEEDED(frame->Commit()) && SUCCEEDED(encoder->Commit());
    }
    std::error_code error;
    if (good) std::filesystem::rename(part, file, error);
    else std::filesystem::remove(part, error);
    return good && !error;
}

}  // namespace jlh::textures
