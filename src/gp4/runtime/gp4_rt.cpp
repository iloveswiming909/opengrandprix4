// gp4_rt.cpp - registry bounds and gp4_call_regs. Linked into BOTH the emulator
// test DLL and the in-game hook DLL. (CRT shims for the freestanding test DLL
// live in gp4_freestanding.cpp.)
#include <gp4/gp4.h>

// ---------------------------------------------------------------- registry bounds
extern "C" __declspec(allocate(".gp4reg$a")) const gp4::ImplRecord gp4_impl_begin = {0, nullptr, nullptr, nullptr};
extern "C" __declspec(allocate(".gp4reg$z")) const gp4::ImplRecord gp4_impl_end = {0, nullptr, nullptr, nullptr};

// ---------------------------------------------------------------- calling original asm routines
// void gp4_call_regs(uint32_t addr, gp4::Regs* r)
// Loads r's GPRs and r->st_in x87 values (80-bit from st_xin where st_xin_mask
// says so), calls addr, stores GPRs, EFLAGS and r->st_out x87 values back (both
// as doubles in st[] and at full precision in st_xout[], st_xout_mask set). The callee must not pop stack arguments (true for
// register-convention routines).
extern "C" __declspec(naked) void __cdecl gp4_call_regs(uint32_t, gp4::Regs*) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        push eax                   // [esp] = r
        mov dword ptr [eax+0x10C], 0   // st_xout_mask: filled below
        mov ecx, [eax+0x60]        // st_in
    in_loop:
        test ecx, ecx
        jz in_done
        dec ecx
        bt dword ptr [eax+0x108], ecx  // st_xin_mask bit k: 80-bit input
        jc in_ext
        fld qword ptr [eax+0x20+ecx*8]
        jmp in_loop
    in_ext:
        lea edx, [ecx+ecx*4]
        fld tbyte ptr [eax+0x68+edx*2] // st_xin[k]
        jmp in_loop
    in_done:
        push dword ptr [esp+24]    // [esp] = target, [esp+4] = r
        push dword ptr [eax+0x1C]  // input EFLAGS (routines that consume CF/ZF from the caller)
        popfd                      // nothing below touches flags before the call
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp]
        pushfd                     // [esp] = flags, [esp+4] = target, [esp+8] = r
        xchg eax, [esp+8]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]   // eflags
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        mov ecx, [esp+4]
        mov [eax], ecx
        mov ecx, [eax+0x64]        // st_out
        xor edx, edx
    out_loop:
        cmp edx, ecx
        jge out_done
        fld st(0)
        fstp qword ptr [eax+0x20+edx*8]
        push edx
        lea edx, [edx+edx*4]
        fstp tbyte ptr [eax+0xB8+edx*2] // st_xout[k]: the value at full precision
        pop edx
        bts dword ptr [eax+0x10C], edx
        inc edx
        jmp out_loop
    out_done:
        add esp, 8
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

// void gp4_call_regs_stdcall(uint32_t addr, gp4::Regs* r, const uint32_t* args, uint32_t n)
// Like gp4_call_regs (GPRs and EFLAGS in, GPRs and EFLAGS out; no x87), but first pushes the n
// dwords args[0..n-1] as stack arguments (args[0] nearest the return address) for a callee that
// pops them itself (stdcall: 'ret 4*n'). Used where an original hand-written routine calls a
// stdcall routine with live registers (eax already set, say) and keeps the registers it returns.
// No static state: the target is staged in the dword just below the arguments, which
// 'call dword ptr [esp-4]' reads before it pushes the return address over it.
extern "C" __declspec(naked) void __cdecl gp4_call_regs_stdcall(uint32_t, gp4::Regs*, const uint32_t*, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: args now at +32, n at +36
        mov ecx, [esp+36]          // n
        mov edx, [esp+32]          // args
    push_loop:
        test ecx, ecx
        jz pushed
        dec ecx
        push dword ptr [edx+ecx*4] // last argument first
        jmp push_loop
    pushed:
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments (no push/pop from here on)
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        pushfd                     // the callee popped its arguments: [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_stdcall1(uint32_t, gp4::Regs*, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r
        push dword ptr [esp+32]    // arg0
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments (no push/pop from here on)
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        pushfd                     // the callee popped its argument: [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

// Scalar stdcall forwarding for N = 2..6. The x86 cdecl ABI already lays the scalar
// arguments out contiguously in ascending memory order, so each noinline boundary can pass
// &arg0 without materialising the caller's fixed array in one of the reconstruction's
// incoming argument slots (the 0x0045bcc0 failure). N = 1 is the naked fast path above;
// larger/irregular calls keep the generic counted form.
extern "C" __declspec(noinline) void __cdecl gp4_call_regs_stdcall2(uint32_t addr, gp4::Regs* r, uint32_t arg0, uint32_t) {
    gp4_call_regs_stdcall(addr, r, &arg0, 2);
}
extern "C" __declspec(noinline) void __cdecl gp4_call_regs_stdcall3(uint32_t addr, gp4::Regs* r, uint32_t arg0, uint32_t, uint32_t) {
    gp4_call_regs_stdcall(addr, r, &arg0, 3);
}
extern "C" __declspec(noinline) void __cdecl gp4_call_regs_stdcall4(uint32_t addr, gp4::Regs* r, uint32_t arg0, uint32_t, uint32_t, uint32_t) {
    gp4_call_regs_stdcall(addr, r, &arg0, 4);
}
extern "C" __declspec(noinline) void __cdecl gp4_call_regs_stdcall5(uint32_t addr, gp4::Regs* r, uint32_t arg0, uint32_t, uint32_t, uint32_t, uint32_t) {
    gp4_call_regs_stdcall(addr, r, &arg0, 5);
}
extern "C" __declspec(noinline) void __cdecl gp4_call_regs_stdcall6(uint32_t addr, gp4::Regs* r, uint32_t arg0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    gp4_call_regs_stdcall(addr, r, &arg0, 6);
}

extern "C" __declspec(naked) uint32_t __cdecl gp4_current_esp() {
    __asm {
        lea eax, [esp+4]             // the caller's esp before this call pushed its return address
        ret
    }
}

// The frame base of the function that calls this naked routine (the reconstruction build keeps
// frame pointers with /Oy-). GP4_REGS_ARG_SLOT uses it to reach incoming stack arguments.
extern "C" __declspec(naked) uint32_t __cdecl gp4_frame_base() {
    __asm {
        mov eax, ebp
        ret
    }
}

// gp4_call_regs_cdecl<N>(uint32_t addr, gp4::Regs* r, uint32_t arg0, ...), N = 1..15
// Like gp4_call_regs_stdcall, for a cdecl callee that leaves its N stack arguments for the caller
// to remove ('ret', not 'ret 4*N'): the arguments are dropped with 'lea esp, [esp+4*N]', which
// leaves the callee's EFLAGS intact. One stub per N so the count is an immediate (no register is
// free after the call and no static state is used). Generated text: production 1, wave 1
// checkpoint (workers b04, b08, b12, b19 deferred on its absence).

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl1(uint32_t, gp4::Regs*, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+32]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+4]          // drop the 1 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl2(uint32_t, gp4::Regs*, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+36]
        push dword ptr [esp+36]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+8]          // drop the 2 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl3(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+40]
        push dword ptr [esp+40]
        push dword ptr [esp+40]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+12]          // drop the 3 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl4(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+44]
        push dword ptr [esp+44]
        push dword ptr [esp+44]
        push dword ptr [esp+44]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+16]          // drop the 4 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl5(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+48]
        push dword ptr [esp+48]
        push dword ptr [esp+48]
        push dword ptr [esp+48]
        push dword ptr [esp+48]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+20]          // drop the 5 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl6(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+52]
        push dword ptr [esp+52]
        push dword ptr [esp+52]
        push dword ptr [esp+52]
        push dword ptr [esp+52]
        push dword ptr [esp+52]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+24]          // drop the 6 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl7(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+56]
        push dword ptr [esp+56]
        push dword ptr [esp+56]
        push dword ptr [esp+56]
        push dword ptr [esp+56]
        push dword ptr [esp+56]
        push dword ptr [esp+56]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+28]          // drop the 7 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl8(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+60]
        push dword ptr [esp+60]
        push dword ptr [esp+60]
        push dword ptr [esp+60]
        push dword ptr [esp+60]
        push dword ptr [esp+60]
        push dword ptr [esp+60]
        push dword ptr [esp+60]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+32]          // drop the 8 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl9(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [esp+64]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+36]          // drop the 9 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl10(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [esp+68]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+40]          // drop the 10 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl11(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [esp+72]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+44]          // drop the 11 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl12(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [esp+76]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+48]          // drop the 12 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl13(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [esp+80]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+52]          // drop the 13 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl14(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [esp+84]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+56]          // drop the 14 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

extern "C" __declspec(naked) void __cdecl gp4_call_regs_cdecl15(uint32_t, gp4::Regs*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov eax, [esp+24]          // r
        mov ebx, [esp+20]          // addr
        push eax                   // [esp] = r: arg0 now at +32
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [esp+88]
        push dword ptr [eax+0x1C]
        popfd                      // input EFLAGS; nothing below writes flags before the call
        mov [esp-4], ebx           // target, just below the arguments
        mov ebx, [eax+4]
        mov ecx, [eax+8]
        mov edx, [eax+12]
        mov esi, [eax+16]
        mov edi, [eax+20]
        mov ebp, [eax+24]
        mov eax, [eax]
        call dword ptr [esp-4]
        lea esp, [esp+60]          // drop the 15 argument(s); flags untouched
        pushfd                     // [esp] = flags, [esp+4] = r
        xchg eax, [esp+4]          // eax = r, slot = callee's eax
        pop dword ptr [eax+0x1C]
        mov [eax+4], ebx
        mov [eax+8], ecx
        mov [eax+12], edx
        mov [eax+16], esi
        mov [eax+20], edi
        mov [eax+24], ebp
        pop ecx                    // callee's eax
        mov [eax], ecx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
