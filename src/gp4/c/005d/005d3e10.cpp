#include <gp4/gp4.h>

// Stores a value in slot `index` (0..3) of the table at +0x7d4 (stride 0x10, and the saved copy at +0x7d0 when `save`
// is set), passes it to the embedded member of that slot (0x005cd650, 0x005cd6f0), then calls vtable slot 3.
// The spec pins the value to the members' current one, so only the callees' early-return paths run.
// FUNCTION: GP4 0x005d3e10
void __fastcall FUN_005d3e10(uint8_t* self, void* /*edx*/, int index, uint32_t value, uint32_t save) {
    if ((uint8_t)save != 0) {
        if (index == 0) {
            GP4_FIELD(uint32_t, self, 0x7d0) = value;
            goto slot0;
        }
        if (index == 1) {
            GP4_FIELD(uint32_t, self, 0x7e0) = value;
            goto slot1;
        }
        if (index == 2) {
            GP4_FIELD(uint32_t, self, 0x7f0) = value;
            goto slot2;
        }
        if (index == 3) {
            GP4_FIELD(uint32_t, self, 0x800) = value;
            goto slot3;
        }
    }
    if (index == 0) {
    slot0:
        GP4_FIELD(uint32_t, self, 0x7d4) = value;
        gp4::thiscall_<0x005cd650, int>(self + 0xe4, value);
        gp4::thiscall_<0x005cd6f0, int>(self + 0xe4, GP4_FIELD(uint32_t, self, 0x7dc));
    } else if (index == 1) {
    slot1:
        GP4_FIELD(uint32_t, self, 0x7e4) = value;
        gp4::thiscall_<0x005cd650, int>(self + 0x124, value);
        gp4::thiscall_<0x005cd6f0, int>(self + 0x124, GP4_FIELD(uint32_t, self, 0x7ec));
    } else if (index == 2) {
    slot2:
        GP4_FIELD(uint32_t, self, 0x7f4) = value;
        gp4::thiscall_<0x005cd650, int>(self + 0x164, value);
        gp4::thiscall_<0x005cd6f0, int>(self + 0x164, GP4_FIELD(uint32_t, self, 0x7fc));
    } else if (index == 3) {
    slot3:
        GP4_FIELD(uint32_t, self, 0x804) = value;
    }
    const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(self);
    reinterpret_cast<void(__fastcall*)(void*, void*, uint32_t, uint32_t, uint32_t)>(vt[3])(
        self, nullptr, GP4_FIELD(uint32_t, self, 0x8c), GP4_FIELD(uint32_t, self, 0x90), save);
}
GP4_IMPL(0x005d3e10, FUN_005d3e10, "thiscall(ptr[0x820]:{*bytes, 0:ptr[0x40]:{0xc:u32{=0x005a8350}}, 0xf4:u32{=1}, 0xf8:u32{=3}, 0x134:u32{=1}, 0x138:u32{=3}, 0x174:u32{=1}, 0x178:u32{=3}, 0x7dc:u32{=1}, 0x7ec:u32{=1}, 0x7fc:u32{=1}}, i32{=0,1,2,3,4}, u32{=3}, u32{=0,1,0x100,0x101}) -> void; comfail=off")
