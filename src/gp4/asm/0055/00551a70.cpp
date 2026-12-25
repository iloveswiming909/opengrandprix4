#include <gp4/gp4.h>

// pushal ... popal; ret: every general register is restored, the flags are those of the last call.
// Clears a 1024 dword buffer and the dword after it, sets a neutral view and camera frame, then
// loads the car collision mesh at query point 0 (after gp4-decomp's note, deoka31).
// The spec pins the CRT stream count 0x00b48ea0 to 0, so the loader's file open fails and it returns
// early: a random fake mesh file faults the original. The mesh-loading path is the callee's own.
// FUNCTION: GP4 0x00551a70
void __cdecl CarColl_LoadCollisionMeshWithNeutralView(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    uint32_t* cleared = GP4_ARRAY(uint32_t, 0x00875e98);
    for (int i = 0; i < 0x400; ++i) {
        cleared[i] = 0;
    }
    GP4_GLOBAL(uint32_t, 0x00876e98) = 0;

    const uint32_t layoutIndex = GP4_GLOBAL(uint32_t, 0x00874f44);
    const uint32_t zoomFactor = GP4_GLOBAL(uint32_t, 0x00875278);
    GP4_GLOBAL(uint32_t, 0x00874f44) = 1;
    GP4_GLOBAL(uint32_t, 0x00875278) = 0x100;
    c.eax = 0;
    c.ecx = 0;
    c.edi = 0x00876e98;
    gp4::call_regs(0x00525f6b, c);

    GP4_GLOBAL(uint16_t, 0x00679b90) = 0;
    GP4_GLOBAL(uint16_t, 0x00679b5e) = 0;
    GP4_GLOBAL(uint16_t, 0x00891510) = 0;
    GP4_GLOBAL(uint32_t, 0x007a8dd4) = 0;
    GP4_GLOBAL(uint32_t, 0x007a8dd8) = 0;
    GP4_GLOBAL(uint32_t, 0x007a8ddc) = 0;
    gp4::call_regs(0x0052728c, c);
    gp4::call_regs(0x0051e5b2, c);

    GP4_GLOBAL(uint32_t, 0x00934df0) = 0;
    GP4_GLOBAL(uint32_t, 0x00934df4) = 0;
    c.ecx = 0;
    GP4_GLOBAL(uint32_t, 0x00934de8) = 0;
    c.edx &= 0xffff0000u;
    GP4_GLOBAL(uint32_t, 0x00934e50) = 0;
    gp4::call_regs(0x0048de80, c);

    GP4_GLOBAL(uint32_t, 0x00875278) = zoomFactor;
    GP4_GLOBAL(uint32_t, 0x00874f44) = layoutIndex;
    gp4::call_regs(0x00525f6b, c);

    r->eflags = (r->eflags & ~0x8d5u) | (c.eflags & 0x8d5u);
}
GP4_IMPL(0x00551a70, CarColl_LoadCollisionMeshWithNeutralView, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=mode_00874f0c; gfields={0x00b48ea0:u32{=0}, 0x00a05c28:u32{=0},0x00874f4c*3/8:ptr[0x40]:{*bytes, 0:u32[2..4096], 4:u32[2..300], 8:i32[2..65536], 0xc:i32[1..65536], 0x18:u32{=0xffffffff,0,1,0x100}}, 0x00874f50*3/8:u32{=0xffffffff,0,1}, 0x00874f44:u32{=0,1,2}, 0x007ad869:u8{=0}, 0x007a8ea6:i32{=480,600,768,1200}, 0x007a8ea2:u32{=640,800,1024,1600}, 0x008751a8:i32{=-1,0,1,3,8}, 0x0095416a:u8{=0,1}, 0x00954224:i32{=-1,0,5,0x20}, 0x007ad844:u8{=0,0xff}}; wall=2400")
