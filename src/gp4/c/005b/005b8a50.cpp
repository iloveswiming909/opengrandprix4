#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_5b8a50_Entry {
    uint32_t Id;
    uint32_t Unknown04[3];
};
struct Unknown_5b8a50 {
    uint8_t Unknown000[0x800];
    uint32_t Unknown800;
    Unknown_5b8a50_Entry Entries804[6];
    uint8_t Unknown864[0x14];
    uint8_t Unknown878;
};
#pragma pack(pop)

// Clears the six 16-byte entries at +0x804 and the counters around them, then gives each entry
// its fixed id (0x14..0x19, the last two swapped). Returns this.
// FUNCTION: GP4 0x005b8a50
int32_t __fastcall FUN_005b8a50(Unknown_5b8a50* self, void* /*edx*/) {
    self->Unknown800 = 0;
    memset(self->Entries804, 0, sizeof(self->Entries804));
    self->Unknown878 = 0;
    self->Entries804[0].Id = 0x14;
    self->Entries804[1].Id = 0x15;
    self->Entries804[2].Id = 0x16;
    self->Entries804[3].Id = 0x17;
    self->Entries804[4].Id = 0x19;
    self->Entries804[5].Id = 0x18;
    return (int32_t)self;
}
GP4_IMPL(0x005b8a50, FUN_005b8a50, "thiscall(ptr[0x880]:bytes) -> i32")
