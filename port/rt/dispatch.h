/* port/rt/dispatch.h - indirect control flow, one dispatcher keyed on the guest address
 * (docs/LIFT_DESIGN.md section 7).
 *
 * g_dispatch_idx covers GP4's code range 0x401000-0x5f0000 with a uint16 index per guest
 * byte: 0 = miss, 1..16383 -> g_dispatch_fns[idx] (the generic C_<A> entry). Targets outside
 * the range are native pointers (IAT values, COM vtable slots, GetProcAddress results) and go
 * to gp4l_ncall_at. An in-range miss goes to the miss handler (the fatal dispatcher-miss
 * report, I1) or traps when none is set.
 *
 * Float-free C, freestanding (/Zl-clean).
 */
#ifndef GP4_PORT_RT_DISPATCH_H
#define GP4_PORT_RT_DISPATCH_H

#include "cpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GP4L_CODE_LO 0x00401000u
#define GP4L_CODE_HI 0x005F0000u
#define GP4L_CODE_SPAN (GP4L_CODE_HI - GP4L_CODE_LO)          /* 0x1EF000 */
#define GP4L_MAX_DISPATCH_ENTRIES 16384u                      /* indices 1..16383; 0 = miss */

extern uint16_t g_dispatch_idx[GP4L_CODE_SPAN];               /* .bss, ~3.96 MB */
extern gp4l_cfn g_dispatch_fns[GP4L_MAX_DISPATCH_ENTRIES];

void      __cdecl gp4l_dispatch_reset(void);
/* Register guest_va -> fn. Returns 1 on success (re-registering an existing va updates fn),
 * 0 when the va is out of range, fn is NULL or the table is full. */
int       __cdecl gp4l_dispatch_register(uint32_t guest_va, gp4l_cfn fn);
/* The registered C_<A> for guest_va, or NULL. */
gp4l_cfn  __cdecl gp4l_dispatch_lookup(uint32_t guest_va);
/* Called on an in-range dispatch miss (esp = the call's guest esp, target = the missed va);
 * its return value is the new guest esp, like any dispatched C_<A>. */
typedef uint32_t (GP4L_FASTCALL* gp4l_miss_fn)(Cpu* c, uint32_t esp, uint32_t target);
void      __cdecl gp4l_dispatch_set_miss_handler(gp4l_miss_fn fn);

/* The lifted `call/jmp [target]` sites: dispatch an in-range guest va, ncall a native
 * pointer. Both return the post-call guest esp. */
uint32_t  GP4L_FASTCALL gp4l_icall(Cpu* c, uint32_t esp, uint32_t target);
uint32_t  GP4L_FASTCALL gp4l_ijmp(Cpu* c, uint32_t esp, uint32_t target);

#ifdef __cplusplus
}  /* extern "C" */
#endif

#endif /* GP4_PORT_RT_DISPATCH_H */
