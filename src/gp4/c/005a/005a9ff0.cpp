#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005a9ff0_Entry { int32_t First00; int32_t Second04; float Third08; };
struct Unknown_005a9ff0 {
    uint8_t Unknown00[0x16c];
    Unknown_005a9ff0_Entry Entries16c[1];
};
#pragma pack(pop)

// Stores two (int, int, float) triples into consecutive 12-byte entries starting at the one selected by the (signed
// byte) index; an index of 1 or more is refused and returns 1, otherwise returns 0. The floats go through the x87 stack.
// FUNCTION: GP4 0x005a9ff0
int32_t __fastcall FUN_005a9ff0(Unknown_005a9ff0* self, void* /*edx*/, int8_t index, int32_t a1, int32_t a2, float a3, int32_t b1, int32_t b2, float b3) {
    using namespace gp4::x87;
    if (index >= 1) {
        return 1;
    }
    Unknown_005a9ff0_Entry* entry = &self->Entries16c[index];
    entry->First00 = a1;
    entry->Second04 = a2;
    entry->Third08 = narrow_f32(ext_f32(a3));
    entry[1].First00 = b1;
    entry[1].Second04 = b2;
    entry[1].Third08 = narrow_f32(ext_f32(b3));
    return 0;
}
GP4_IMPL(0x005a9ff0, FUN_005a9ff0, "thiscall(ptr[0x200]:bytes, i32[-3..3], i32, i32, u32{0x7fa00000,0x3f800000,0xff800001,0x80000000}, i32, i32, u32{0x7fa00000,0x3f800000,0xff800001,0x80000000}) -> i32")
