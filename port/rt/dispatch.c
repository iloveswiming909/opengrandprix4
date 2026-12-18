/* port/rt/dispatch.c - the guest-address-keyed dispatcher (docs/LIFT_DESIGN.md section 7).
 *
 * Freestanding (/Zl): no CRT, no float, no x87, no volatile (I3). The reset walks the list of
 * registered vas rather than clearing 3.96 MB of index table.
 */
#include "dispatch.h"
#include "bridge.h"

uint16_t g_dispatch_idx[GP4L_CODE_SPAN];
gp4l_cfn g_dispatch_fns[GP4L_MAX_DISPATCH_ENTRIES];
static uint32_t g_dispatch_vas[GP4L_MAX_DISPATCH_ENTRIES];   /* slot order of registration */
static uint32_t g_dispatch_n;
static gp4l_miss_fn g_miss;

void __cdecl gp4l_dispatch_reset(void)
{
    uint32_t i;
    for (i = 0; i < g_dispatch_n; i++)
        g_dispatch_idx[g_dispatch_vas[i] - GP4L_CODE_LO] = 0;
    g_dispatch_n = 0;
}

int __cdecl gp4l_dispatch_register(uint32_t guest_va, gp4l_cfn fn)
{
    uint32_t slot;
    if (guest_va < GP4L_CODE_LO || guest_va >= GP4L_CODE_HI || !fn)
        return 0;
    slot = guest_va - GP4L_CODE_LO;
    if (g_dispatch_idx[slot]) {                 /* re-register: replace the target */
        g_dispatch_fns[g_dispatch_idx[slot]] = fn;
        return 1;
    }
    if (g_dispatch_n + 1u >= GP4L_MAX_DISPATCH_ENTRIES)
        return 0;
    g_dispatch_n++;
    g_dispatch_idx[slot] = (uint16_t)g_dispatch_n;
    g_dispatch_fns[g_dispatch_n] = fn;
    g_dispatch_vas[g_dispatch_n - 1u] = guest_va;
    return 1;
}

gp4l_cfn __cdecl gp4l_dispatch_lookup(uint32_t guest_va)
{
    uint16_t idx;
    if (guest_va < GP4L_CODE_LO || guest_va >= GP4L_CODE_HI)
        return (gp4l_cfn)0;
    idx = g_dispatch_idx[guest_va - GP4L_CODE_LO];
    return idx ? g_dispatch_fns[idx] : (gp4l_cfn)0;
}

void __cdecl gp4l_dispatch_set_miss_handler(gp4l_miss_fn fn)
{
    g_miss = fn;
}

static uint32_t GP4L_FASTCALL gp4l_dispatch_go(Cpu* c, uint32_t esp, uint32_t target)
{
    uint16_t idx;
    if (target >= GP4L_CODE_LO && target < GP4L_CODE_HI) {
        idx = g_dispatch_idx[target - GP4L_CODE_LO];
        if (idx)
            return g_dispatch_fns[idx](c, esp);
        if (g_miss)
            return g_miss(c, esp, target);
        __asm int 3                             /* dispatcher miss (I1): fatal */
        return 0;
    }
    return gp4l_ncall_at(c, esp, target);       /* native pointer: IAT, vtable, ... */
}

uint32_t GP4L_FASTCALL gp4l_icall(Cpu* c, uint32_t esp, uint32_t target)
{
    return gp4l_dispatch_go(c, esp, target);
}

uint32_t GP4L_FASTCALL gp4l_ijmp(Cpu* c, uint32_t esp, uint32_t target)
{
    return gp4l_dispatch_go(c, esp, target);
}
