/* port/rt/bridge.h - the lifted <-> native boundary (docs/LIFT_DESIGN.md section 8).
 *
 * Two directions, both guest-register-exact and guest-x87-exact (I3: the bridges never touch
 * the FPU):
 *
 *   native -> lifted: each guest entry gets an `E_<A>` stub from GP4L_DEFINE_ENTRY which
 *   pushes the generic `C_<A>` function pointer and falls into the shared naked
 *   `gp4l_enter_native`. The push imm32 encoding clobbers NO guest register or flag.
 *
 *   lifted -> native: a lifted body calls `gp4l_ncall_at` (or `_f` when the guest reads the
 *   callee's flags afterwards, section 3 "flags after imports") with the guest esp and the
 *   native target. The real esp becomes the guest stack for the duration of the call, so
 *   cdecl/stdcall/thiscall all work with no argument count.
 *
 * Float-free C, freestanding (/Zl-clean): no CRT, no float, no x87, no volatile.
 */
#ifndef GP4_PORT_RT_BRIDGE_H
#define GP4_PORT_RT_BRIDGE_H

#include "cpu.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The thread's Cpu. A single static pointer for now; thread.c replaces or hooks TLS. */
Cpu* __cdecl gp4l_current_cpu(void);
void __cdecl gp4l_set_current_cpu(Cpu* c);

/* Zero *c and point the side stack at [side_stack_base + side_stack_size), 16-aligned.
 * eflags = 0x202 (bit 1 + IF), cc_op = CC_NONE. */
void __cdecl gp4l_init_cpu(Cpu* c, void* side_stack_base, uint32_t side_stack_size);

/* Pushfd image of the guest flags (lazy record + c->df merged in). Pure read of *c. */
uint32_t GP4L_FASTCALL gp4l_materialize_eflags(Cpu* c);

/* Shared native -> lifted entry (naked). Reached only through the entry stubs below:
 * on entry [esp] = the C_<A> function pointer, [esp+4] = the native return address.
 * Never call it directly. */
void gp4l_enter_native(void);

/* A guest entry point E_name that captures the guest CPU and runs C_fn(c, guest_esp).
 * `push offset C_fn` touches no GPR and no flag (section 8: the old `mov edx, C_fn`
 * encoding corrupted edx before capture and broke every edx-input entry). */
#if defined(_M_IX86) && defined(_MSC_VER)
#define GP4L_DEFINE_ENTRY(E_name, C_fn)          \
    __declspec(naked) void E_name(void) {        \
        __asm { push offset C_fn }               \
        __asm { jmp gp4l_enter_native }          \
    }
#else
#error "GP4L_DEFINE_ENTRY: no entry-stub backend for this target"
#endif

/* Lifted -> native call (naked, __fastcall: ecx = c, edx = guest_esp, [esp+4] = target).
 * [guest_esp] holds the guest return slot (saved and restored); the callee sees its own
 * return address there. Returns the post-call guest esp in eax. `_f` also materialises the
 * guest EFLAGS before the call and captures the callee's EFLAGS into *c on return. */
uint32_t GP4L_FASTCALL gp4l_ncall_at(Cpu* c, uint32_t guest_esp, uint32_t target);
uint32_t GP4L_FASTCALL gp4l_ncall_at_f(Cpu* c, uint32_t guest_esp, uint32_t target);

#ifdef __cplusplus
}  /* extern "C" */
#endif

#endif /* GP4_PORT_RT_BRIDGE_H */
