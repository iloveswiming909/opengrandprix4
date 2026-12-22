#include <gp4/gp4.h>

// Walks a 0x19-terminated tree of 0x2a0-byte nodes (children at +0x16c, siblings at +0x170): each node's
// 0x40-byte world matrix at +0x374 is its local matrix (+0x2d8, +0x334 as the pair) combined through the
// D3DX thunk 0x0055c3ee, then combined again with its parent's matrix. Callers read the edx the walk leaves
// (the last node's +0x2d8 address, as the thunk keeps edx), so everything goes through call_regs.
// FUNCTION: GP4 0x00487750
void __cdecl SceneGraph_UpdateMatrices(gp4::Regs* r, int index) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    gp4::Regs c = *r;
    while (index != 0x19) {
        uint8_t* node = self + index * 0x2a0;
        uint8_t* world = node + 0x374;
        c.edx = (uint32_t)(uintptr_t)(node + 0x2d8);
        const uint32_t first[3] = {(uint32_t)(uintptr_t)world, (uint32_t)(uintptr_t)(node + 0x2d8), (uint32_t)(uintptr_t)(node + 0x334)};
        gp4::call_regs_stdcall(0x0055c3ee, c, first);
        const int parent = *reinterpret_cast<int32_t*>(node + 0x168);
        const uint32_t second[3] = {(uint32_t)(uintptr_t)world, (uint32_t)(uintptr_t)world, (uint32_t)(uintptr_t)(self + parent * 0x2a0 + 0x374)};
        gp4::call_regs_stdcall(0x0055c3ee, c, second);
        const int child = *reinterpret_cast<int32_t*>(node + 0x16c);
        if (child != 0x19) {
            c.ecx = r->ecx;
            const uint32_t sub[1] = {(uint32_t)child};
            gp4::call_regs_stdcall(0x00487750, c, sub);
        }
        index = *reinterpret_cast<int32_t*>(node + 0x170);
    }
    r->edx = c.edx;
}
GP4_IMPL(0x00487750, SceneGraph_UpdateMatrices, "regs(ecx:ptr[0x1200]:{0x168*4/0x2a0:u32{=0,1,2,3}, 0x16c:u32{=0x19,1}, 0x40c*3/0x2a0:u32{=0x19}, 0x170:u32{=0x19}, 0x410:u32{=0x19,2}, 0x6b0*2/0x2a0:u32{=0x19}}, edx:u32, arg0:i32{=0,1,2,0x19}) -> (edx); pop=4")
