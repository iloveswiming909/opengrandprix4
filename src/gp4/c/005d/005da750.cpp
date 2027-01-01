#include <gp4/gp4.h>

typedef void (__stdcall* BinkGoto_t)(void* bink, int32_t frame, int32_t flags);

#pragma pack(push, 1)
struct Unknown_005da750 { void* Bink00; uint8_t Unknown04[0xfc]; };
#pragma pack(pop)

// Seeks the Bink movie handle stored at +0 to the given frame: BinkGoto(bink, frame, 0).
// FUNCTION: GP4 0x005da750
void __fastcall FUN_005da750(Unknown_005da750* self, void* /*edx*/, int32_t frame) {
    GP4_IAT(BinkGoto_t, 0x005f03d0)(self->Bink00, frame, 0);
}
GP4_IMPL(0x005da750, FUN_005da750, "thiscall(ptr[0x100]:{0:ptr[0x20]:{0:u32{=320,640}, 4:u32{=240,480}, 8:u32[1..400], 0xc:u32[1..40], 0x10:u32[0..40], 0x14:u32{=25}, 0x18:u32{=1}}}, i32) -> void")
