// D3D11 renderer. The whole GS pixel pipeline (texture function, tests, blend, dither, format
// truncation) runs in the pixel shader on rasterizer ordered views, so it stays in integers and
// keeps primitive order.
#include "d3d11_backend.hpp"

#include <d3d11_3.h>
#include <d3dcompiler.h>

#include <cstdio>
#include <cstring>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace jlh::gs {
namespace {

const char* const kShader = R"hlsl(
cbuffer State : register(b0) {
    uint flags;
    uint frameMask;
    uint alphaFunction;
    uint alphaReference;
    uint alphaFail;
    uint depthFunction;
    uint blendA, blendB, blendC, blendD;
    uint blendFix, textureFunction, wrapU, wrapV;
    int minU, maxU, minV, maxV;
    int textureWidth, textureHeight;
    uint depthMax;
    int4 ditherRows[4];
    int2 textureOrigin;
    float2 targetSize;
};
Texture2D<uint> image : register(t0);
RasterizerOrderedTexture2D<uint> colorBuffer : register(u0);
RasterizerOrderedTexture2D<uint> depthBuffer : register(u1);

struct Input {
    float2 position : POSITION;
    float z : DEPTH;
    uint flatZ : FLATZ;
    uint useFlatZ : USEFLATZ;
    float4 color : COLOR;
    float3 stq : STQ;
};
struct Pixel {
    float4 position : SV_Position;
    noperspective float z : DEPTH;
    nointerpolation uint flatZ : FLATZ;
    nointerpolation uint useFlatZ : USEFLATZ;
    noperspective float4 color : COLOR;
    noperspective float3 stq : STQ;
};

Pixel vertexMain(Input input) {
    Pixel output;
    output.position = float4(input.position.x / targetSize.x * 2 - 1, 1 - input.position.y / targetSize.y * 2, 0, 1);
    output.z = input.z;
    output.flatZ = input.flatZ;
    output.useFlatZ = input.useFlatZ;
    output.color = input.color;
    output.stq = input.stq;
    return output;
}

int4 unpack(uint v) { return int4(v & 255, (v >> 8) & 255, (v >> 16) & 255, v >> 24); }
uint pack(int4 c) { return uint(c.r) | uint(c.g) << 8 | uint(c.b) << 16 | uint(c.a) << 24; }

int wrapCoordinate(int c, uint mode, int size, int low, int high) {
    if (mode == 0) return c & (size - 1);
    if (mode == 1) return clamp(c, 0, size - 1);
    if (mode == 2) return clamp(c, low, high);
    return (c & low) | high;
}
int4 texel(int u, int v) {
    int2 at = int2(wrapCoordinate(u, wrapU, textureWidth, minU, maxU),
                   wrapCoordinate(v, wrapV, textureHeight, minV, maxV)) - textureOrigin;
    return unpack(image.Load(int3(at, 0)));
}

void pixelMain(Pixel input) {
    int2 p = int2(input.position.xy);
    int4 source = clamp(int4(floor(input.color + 1.0 / 256)), 0, 255);

    if (flags & 1) {
        float2 uv = (flags & 2) ? input.stq.xy : input.stq.xy / input.stq.z;
        int4 t;
        if (flags & 4) {
            int2 fixedPoint = int2(floor(uv * 16 + 1.0 / 32)) - 8;
            int2 i = fixedPoint >> 4;
            int2 f = fixedPoint & 15;
            t = (texel(i.x, i.y) * ((16 - f.x) * (16 - f.y)) + texel(i.x + 1, i.y) * (f.x * (16 - f.y)) +
                 texel(i.x, i.y + 1) * ((16 - f.x) * f.y) + texel(i.x + 1, i.y + 1) * (f.x * f.y)) >> 8;
        } else {
            int2 i = int2(floor(uv + 1.0 / 512));
            t = texel(i.x, i.y);
        }
        bool tcc = (flags & 8) != 0;
        int4 f = source;
        if (textureFunction == 0) {
            source = min((t * f) >> 7, 255);
            if (!tcc) source.a = f.a;
        } else if (textureFunction == 1) {
            source = t;
            if (!tcc) source.a = f.a;
        } else {
            source.rgb = min(((t.rgb * f.rgb) >> 7) + f.a, 255);
            source.a = !tcc ? f.a : textureFunction == 2 ? min(t.a + f.a, 255) : t.a;
        }
    }

    bool writeColor = true, writeAlpha = true, writeDepth = true;
    if (flags & 32) {
        int a = source.a, reference = int(alphaReference);
        bool passed = false;
        if (alphaFunction == 1) passed = true;
        else if (alphaFunction == 2) passed = a < reference;
        else if (alphaFunction == 3) passed = a <= reference;
        else if (alphaFunction == 4) passed = a == reference;
        else if (alphaFunction == 5) passed = a >= reference;
        else if (alphaFunction == 6) passed = a > reference;
        else if (alphaFunction == 7) passed = a != reference;
        if (!passed) {
            if (alphaFail == 0) discard;
            if (alphaFail == 1) writeDepth = false;
            if (alphaFail == 2) writeColor = false;
            if (alphaFail == 3) { writeDepth = false; writeAlpha = false; }
        }
    }

    uint stored = colorBuffer[p];
    int4 destination = unpack(stored);
    if ((flags & 64) && uint(destination.a >> 7) != ((flags >> 7) & 1)) discard;

    uint z = input.useFlatZ ? input.flatZ : min(uint(max(input.z, 0) + 1.0 / 256), depthMax);
    if (flags & 256) {
        uint old = depthBuffer[p] & depthMax;
        if (depthFunction == 0) discard;
        if (depthFunction == 2 && !(z >= old)) discard;
        if (depthFunction == 3 && !(z > old)) discard;
    }

    int3 color = source.rgb;
    if ((flags & 16) && !((flags & 2048) && source.a < 128)) {
        int destinationAlpha = (flags & 32768) ? 128 : destination.a;
        int3 zero = int3(0, 0, 0);
        int3 a = blendA == 0 ? source.rgb : blendA == 1 ? destination.rgb : zero;
        int3 b = blendB == 0 ? source.rgb : blendB == 1 ? destination.rgb : zero;
        int c = blendC == 0 ? source.a : blendC == 1 ? destinationAlpha : int(blendFix);
        int3 d = blendD == 0 ? source.rgb : blendD == 1 ? destination.rgb : zero;
        color = (((a - b) * c) >> 7) + d;
    }
    if (flags & 8192) color += ditherRows[p.y & 3][p.x & 3];
    color = (flags & 1024) ? clamp(color, 0, 255) : (color & 255);

    int alpha = source.a;
    if (flags & 4096) alpha |= 128;
    uint value = pack(int4(color, alpha));
    if (flags & 16384) value &= 0x80F8F8F8;
    uint keep = frameMask;
    if (!writeAlpha || (flags & 32768)) keep |= 0xFF000000;
    if (writeColor) colorBuffer[p] = (value & ~keep) | (stored & keep);
    if ((flags & 512) && writeDepth) depthBuffer[p] = z;
}
)hlsl";

// Mirrors the cbuffer above (HLSL packing: 16-byte rows).
struct Constants {
    uint32_t flags, frameMask, alphaFunction, alphaReference;
    uint32_t alphaFail, depthFunction, blendA, blendB;
    uint32_t blendC, blendD, blendFix, textureFunction;
    uint32_t wrapU, wrapV;
    int32_t minU, maxU;
    int32_t minV, maxV, textureWidth, textureHeight;
    uint32_t depthMax, padding[3];
    int32_t dither[16];
    int32_t originX, originY;
    float targetWidth, targetHeight;
};
// HLSL does not let a member straddle a 16-byte row, which fixes these offsets.
static_assert(offsetof(Constants, blendA) == 24);
static_assert(offsetof(Constants, blendC) == 32);
static_assert(offsetof(Constants, wrapU) == 48);
static_assert(offsetof(Constants, minV) == 64);
static_assert(offsetof(Constants, depthMax) == 80);
static_assert(offsetof(Constants, dither) == 96);
static_assert(offsetof(Constants, originX) == 160);

template <class T>
class Com {
public:
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    Com(Com&& other) noexcept : pointer_(other.pointer_) { other.pointer_ = nullptr; }
    Com& operator=(Com&& other) noexcept {
        if (this != &other) {
            reset();
            pointer_ = other.pointer_;
            other.pointer_ = nullptr;
        }
        return *this;
    }
    ~Com() { reset(); }
    void reset() {
        if (pointer_) pointer_->Release();
        pointer_ = nullptr;
    }
    T** out() {
        reset();
        return &pointer_;
    }
    T* get() const { return pointer_; }
    T* operator->() const { return pointer_; }

private:
    T* pointer_ = nullptr;
};

void check(HRESULT result, const char* what) {
    if (SUCCEEDED(result)) return;
    char code[16];
    std::snprintf(code, sizeof code, "0x%08lX", static_cast<unsigned long>(result));
    throw std::runtime_error(std::string("D3D11: ") + what + " falhou (" + code + ")");
}

struct Surface {
    Com<ID3D11Texture2D> texture, staging;
    Com<ID3D11UnorderedAccessView> view;
};

class D3D11Backend final : public Backend {
public:
    explicit D3D11Backend(bool hardware) {
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
        check(D3D11CreateDevice(nullptr, hardware ? D3D_DRIVER_TYPE_HARDWARE : D3D_DRIVER_TYPE_WARP, nullptr, 0,
                                levels, 2, D3D11_SDK_VERSION, device_.out(), nullptr, context_.out()),
              "criar o dispositivo");
        D3D11_FEATURE_DATA_D3D11_OPTIONS2 options{};
        check(device_->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS2, &options, sizeof options),
              "consultar os recursos");
        if (!options.ROVsSupported) throw std::runtime_error("D3D11: o driver não tem rasterizer ordered views");

        const Com<ID3DBlob> vertexCode = compile("vertexMain", "vs_5_0");
        const Com<ID3DBlob> pixelCode = compile("pixelMain", "ps_5_0");
        check(device_->CreateVertexShader(vertexCode->GetBufferPointer(), vertexCode->GetBufferSize(), nullptr,
                                          vertexShader_.out()), "criar o vertex shader");
        check(device_->CreatePixelShader(pixelCode->GetBufferPointer(), pixelCode->GetBufferSize(), nullptr,
                                         pixelShader_.out()), "criar o pixel shader");
        const D3D11_INPUT_ELEMENT_DESC layout[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(GpuVertex, x), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"DEPTH", 0, DXGI_FORMAT_R32_FLOAT, 0, offsetof(GpuVertex, z), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"FLATZ", 0, DXGI_FORMAT_R32_UINT, 0, offsetof(GpuVertex, flatZ), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"USEFLATZ", 0, DXGI_FORMAT_R32_UINT, 0, offsetof(GpuVertex, useFlatZ), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(GpuVertex, color), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"STQ", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(GpuVertex, s), D3D11_INPUT_PER_VERTEX_DATA, 0}};
        check(device_->CreateInputLayout(layout, 6, vertexCode->GetBufferPointer(), vertexCode->GetBufferSize(),
                                         inputLayout_.out()), "criar o input layout");

        D3D11_RASTERIZER_DESC rasterizer{};
        rasterizer.FillMode = D3D11_FILL_SOLID;
        rasterizer.CullMode = D3D11_CULL_NONE;
        rasterizer.DepthClipEnable = TRUE;
        rasterizer.ScissorEnable = TRUE;
        check(device_->CreateRasterizerState(&rasterizer, rasterizer_.out()), "criar o rasterizer");

        D3D11_BUFFER_DESC constants{};
        constants.ByteWidth = sizeof(Constants);
        constants.Usage = D3D11_USAGE_DEFAULT;
        constants.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        check(device_->CreateBuffer(&constants, nullptr, constants_.out()), "criar o buffer de constantes");
    }

    void setTarget(int width, int height, const uint32_t* color, const uint32_t* depth) override {
        if (width != width_ || height != height_) {
            width_ = width;
            height_ = height;
            create(color_);
            create(depth_);
        }
        context_->UpdateSubresource(color_.texture.get(), 0, nullptr, color, width * 4, 0);
        if (depth) context_->UpdateSubresource(depth_.texture.get(), 0, nullptr, depth, width * 4, 0);
    }

    void readTarget(uint32_t* color, uint32_t* depth) override {
        read(color_, color);
        if (depth) read(depth_, depth);
    }

    int createTexture(int width, int height, const uint32_t* rgba) override {
        D3D11_TEXTURE2D_DESC description{};
        description.Width = width;
        description.Height = height;
        description.MipLevels = 1;
        description.ArraySize = 1;
        description.Format = DXGI_FORMAT_R32_UINT;
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_IMMUTABLE;
        description.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        const D3D11_SUBRESOURCE_DATA data{rgba, static_cast<UINT>(width * 4), 0};
        Com<ID3D11Texture2D> texture;
        check(device_->CreateTexture2D(&description, &data, texture.out()), "criar uma textura");
        Com<ID3D11ShaderResourceView> view;
        check(device_->CreateShaderResourceView(texture.get(), nullptr, view.out()), "criar a view da textura");
        textures_.emplace(nextTexture_, std::move(view));
        return nextTexture_++;
    }

    void destroyTexture(int id) override { textures_.erase(id); }

    void draw(const PixelState& state, const TextureRef& texture, const GpuVertex* vertices, size_t count) override {
        Constants c{};
        c.flags = state.flags;
        c.frameMask = state.frameMask;
        c.alphaFunction = state.alphaFunction;
        c.alphaReference = state.alphaReference;
        c.alphaFail = state.alphaFail;
        c.depthFunction = state.depthFunction;
        c.blendA = state.blendA;
        c.blendB = state.blendB;
        c.blendC = state.blendC;
        c.blendD = state.blendD;
        c.blendFix = state.blendFix;
        c.textureFunction = state.textureFunction;
        c.wrapU = state.wrapU;
        c.wrapV = state.wrapV;
        c.minU = state.minU;
        c.maxU = state.maxU;
        c.minV = state.minV;
        c.maxV = state.maxV;
        c.textureWidth = state.textureWidth;
        c.textureHeight = state.textureHeight;
        c.depthMax = state.depthMax ? state.depthMax : 0xFFFFFFFFu;
        std::memcpy(c.dither, state.dither, sizeof c.dither);
        c.originX = texture.originX;
        c.originY = texture.originY;
        c.targetWidth = static_cast<float>(width_);
        c.targetHeight = static_cast<float>(height_);
        context_->UpdateSubresource(constants_.get(), 0, nullptr, &c, 0, 0);

        upload(vertices, count);
        const UINT stride = sizeof(GpuVertex), offset = 0;
        ID3D11Buffer* buffer = vertexBuffer_.get();
        context_->IASetVertexBuffers(0, 1, &buffer, &stride, &offset);
        context_->IASetInputLayout(inputLayout_.get());
        context_->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ID3D11Buffer* constants = constants_.get();
        context_->VSSetShader(vertexShader_.get(), nullptr, 0);
        context_->VSSetConstantBuffers(0, 1, &constants);
        context_->PSSetShader(pixelShader_.get(), nullptr, 0);
        context_->PSSetConstantBuffers(0, 1, &constants);
        ID3D11ShaderResourceView* image = nullptr;
        const auto found = textures_.find(texture.id);
        if (found != textures_.end()) image = found->second.get();
        context_->PSSetShaderResources(0, 1, &image);

        const D3D11_VIEWPORT viewport{0, 0, static_cast<float>(width_), static_cast<float>(height_), 0, 1};
        const D3D11_RECT scissor{state.scissor[0], state.scissor[1], state.scissor[2], state.scissor[3]};
        context_->RSSetState(rasterizer_.get());
        context_->RSSetViewports(1, &viewport);
        context_->RSSetScissorRects(1, &scissor);
        ID3D11UnorderedAccessView* views[2] = {color_.view.get(), depth_.view.get()};
        context_->OMSetRenderTargetsAndUnorderedAccessViews(0, nullptr, nullptr, 0, 2, views, nullptr);
        context_->Draw(static_cast<UINT>(count), 0);
    }

private:
    static Com<ID3DBlob> compile(const char* entry, const char* profile) {
        Com<ID3DBlob> code, errors;
        const HRESULT result = D3DCompile(kShader, std::strlen(kShader), "gs.hlsl", nullptr, nullptr, entry, profile,
                                          D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, code.out(), errors.out());
        if (FAILED(result))
            throw std::runtime_error(std::string("shader: ") +
                                     (errors.get() ? static_cast<const char*>(errors->GetBufferPointer()) : entry));
        return code;
    }

    void create(Surface& surface) {
        D3D11_TEXTURE2D_DESC description{};
        description.Width = width_;
        description.Height = height_;
        description.MipLevels = 1;
        description.ArraySize = 1;
        description.Format = DXGI_FORMAT_R32_UINT;
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_DEFAULT;
        description.BindFlags = D3D11_BIND_UNORDERED_ACCESS;
        check(device_->CreateTexture2D(&description, nullptr, surface.texture.out()), "criar o alvo");
        check(device_->CreateUnorderedAccessView(surface.texture.get(), nullptr, surface.view.out()),
              "criar a view do alvo");
        description.Usage = D3D11_USAGE_STAGING;
        description.BindFlags = 0;
        description.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        check(device_->CreateTexture2D(&description, nullptr, surface.staging.out()), "criar o buffer de leitura");
    }

    void read(Surface& surface, uint32_t* out) {
        context_->CopyResource(surface.staging.get(), surface.texture.get());
        D3D11_MAPPED_SUBRESOURCE mapped{};
        check(context_->Map(surface.staging.get(), 0, D3D11_MAP_READ, 0, &mapped), "ler o alvo");
        for (int y = 0; y < height_; ++y)
            std::memcpy(out + static_cast<size_t>(y) * width_,
                        static_cast<const uint8_t*>(mapped.pData) + static_cast<size_t>(y) * mapped.RowPitch,
                        static_cast<size_t>(width_) * 4);
        context_->Unmap(surface.staging.get(), 0);
    }

    void upload(const GpuVertex* vertices, size_t count) {
        if (count > vertexCapacity_) {
            vertexCapacity_ = count * 2 > 4096 ? count * 2 : 4096;
            D3D11_BUFFER_DESC description{};
            description.ByteWidth = static_cast<UINT>(vertexCapacity_ * sizeof(GpuVertex));
            description.Usage = D3D11_USAGE_DYNAMIC;
            description.BindFlags = D3D11_BIND_VERTEX_BUFFER;
            description.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
            check(device_->CreateBuffer(&description, nullptr, vertexBuffer_.out()), "criar o buffer de vértices");
        }
        D3D11_MAPPED_SUBRESOURCE mapped{};
        check(context_->Map(vertexBuffer_.get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "gravar vértices");
        std::memcpy(mapped.pData, vertices, count * sizeof(GpuVertex));
        context_->Unmap(vertexBuffer_.get(), 0);
    }

    Com<ID3D11Device> device_;
    Com<ID3D11DeviceContext> context_;
    Com<ID3D11VertexShader> vertexShader_;
    Com<ID3D11PixelShader> pixelShader_;
    Com<ID3D11InputLayout> inputLayout_;
    Com<ID3D11RasterizerState> rasterizer_;
    Com<ID3D11Buffer> constants_, vertexBuffer_;
    size_t vertexCapacity_ = 0;
    Surface color_, depth_;
    int width_ = 0, height_ = 0;
    std::map<int, Com<ID3D11ShaderResourceView>> textures_;
    int nextTexture_ = 0;
};

}  // namespace

std::unique_ptr<Backend> createD3D11Backend(bool hardware) { return std::make_unique<D3D11Backend>(hardware); }

}  // namespace jlh::gs
