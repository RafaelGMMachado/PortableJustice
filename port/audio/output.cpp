#define INITGUID
#include <windows.h>
#include <audioclient.h>
#include <mmdeviceapi.h>

#include <thread>
#include <utility>
#include <vector>

#include "mixer.hpp"
#include "output.hpp"

namespace jlh::audio {
namespace {

using Render = std::function<void(size_t, int16_t*)>;

template <class T> class Com {
public:
    ~Com() { if (it_) it_->Release(); }
    T** to() { return &it_; }
    void** raw() { return reinterpret_cast<void**>(&it_); }
    T* operator->() const { return it_; }

private:
    T* it_ = nullptr;
};

// Toca no dispositivo padrão até ele falhar ou ser tirado.
void play(const Render& render) {
    Com<IMMDeviceEnumerator> devices;
    Com<IMMDevice> device;
    Com<IAudioClient> client;
    Com<IAudioRenderClient> buffer;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL, IID_IMMDeviceEnumerator, devices.raw()))) return;
    if (FAILED(devices->GetDefaultAudioEndpoint(eRender, eConsole, device.to()))) return;
    if (FAILED(device->Activate(IID_IAudioClient, CLSCTX_ALL, nullptr, client.raw()))) return;
    WAVEFORMATEX format{WAVE_FORMAT_PCM, 2, kRate, kRate * 4, 4, 16, 0};
    constexpr DWORD kFlags = AUDCLNT_STREAMFLAGS_EVENTCALLBACK | 0x80000000 | 0x08000000;  // o Windows converte o formato, com boa qualidade
    if (FAILED(client->Initialize(AUDCLNT_SHAREMODE_SHARED, kFlags, 400000, 0, &format, nullptr))) return;  // 40 ms
    const HANDLE ready = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    UINT32 size = 0;
    if (SUCCEEDED(client->SetEventHandle(ready)) && SUCCEEDED(client->GetBufferSize(&size)) && SUCCEEDED(client->GetService(IID_IAudioRenderClient, buffer.raw())) &&
        SUCCEEDED(client->Start())) {
        for (;;) {
            UINT32 waiting = 0;
            BYTE* out = nullptr;
            if (FAILED(client->GetCurrentPadding(&waiting))) break;
            if (const UINT32 room = size - waiting) {
                if (FAILED(buffer->GetBuffer(room, &out))) break;
                render(room, reinterpret_cast<int16_t*>(out));
                if (FAILED(buffer->ReleaseBuffer(room, 0))) break;
            }
            if (WaitForSingleObject(ready, 1000) != WAIT_OBJECT_0) break;
        }
        client->Stop();
    }
    CloseHandle(ready);
}

void run(const Render& render) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    std::vector<int16_t> discarded(kRate / 100 * 2);
    for (;;) {
        play(render);
        // Sem dispositivo: o tempo do som segue andando, e daqui a um segundo tenta de novo.
        for (int i = 0; i < 100; ++i) Sleep(10), render(discarded.size() / 2, discarded.data());
    }
}

}  // namespace

void startOutput(Render render) { std::thread(run, std::move(render)).detach(); }

}  // namespace jlh::audio
