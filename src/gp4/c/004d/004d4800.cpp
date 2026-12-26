#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f38.h>


// Base constructor: 0x005ac6b0(a, b) on this, 0x005a7360 on the sub-object at +0xc, then allocates a
// 0x10-byte voice slot table (0x005ac700), a 0x10-byte slot table (0x005a7ab0) and a zeroed array of
// `count` dwords; sets default fields. Returns this.
// FUNCTION: GP4 0x004d4800
Class_005f0f38* __fastcall Class_005f0f38_Constructor(Class_005f0f38* self, void* /*edx*/, int32_t a, int32_t b,
                                          uint8_t voices, uint8_t slots, uint8_t count) {
    gp4::thiscall_<0x005ac6b0, uint32_t>(self, a, b);
    gp4::thiscall_<0x005a7360, int32_t>(&(*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))));
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f38;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = 0x005f0f30;
    gp4::cdecl_<0x005ae990, void>();
    self->field_030 = 0;
    self->field_02c = 0;
    self->field_034 = 0;
    self->field_020 = 0;
    self->field_024 = 0;
    self->field_028 = 0;
    self->field_050 = 0;
    self->field_040 = 0;
    self->field_014 = 0;
    self->field_018 = 0;
    self->field_01c = 0;
    void* mem = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
    uint32_t table = 0;
    if (mem != nullptr) {
        table = gp4::thiscall_<0x005ac700, uint32_t>(mem, voices);
    }
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->voices_05c)))) = table;
    mem = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
    table = 0;
    if (mem != nullptr) {
        table = gp4::thiscall_<0x005a7ab0, uint32_t>(mem, slots);
    }
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->table_054)))) = table;
    int32_t n = count;
    (*reinterpret_cast<int32_t**>(const_cast<void*>(static_cast<const void*>(&self->array_060)))) = reinterpret_cast<int32_t*>(gp4::cdecl_<0x00446a40, int32_t>(n * 4));
    self->count_064 = count;
    self->field_065 = 0;
    for (int32_t i = 0; i < n; i++) {
        (*reinterpret_cast<int32_t**>(const_cast<void*>(static_cast<const void*>(&self->array_060))))[i] = 0;
    }
    self->words_044[0] = 10000;
    self->words_044[1] = 10000;
    self->words_044[2] = 10000;
    self->words_044[3] = 10000;
    self->words_044[4] = 10000;
    self->words_044[5] = 10000;
    self->field_066 = 0xff;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->link_058)))) = 0;
    self->flag_010 = 1;
    *reinterpret_cast<uint32_t*>(&self->limit_03c) = 0x4b189680;
    *reinterpret_cast<uint32_t*>(&self->scale_038) = 0x3f800000;
    self->field_042 = 0;
    return self;
}
GP4_IMPL(0x004d4800, Class_005f0f38_Constructor, "thiscall(ptr[0x100]:bytes, i32, i32, u32{=0,2,3,7}, u32{=0,2,4,10,40}, u32{=0,2,4,10,40,45}) -> u32; allocfail=4")
