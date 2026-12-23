#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d68e0 {
    uint8_t Unknown00[0x28];
    int32_t Value28;
    uint8_t Unknown2c[0x1f50 - 0x2c];
    int32_t Index1f50;
};
struct Unknown_005d68e0_Entry {
    void** Vptr00;
    int32_t Kind04;
    int32_t Arg08;
    uint8_t Unknown0c[0x0c];
    int32_t Value18;
    int32_t Value1c;
};
#pragma pack(pop)

typedef void(__fastcall* Slot18_005d68e0)(void* self, void* edx, int32_t a, int32_t b, int32_t c);

// Looks up the entry for the index at +0x1f50, marks it (flag byte and the +0x28 value), calls the entry's
// virtual +0x18 with a frame offset by the argument for kinds 1 and 4, then queues it with 0x005bb130.
// FUNCTION: GP4 0x005d68e0
void __fastcall FUN_005d68e0(Unknown_005d68e0* self, void* /*edx*/, int32_t offset) {
    Unknown_005d68e0_Entry* entry = (Unknown_005d68e0_Entry*)gp4::thiscall_<0x005bcd00, int32_t>(
        GP4_GLOBAL(void*, 0x00b471c4), self->Index1f50);
    gp4::thiscall_<0x005bb230, int32_t>(GP4_ARRAY(uint8_t, 0x00b36aa0), entry->Arg08);
    GP4_ARRAY(uint8_t, 0x00b304d4)[self->Index1f50] = 1;
    GP4_ARRAY(int32_t, 0x00b2f494)[self->Index1f50] = self->Value28;
    int32_t kind = entry->Kind04;
    if (kind == 1) {
        ((Slot18_005d68e0)entry->Vptr00[6])(entry, nullptr, entry->Value18 + offset, 1, 0);
    } else if (kind == 4) {
        ((Slot18_005d68e0)entry->Vptr00[6])(entry, nullptr, entry->Value1c + offset, 1, 0);
    }
    gp4::thiscall_<0x005bb130, void>(GP4_ARRAY(uint8_t, 0x00b348f8), self->Index1f50, 0);
}
GP4_IMPL(0x005d68e0, FUN_005d68e0, "thiscall(ptr[0x1f60]:{0x28:u32, 0x1f50:i32{=1,2,3}}, i32) -> void; gfields={0x00b471c4:ptr[0x100]:{0x10*8/4:ptr[0x40]:{0:ptr[0x40]:{0x18:u32{=0x005a8350}}, 4:u32{=1,4,5}, 8:i32[1..0x38], 0x18:u32, 0x1c:u32}}, 0x00b36aa4:u32{=0}}")
