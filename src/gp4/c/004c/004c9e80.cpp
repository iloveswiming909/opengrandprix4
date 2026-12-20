#include <gp4/gp4.h>
#include <gp4/types/Class_005f0cc4.h>

// Vtable slot 1 of Class_005f0cc4: re-applies the constructor's defaults at +0x9a..+0xae, runs the empty
// routine 0x005ae990, then resolves the helper chain link_058 -> +0x74 -> +0x258/+0x238/+0x248 -> +8 into
// values_068[0..6], returning 1 on the first missing link. Otherwise fills words_084[0..9] with the ids
// 0x39, 0x36, 0x37, 0x38, 0x34, 0x35, 0x30..0x33 and registers each through the slot object at
// values_068[6] (0x005a7820 with mode 2 or 4, 0x005a7640, 0x005a79d0) and 0x004d4b80 on self.
// FUNCTION: GP4 0x004c9e80
int32_t __fastcall FUN_004c9e80(Class_005f0cc4* self, void* /*edx*/) {
    self->value_0a2 = 5000;
    self->value_09a = 5000;
    self->flag_098 = 0;
    self->field_09c = 0;
    self->value_0a0 = 0;
    self->field_0aa = 0xffffffffu;
    self->field_0ae = 0xffffffffu;
    gp4::cdecl_<0x005ae990, void>();
    uint8_t* link = reinterpret_cast<uint8_t*>(self->link_058);
    self->values_068[0] = reinterpret_cast<uint32_t>(link);
    if (link == nullptr) return 1;
    uint8_t* p6c = *reinterpret_cast<uint8_t**>(link + 0x74);
    self->values_068[1] = reinterpret_cast<uint32_t>(p6c);
    if (p6c == nullptr) return 1;
    uint8_t* p70 = *reinterpret_cast<uint8_t**>(p6c + 0x258);
    self->values_068[2] = reinterpret_cast<uint32_t>(p70);
    if (p70 == nullptr) return 1;
    uint8_t* p74 = p70 + 0x14;
    self->values_068[3] = reinterpret_cast<uint32_t>(p74);
    if (p74 == nullptr) return 1;
    uint8_t* p7c = *reinterpret_cast<uint8_t**>(p6c + 0x238);
    self->values_068[5] = reinterpret_cast<uint32_t>(p7c);
    if (p7c == nullptr) return 1;
    uint8_t* p80 = *reinterpret_cast<uint8_t**>(p7c + 8);
    self->values_068[6] = reinterpret_cast<uint32_t>(p80);
    if (p80 == nullptr) return 1;
    uint8_t* p78 = *reinterpret_cast<uint8_t**>(p6c + 0x248);
    self->values_068[4] = reinterpret_cast<uint32_t>(p78);
    if (p78 == nullptr) return 1;
    self->words_084[0] = 0x39;
    self->flag_098 = 0;
    self->words_084[1] = 0x36;
    self->words_084[2] = 0x37;
    self->words_084[3] = 0x38;
    self->words_084[4] = 0x34;
    self->words_084[5] = 0x35;
    self->words_084[6] = 0x30;
    self->words_084[7] = 0x31;
    self->words_084[8] = 0x32;
    self->words_084[9] = 0x33;
    gp4::thiscall_<0x005a7820, int32_t>(p80, 0x39, 2);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[1], 2);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[2], 2);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[3], 2);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[4], 2);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[5], 2);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[6], 4);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[7], 4);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[8], 4);
    gp4::thiscall_<0x005a7820, int32_t>(p80, (int32_t)self->words_084[9], 4);
    gp4::thiscall_<0x005a7640, int32_t>(p80, (int32_t)self->words_084[6], 0);
    gp4::thiscall_<0x005a7640, int32_t>(p80, (int32_t)self->words_084[7], 0);
    gp4::thiscall_<0x005a7640, int32_t>(p80, (int32_t)self->words_084[8], 0);
    gp4::thiscall_<0x005a7640, int32_t>(p80, (int32_t)self->words_084[9], 0);
    gp4::thiscall_<0x004d4bc0, int32_t>(self);
    int32_t r = gp4::thiscall_<0x005a79d0, int32_t>(p80, (int32_t)self->words_084[0]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, r);
    for (int32_t i = 1; i < 10; i++) {
        r = gp4::thiscall_<0x005a79d0, int32_t>(p80, (int32_t)self->words_084[i]);
        gp4::thiscall_<0x004d4b80, int32_t>(self, r);
    }
    return 0;
}
GP4_IMPL(0x004c9e80, FUN_004c9e80, "thiscall(ptr[0x100]:{0:u32{=0x00640302,0x00640203,0x00640000,0x00640305,0x00640a05}, 0x54:ptr[0x10]:{4:u16{=0}}, 0x64:u8{=0}, 0x58:nptr[0x300]:{0x74:nptr[0x300]:{0x258:u32{=0,0xffffffec,0x1000}, 0x248:nptr[0x40]:bytes, 0x238:nptr[0x40]:{8:nptr[0x20]:{4:nptr[0x20]:{8:ptr[0x40]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16[0..8], 8:ptr[0x40]:{0x10:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}, 0x1c:ptr[0x100]:{0:ptr[0xd8]:{0xd0:u32{=0x005bc6e0}}}, 0x54:u16, 0x56:u8{0,1}}}, 0xc:ptr[0x20]:bytes}}}}}}}) -> i32")
