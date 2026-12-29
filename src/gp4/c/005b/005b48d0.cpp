#include <gp4/gp4.h>

#define DAT_00b2dd0c GP4_GLOBAL(uint32_t, 0x00b2dd0c)
#define DAT_00b2dd14 GP4_GLOBAL(uint32_t, 0x00b2dd14)
#define DAT_00b2dd18 GP4_GLOBAL(uint32_t, 0x00b2dd18)

// Tears down the front-end object at 0x00b2dd0c: stores the results of 0x005b6510 and 0x005b7060(arg) in
// 0x00b2dd14/0x00b2dd18, runs the object's destructor, frees it and clears the pointer, then 0x005b5110 on
// the static block 0x00b2dcf0. Returns al = 1 (0 when there is no object); callers read ecx and edx.
// FUNCTION: GP4 0x005b48d0
void __cdecl FUN_005b48d0(gp4::Regs* r, int32_t arg0) {
    uint32_t object = DAT_00b2dd0c;
    r->ecx = object;
    if (object == 0) {
        r->eax = r->eax & 0xffffff00u;
        return;
    }
    gp4::Regs c = *r;
    c.ecx = object;
    gp4::call_regs(0x005b6510, c);
    DAT_00b2dd14 = c.eax;
    c.ecx = DAT_00b2dd0c;
    const uint32_t args[1] = {(uint32_t)arg0};
    gp4::call_regs_stdcall(0x005b7060, c, args);
    uint32_t esi = DAT_00b2dd0c;
    DAT_00b2dd18 = c.eax;
    if (esi != 0) {
        c.ecx = esi;
        gp4::call_regs(0x005b5a60, c);
        gp4::cdecl_<0x00446a60, int>(esi);
    }
    c.ecx = 0x00b2dcf0;
    DAT_00b2dd0c = 0;
    gp4::call_regs(0x005b5110, c);
    r->eax = (c.eax & 0xffffff00u) | 1u;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005b48d0, FUN_005b48d0, "regs(edx:u32, arg0:i32{=0,1}) -> (ecx, edx); pop=0; comfail=off; "
         "gfields={0x00b2dd0c:nptr[0x27e0]:{"
         "8:nptr[0x40]:{0x18:u32{=0}, 0x20:u32[0..3]}, "
         "0x10:nptr[0x80]+4:{0:u32{=0}}, "
         "0x38:nptr[16]:com=IDirect3DVertexBuffer8, "
         "0x40:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}, "
         "0x124:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, "
         "0x18c:u32{=0}, "
         "0x1ac:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, "
         "0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, "
         "0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, "
         "0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, "
         "0x1b0:u8{=0}, 0x1c4:u32{=0}, "
         "0x1c8:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, "
         "0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, "
         "0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, "
         "0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, "
         "0x620:u32{=0}, "
         "0x26a0:nptr[0x100]:{0:u32{=0}}, "
         "0x26c8:nptr[0x40]:{0x18:u32{=0}}, "
         "0x26d4:nptr[16]:com=IDirectInputDevice8A, "
         "0x26dc:nptr[0x84]+4:{0:u32[0..3]}, "
         "0x2774:nptr[0x40]:{0:nptr[0x40]:{0:u32{=0}}}}, "
         "0x00b2dcf0:u8{=0,1}, "
         "0x00b2e808:ptr[16]:com=IDirect3DDevice8, "
         "0x00b2e80c:u32{=0,1,1}, "
         "0x00b2e810:nptr[0x20]:{0:ptr[0x20]:{0:u32{=0x005a82b0}}}, "
         "0x00b3d32c*4/1:u8{=0,1}, 0x00b3d330*508/1:u8{=0}, "
         "0x00b348e0:ptr[0x100]:{0x38:ptr[16]:com=IDirect3DVertexBuffer8, 0x44:u32{=1,2}}, "
         "0x00abc0b0:u32{=1}, "
         "0x00b4763c:nptr[0x40]:{0x20:nptr[16]:com=IDirect3DVertexBuffer8}, "
         "0x00b471c4:nptr[0x40]:{8:u32{=0}}, "
         "0x00b47614:nptr[0x80]+4:{0:u32{=0}}, "
         "0x00b47620:nptr[0x80]+4:{0:u32{=0}}, "
         "0x00b2ec24:u32{=0x443,0x444,0x445}, "
         "0x00b304c0:u8{=0,1}}")
