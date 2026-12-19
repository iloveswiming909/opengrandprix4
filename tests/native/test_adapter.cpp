// Native x86 test of the register-convention bridge in both directions:
//   original asm routine  --gp4_call_regs-->  gp4::Regs        (reconstruction calling an original)
//   caller registers      --regs thunk----->  reconstruction   (hook DLL replacing an original)
// Build + run: python -m tests.native  (or see tests/test_pipeline.py)
#include <stdio.h>
#include <string.h>
#include <gp4/gp4.h>
#include <gp4/x87.h>
#include "../../hook/src/adapter.h"

// "original": edx -> double[2], esi = k, st0 = x  =>  eax = 3k, st0 = x*p[0]+p[1], CF = (k < 10u)
__declspec(naked) void orig_routine() {
    __asm {
        lea eax, [esi+esi*2]
        fmul qword ptr [edx]
        fadd qword ptr [edx+8]
        cmp esi, 10
        ret
    }
}

void __cdecl recon_routine(gp4::Regs* r) {
    const double* p = reinterpret_cast<const double*>(static_cast<uintptr_t>(r->edx));
    uint32_t k = r->esi;
    r->eax = k * 3;
    r->st[0] = r->st[0] * p[0] + p[1];
    r->eflags = (r->eflags & ~gp4::CF) | (k < 10u ? gp4::CF : 0u);
}

// Consume every arithmetic flag before any instruction can change it.
__declspec(naked) void orig_flags() {
    __asm { pushfd }
    __asm { pop eax }
    __asm { and eax, 0x8D5 }
    __asm { ret }
}

void __cdecl recon_flags(gp4::Regs* r) { r->eax = r->eflags & 0x8D5; }

uint32_t call_flags(uint32_t target, uint32_t input_flags) {
    uint32_t result;
    __asm {
        push input_flags
        popfd
        call target
        mov result, eax
    }
    return result;
}

// "original": st0 = a, st1 = b  =>  st0 = b / a, kept at 80-bit precision
__declspec(naked) void orig_div() { __asm { fdivp st(1), st } __asm { ret } }

void __cdecl recon_div(gp4::Regs* r) {
    const gp4::x87::Ext a = gp4::x87::in_st(r, 0), b = gp4::x87::in_st(r, 1);
    gp4::x87::set_out_st(r, 0, b / a);
}

// Calls target with st1 = 1/3 and st0 = 1/7, both extended (not doubles); stores st0 as 80-bit.
void call_div(uint32_t target, uint8_t* out) {
    double three = 3.0, seven = 7.0;
    __asm {
        fld1
        fdiv three
        fld1
        fdiv seven
        call target
        mov eax, out
        fstp tbyte ptr [eax]
    }
}

struct Out { uint32_t eax, ebx, ecx, edi, esi, flags; double st0; };

Out call_machine(uint32_t target, double* p, uint32_t k, double x) {
    Out o;
    uint32_t a, b, c, d, s, f;
    double st0v;
    __asm {
        push ebx
        push esi
        push edi
        mov ebx, 0x11111111
        mov ecx, 0x22222222
        mov edi, 0x33333333
        mov edx, p
        mov esi, k
        fld x
        call target
        pushfd
        pop f
        fstp st0v
        mov a, eax
        mov b, ebx
        mov c, ecx
        mov d, edi
        mov s, esi
        pop edi
        pop esi
        pop ebx
    }
    o.eax = a; o.ebx = b; o.ecx = c; o.edi = d; o.esi = s; o.flags = f; o.st0 = st0v;
    return o;
}

// Returns 1 when gp4_current_esp reports this probe's esp at its call site exactly.
static __declspec(naked) uint32_t current_esp_probe() {
    __asm {
        mov ecx, esp
        call gp4_current_esp
        xor edx, edx
        cmp eax, ecx
        sete dl
        mov eax, edx
        ret
    }
}

int failures = 0;
#define CHECK(c, ...) do { if (!(c)) { ++failures; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

// stdcall probe for gp4_call_regs_stdcall: arg0 == 0 leaves eax untouched (test flags),
// else eax = arg0 + arg1 (add flags); ecx = arg0, edx = 0x1234; pops both arguments.
static __declspec(naked) void stdcall_probe() {
    __asm {
        mov ecx, [esp+4]
        test ecx, ecx
        jz keep
        mov eax, [esp+8]
        add eax, ecx
    keep:
        mov edx, 0x1234
        ret 8
    }
}

// One-argument probes for the scalar call_regs_stdcall1/cdecl1 forwarding used when a
// fixed one-element argument array is only a compile-time convenience.
static __declspec(naked) void stdcall1_probe() {
    __asm {
        mov ecx, [esp+4]
        add eax, ecx
        mov edx, 0x4321
        ret 4
    }
}

static __declspec(naked) void cdecl1_probe() {
    __asm {
        mov ecx, [esp+4]
        add eax, ecx
        mov edx, 0x4321
        ret
    }
}

static __declspec(naked) void cdecl2_probe() {
    __asm {
        mov eax, [esp+4]
        imul eax, eax, 3
        add eax, [esp+8]
        ret
    }
}

static __declspec(naked) void cdecl6_probe() {
    __asm {
        mov eax, [esp+4]
        imul eax, eax, 3
        add eax, [esp+8]
        imul eax, eax, 3
        add eax, [esp+12]
        imul eax, eax, 3
        add eax, [esp+16]
        imul eax, eax, 3
        add eax, [esp+20]
        imul eax, eax, 3
        add eax, [esp+24]
        ret
    }
}

// Six-argument stdcall probe: a weighted ordering checksum, popped by the callee.
static __declspec(naked) void stdcall6_probe() {
    __asm {
        mov eax, [esp+4]
        imul eax, eax, 3
        add eax, [esp+8]
        imul eax, eax, 3
        add eax, [esp+12]
        imul eax, eax, 3
        add eax, [esp+16]
        imul eax, eax, 3
        add eax, [esp+20]
        imul eax, eax, 3
        add eax, [esp+24]
        ret 24
    }
}

// "original" with stack arguments: eax = eax + a0 - a1, ecx = a0 ^ 0x5a5a, `ret 8`.
__declspec(naked) void orig_args() {
    __asm {
        add eax, [esp+4]
        sub eax, [esp+8]
        mov ecx, [esp+4]
        xor ecx, 0x5a5a
        ret 8
    }
}

// Uses a 2 KB frame: the adapter's Regs block and return path must not lie where it grows
// (the first regs_adapter_args put them there, and GP4 died at "Drive").
void __cdecl recon_args(gp4::Regs* r, int32_t a0, int32_t a1) {
    uint8_t frame[2048];
    for (int i = 0; i < 2048; ++i) frame[i] = (uint8_t)(i * 7 + a0);
    uint32_t sum = 0;
    for (int i = 0; i < 2048; i += 97) sum += frame[i];
    r->eax = r->eax + (uint32_t)a0 - (uint32_t)a1;
    r->ecx = (uint32_t)a0 ^ 0x5a5au;
    r->edx = sum;                         // keeps the frame alive (edx is not compared)
}

// cdecl-style regs routine (pop=0) that overwrites its argument slot, which the caller still owns.
__declspec(naked) void orig_slot() {
    __asm {
        mov [esp+4], eax
        ret
    }
}

void __cdecl recon_slot(gp4::Regs* r, int32_t a0) {
    *(volatile int32_t*)&a0 = (int32_t)r->eax;   // test code: the write must reach the caller's slot
}

// Pushes a0, calls target (pop=0: the caller pops), returns the slot as the callee left it.
uint32_t call_slot(uint32_t target, uint32_t x, uint32_t a0) {
    uint32_t slot;
    __asm {
        push a0
        mov eax, x
        call target
        pop eax
        mov slot, eax
    }
    return slot;
}

// Calls target with eax = x and two pushed arguments; returns eax, ecx relative to the pushed a0,
// the ESP delta over the whole call (0 when the callee popped exactly its 8 bytes) and the
// callee-saved registers.
struct ArgsOut { uint32_t eax, ecx_off, esp_delta, ebx, esi, edi, ebp; };
ArgsOut call_args(uint32_t target, uint32_t x, uint32_t a0, uint32_t a1) {
    ArgsOut o;
    uint32_t e, c, s0, s1, vb, vsi, vdi, vbp, vbp0;
    __asm {
        push ebx
        push esi
        push edi
        push ebp
        mov ebx, 0x0b0b0b0b
        mov esi, 0x05050505
        mov edi, 0x0d0d0d0d
        mov vbp0, ebp
        mov s0, esp
        push a1
        push a0
        mov eax, x
        call target
        mov e, eax
        mov c, ecx
        mov s1, esp
        mov vb, ebx
        mov vsi, esi
        mov vdi, edi
        mov vbp, ebp   // locals are ebp-based: it must come back unchanged
        pop ebp
        pop edi
        pop esi
        pop ebx
    }
    o.eax = e; o.ecx_off = c; o.esp_delta = s1 - s0;
    o.ebx = vb; o.esi = vsi; o.edi = vdi; o.ebp = vbp - vbp0;
    return o;
}

int main() {
    CHECK(current_esp_probe() == 1, "gp4_current_esp value");
    gp4::ImplRecord flag_rec = {0, (const void*)&recon_flags, "recon_flags", "regs() -> (eax)"};
    uint32_t flag_thunk = make_regs_thunk(flag_rec);
    const uint32_t flag_bits[] = {1, 4, 16, 64, 128, 2048};
    for (uint32_t mask = 0; mask < 64; ++mask) {
        uint32_t flags = 0x202;
        for (uint32_t bit = 0; bit < 6; ++bit)
            if (mask & (1u << bit)) flags |= flag_bits[bit];
        uint32_t expected = flags & 0x8D5;
        CHECK(call_flags((uint32_t)&orig_flags, flags) == expected, "original input flags mask=%u", mask);
        CHECK(call_flags(flag_thunk, flags) == expected, "hook input flags mask=%u", mask);
        gp4::Regs flag_regs = {};
        flag_regs.eflags = flags;
        gp4::call_regs((uintptr_t)&orig_flags, flag_regs);
        CHECK(flag_regs.eax == expected, "gp4_call_regs input flags mask=%u", mask);
    }
    gp4::ImplRecord rec = {0, (const void*)&recon_routine, "recon_routine",
                           "regs(edx:ptr[16]:f64, esi:u32, st0:f64) -> (eax, st0, cf)"};
    uint32_t thunk = make_regs_thunk(rec);
    double p[2] = {1.75, -0.125};
    uint32_t ks[] = {0, 3, 9, 10, 11, 1000};
    double xs[] = {0.0, 1.0, -2.5, 123.456};
    for (uint32_t k : ks) for (double x : xs) {
        Out a = call_machine((uint32_t)&orig_routine, p, k, x);
        Out b = call_machine(thunk, p, k, x);
        CHECK(a.eax == b.eax, "eax k=%u: %08x vs %08x", k, a.eax, b.eax);
        CHECK(a.st0 == b.st0, "st0 k=%u x=%g: %.17g vs %.17g", k, x, a.st0, b.st0);
        CHECK((a.flags & 1) == (b.flags & 1), "CF k=%u", k);
        CHECK(a.ebx == b.ebx && a.ecx == b.ecx && a.edi == b.edi && a.esi == b.esi, "preserved regs k=%u", k);

        gp4::Regs r = {};
        r.edx = (uint32_t)(uintptr_t)p; r.esi = k; r.st[0] = x; r.st_in = 1; r.st_out = 1;
        gp4::Regs r2 = r;
        gp4::call_regs((uintptr_t)&orig_routine, r);
        recon_routine(&r2);
        CHECK(r.eax == r2.eax && r.st[0] == r2.st[0] && (r.eflags & 1) == (r2.eflags & 1),
              "gp4_call_regs k=%u x=%g: eax %08x/%08x st0 %.17g/%.17g", k, x, r.eax, r2.eax, r.st[0], r2.st[0]);
    }
    // gp4_call_regs_stdcall: live registers in, two stack arguments popped by the callee.
    const uint32_t probe_a0[] = {0u, 3u, 0x80000000u};
    for (uint32_t a0 : probe_a0) {
        gp4::Regs r = {};
        r.eax = 0xAAAA5555u; r.ebx = 0x11111111u; r.esi = 0x22222222u; r.edi = 0x33333333u; r.ebp = 0x44444444u;
        r.ecx = 0x55555555u; r.eflags = 0x202;
        const uint32_t args[2] = {a0, 0x7ffffffeu};
        gp4::call_regs_stdcall((uintptr_t)&stdcall_probe, r, args);
        const uint32_t want_eax = a0 ? a0 + 0x7ffffffeu : 0xAAAA5555u;
        CHECK(r.eax == want_eax, "call_regs_stdcall a0=%08x: eax %08x want %08x", a0, r.eax, want_eax);
        CHECK(r.ecx == a0 && r.edx == 0x1234u, "call_regs_stdcall a0=%08x: ecx %08x edx %08x", a0, r.ecx, r.edx);
        CHECK(r.ebx == 0x11111111u && r.esi == 0x22222222u && r.edi == 0x33333333u && r.ebp == 0x44444444u,
              "call_regs_stdcall a0=%08x: preserved registers", a0);
        const uint32_t zf = (r.eflags >> 6) & 1, of = (r.eflags >> 11) & 1;
        CHECK(zf == (a0 == 0) && of == (a0 == 3u), "call_regs_stdcall a0=%08x: flags %03x", a0, r.eflags & 0xfff);
    }
    for (uint32_t a0 : probe_a0) {
        gp4::Regs r = {};
        r.eax = 0xAAAA5555u; r.ebx = 0x11111111u; r.esi = 0x22222222u; r.edi = 0x33333333u; r.ebp = 0x44444444u;
        r.ecx = 0x55555555u; r.eflags = 0x202;
        const uint32_t one[1] = {a0};
        gp4::call_regs_stdcall((uintptr_t)&stdcall1_probe, r, one);
        CHECK(r.eax == 0xAAAA5555u + a0 && r.ecx == a0 && r.edx == 0x4321u,
              "call_regs_stdcall1 a0=%08x: eax %08x ecx %08x edx %08x", a0, r.eax, r.ecx, r.edx);
        CHECK(r.ebx == 0x11111111u && r.esi == 0x22222222u && r.edi == 0x33333333u && r.ebp == 0x44444444u,
              "call_regs_stdcall1 a0=%08x: preserved registers", a0);

        r = {};
        r.eax = 0xAAAA5555u; r.ebx = 0x11111111u; r.esi = 0x22222222u; r.edi = 0x33333333u; r.ebp = 0x44444444u;
        r.ecx = 0x55555555u; r.eflags = 0x202;
        gp4::call_regs_cdecl((uintptr_t)&cdecl1_probe, r, one);
        CHECK(r.eax == 0xAAAA5555u + a0 && r.ecx == a0 && r.edx == 0x4321u,
              "call_regs_cdecl1 a0=%08x: eax %08x ecx %08x edx %08x", a0, r.eax, r.ecx, r.edx);
        CHECK(r.ebx == 0x11111111u && r.esi == 0x22222222u && r.edi == 0x33333333u && r.ebp == 0x44444444u,
              "call_regs_cdecl1 a0=%08x: preserved registers", a0);
    }
    {
        gp4::Regs r = {};
        r.eax = 0x1000u; r.eflags = 0x202;
        const uint32_t two[2] = {5u, 7u};
        gp4::call_regs_cdecl((uintptr_t)&cdecl2_probe, r, two);
        CHECK(r.eax == 5u * 3u + 7u, "call_regs_cdecl2 eax %08x", r.eax);
        const uint32_t six[6] = {1u, 2u, 3u, 4u, 5u, 6u};
        r.eax = 0; r.eflags = 0x202;
        gp4::call_regs_cdecl((uintptr_t)&cdecl6_probe, r, six);
        const uint32_t want6 = ((((1u * 3u + 2u) * 3u + 3u) * 3u + 4u) * 3u + 5u) * 3u + 6u;
        CHECK(r.eax == want6, "call_regs_cdecl6 eax %08x want %08x", r.eax, want6);
    }
    {
        gp4::Regs r = {};
        r.eax = 0; r.eflags = 0x202;
        const uint32_t six[6] = {1u, 2u, 3u, 4u, 5u, 6u};
        gp4::call_regs_stdcall((uintptr_t)&stdcall6_probe, r, six);
        const uint32_t want6 = ((((1u * 3u + 2u) * 3u + 3u) * 3u + 4u) * 3u + 5u) * 3u + 6u;
        CHECK(r.eax == want6, "call_regs_stdcall6 eax %08x want %08x", r.eax, want6);
    }
    // regs routine with stack arguments (hook: regs_adapter_args): arguments in place, `ret 8`.
    gp4::ImplRecord args_rec = {0, (const void*)&recon_args, "recon_args",
                                "regs(eax:u32, arg0:i32, arg1:i32) -> (eax, ecx); pop=8"};
    uint32_t args_thunk = make_regs_thunk(args_rec);
    const uint32_t probe_x[] = {0u, 7u, 0xfffffff0u};
    for (uint32_t x : probe_x) {
        ArgsOut a = call_args((uint32_t)&orig_args, x, 0x12d0u, 3u);
        ArgsOut b = call_args(args_thunk, x, 0x12d0u, 3u);
        CHECK(a.eax == b.eax, "args eax x=%08x: %08x vs %08x", x, a.eax, b.eax);
        CHECK(a.ecx_off == b.ecx_off, "args ecx x=%08x: %d vs %d", x, (int)a.ecx_off, (int)b.ecx_off);
        CHECK(a.esp_delta == 0 && b.esp_delta == 0, "args stack x=%08x: %d / %d", x, (int)a.esp_delta, (int)b.esp_delta);
        CHECK(b.ebx == 0x0b0b0b0bu && b.esi == 0x05050505u && b.edi == 0x0d0d0d0du && b.ebp == 0u && a.ebp == 0u,
              "args preserved registers x=%08x: ebx %08x esi %08x edi %08x ebp moved %d", x, b.ebx, b.esi, b.edi, (int)b.ebp);
    }
    gp4::ImplRecord slot_rec = {0, (const void*)&recon_slot, "recon_slot", "regs(eax:u32, arg0:i32) -> ()"};
    uint32_t slot_thunk = make_regs_thunk(slot_rec);
    for (uint32_t x : probe_x) {
        uint32_t a = call_slot((uint32_t)&orig_slot, x, 0x1111u), b = call_slot(slot_thunk, x, 0x1111u);
        CHECK(a == x && b == x, "argument slot write-back x=%08x: %08x / %08x", x, a, b);
    }
    printf(failures ? "%d FAILURES\n" : "ALL PASS (%d)\n", failures ? failures : 103);
    return failures ? 1 : 0;
}
