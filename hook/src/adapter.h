#pragma once
#include <stdint.h>
#include <gp4/gp4.h>

// Returns the address of an executable thunk that, when jumped to in place of an
// original register-convention routine, packs the machine state into gp4::Regs,
// calls r.impl, and unpacks the outputs (GPRs, EFLAGS, x87 stack per r.spec).
uint32_t make_regs_thunk(const gp4::ImplRecord& r);

// Optional (hook DLL): called by the stack-argument adapter before each reconstruction, with the
// original's address and the adapter frame (+0x11C caller's return address, +0x120 arg0 ...).
extern void (__cdecl* g_adapter_trace)(uint32_t addr, const uint32_t* frame);
