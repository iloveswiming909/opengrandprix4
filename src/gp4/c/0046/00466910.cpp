#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Mgr_00466910 {
    uint8_t pad00[4];
    void* Slots04;        // +0x4: the slot vector (vec_0044ef50)
    void** Device08;      // +0x8
};
struct Owner_00466910 {
    uint8_t pad00[0x1ac];
    Mgr_00466910* Mgr1ac; // +0x1ac
};
struct Obj_00466910 {
    uint8_t pad00[4];
    Owner_00466910* Owner04;  // +0x4
    uint8_t pad08[4];
    int32_t Handle0c;         // +0xc
    uint8_t pad10[0x11c];
    uint32_t Flags12c;        // +0x12c
    uint8_t* Obj130;          // +0x130
    uint8_t pad134[0x28];
    uint8_t Flag15c;          // +0x15c
    uint8_t pad15d[0x1b];
    int32_t Field178;         // +0x178
    uint8_t pad17c[4];
    int32_t Field180;         // +0x180
    uint8_t pad184[0x14];
    uint8_t Flag198;          // +0x198
};
#pragma pack(pop)

// When the handle at +0xc is set: clears the flag byte at +0x15c and masks bit 0x220 off the
// flags at +0x12c when 0x880 is set. When the fields at +0x178 and +0x180 are both nonzero it
// picks the argument word for the device-submit routine 0x0056dd78 from the flags (0x110 when
// the byte at +0x198 has 0x30 set; otherwise the flags with 0x110 ORed in and bit 0x15c set
// when 0x440 is set) and appends a record to the slot vector at owner+0x1ac+0x4 through
// 0x0044ef50, tagged with the source file "GP4VB.CPP".
// FUNCTION: GP4 0x00466910
void __fastcall FUN_00466910(Obj_00466910* self, void* /*edx*/) {
    if (self->Handle0c == 0) {
        return;
    }
    self->Flag15c = 0;
    uint32_t flags = self->Flags12c;
    if ((flags & 0x880) != 0) {
        flags &= 0xfffffddf;
        self->Flags12c = flags;
    }
    if (self->Field180 == 0 || self->Field178 == 0) {
        return;
    }
    uint32_t arg2;
    if ((self->Flag198 & 0x30) != 0) {
        arg2 = 0x110;
    } else if ((flags & 0x440) != 0) {
        self->Flag15c = 1;
        arg2 = (flags & 0xffffd11f) | 0x110;
    } else {
        arg2 = flags;
    }
    Mgr_00466910* mgr = self->Owner04->Mgr1ac;
    gp4::stdcall_<0x0056dd78, int32_t>(self->Field180, self->Field178, static_cast<int32_t>(arg2),
                                       self->Handle0c, static_cast<int32_t>(reinterpret_cast<uintptr_t>(mgr->Device08)),
                                       static_cast<int32_t>(reinterpret_cast<uintptr_t>(&self->Obj130)));
    gp4::Regs c = {};
    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mgr->Slots04));
    const uint32_t args[3] = {
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->Obj130)),
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)),
        0x0063f624u
    };
    gp4::call_regs_stdcall(0x0044ef50, c, args);
}
GP4_IMPL(0x00466910, FUN_00466910,
         "thiscall(ptr[0x1a0]:{*bytes, 4:ptr[0x1b0]:{0x1ac:ptr[0x10]:{4:ptr[0xbb0]:layout=vec_0044ef50, 8:ptr[16]:com=IDirect3DDevice8}}, "
         "0xc:u32{=0,0x12,0x112,0x112,0x152,0x42}, 0x12c:u32{=0,0x110,0x111,0x220,0x221,0x440,0x660,0x880,0xaa0,0xaa1,0xee0,0x3000}, "
         "0x130:u32{=0}, 0x178:u32{=0,1,3,8,24,24,0x10000}, 0x180:u32{=0,1,2,12,12,0x10000}, 0x198:u8{=0,0,0xf,0x10,0x20,0x30}}) -> void")
