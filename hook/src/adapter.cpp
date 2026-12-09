// adapter.cpp - bridges hand-written-asm register conventions to reconstructions
// written as `void __cdecl fn(gp4::Regs*)`. Used by the hook DLL; unit-tested by
// tests/native/test_adapter.cpp.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "adapter.h"

void (__cdecl* g_adapter_trace)(uint32_t addr, const uint32_t* frame) = nullptr;

namespace {
struct HookInfo {
    const void* impl;   // void __cdecl impl(gp4::Regs*[, arg0, ...])
    int32_t st_in;
    int32_t st_out;
    int32_t pop;        // bytes of stack arguments the original pops (`ret pop`); regs_adapter_args only
    uint32_t addr;      // the original's address (for g_adapter_trace)
    int32_t slots;      // argument dwords (regs_adapter_args): 1 per argN, 2 for 64-bit types
};

// entry: [esp] = HookInfo*, [esp+4] = caller's return address; machine state = original inputs
__declspec(naked) void regs_adapter() {
    __asm {
        lea esp, [esp-0x110]        // gp4::Regs; preserve incoming EFLAGS before saving them
        mov [esp+0x00], eax
        mov [esp+0x04], ebx
        mov [esp+0x08], ecx
        mov [esp+0x0C], edx
        mov [esp+0x10], esi
        mov [esp+0x14], edi
        mov [esp+0x18], ebp
        pushfd
        pop dword ptr [esp+0x1C]
        mov eax, [esp+0x110]         // HookInfo*
        mov ecx, [eax+4]             // st_in: pop x87 inputs into Regs.st[0..] and st_xin[0..]
        xor edx, edx
        mov dword ptr [esp+0x108], 0 // st_xin_mask
        mov dword ptr [esp+0x10C], 0 // st_xout_mask
    l_in:
        cmp edx, ecx
        jge d_in
        fld st(0)
        fstp qword ptr [esp+0x20+edx*8]
        lea ebx, [edx+edx*4]
        fstp tbyte ptr [esp+0x68+ebx*2]  // full precision copy
        bts dword ptr [esp+0x108], edx
        inc edx
        jmp l_in
    d_in:
        mov [esp+0x60], ecx
        mov ecx, [eax+8]
        mov [esp+0x64], ecx
        mov ecx, esp
        push ecx
        call dword ptr [eax]
        add esp, 4
        mov eax, [esp+0x110]
        mov ecx, [eax+8]             // st_out: push st[n-1] .. st[0] (80-bit where st_xout_mask says)
    l_out:
        test ecx, ecx
        jz d_out
        dec ecx
        bt dword ptr [esp+0x10C], ecx
        jc l_ext
        fld qword ptr [esp+0x20+ecx*8]
        jmp l_out
    l_ext:
        lea edx, [ecx+ecx*4]
        fld tbyte ptr [esp+0xB8+edx*2]
        jmp l_out
    d_out:
        push dword ptr [esp+0x1C]
        popfd
        mov ebx, [esp+0x04]
        mov ecx, [esp+0x08]
        mov edx, [esp+0x0C]
        mov esi, [esp+0x10]
        mov edi, [esp+0x14]
        mov ebp, [esp+0x18]
        mov eax, [esp+0x00]
        lea esp, [esp+0x114]         // Regs + HookInfo* (lea: must not touch the restored flags)
        ret
    }
}

// For routines with stack arguments ("regs(..., arg0:...) -> (...); pop=N"). The reconstruction is
// `void __cdecl impl(gp4::Regs*, arg0, ...)`. Its own frame grows below the call, so the Regs block
// cannot sit there: the `slots` argument dwords are copied below the Regs block, impl is called on
// the copy, and the copy is written back afterwards (a callee may change its argument slots, which
// a caller that does not pop them can read). On the way out the return address is put back `pop`
// bytes higher, so the caller sees `ret pop`.
// (An earlier version left the arguments in place and put Regs* in the return-address slot: impl's
// frame then grew over the Regs block and the saved return address, and the game died at "Drive".)
// entry: [esp] = HookInfo*, [esp+4] = caller's return address, [esp+8] = arg0 ...
// frame (ebx = esp after the lea): +0x000 Regs, +0x110 scratch, +0x114 HookInfo* / final esp,
// +0x118 HookInfo* slot, +0x11C caller's return address, +0x120 arg0 ...
__declspec(naked) void regs_adapter_args() {
    __asm {
        lea esp, [esp-0x118]
        mov [esp+0x00], eax
        mov [esp+0x04], ebx
        mov [esp+0x08], ecx
        mov [esp+0x0C], edx
        mov [esp+0x10], esi
        mov [esp+0x14], edi
        mov [esp+0x18], ebp
        pushfd
        pop dword ptr [esp+0x1C]
        mov eax, [esp+0x118]         // HookInfo*
        mov [esp+0x114], eax
        mov ecx, [eax+4]             // st_in
        xor edx, edx
        mov dword ptr [esp+0x108], 0
        mov dword ptr [esp+0x10C], 0
    l_in:
        cmp edx, ecx
        jge d_in
        fld st(0)
        fstp qword ptr [esp+0x20+edx*8]
        lea ebx, [edx+edx*4]
        fstp tbyte ptr [esp+0x68+ebx*2]
        bts dword ptr [esp+0x108], edx
        inc edx
        jmp l_in
    d_in:
        mov [esp+0x60], ecx
        mov ecx, [eax+8]
        mov [esp+0x64], ecx
        mov ecx, g_adapter_trace     // optional trace (hook DLL): frame as laid out above
        test ecx, ecx
        jz no_trace
        mov edx, esp
        push edx
        push dword ptr [eax+16]
        call ecx
        add esp, 8
        mov eax, [esp+0x114]
    no_trace:
        mov ebx, esp                 // frame base; callee-saved across the cdecl call
        mov ecx, [eax+20]            // slots: argument dwords
    l_arg:                           // push arg[slots-1] .. arg[0] below the Regs block
        test ecx, ecx
        jz d_arg
        dec ecx
        push dword ptr [ebx+0x120+ecx*4]
        jmp l_arg
    d_arg:
        push ebx                     // Regs*
        call dword ptr [eax]
        mov eax, [ebx+0x114]         // HookInfo*
        mov ecx, [eax+20]
    l_back:                          // write the (possibly changed) argument slots back
        test ecx, ecx
        jz d_back
        dec ecx
        mov edx, [esp+4+ecx*4]
        mov [ebx+0x120+ecx*4], edx
        jmp l_back
    d_back:
        mov esp, ebx
        mov ecx, [esp+0x11C]         // caller's return address
        mov [esp+0x110], ecx
        mov ecx, [eax+8]             // st_out
    l_out:
        test ecx, ecx
        jz d_out
        dec ecx
        bt dword ptr [esp+0x10C], ecx
        jc l_ext
        fld qword ptr [esp+0x20+ecx*8]
        jmp l_out
    l_ext:
        lea edx, [ecx+ecx*4]
        fld tbyte ptr [esp+0xB8+edx*2]
        jmp l_out
    d_out:
        mov ecx, [eax+12]            // pop
        mov edx, [esp+0x110]
        mov [esp+0x11C+ecx], edx     // return address, `pop` bytes above its old slot
        lea edx, [esp+0x11C+ecx]
        mov [esp+0x114], edx         // final esp
        push dword ptr [esp+0x1C]
        popfd
        mov ebx, [esp+0x04]
        mov ecx, [esp+0x08]
        mov edx, [esp+0x0C]
        mov esi, [esp+0x10]
        mov edi, [esp+0x14]
        mov ebp, [esp+0x18]
        mov eax, [esp+0x00]
        mov esp, [esp+0x114]         // mov: the restored flags stay
        ret
    }
}

uint8_t* g_thunks = nullptr;
size_t g_thunk_used = 0;

}  // namespace

uint32_t make_regs_thunk(const gp4::ImplRecord& r) {
    // "regs(... st0:..., st1:...) -> (eax, st0)": count st inputs / outputs from the spec
    const char* spec = r.spec;
    const char* arrow = strstr(spec, "->");
    int st_in = 0, st_out = 0;
    for (const char* p = spec; p && *p && p < arrow; ++p)
        if (p[0] == 's' && p[1] == 't' && p[2] >= '0' && p[2] <= '7' && p[3] == ':') ++st_in;
    for (const char* p = arrow; p && *p && *p != ';'; ++p)
        if (p[0] == 's' && p[1] == 't' && p[2] >= '0' && p[2] <= '7') ++st_out;
    if (!g_thunks) g_thunks = (uint8_t*)VirtualAlloc(nullptr, 1 << 20, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    // stack arguments ("argN:TYPE" before the arrow) or "pop=N": the argument-copying adapter
    bool args = false;
    int32_t slots = 0;
    for (const char* p = spec; p && *p && p < arrow; ++p)
        if (p[0] == 'a' && p[1] == 'r' && p[2] == 'g' && p[3] >= '0' && p[3] <= '9' && (p == spec || p[-1] == ' ' || p[-1] == '(')) {
            args = true;
            const char* ty = strchr(p, ':');
            slots += (ty && (strncmp(ty + 1, "f64", 3) == 0 || strncmp(ty + 1, "i64", 3) == 0 || strncmp(ty + 1, "u64", 3) == 0)) ? 2 : 1;
        }
    const char* pp = strstr(spec, "pop=");
    int32_t pop = pp ? (int32_t)strtol(pp + 4, nullptr, 0) : 0;
    HookInfo* info = new HookInfo{r.impl, st_in, st_out, pop, r.addr, slots};
    void (*adapter)() = (args || pop) ? regs_adapter_args : regs_adapter;
    uint8_t* t = g_thunks + g_thunk_used;
    t[0] = 0x68;                                   // push imm32 (HookInfo*)
    uint32_t v = (uint32_t)info;
    memcpy(t + 1, &v, 4);
    t[5] = 0xE9;                                   // jmp regs_adapter
    int32_t rel = (int32_t)((uint32_t)adapter - ((uint32_t)t + 10));
    memcpy(t + 6, &rel, 4);
    g_thunk_used += 16;
    return (uint32_t)t;
}

