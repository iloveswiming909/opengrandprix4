#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

static inline uint32_t Bits(const float& f)
{
    return *(const uint32_t*)&f;
}

// Slot 13 of the 0x005fa138 vtable: refreshes the member at +0xf4, then looks up two table entries
// (0x00b36ac0 / 0x00b36ab8 objects) and forwards the object's rectangle and state to 0x005be970.
// FUNCTION: GP4 0x005be8a0
void __fastcall FUN_005be8a0(Class_005fa138* self)
{
    gp4::thiscall_<0x005cf590, void>(&self->member_0f4);
    uint32_t a = gp4::thiscall_<0x005b8f60, uint32_t>((void*)0x00b36ac0, (uint32_t)self->field_178);
    uint32_t b = gp4::thiscall_<0x005b9520, uint32_t>((void*)0x00b36ab8, self->field_18c);
    uint32_t c = gp4::thiscall_<0x005b9520, uint32_t>((void*)0x00b36ab8, GP4_GLOBAL(uint32_t, 0x00b47630));
    uint32_t r = gp4::thiscall_<0x005be970, uint32_t>(
        self, (uint32_t)self->field_28, Bits(self->field_84), Bits(self->field_88), Bits(self->field_8c),
        Bits(self->field_90), b, Bits(self->field_184), a, self->field_74[0], self->field_74[1],
        GP4_FIELD(uint32_t, self, 0x17c), GP4_FIELD(uint32_t, self, 0x140), c);
    if (GP4_FIELD(uint32_t, self, 0x5c8) != 0) {
        gp4::thiscall_<0x005be2f0, void>((void*)GP4_FIELD(uint32_t, self, 0x5c8), r, GP4_FIELD(uint32_t, self, 0x5c4));
    }
    gp4::thiscall_<0x005ced00, void>(self);
}
#define K_ "u32{=1,2,3,4,9}"
GP4_IMPL(0x005be8a0, FUN_005be8a0, "thiscall(ptr[0x5e0]:{0:ptr[0x80]:{4:u32{=0x005a8350}, 0xc:u32{=0x005a8350}, 0x20:u32{=0x005a8350}}, 0xf4:nptr[16]:com=IDirect3DVertexBuffer8, 0xfc:nptr[0x58]:{0x50:nptr[0x58]:{0x50:nptr[0x58]:{0x50:u32{=0}}}}, 0x178:u32{=0}, 0x18c:" K_ ", 0x5c8:nptr[0x5c8]:bytes}) -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b36b0c:u32{=0}, 0x00b47630:" K_ ", 0x00b36ab8:nptr[0x10c]:{0:u32{=1,2,3,4}, 4:u32, 0x108:u32{=0}}}")
