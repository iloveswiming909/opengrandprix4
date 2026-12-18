/* tests/native/test_lift_bridge.cpp - port/rt/bridge.c + dispatch.c end-to-end (D5).
 *
 * Checks (docs/LIFT_DESIGN.md item 4):
 *   1. an 8-deep 80-bit x87 stack survives E_ -> lifted -> gp4l_ncall_at -> native -> back
 *   2. 4-deep native/lifted nesting reuses one side stack, strictly below the outer frame
 *   3. stdcall ret N fixes esp in both directions
 *   4. the E_ entry captures edx and all 7 GPRs + EFLAGS (the zero-clobber regression)
 *   5. gp4l_ncall_at_f flag capture + gp4l_icall/gp4l_ijmp dispatch and the miss handler
 *
 * The C_* functions below play the role of lifted bodies: they receive (Cpu* c, guest_esp)
 * __fastcall, write a guest return pc at [esp-4-argbytes] before calling the bridge, and
 * exit like a guest `ret`: ret_to = *esp, ret_slot = esp, return esp + 4 + argbytes.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "../../port/rt/cpu.h"
#include "../../port/rt/flags_lazy.h"
#include "../../port/rt/bridge.h"
#include "../../port/rt/dispatch.h"

static int g_fails;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL %d: %s\n", __LINE__, #cond); ++g_fails; } } while (0)

__declspec(align(16)) static uint8_t side_buf[0x8000];
__declspec(align(16)) static uint8_t gstk[0x4000];
static Cpu cpu;

/* ---------------------------------------------------------------- check 1: x87 ------- */

static int __cdecl x87_passthrough_native(void)
{
    return 0x515;                       /* integer work only: the FPU must stay untouched */
}

static uint32_t g_ncall_post, g_ncall_g, g_slot_ok = 1;

static uint32_t GP4L_FASTCALL C_x87_passthrough(Cpu* c, uint32_t esp)
{
    uint32_t g = esp - 4, post;
    MEM32(g) = 0x004DC0DEu;             /* guest return pc for the simulated `call` */
    post = gp4l_ncall_at(c, g, (uint32_t)(uintptr_t)&x87_passthrough_native);
    g_ncall_g = g;
    g_ncall_post = post;
    g_slot_ok &= (MEM32(g) == 0x004DC0DEu);   /* bridge must restore the guest ret slot */
    c->ret_to = MEM32(esp);             /* guest `ret` */
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_x87_passthrough, C_x87_passthrough)

__declspec(naked) static void fill_x87(void)
{
    __asm {
        sub esp, 4
        fldpi
        fldl2e
        fldl2t
        fldlg2
        fldln2
        mov dword ptr [esp], 3          /* st0 = 1/3 (80-bit; no 64-bit-exact form) */
        fild dword ptr [esp]
        fld1
        fdiv st, st(1)
        fstp st(1)
        mov dword ptr [esp], 7          /* st0 = 1/7 */
        fild dword ptr [esp]
        fld1
        fdiv st, st(1)
        fstp st(1)
        mov dword ptr [esp], 11         /* st0 = 1/11 */
        fild dword ptr [esp]
        fld1
        fdiv st, st(1)
        fstp st(1)
        add esp, 4
        ret
    }
}

static uint8_t fpu_img0[112], fpu_img1[112];   /* FNSAVE is 28-byte env + 80-byte regs */

static int fpu_same(const uint8_t* a, const uint8_t* b)
{
    return memcmp(a, b, 2) == 0                 /* control word   */
        && memcmp(a + 4, b + 4, 2) == 0         /* status word    */
        && memcmp(a + 8, b + 8, 2) == 0         /* tag word       */
        && memcmp(a + 28, b + 28, 80) == 0;     /* ST0..ST7       */
}

static void check_x87(void)
{
    fill_x87();
    __asm { lea eax, fpu_img0 }
    __asm { fnsave [eax] }
    __asm { frstor [eax] }
    ((void (__cdecl*)(void))&E_x87_passthrough)();
    __asm { lea eax, fpu_img1 }
    __asm { fnsave [eax] }
    __asm { frstor [eax] }
    CHECK(fpu_same(fpu_img0, fpu_img1));
    CHECK(g_ncall_post == g_ncall_g + 4);       /* cdecl callee: esp = g + 4 */
    CHECK(g_slot_ok);
    CHECK(cpu.eax == 0x515u);
}

/* ------------------------------------------------------- check 2: nested side stack --- */

static uint32_t g_sps[8];
static int __cdecl nest_native(int depth);

static uint32_t GP4L_FASTCALL C_nest(Cpu* c, uint32_t esp)
{
    uint32_t depth = MEM32(esp + 4), g, post;
    g_sps[depth] = c->host_sp;
    if (depth) {
        g = esp - 8;                            /* guest call frame: ret pc + 1 arg */
        MEM32(g) = 0x4D0000u + depth;
        MEM32(g + 4) = depth - 1;
        post = gp4l_ncall_at(c, g, (uint32_t)(uintptr_t)&nest_native);
        g_slot_ok &= (MEM32(g) == 0x4D0000u + depth);
        c->eax = c->eax * 4u + 1u;              /* accumulate: 1 -> 5 -> 21 -> 85 -> 341 */
        (void)post;
    } else {
        c->eax = 1;
    }
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_nest, C_nest)

static int __cdecl nest_native(int depth)
{
    return ((int (__cdecl*)(int))&E_nest)(depth);
}

static void check_nesting(void)
{
    uint32_t base = (uint32_t)(uintptr_t)side_buf;
    uint32_t top = base + (uint32_t)sizeof(side_buf);
    uint32_t initial = cpu.host_sp;
    int eax = ((int (__cdecl*)(int))&E_nest)(4);
    int d;
    CHECK(eax == 341);
    CHECK(cpu.host_sp == initial);
    for (d = 0; d <= 4; d++) {
        CHECK(g_sps[d] >= base && g_sps[d] < top);
        if (d)
            CHECK(g_sps[d] > g_sps[d - 1]);     /* outer level ran on a higher frame */
    }
    CHECK(g_slot_ok);
}

/* ------------------------------------------------------------ check 3: stdcall -------- */

static int __stdcall stdcall_4args(int a, int b, int c3, int d)
{
    return a + b * 3 + c3 * 5 + d * 7;
}

static uint32_t g_std_post, g_std_g;

static uint32_t GP4L_FASTCALL C_call_std4(Cpu* c, uint32_t esp)
{
    uint32_t g = esp - 20;                      /* ret pc + 4 args */
    MEM32(g) = 0x5A5A0001u;
    MEM32(g + 4) = 7;
    MEM32(g + 8) = 11;
    MEM32(g + 12) = 13;
    MEM32(g + 16) = 17;
    g_std_g = g;
    g_std_post = gp4l_ncall_at(c, g, (uint32_t)(uintptr_t)&stdcall_4args);
    g_slot_ok &= (MEM32(g) == 0x5A5A0001u);
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_call_std4, C_call_std4)

static uint32_t GP4L_FASTCALL C_stdcall_3args(Cpu* c, uint32_t esp)
{
    c->eax = MEM32(esp + 4) + MEM32(esp + 8) + MEM32(esp + 12);
    c->ret_to = MEM32(esp);                     /* guest `ret 12` */
    c->ret_slot = esp;
    return esp + 4 + 12;
}
GP4L_DEFINE_ENTRY(E_stdcall_3args, C_stdcall_3args)

static uint32_t g_before, g_after, g_sum;
__declspec(naked) static void call_std3_asm(void)
{
    __asm {
        mov eax, esp
        mov g_before, eax
        push 30
        push 20
        push 10
        call E_stdcall_3args
        mov g_sum, eax
        mov ecx, esp
        mov g_after, ecx
        ret
    }
}

static void check_stdcall(void)
{
    ((void (__cdecl*)(void))&E_call_std4)();
    CHECK(g_std_post == g_std_g + 4 + 16);      /* callee's ret 16 cleaned the 4 args */
    CHECK(cpu.eax == 7u + 11u * 3u + 13u * 5u + 17u * 7u);
    call_std3_asm();
    CHECK(g_after == g_before);                 /* lifted `ret 12` balanced the args */
    CHECK(g_sum == 60u);
    CHECK(g_slot_ok);
}

/* ------------------------------------------- check 4: register + flags capture --------- */

#define PAT_EAX 0x11223344u
#define PAT_ECX 0x22334455u
#define PAT_EDX 0x33445566u
#define PAT_EBX 0x44556677u
#define PAT_EBP 0x55667788u
#define PAT_ESI 0x66778899u
#define PAT_EDI 0x778899AAu

#define NEW_EAX 0x0BADBEEFu
#define NEW_ECX 0x0DEC0DE2u
#define NEW_EDX 0x5EEDF00Du

static uint32_t g_in[7], g_in_flags, g_out[7], g_out_flags;

static uint32_t GP4L_FASTCALL C_capture_regs(Cpu* c, uint32_t esp)
{
    g_in[0] = c->eax; g_in[1] = c->ecx; g_in[2] = c->edx; g_in[3] = c->ebx;
    g_in[4] = c->ebp; g_in[5] = c->esi; g_in[6] = c->edi;
    g_in_flags = gp4l_eflags(c);
    c->eax = NEW_EAX; c->ecx = NEW_ECX; c->edx = NEW_EDX;
    gp4l_cc_set(c, CC_SUB32, 5u, 7u);           /* lazy record: flags of `sub 5, 7` */
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_capture_regs, C_capture_regs)

__declspec(naked) static void run_capture(void)
{
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        push 0A87h                 /* bit1 | IF | CF | PF | SF | OF (ZF = AF = DF = 0) */
        popfd
        mov eax, PAT_EAX
        mov ecx, PAT_ECX
        mov edx, PAT_EDX
        mov ebx, PAT_EBX
        mov ebp, PAT_EBP
        mov esi, PAT_ESI
        mov edi, PAT_EDI
        call E_capture_regs
        mov g_out[0], eax
        mov g_out[4], ecx
        mov g_out[8], edx
        mov g_out[12], ebx
        mov g_out[16], ebp
        mov g_out[20], esi
        mov g_out[24], edi
        pushfd
        pop eax
        mov g_out_flags, eax
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

static void check_regs(void)
{
    const uint32_t pats[7] = { PAT_EAX, PAT_ECX, PAT_EDX, PAT_EBX, PAT_EBP, PAT_ESI, PAT_EDI };
    int i;
    run_capture();
    for (i = 0; i < 7; i++)
        CHECK(g_in[i] == pats[i]);
    CHECK((g_in_flags & GP4L_ARITH) == 0x885u);           /* CF|PF|SF|OF reached *c */
    CHECK((g_in_flags & GP4L_DF) == 0 && cpu.df == 0);
    CHECK(cpu.cc_op == CC_SUB32);                         /* lazy record survives the exit */
    CHECK(g_out[0] == NEW_EAX && g_out[1] == NEW_ECX && g_out[2] == NEW_EDX);
    CHECK(g_out[3] == PAT_EBX && g_out[4] == PAT_EBP &&   /* preserved regs round-trip */
          g_out[5] == PAT_ESI && g_out[6] == PAT_EDI);
    CHECK((g_out_flags & GP4L_ARITH) == gp4l_cc_compute(CC_SUB32, 5u, 7u));
}

/* ------------------------------------------------- check 5: _f flags + dispatch -------- */

__declspec(naked) static void flag_native(void)
{
    __asm {
        mov eax, 7
        sub eax, 9                       /* leaves CF|AF|SF, result -2 in eax */
        ret
    }
}

static uint32_t g_f_flags, g_f_ccop, g_f_eax, g_f_post;

static uint32_t GP4L_FASTCALL C_call_f(Cpu* c, uint32_t esp)
{
    uint32_t g = esp - 4;
    MEM32(g) = 0x4D600001u;
    g_f_post = gp4l_ncall_at_f(c, g, (uint32_t)(uintptr_t)&flag_native);
    g_slot_ok &= (MEM32(g) == 0x4D600001u);
    g_f_flags = c->eflags;
    g_f_ccop = c->cc_op;
    g_f_eax = c->eax;
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_call_f, C_call_f)

static int g_icall_registered, g_icall_miss;
static uint32_t g_miss_target, g_icall_post;

/* A genuinely native target: outside the guest code range the test exe occupies. */
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentProcessId(void);

static uint32_t GP4L_FASTCALL C_dispatched(Cpu* c, uint32_t esp)
{
    ++g_icall_registered;
    c->eax = 0x2Au;
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
static uint32_t GP4L_FASTCALL miss_handler(Cpu* c, uint32_t esp, uint32_t target)
{
    ++g_icall_miss;
    g_miss_target = target;
    c->eax = 0x1234u;
    return esp + 4;                      /* emulate a normal cdecl return */
}

static uint32_t GP4L_FASTCALL C_icall_registered(Cpu* c, uint32_t esp)
{
    uint32_t g = esp - 4;
    MEM32(g) = 0x4D700001u;
    g_icall_post = gp4l_icall(c, g, 0x00416708u);
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_icall_registered, C_icall_registered)

static uint32_t GP4L_FASTCALL C_icall_miss(Cpu* c, uint32_t esp)
{
    uint32_t g = esp - 4, post;
    MEM32(g) = 0x4D700002u;
    post = gp4l_icall(c, g, 0x00416709u);
    g_icall_post = post;
    esp = post;                          /* the miss consumed the call; continue at post */
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_icall_miss, C_icall_miss)

static uint32_t GP4L_FASTCALL C_icall_native(Cpu* c, uint32_t esp)
{
    uint32_t g = esp - 4;
    MEM32(g) = 0x4D700003u;
    /* out-of-range va -> gp4l_ncall_at -> real stdcall callee (0 args, ret 0) */
    g_icall_post = gp4l_icall(c, g, (uint32_t)(uintptr_t)&GetCurrentProcessId);
    g_slot_ok &= (MEM32(g) == 0x4D700003u);
    c->ret_to = MEM32(esp);
    c->ret_slot = esp;
    return esp + 4;
}
GP4L_DEFINE_ENTRY(E_icall_native, C_icall_native)

static uint32_t GP4L_FASTCALL C_ijmp(Cpu* c, uint32_t esp)
{
    return gp4l_ijmp(c, esp, 0x00416708u);   /* tail dispatch: C_dispatched does the ret */
}
GP4L_DEFINE_ENTRY(E_ijmp, C_ijmp)

static void check_dispatch(void)
{
    gp4l_dispatch_reset();
    gp4l_dispatch_set_miss_handler(&miss_handler);
    CHECK(gp4l_dispatch_register(0x00416708u, &C_dispatched) == 1);
    CHECK(gp4l_dispatch_lookup(0x00416708u) == &C_dispatched);
    CHECK(gp4l_dispatch_lookup(0x00416709u) == (gp4l_cfn)0);
    CHECK(gp4l_dispatch_lookup(0x00001000u) == (gp4l_cfn)0);

    /* _f variant: native EFLAGS captured into *c */
    ((void (__cdecl*)(void))&E_call_f)();
    CHECK(g_f_post != 0);
    CHECK(g_f_ccop == 0u);                                       /* CC_NONE */
    CHECK((g_f_flags & GP4L_ARITH) == gp4l_cc_compute(CC_SUB32, 7u, 9u));
    CHECK(g_f_eax == 0xFFFFFFFEu);
    CHECK(g_slot_ok);

    /* registered guest va -> the C_<A> entry */
    ((void (__cdecl*)(void))&E_icall_registered)();
    CHECK(g_icall_registered == 1);
    CHECK(cpu.eax == 0x2Au);

    /* unregistered guest va -> miss handler */
    ((void (__cdecl*)(void))&E_icall_miss)();
    CHECK(g_icall_miss == 1 && g_miss_target == 0x00416709u);
    CHECK(cpu.eax == 0x1234u);

    /* native pointer outside the code range -> gp4l_ncall_at */
    ((void (__cdecl*)(void))&E_icall_native)();
    CHECK(cpu.eax == GetCurrentProcessId());
    CHECK(g_icall_miss == 1);                         /* not a dispatch miss */
    CHECK(g_slot_ok);

    /* ijmp: tail dispatch to the registered va */
    ((void (__cdecl*)(void))&E_ijmp)();
    CHECK(g_icall_registered == 2);
    CHECK(cpu.eax == 0x2Au);

    gp4l_dispatch_reset();
    CHECK(gp4l_dispatch_lookup(0x00416708u) == (gp4l_cfn)0);
}

int main(void)
{
    gp4l_init_cpu(&cpu, side_buf, sizeof(side_buf));
    gp4l_set_current_cpu(&cpu);
    check_x87();
    check_nesting();
    check_stdcall();
    check_regs();
    check_dispatch();
    if (g_fails) {
        printf("%d CHECK(S) FAILED\n", g_fails);
        return 1;
    }
    printf("ALL PASS\n");
    return 0;
}
