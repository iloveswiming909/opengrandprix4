#include <gp4/gp4.h>

// When the dirty byte at +0x4a07 is set, rebuilds the matrices of the 0x19 nodes (0x2a0 bytes each) whose
// parent index (+0x168) is 0x19, i.e. the roots: copies the 0x40-byte matrix at +0x374 to +0x3b4, combines
// the pair at +0x2d8/+0x334 into it through the D3DX thunk, and updates the root's children. Clears the flag.
// Callers read edx, which the thunk and the child walk leave as they got it, so calls go through call_regs.
// FUNCTION: GP4 0x004877e0
void __cdecl SceneGraph_UpdateDirtyMatrices(gp4::Regs* r) {
    uint8_t* base = reinterpret_cast<uint8_t*>(r->ecx);
    if (base[0x4a07] == 0) {
        return;
    }
    gp4::Regs c = *r;
    uint8_t* p = base + 0x3b4;
    for (int n = 0x19; n != 0; --n) {
        if (*reinterpret_cast<int32_t*>(p - 0x24c) == 0x19) {
            uint32_t* src = reinterpret_cast<uint32_t*>(p - 0x40);
            uint32_t* dst = reinterpret_cast<uint32_t*>(p);
            for (int k = 0; k < 0x10; ++k) {
                dst[k] = src[k];
            }
            c.edx = (uint32_t)(uintptr_t)(p - 0xdc);
            const uint32_t args[3] = {(uint32_t)(uintptr_t)(p - 0x40), (uint32_t)(uintptr_t)(p - 0xdc), (uint32_t)(uintptr_t)(p - 0x80)};
            gp4::call_regs_stdcall(0x0055c3ee, c, args);
            const int child = *reinterpret_cast<int32_t*>(p - 0x248);
            if (child != 0x19) {
                c.ecx = r->ecx;
                const uint32_t sub[1] = {(uint32_t)child};
                gp4::call_regs_stdcall(0x00487750, c, sub);
            }
        }
        p += 0x2a0;
    }
    base[0x4a07] = 0;
    r->edx = c.edx;
}
GP4_IMPL(0x004877e0, SceneGraph_UpdateDirtyMatrices, "regs(ecx:ptr[0x5000]:{0x4a07:u8{=0,1}, 0x168*25/0x2a0:u32{=0x19,0x19,0,1,2}, 0x16c*24/0x2a0:u32{=0x19,24}, 0x406c:u32{=0x19}, 0x170*25/0x2a0:u32{=0x19}}, edx:u32) -> (edx)")
