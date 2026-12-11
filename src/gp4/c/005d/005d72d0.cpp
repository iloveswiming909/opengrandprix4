#include <gp4/gp4.h>
#include <gp4/types/Class_005fa9d4.h>

// Abstract view of the embedded member at +0x120: only virtual slot 7 (+0x1c) is called.
struct Member_005d72d0 {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
};

// Destructor body of Class_005fa9d4: stores the vtable, releases the member at +0xe0 (0x005cd720), calls virtual
// slot 7 on the member at +0x120, runs its destructor 0x005bd470, the empty destructor 0x005ae990 on +0xe0,
// then the base destructor body 0x005ce1a0.
// FUNCTION: GP4 0x005d72d0
void __fastcall FUN_005d72d0(Class_005fa9d4* self, void* /*edx*/) {
    self->vtable = reinterpret_cast<const void*>(0x005fa9d4);
    gp4::thiscall_<0x005cd720, int>(&self->member_0e0);
    reinterpret_cast<Member_005d72d0*>(&self->member_120)->Slot07();
    gp4::thiscall_<0x005bd470, void>(&self->member_120);
    gp4::thiscall_<0x005ae990, void>(&self->member_0e0);
    gp4::thiscall_<0x005ce1a0, void>(self);
}
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
GP4_IMPL(0x005d72d0, FUN_005d72d0, "thiscall(ptr[0x744]:{0xd0:" H_ ", 0xe0:nptr[16]:com=IDirect3DVertexBuffer8, 0xf4:u32{=0}, 0xfc:nptr[0x40]:bytes, 0x120:" V_ ", 0x1f0:" H_ ", 0x27c:u8{=0}, 0x278:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, 0x290:u32{=0}, 0x258:u32{=0}, 0x6ec:u32{=0}, 0x294:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
