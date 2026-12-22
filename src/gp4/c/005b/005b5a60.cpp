#include <gp4/gp4.h>

// Destructor body: frees the sub-object lists (0x005b5b60), reports every image still marked loaded
// in the 0x200-entry table at 0x00b3d32c with sprintf into a local buffer, then tears down the members
// at +0x26d0, +0x54, +0x18 and +0x14. Callers read edx, so every callee runs with its registers.
// FUNCTION: GP4 0x005b5a60
void __cdecl ImageStore_Destructor(gp4::Regs* r) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    char buffer[256];
    gp4::Regs c = {};
    c.ecx = r->ecx;
    c.edx = r->edx;
    gp4::call_regs(0x005b5b60, c);
    for (int i = 0; i < 0x200; i++) {
        if (GP4_ARRAY(uint8_t, 0x00b3d32c)[i] == 1) {
            const uint32_t args[3] = {reinterpret_cast<uint32_t>(buffer), 0x009ed5e8u, static_cast<uint32_t>(i)};
            gp4::call_regs_cdecl(0x005db088, c, args);
        }
    }
    c.ecx = reinterpret_cast<uint32_t>(self + 0x26d0);
    gp4::call_regs(0x005bd0f0, c);
    c.ecx = reinterpret_cast<uint32_t>(self + 0x54);
    gp4::call_regs(0x005bd470, c);
    c.ecx = reinterpret_cast<uint32_t>(self + 0x18);
    gp4::call_regs(0x005b5620, c);
    c.ecx = reinterpret_cast<uint32_t>(self + 0x14);
    gp4::call_regs(0x005ae990, c);
    r->edx = c.edx;
}
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
GP4_IMPL(0x005b5a60, ImageStore_Destructor, "regs(edx:u32, ecx:ptr[0x27e0]:{0x38:nptr[16]:com=IDirect3DVertexBuffer8, 0x40:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}, 0x124:" H_ ", 0x1b0:u8{=0}, 0x1ac:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, 0x1c4:u32{=0}, 0x18c:u32{=0}, 0x620:u32{=0}, 0x1c8:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}, 0x26d4:nptr[16]:com=IDirectInputDevice8A, 0x26dc:nptr[0x84]+4:{0:u32[0..3]}, 0x2774:nptr[0x40]:{0:nptr[0x40]:{0:u32{=0}}}}) -> (edx); gfields={0x00b2e808:ptr[16]:com=IDirect3DDevice8, 0x00b2e80c:u32{=0,1,1}, 0x00b3d32c*4/1:u8{=0,1}, 0x00b3d330*508/1:u8{=0}}")
