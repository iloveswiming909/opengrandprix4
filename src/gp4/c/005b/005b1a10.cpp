#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b1a10 {
    uint32_t Vptr00;
    uint16_t Count04;
    uint8_t Unknown06[2];
    uint32_t Table08;
    uint32_t Table0C;
};
#pragma pack(pop)

// Constructor: stamps the vtable 0x005f9e88, builds two 0x10-byte slot tables (0x005a7ab0) of `count`
// entries (null when the heap allocation fails) at +8 and +0xc and stores the count at +4. Returns this.
// FUNCTION: GP4 0x005b1a10
Unknown_005b1a10* __fastcall FUN_005b1a10(Unknown_005b1a10* self, void* /*edx*/, uint32_t count) {
    self->Vptr00 = 0x005f9e88;
    void* mem = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
    uint32_t table = 0;
    if (mem != nullptr) {
        table = gp4::thiscall_<0x005a7ab0, uint32_t>(mem, count);
    }
    self->Table08 = table;
    mem = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
    table = 0;
    if (mem != nullptr) {
        table = gp4::thiscall_<0x005a7ab0, uint32_t>(mem, count);
    }
    self->Table0C = table;
    self->Count04 = static_cast<uint16_t>(count);
    return self;
}
GP4_IMPL(0x005b1a10, FUN_005b1a10, "thiscall(ptr[0x100]:bytes, u32{=0}) -> u32; allocfail=4")
