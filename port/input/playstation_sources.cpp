// Os controles de PlayStation, lidos por HID numa thread própria: abrir e escrever num aparelho pode demorar, e o jogo não espera.
#include "controllers.hpp"
#include "playstation.hpp"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <cwctype>
#include <iterator>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#endif

namespace jlh::input {

#ifdef _WIN32

namespace {

struct Pad {
    std::wstring path;
    int id = 0;
    SonyModel model = SonyModel::none;
    bool bluetooth = false, ready = false;  // `ready`: já mandou um relatório
    size_t longest = 0;                     // do relatório de saída: o Windows recusa um mais curto
    HANDLE file = INVALID_HANDLE_VALUE;
    OVERLAPPED reading = {}, writing = {};
    uint8_t report[1024] = {};
    XInputPad state;
    bool small = false, sent = true;
    uint8_t big = 0, sequence = 0;

    ~Pad() {
        if (file != INVALID_HANDLE_VALUE) {
            DWORD count;
            CancelIo(file);  // os dois pedidos escrevem neste objeto: só some depois que acabarem
            for (OVERLAPPED* one : {&reading, &writing})
                if (one->hEvent) GetOverlappedResult(file, one, &count, TRUE);
            CloseHandle(file);
        }
        for (OVERLAPPED* one : {&reading, &writing})
            if (one->hEvent) CloseHandle(one->hEvent);
    }
};

std::mutex g_lock;  // da lista e do que muda em cada um; só a thread daqui põe e tira
std::vector<std::unique_ptr<Pad>> g_pads;
HANDLE g_wake;
int g_scans;  // quantas procuras faltam: logo depois do aviso o aparelho pode ainda não abrir

size_t output_length(HANDLE file) {
    struct Caps { USHORT usage, page, input, output, rest[60]; };
    static const HMODULE hid = LoadLibraryA("hid.dll");
    const auto find = [](const char* name) { return reinterpret_cast<void*>(GetProcAddress(hid, name)); };
    static const auto open = reinterpret_cast<BOOLEAN(WINAPI*)(HANDLE, void**)>(find("HidD_GetPreparsedData"));
    static const auto read = reinterpret_cast<LONG(WINAPI*)(void*, Caps*)>(find("HidP_GetCaps"));
    static const auto close = reinterpret_cast<BOOLEAN(WINAPI*)(void*)>(find("HidD_FreePreparsedData"));
    void* data = nullptr;
    Caps caps = {};
    if (!open || !read || !close || !open(file, &data)) return 0;
    read(data, &caps);
    close(data);
    return caps.output;
}

bool listen(Pad& pad) {
    if (ReadFile(pad.file, pad.report, sizeof pad.report, nullptr, &pad.reading) || GetLastError() == ERROR_IO_PENDING) return true;
    pad.reading.Internal = 0, SetEvent(pad.reading.hEvent);  // o pedido nem começou: ninguém deve esperar por ele (~Pad)
    return false;
}

void scan() {
    UINT count = 0;
    GetRawInputDeviceList(nullptr, &count, sizeof(RAWINPUTDEVICELIST));
    std::vector<RAWINPUTDEVICELIST> all(count + 8);
    count = static_cast<UINT>(all.size());
    count = GetRawInputDeviceList(all.data(), &count, sizeof(RAWINPUTDEVICELIST));
    if (count == ~0u) return;
    all.resize(count);
    for (const RAWINPUTDEVICELIST& one : all) {
        if (one.dwType != RIM_TYPEHID) continue;
        RID_DEVICE_INFO info = {};
        info.cbSize = sizeof info;
        UINT size = sizeof info;
        if (static_cast<int>(GetRawInputDeviceInfoW(one.hDevice, RIDI_DEVICEINFO, &info, &size)) <= 0) continue;
        const SonyModel model = sony_model(info.hid.dwVendorId, info.hid.dwProductId);
        if (model == SonyModel::none || info.hid.usUsagePage != 1 || info.hid.usUsage != 5) continue;
        wchar_t path[512] = {};
        size = static_cast<UINT>(std::size(path)) - 1;
        if (static_cast<int>(GetRawInputDeviceInfoW(one.hDevice, RIDI_DEVICENAME, path, &size)) <= 0) continue;
        if (std::any_of(g_pads.begin(), g_pads.end(), [&](const auto& pad) { return pad->path == path; })) continue;

        auto pad = std::make_unique<Pad>();
        pad->path = path, pad->model = model;
        std::wstring lower = path;
        for (wchar_t& c : lower) c = static_cast<wchar_t>(std::towlower(c));
        pad->bluetooth = lower.find(L"{00001124-") != std::wstring::npos;  // o serviço HID do Bluetooth
        for (const DWORD access : {GENERIC_READ | GENERIC_WRITE, GENERIC_READ})
            if (pad->file == INVALID_HANDLE_VALUE) pad->file = CreateFileW(path, access, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
        if (pad->file == INVALID_HANDLE_VALUE) continue;  // outro programa o tem só para si
        pad->longest = output_length(pad->file);
        pad->reading.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!listen(*pad)) {
            CloseHandle(std::exchange(pad->reading.hEvent, nullptr));
            continue;
        }
        pad->writing.hEvent = CreateEventW(nullptr, TRUE, TRUE, nullptr);
        static int next = 100;
        pad->id = next++;
        const std::lock_guard hold(g_lock);
        g_pads.push_back(std::move(pad));
    }
}

void send(Pad& pad) {
    if (WaitForSingleObject(pad.writing.hEvent, 0) != WAIT_OBJECT_0) return;  // o anterior ainda não saiu
    std::vector<uint8_t> report;
    {
        const std::lock_guard hold(g_lock);
        if (std::exchange(pad.sent, true)) return;
        report = sony_rumble(pad.model, pad.bluetooth, pad.small, pad.big, pad.sequence++);
    }
    static uint8_t buffers[16][1024];  // a escrita continua depois daqui
    uint8_t* const out = buffers[pad.id % 16];
    std::fill_n(out, sizeof buffers[0], uint8_t{0});
    std::copy(report.begin(), report.end(), out);
    if (!WriteFile(pad.file, out, static_cast<DWORD>(std::clamp(pad.longest, report.size(), sizeof buffers[0])), nullptr, &pad.writing) && GetLastError() != ERROR_IO_PENDING)
        SetEvent(pad.writing.hEvent);
}

DWORD WINAPI run(void*) {
    for (ULONGLONG due = 0;;) {
        bool search = GetTickCount64() >= due;
        {
            const std::lock_guard hold(g_lock);
            search = search && g_scans > 0 && g_scans--;
        }
        if (search) scan(), due = GetTickCount64() + 500;
        std::vector<HANDLE> events = {g_wake};
        for (const auto& pad : g_pads)
            if (events.size() < MAXIMUM_WAIT_OBJECTS) events.push_back(pad->reading.hEvent);
        WaitForMultipleObjects(static_cast<DWORD>(events.size()), events.data(), FALSE, 500);
        for (size_t i = 0; i < g_pads.size();) {
            Pad& pad = *g_pads[i];
            DWORD count = 0;
            bool here = true;
            if (GetOverlappedResult(pad.file, &pad.reading, &count, FALSE)) {
                {
                    const std::lock_guard hold(g_lock);
                    pad.ready |= read_sony_report(pad.model, pad.bluetooth, pad.report, count, pad.state);
                }
                here = listen(pad);
            } else here = GetLastError() == ERROR_IO_INCOMPLETE;
            if (here) {
                send(pad), ++i;
                continue;
            }
            std::unique_ptr<Pad> gone;
            const std::lock_guard hold(g_lock);
            gone = std::move(g_pads[i]);
            g_pads.erase(g_pads.begin() + static_cast<ptrdiff_t>(i));
        }
    }
}

}  // namespace

void find_sony() {
    static const bool started = [] {
        g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (const HANDLE thread = CreateThread(nullptr, 0, run, nullptr, 0, nullptr)) CloseHandle(thread);
        return true;
    }();
    (void)started;
    {
        const std::lock_guard hold(g_lock);
        g_scans = 4;
    }
    SetEvent(g_wake);
}

void poll_sony(std::vector<Controller>& out) {
    const std::lock_guard hold(g_lock);
    for (const auto& pad : g_pads)
        if (pad->ready) out.push_back({pad->id, Device::playstation, pad->state});
}

void vibrate_sony(int id, bool small, uint8_t big) {
    {
        const std::lock_guard hold(g_lock);
        for (const auto& pad : g_pads)
            if (pad->id == id) pad->small = small, pad->big = big, pad->sent = false;
    }
    if (g_wake) SetEvent(g_wake);
}

#else

void find_sony() {}
void poll_sony(std::vector<Controller>&) {}
void vibrate_sony(int, bool, uint8_t) {}

#endif

// Perguntar ao XInput por um controle que não existe é lento: as vagas vazias só são vistas de vez em quando.
std::vector<Controller> poll_controllers() {
    static bool there[4];
    static unsigned count = 0;
    if (count == 0) find_sony();
    const bool all = count++ % 60 == 0;
    std::vector<Controller> out;
    for (int i = 0; i < 4; ++i) {
        XInputPad pad;
        if ((there[i] || i == 0 || all) && (there[i] = poll_xinput(i, pad))) out.push_back({i, Device::xbox, pad});
    }
    poll_sony(out);
    return out;
}

void controllers_changed() { find_sony(); }

void vibrate(int id, bool small, uint8_t big) {
    if (id >= 100) vibrate_sony(id, small, big);
    else if (id >= 0) vibrate_xinput(id, small, big);
}

}  // namespace jlh::input
