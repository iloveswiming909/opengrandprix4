#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// Base-class constructor of the DirectSound engine object (CAAudioDriverDX8EAX family):
// stamps vtable 0x005f9a40, records the channel count and flag argument, allocates the
// fifteen count-sized tables and the two owned sub-objects, constructs one 0x40-byte
// entry per channel and clears the state block. +0x3c (busy) is left untouched.
// Fields in the header's unnamed padding go through GP4_FIELD.
// FUNCTION: GP4 0x005a7f80
int32_t __fastcall CAAudioDriverBase_Constructor(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t arg0, uint32_t arg1) {
    self->channelCount = (uint16_t)arg0;
    uint32_t count = arg0 & 0xffff;
    self->vtable = reinterpret_cast<const uint32_t*>(0x005f9a40);
    GP4_FIELD(uint8_t, self, 0x38) = (uint8_t)arg1;
    uint32_t cb4 = count * 4;
    self->table_014 = static_cast<uint32_t*>(gp4::cdecl_<0x00446a40, void*>(cb4));
    void* obj = gp4::cdecl_<0x00446a40, void*>(0x18);
    self->unk_004 = obj != 0
        ? reinterpret_cast<void*>(gp4::thiscall_<0x005b1eb0, int>(obj, arg0, arg1, (int32_t)(intptr_t)self))
        : 0;
    obj = gp4::cdecl_<0x00446a40, void*>(8);
    self->unk_008 = obj != 0 ? (uint32_t)gp4::thiscall_<0x005a73a0, int>(obj) : 0;
    self->link_00c = 0;
    self->object_010 = 0;
    self->entries_018 = static_cast<void**>(gp4::cdecl_<0x00446a40, void*>(cb4));
    uint32_t* arr1c = static_cast<uint32_t*>(gp4::cdecl_<0x00446a40, void*>(cb4));
    GP4_FIELD(uint32_t*, self, 0x1c) = arr1c;
    uint32_t* arr20 = static_cast<uint32_t*>(gp4::cdecl_<0x00446a40, void*>(cb4));
    GP4_FIELD(uint32_t*, self, 0x20) = arr20;
    uint32_t* arr24 = static_cast<uint32_t*>(gp4::cdecl_<0x00446a40, void*>(cb4));
    GP4_FIELD(uint32_t*, self, 0x24) = arr24;
    self->channelFlags = static_cast<uint8_t*>(gp4::cdecl_<0x00446a40, void*>(count));
    uint8_t* arr30 = static_cast<uint8_t*>(gp4::cdecl_<0x00446a40, void*>(count));
    GP4_FIELD(uint8_t*, self, 0x30) = arr30;
    uint32_t* arr28 = static_cast<uint32_t*>(gp4::cdecl_<0x00446a40, void*>(cb4));
    GP4_FIELD(uint32_t*, self, 0x28) = arr28;
    GP4_FIELD(uint8_t, self, 0x70) = 1;
    *reinterpret_cast<uint16_t*>(&self->table_050) = 0;
    GP4_FIELD(void*, self, 0x54) = gp4::cdecl_<0x00446a40, void*>(count * 2);
    self->table_05c = static_cast<uint8_t*>(gp4::cdecl_<0x00446a40, void*>(count));
    self->table_058 = static_cast<uint8_t*>(gp4::cdecl_<0x00446a40, void*>(count));
    GP4_FIELD(void*, self, 0x60) = gp4::cdecl_<0x00446a40, void*>(count * 0xc);
    GP4_FIELD(void*, self, 0x64) = gp4::cdecl_<0x00446a40, void*>(count * 0xc);
    GP4_FIELD(void*, self, 0x68) = gp4::cdecl_<0x00446a40, void*>(cb4);
    GP4_FIELD(void*, self, 0x6c) = gp4::cdecl_<0x00446a40, void*>(cb4);
    GP4_FIELD(uint16_t, self, 0x34) = 0;
    self->active_071 = 0;
    self->flag_03b = 0;
    if (count != 0) {
        int i = 0;
        do {
            obj = gp4::cdecl_<0x00446a40, void*>(0x40);
            self->entries_018[i] = obj != 0
                ? reinterpret_cast<void*>(gp4::thiscall_<0x005b1d00, int>(obj, 0))
                : 0;
            i++;
            arr1c[i - 1] = 0;
            arr20[i - 1] = 0;
            arr24[i - 1] = 0;
            self->channelFlags[i - 1] = 0;
            arr30[i - 1] = 0;
            arr28[i - 1] = 0;
            self->table_014[i - 1] = 0;
            self->table_058[i - 1] = 0;
        } while (i < (int)count);
    }
    GP4_FIELD(uint8_t, self, 0x39) = 0;
    GP4_FIELD(uint8_t, self, 0xec) = 0;
    GP4_FIELD(uint32_t, self, 0xf0) = 0;
    GP4_FIELD(uint16_t, self, 0xea) = 0;
    self->flag_03d = 0;
    gp4::thiscall_<0x005a8950, int>(self, 1);
    GP4_FIELD(uint32_t, self, 0xf8) = 0;
    GP4_FIELD(uint16_t, self, 0xfc) = 0;
    GP4_FIELD(uint16_t, self, 0xfe) = 0;
    self->unk_048 = 0x3f800000;
    self->unk_044 = 0x3f800000;
    self->state_040 = 0;
    self->mode_04c = 0;
    self->next_072 = 0;
    self->block_130[0] = 0;
    self->block_130[1] = 0;
    self->block_130[2] = 0;
    self->block_130[3] = 0;
    self->block_130[4] = 0;
    self->block_130[5] = 0x3f800000;
    self->block_130[6] = 0;
    self->block_130[7] = 0x3f800000;
    self->block_130[8] = 0;
    self->block_130[9] = 0;
    self->block_130[10] = 0;
    self->block_130[11] = 0;
    GP4_FIELD(uint32_t, self, 0x160) = 0;
    GP4_FIELD(uint32_t, self, 0x164) = 0;
    GP4_FIELD(uint32_t, self, 0x168) = 0;
    GP4_FIELD(uint32_t, self, 0x16c) = 0;
    GP4_FIELD(uint32_t, self, 0x170) = 0;
    GP4_FIELD(uint32_t, self, 0x174) = 0x3f800000;
    GP4_FIELD(uint32_t, self, 0x178) = 0;
    GP4_FIELD(uint32_t, self, 0x17c) = 0x3f800000;
    GP4_FIELD(uint32_t, self, 0x180) = 0;
    GP4_FIELD(uint32_t, self, 0x184) = 0;
    GP4_FIELD(uint32_t, self, 0x188) = 0;
    GP4_FIELD(uint32_t, self, 0x18c) = 0;
    self->byteTable[0] = 0xff;
    GP4_FIELD(uint8_t, self, 0xe8) = 0;
    GP4_FIELD(uint16_t, self, 0xb4) = 0;
    GP4_FIELD(uint16_t, self, 0xb6) = 0;
    self->unk_0f4 = 0;
    return (int32_t)(intptr_t)self;
}
GP4_IMPL(0x005a7f80, CAAudioDriverBase_Constructor, "thiscall(ptr[0x290]:bytes, u32{=0,1,2,4}, u32[0..0xff]) -> i32; allocfail=@2,@5,@20")
