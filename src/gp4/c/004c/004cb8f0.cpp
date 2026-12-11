#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004cb8f0 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x74];
    uint16_t Word84;
    uint16_t Word86;
    uint16_t Word88;
    uint16_t Word8a;
    uint16_t Word8c;
    uint16_t Word8e;
    uint16_t Word90;
};
#pragma pack(pop)

// Constructor: runs base constructor 0x004d4800(arg0, arg1, 0, 0, 10), clears the seven words at +0x84..+0x90 and
// stamps the vptrs at +0 and +0xc. Returns this.
// FUNCTION: GP4 0x004cb8f0
Unknown_004cb8f0* __fastcall FUN_004cb8f0(Unknown_004cb8f0* self, void* /*edx*/, int32_t arg0, int32_t arg1) {
    gp4::thiscall_<0x004d4800, int32_t>(self, arg0, arg1, 0, 0, 10);
    self->Word84 = 0;
    self->Word86 = 0;
    self->Word88 = 0;
    self->Word8a = 0;
    self->Word8c = 0;
    self->Word8e = 0;
    self->Word90 = 0;
    self->Vptr00 = 0x005f0db8;
    self->Vptr0c = 0x005f0db0;
    return self;
}
GP4_IMPL(0x004cb8f0, FUN_004cb8f0, "thiscall(ptr[0x100]:bytes, i32, i32) -> i32")
