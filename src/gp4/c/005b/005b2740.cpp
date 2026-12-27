#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e9c.h>

// Mem_HeapAlloc(0x24) followed by the constructor 0x005ab4c0 (null when the allocation fails).
static __forceinline uint32_t NewSound_005b2740(int32_t id, int32_t data) {
    int32_t mem = gp4::cdecl_<0x00446a40, int32_t>(0x24);
    if (mem == 0) {
        return 0;
    }
    return gp4::thiscall_<0x005ab4c0, uint32_t>((void*)mem, id, data);
}

// Creates the slot table (field +0x1c) and the voice table (+0x14, four voices per entry plus seven),
// then fills the voice table with seven fixed sounds and four sounds per entry.
// FUNCTION: GP4 0x005b2740
int32_t __fastcall FUN_005b2740(Class_005f9e9c* self, void* /*edx*/) {
    int32_t mem = gp4::cdecl_<0x00446a40, int32_t>(0x10);
    uint32_t table = 0;
    if (mem != 0) {
        table = gp4::thiscall_<0x005a7ab0, uint32_t>((void*)mem, (uint32_t)self->field_018);  // SlotTable
    }
    self->target = (void*)table;

    mem = gp4::cdecl_<0x00446a40, int32_t>(0x10);
    uint32_t voices = 0;
    if (mem != 0) {
        voices = gp4::thiscall_<0x005ac700, uint32_t>(
            (void*)mem, (uint32_t)(uint16_t)(self->field_018 << 2) + 7);  // VoiceSlotTable
    }
    self->field_014 = voices;

    uint32_t sound = NewSound_005b2740(0x2710, (int32_t)GP4_ARRAY(uint8_t, 0x009ecf10));
    gp4::thiscall_<0x005ab5c0, uint32_t>((void*)sound, 0);
    gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, 0);

    sound = NewSound_005b2740(0x2711, (int32_t)GP4_ARRAY(uint8_t, 0x009ecf0c));
    gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
    gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, 1);

    sound = NewSound_005b2740(0x2712, (int32_t)GP4_ARRAY(uint8_t, 0x009ecf08));
    gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
    gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, 2);

    sound = NewSound_005b2740(0x2713, (int32_t)GP4_ARRAY(uint8_t, 0x009ecf04));
    gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
    gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, 3);

    sound = NewSound_005b2740(0x2715, (int32_t)GP4_ARRAY(uint8_t, 0x009ecf00));
    gp4::thiscall_<0x005ab5c0, uint32_t>((void*)sound, 0);
    gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, 4);

    sound = NewSound_005b2740(0x2716, (int32_t)GP4_ARRAY(uint8_t, 0x009ecefc));
    gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
    gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, 5);

    sound = NewSound_005b2740(0x2720, (int32_t)GP4_ARRAY(uint8_t, 0x009ecef8));
    gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
    int32_t result = gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, 6);

    for (int32_t i = 0; i < self->field_018; i++) {
        sound = NewSound_005b2740(i * 4 + 0x2717, 0);
        gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
        gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, i * 4 + 7);

        sound = NewSound_005b2740(i * 4 + 0x2718, 0);
        gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
        gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, i * 4 + 8);

        sound = NewSound_005b2740(i * 4 + 0x2719, 0);
        gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
        gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, i * 4 + 9);

        sound = NewSound_005b2740(i * 4 + 0x271a, 0);
        gp4::thiscall_<0x005ab5e0, uint32_t>((void*)sound, 0);
        gp4::thiscall_<0x005ac750, int32_t>((void*)self->field_014, sound, i * 4 + 10);
        result = self->field_018;
    }
    self->flag_01a = 0;
    return result;
}
GP4_IMPL(0x005b2740, FUN_005b2740, "thiscall(ptr[0x100]:{0x18:u16[0..3]}) -> i32; allocfail=1")
