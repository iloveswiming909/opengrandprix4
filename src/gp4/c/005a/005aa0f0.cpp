#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005aa0f0_Entry { int32_t First00; int32_t Second04; int32_t Third08; };
struct Unknown_005aa0f0 {
    uint8_t Unknown00[0x16c];
    Unknown_005aa0f0_Entry Entries16c[2];
};
#pragma pack(pop)

// Copies the 12-byte entry selected by the (signed byte) index from the table at +0x16c, and the entry
// after it, to six output pointers; an index of 1 or more is refused and returns 1, otherwise returns 0.
// FUNCTION: GP4 0x005aa0f0
int32_t __fastcall FUN_005aa0f0(Unknown_005aa0f0* self, void* /*edx*/, int8_t index, int32_t* first, int32_t* second,
                                int32_t* third, int32_t* fourth, int32_t* fifth, int32_t* sixth) {
    if (index >= 1) {
        return 1;
    }
    const Unknown_005aa0f0_Entry* entry = &self->Entries16c[index];
    *first = entry[0].First00;
    *second = entry[0].Second04;
    *third = entry[0].Third08;
    *fourth = entry[1].First00;
    *fifth = entry[1].Second04;
    *sixth = entry[1].Third08;
    return 0;
}
GP4_IMPL(0x005aa0f0, FUN_005aa0f0, "thiscall(ptr[0x300]:bytes, i32[-3..3], ptr[4]:bytes, ptr[4]:bytes, ptr[4]:bytes, ptr[4]:bytes, ptr[4]:bytes, ptr[4]:bytes) -> i32")
