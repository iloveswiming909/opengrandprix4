#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005078b0_Id { uint32_t Data[4]; };
struct Unknown_005078b0_Entry {
    Unknown_005078b0_Id Id;
    char Name[0x20];
    uint32_t Value30;
};
struct Unknown_005078b0_Source {
    uint32_t Unknown00;
    uint32_t Value04;
    Unknown_005078b0_Id Id;
    uint8_t Unknown18[0x18];
    const char* Name;
};
#pragma pack(pop)

#define DAT_00ae6b68 GP4_ARRAY(Unknown_005078b0_Entry, 0x00ae6b68)
#define DAT_00b1b3e0 GP4_GLOBAL(int32_t, 0x00b1b3e0)

// Unless bit 0 of the flags is set, appends the source record to the session list (at most 6 entries).
// Returns 0 when the flag is set, otherwise 1.
// FUNCTION: GP4 0x005078b0
int __stdcall FUN_005078b0(const Unknown_005078b0_Source* source, int /*unused2*/, int flags, int /*unused4*/) {
    if (flags & 1) {
        return 0;
    }
    const int index = DAT_00b1b3e0;
    if (index < 6) {
        Unknown_005078b0_Entry* entry = &DAT_00ae6b68[index];
        entry->Id = source->Id;
        entry->Value30 = source->Value04;
        const char* from = source->Name;
        if (from != 0) {
            char* to = entry->Name;
            char c;
            do {
                c = *from++;
                *to++ = c;
            } while (c != '\0');
        }
        DAT_00b1b3e0 = index + 1;
    }
    return 1;
}
GP4_IMPL(0x005078b0, FUN_005078b0, "stdcall(ptr[0x40]:{*bytes, 0x30:nptr[0x20]:{0:u8[0..255], 1:u8[0..255], 2:u8[0..255], 3:u8[0..255], 4:u8{=0,0x41}, 5:u8{=0,0x42}}}, i32, i32, i32) -> i32; gfields={0x00b1b3e0:i32[0..8]}")
