#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f20.h>

// Vtable slot 1 of Class_005f0f20: resolves the owner's pointers (+0x58 -> +0x6c -> ... into
// values_06c), returning 1 as soon as one is missing, like 0x004cd4d0 (slot 1 of Class_005f0e3c).
// Then sets the four ids of group arg_068 (0x20/0x24/0x28/0x2c) in words_084 and runs the
// voice-object calls on each: 0x005a7820, 0x005a7640 and 0x005a75c0 on the voice host at
// values_06c[5], the child-table reset 0x004d4bc0 on self, then 0x005a79d0 + 0x004d4b80 per id
// (look the id up, append the result to the +0x60 dword list).
// FUNCTION: GP4 0x004d43b0
int32_t __fastcall FUN_004d43b0(Class_005f0f20* self, void* /*edx*/) {
    uint8_t* link = reinterpret_cast<uint8_t*>(self->link_058);
    self->values_06c[0] = reinterpret_cast<uint32_t>(link);
    if (link == nullptr) return 1;
    uint8_t* owner = GP4_FIELD(uint8_t*, link, 0x6c);
    self->values_06c[1] = reinterpret_cast<uint32_t>(owner);
    if (owner == nullptr) return 1;
    uint32_t records = GP4_FIELD(uint32_t, owner, 0x258) + 0x14;
    self->values_06c[2] = records;
    if (records == 0) return 1;
    uint8_t* holder = GP4_FIELD(uint8_t*, owner, 0x238);
    self->values_06c[4] = reinterpret_cast<uint32_t>(holder);
    if (holder == nullptr) return 1;
    uint8_t* voices = GP4_FIELD(uint8_t*, holder, 8);
    self->values_06c[5] = reinterpret_cast<uint32_t>(voices);
    if (voices == nullptr) return 1;
    uint32_t misc = GP4_FIELD(uint32_t, owner, 0x248);
    self->values_06c[3] = misc;
    if (misc == 0) return 1;

    switch (self->arg_068) {
    case 0:
        self->words_084[1] = 0x20; self->words_084[3] = 0x21;
        self->words_084[0] = 0x22; self->words_084[2] = 0x23;
        break;
    case 1:
        self->words_084[1] = 0x24; self->words_084[3] = 0x25;
        self->words_084[0] = 0x26; self->words_084[2] = 0x27;
        break;
    case 2:
        self->words_084[1] = 0x28; self->words_084[3] = 0x29;
        self->words_084[0] = 0x2a; self->words_084[2] = 0x2b;
        break;
    case 3:
        self->words_084[1] = 0x2c; self->words_084[3] = 0x2d;
        self->words_084[0] = 0x2e; self->words_084[2] = 0x2f;
        break;
    }

    gp4::thiscall_<0x005a7820, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[1], 4);
    gp4::thiscall_<0x005a7820, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[3], 4);
    gp4::thiscall_<0x005a7820, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[0], 4);
    gp4::thiscall_<0x005a7820, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[2], 4);
    gp4::thiscall_<0x005a7640, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[1], 0);
    gp4::thiscall_<0x005a7640, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[3], 0);
    gp4::thiscall_<0x005a7640, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[0], 0);
    gp4::thiscall_<0x005a7640, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[2], 0);
    gp4::thiscall_<0x005a75c0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[1], 0x41200000, 0x4b989680);
    gp4::thiscall_<0x005a75c0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[3], 0x41200000, 0x4b989680);
    gp4::thiscall_<0x005a75c0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[0], 0x41200000, 0x4b989680);
    gp4::thiscall_<0x005a75c0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[2], 0x41200000, 0x4b989680);
    gp4::thiscall_<0x004d4bc0, int32_t>(self);
    int32_t id = gp4::thiscall_<0x005a79d0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[1]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, id);
    id = gp4::thiscall_<0x005a79d0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[3]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, id);
    id = gp4::thiscall_<0x005a79d0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[0]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, id);
    id = gp4::thiscall_<0x005a79d0, int32_t>(reinterpret_cast<uint8_t*>(self->values_06c[5]), self->words_084[2]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, id);
    return 0;
}
GP4_IMPL(0x004d43b0, FUN_004d43b0, "thiscall(ptr[0x100]:{0x54:ptr[0x10]:{4:u16{=0}}, 0x58:nptr[0x100]:{0x6c:nptr[0x300]:{0x238:nptr[0x10]:{8:nptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16[0..8], 8:ptr[0x40]:{0x10:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}, 0x1c:ptr[0x100]:{0:ptr[0x140]:{0x40:u32{=0x005a8350}, 0xd0:u32{=0x005bc6e0}, 0x134:u32{=0x005a9d40}}}, 0x54:u16, 0x56:u8{0,1}, 0x70:u16{=0,1,2,0xffff}}}, 0xc:ptr[0x20]:bytes}}}}, 0x248:u32{=0,1}, 0x258:u32{=0xffffffec,1}}}, 0x60:ptr[0x100]:bytes, 0x64:u8[0..16], 0x68:u32[0..4], 0x84:u16, 0x86:u16, 0x88:u16, 0x8a:u16}) -> i32")
