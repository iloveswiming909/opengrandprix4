// D3D8 call-stream log (review N1, renderer pilot).
//
// Renderer functions are COM-heavy: the emulator would need a model of Direct3D 8 to verify them.
// The call stream they send to the device is the behaviour that matters, so a run with the original
// function and a run with its reconstruction, on the same fixed scene (a paused replay), must send
// identical streams. This logs it:
//
//   [d3dlog]
//   enabled=1        ; install the device thunks
//   frames=30        ; Present calls to log after the first F9 mark (then logging stops)
//
// Line format (tools/d3d_diff.py reads it):
//   F <frame>                                   at each Present inside the window
//   C <idx> <caller> <a0> <a1> ... [#<hash>]    one per device call; idx = vtable slot (0..96),
//                                               caller = return address, args as hex dwords,
//                                               hash = FNV-1a of the data pointer args point at
// Pointer arguments to fixed-size inputs (matrices, viewport, material, light, clip plane, constants,
// user-pointer vertex/index data) are logged as `*` and their bytes go into the hash, so heap
// addresses do not differ between runs; COM objects (textures, buffers, surfaces) are logged as
// `o<n>`, numbered in order of first use within the run.
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unordered_map>

#include "d3dlog.h"

extern "C" void* g_d3d_orig_tbl[97] = {};          // the device's original methods, by slot
extern "C" void __cdecl d3dlog_call(uint32_t idx, uint32_t* frame);

namespace d3dlog {
namespace {

// Per slot: argument kinds after `this`. v = value, o = COM object, p<N> = pointer to N input bytes,
// P = pointer to output (logged as `-`), u/U/c/x = special sizes (see arg_bytes).
const char* const SIG[97] = {
    "PP", "", "", "", "", "v", "P", "P", "P", "P",                                   // 0-9
    "vvo", "vvv", "v", "PP", "P", "PPvP", "vvP", "P", "vP", "P",                    // 10-19
    "vvvvvvP", "vvvvvvvP", "vvvvvP", "vvvvP", "vvvvP", "vvvvvP", "vvvvP", "vvvP",   // 20-27
    "oPvoP", "oo", "o", "oo", "P", "P", "", "", "vPvvvv", "vp64", "vP", "vp64",     // 28-39
    "p24", "P", "p68", "P", "vp104", "vP", "vv", "vP", "vp16", "vP",                // 40-49
    "vv", "vP", "", "P", "v", "v", "v", "vP", "p24", "P",                           // 50-59
    "vP", "vo", "vvP", "vvv", "P", "vPv", "vc", "vP", "v", "P",                     // 60-69
    "vvv", "vvvvv", "vvuv", "vvvvxvUv", "vvvov", "PPPv", "v", "P", "v", "vkv",      // 70-79
    "vPv", "vPP", "vPP", "vov", "vPP", "ov", "PP", "PP", "v", "P",                  // 80-89
    "v", "vkv", "vPv", "vPP", "vPP", "vPP", "v"};                                     // 90-96

FILE* g_out = nullptr;
volatile long* g_markp = nullptr;
long g_frames = 30, g_frame = -1;        // -1: waiting for the mark
CRITICAL_SECTION g_lock;
void** g_vtbl = nullptr;
std::unordered_map<uint32_t, uint32_t>* g_objs;
void (*g_log)(const char*, ...) = nullptr;

uint32_t verts_for(uint32_t prim, uint32_t count) {
    switch (prim) {
        case 1: return count;            // point list
        case 2: return 2 * count;        // line list
        case 3: return count + 1;        // line strip
        case 4: return 3 * count;        // triangle list
        case 5: case 6: return count + 2;  // strip, fan
        default: return 0;
    }
}

uint32_t fnv(uint32_t h, const void* p, uint32_t n) {
    if (!p || n > (1u << 24)) return h;
    __try {
        const uint8_t* b = (const uint8_t*)p;
        for (uint32_t i = 0; i < n; ++i) h = (h ^ b[i]) * 16777619u;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        h ^= 0xdeadbeef;
    }
    return h;
}

}  // namespace
}  // namespace d3dlog

// cdecl, called from the thunk with the stack frame [ret, this, args...]
extern "C" void __cdecl d3dlog_call(uint32_t idx, uint32_t* frame) {
    using namespace d3dlog;
    if (!g_out || idx > 96) return;
    if (g_frame < 0) {
        if (*g_markp == 0) return;
        g_frame = 0;
        fprintf(g_out, "F 0\n");
    }
    if (g_frame >= g_frames) return;
    EnterCriticalSection(&g_lock);
    const uint32_t* a = frame + 2;
    const char* sig = SIG[idx];
    char line[512];
    int k = _snprintf_s(line, sizeof line, _TRUNCATE, "C %u %08x", idx, frame[0]);
    uint32_t h = 2166136261u, nh = 0;
    for (int i = 0; sig[i]; ++i) {
        uint32_t v = a[i];
        char c = sig[i];
        if (c == 'p') {                     // p<N>: fixed-size input
            uint32_t n = (uint32_t)atoi(sig + i + 1);
            while (sig[i + 1] >= '0' && sig[i + 1] <= '9') ++i;
            h = fnv(h, (void*)(uintptr_t)v, v ? n : 0); ++nh;
            k += _snprintf_s(line + k, sizeof line - k, _TRUNCATE, v ? " *" : " 0");
            continue;
        }
        if (c == 'o') {
            uint32_t id = 0;
            if (v) {
                auto it = g_objs->find(v);
                id = it != g_objs->end() ? it->second : ((*g_objs)[v] = (uint32_t)g_objs->size() + 1);
            }
            k += _snprintf_s(line + k, sizeof line - k, _TRUNCATE, " o%u", id);
            continue;
        }
        if (c == 'P') { k += _snprintf_s(line + k, sizeof line - k, _TRUNCATE, " -"); continue; }
        uint32_t n = 0;
        if (c == 'u') n = verts_for(a[0], a[1]) * a[3];                       // DrawPrimitiveUP data
        else if (c == 'U') n = (a[1] + a[2]) * a[7];                          // DrawIndexedPrimitiveUP vertices
        else if (c == 'x') n = verts_for(a[0], a[3]) * (a[5] == 101 ? 2 : 4); // indices (D3DFMT_INDEX16 = 101)
        else if (c == 'k') n = a[i + 1] * 16;                                 // shader constants: count * 4 floats
        else if (c == 'c') n = 256 * 4;                                       // palette entries
        if (n) { h = fnv(h, (void*)(uintptr_t)v, n); ++nh; k += _snprintf_s(line + k, sizeof line - k, _TRUNCATE, " *"); continue; }
        k += _snprintf_s(line + k, sizeof line - k, _TRUNCATE, " %x", v);
    }
    if (nh) _snprintf_s(line + k, sizeof line - k, _TRUNCATE, " #%08x", h);
    fputs(line, g_out);
    fputc('\n', g_out);
    if (idx == 15) {                         // Present: next frame
        ++g_frame;
        if (g_frame < g_frames) fprintf(g_out, "F %ld\n", g_frame);
        else { fflush(g_out); if (g_log) g_log("d3dlog: %ld frames logged\n", g_frame); }
    }
    LeaveCriticalSection(&g_lock);
}

namespace d3dlog {
namespace {

// Thunk N: push N, jump to the common part, which logs and then returns into the original method
// with the caller's stack untouched (all registers and flags restored).
__declspec(naked) void d3d_common() {
    __asm {
        pushfd
        pushad
        lea eax, [esp + 40]          ; frame: [ret, this, args]
        push eax
        push dword ptr [esp + 40]    ; idx (esp moved by 4)
        call d3dlog_call
        add esp, 8
        mov eax, [esp + 36]
        mov eax, g_d3d_orig_tbl[eax * 4]
        mov [esp + 36], eax          ; the idx slot becomes the target
        popad
        popfd
        ret
    }
}
#define T(n) __declspec(naked) void t##n() { __asm push n __asm jmp d3d_common }
#define T10(d) T(d##0) T(d##1) T(d##2) T(d##3) T(d##4) T(d##5) T(d##6) T(d##7) T(d##8) T(d##9)
T(0) T(1) T(2) T(3) T(4) T(5) T(6) T(7) T(8) T(9)
T10(1) T10(2) T10(3) T10(4) T10(5) T10(6) T10(7) T10(8)
T(90) T(91) T(92) T(93) T(94) T(95) T(96)
#define R10(d) t##d##0, t##d##1, t##d##2, t##d##3, t##d##4, t##d##5, t##d##6, t##d##7, t##d##8, t##d##9
void (*const THUNKS[97])() = {t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, R10(1), R10(2), R10(3), R10(4),
                              R10(5), R10(6), R10(7), R10(8), t90, t91, t92, t93, t94, t95, t96};

void patch_device(void* dev) {
    void** vt = *(void***)dev;
    if (g_vtbl == vt) return;
    if (g_vtbl) { if (g_log) g_log("d3dlog: a second device vtable %p is not logged\n", vt); return; }
    DWORD old;
    if (!VirtualProtect(vt, 97 * 4, PAGE_READWRITE, &old)) return;
    for (int i = 0; i < 97; ++i) {
        g_d3d_orig_tbl[i] = vt[i];
        vt[i] = (void*)THUNKS[i];
    }
    VirtualProtect(vt, 97 * 4, old, &old);
    g_vtbl = vt;
    if (g_log) g_log("d3dlog: device %p vtable %p patched (97 slots)\n", dev, vt);
}

typedef HRESULT(WINAPI* CreateDeviceFn)(void*, UINT, DWORD, HWND, DWORD, void*, void**);
CreateDeviceFn g_create_device = nullptr;
HRESULT WINAPI my_create_device(void* d3d, UINT ad, DWORD type, HWND w, DWORD flags, void* pp, void** out) {
    HRESULT hr = g_create_device(d3d, ad, type, w, flags, pp, out);
    if (hr >= 0 && out && *out) patch_device(*out);
    return hr;
}

typedef void*(WINAPI* Create8Fn)(UINT);
Create8Fn g_create8 = nullptr;
void* WINAPI my_create8(UINT sdk) {
    void* d3d = g_create8(sdk);
    if (d3d && !g_create_device) {
        void** vt = *(void***)d3d;                // IDirect3D8::CreateDevice is slot 15
        DWORD old;
        if (VirtualProtect(&vt[15], 4, PAGE_READWRITE, &old)) {
            g_create_device = (CreateDeviceFn)vt[15];
            vt[15] = (void*)&my_create_device;
            VirtualProtect(&vt[15], 4, old, &old);
        }
    }
    return d3d;
}

}  // namespace

bool install(const char* dir, const char* ini, volatile long* mark, void (*log)(const char* fmt, ...)) {
    if (GetPrivateProfileIntA("d3dlog", "enabled", 0, ini) != 1) return false;
    g_log = log;
    g_markp = mark;
    g_frames = (long)GetPrivateProfileIntA("d3dlog", "frames", 30, ini);
    g_objs = new std::unordered_map<uint32_t, uint32_t>();
    InitializeCriticalSection(&g_lock);
    char path[MAX_PATH];
    _snprintf_s(path, sizeof path, _TRUNCATE, "%s\\d3dcalls.log", dir);
    if (fopen_s(&g_out, path, "w") != 0) return false;
    setvbuf(g_out, nullptr, _IOFBF, 1 << 20);
    auto* base = (uint8_t*)GetModuleHandleA(nullptr);
    auto* nt = (IMAGE_NT_HEADERS32*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    const IMAGE_DATA_DIRECTORY& dirent = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    for (auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + dirent.VirtualAddress); d->Name; ++d) {
        if (_stricmp((const char*)(base + d->Name), "d3d8.dll") != 0) continue;
        auto* slot = (IMAGE_THUNK_DATA32*)(base + d->FirstThunk);
        auto* orig = (IMAGE_THUNK_DATA32*)(base + (d->OriginalFirstThunk ? d->OriginalFirstThunk : d->FirstThunk));
        for (; slot->u1.Function; ++slot, ++orig) {
            if (IMAGE_SNAP_BY_ORDINAL32(orig->u1.Ordinal)) continue;
            auto* ibn = (IMAGE_IMPORT_BY_NAME*)(base + orig->u1.AddressOfData);
            if (strcmp((const char*)ibn->Name, "Direct3DCreate8") != 0) continue;
            DWORD old;
            VirtualProtect(&slot->u1.Function, 4, PAGE_READWRITE, &old);
            g_create8 = (Create8Fn)(uintptr_t)slot->u1.Function;
            slot->u1.Function = (DWORD)(uintptr_t)&my_create8;
            VirtualProtect(&slot->u1.Function, 4, old, &old);
            log("d3dlog: Direct3DCreate8 redirected; %ld frames after the first F9 -> %s\n", g_frames, path);
            return true;
        }
    }
    log("d3dlog: Direct3DCreate8 import not found\n");
    return false;
}

void shutdown() {
    if (g_out) { FILE* f = g_out; g_out = nullptr; fflush(f); fclose(f); }
}

}  // namespace d3dlog
