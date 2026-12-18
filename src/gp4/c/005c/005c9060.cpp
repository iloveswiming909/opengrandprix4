#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa2f8.h>

#define DAT_005fa2f4 GP4_GLOBAL(float, 0x005fa2f4)
#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)

// Constructor of Class_005fa2f8 (size 0x3dc, built by MenuElement_Create): base constructor 0x005ce0c0,
// member constructors, vtable, then zeroes the state fields (padding bytes reached by offset).
// FUNCTION: GP4 0x005c9060
int32_t __fastcall FUN_005c9060(Class_005fa2f8* self, void* /*edx*/) {
    gp4::thiscall_<0x005ce0c0, int>(self);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_0e0);
    gp4::thiscall_<0x005cd290, uint32_t>(&self->member_120);
    gp4::thiscall_<0x005d44f0, int>(&self->member_180);
    self->vtable = reinterpret_cast<const void*>(0x005fa2f8);
    for (uint32_t off = 0x360; off <= 0x394; off += 4) GP4_FIELD(uint32_t, self, off) = 0;
    self->field_3c4 = 1;
    self->field_3c8 = nullptr;
    GP4_FIELD(uint32_t, self, 0x3cc) = 0;
    GP4_FIELD(uint32_t, self, 0x3d0) = 0;
    GP4_FIELD(uint32_t, self, 0x3ac) = 0;
    GP4_FIELD(uint32_t, self, 0x3b0) = 0;
    GP4_FIELD(uint32_t, self, 0x3b4) = 0;
    GP4_FIELD(uint32_t, self, 0x3b8) = 0x18;
    GP4_FIELD(uint32_t, self, 0x3c0) = 0;
    GP4_FIELD(uint8_t, self, 0x175) = 0;
    GP4_FIELD(uint32_t, self, 0x3a0) = 0xffffffff;
    GP4_FIELD(uint32_t, self, 0x178) = 0;
    GP4_FIELD(uint32_t, self, 0x3d8) = 0;
    GP4_FIELD(uint8_t, self, 0x174) = 0;
    GP4_FIELD(uint32_t, self, 0x170) = 0;
    GP4_FIELD(uint8_t, self, 0x3a4) = 0;
    GP4_FIELD(uint8_t, self, 0x17c) = 0;
    GP4_FIELD(uint32_t, self, 0x160) = 0;
    GP4_FIELD(uint32_t, self, 0x164) = 0;
    GP4_FIELD(uint32_t, self, 0x3d4) = 0;
    GP4_FIELD(uint32_t, self, 0x398) = 0x3f800000;
    GP4_FIELD(uint8_t, self, 0x3a5) = 0;
    GP4_FIELD(uint8_t, self, 0x35c) = 0;
    GP4_FIELD(uint8_t, self, 0x17d) = 0;
    GP4_FIELD(float, self, 0x3bc) = gp4::x87::narrow_f32(gp4::x87::ext_f32(DAT_005fa2f4) / gp4::x87::ext_i32(DAT_009ed5b8));
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x005c9060, FUN_005c9060, "thiscall(ptr[0x400]:bytes) -> i32; globals=fuzz:i32")
