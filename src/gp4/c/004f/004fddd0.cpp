#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004fddd0 {
    uint8_t Unknown00[0xc];
    uint8_t Index0c;
    uint8_t Unknown0d[0x12];
    uint8_t Flags1f;
};
#pragma pack(pop)

// Looks up the entry of the current list 0x00aa2d38 (unless null or the static list 0x00667108) for the
// item's index byte; the result is kept in 0x00aa357c and, when positive, 0x005b4da0 is called with 1 if
// the item's flags 0x30 are clear, else with 0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fddd0
void __stdcall MenuBridge_SyncLegacyItemEnabledToGuiControl(Unknown_004fddd0* item) {
    uint32_t list = GP4_GLOBAL(uint32_t, 0x00aa2d38);
    if (list == 0 || list == 0x00667108) {
        return;
    }
    int32_t result = gp4::stdcall_<0x004fd5b0, int32_t>(list, static_cast<uint32_t>(item->Index0c));
    GP4_GLOBAL(int32_t, 0x00aa357c) = result;
    if (result > 0) {
        if ((item->Flags1f & 0x30) == 0) {
            gp4::cdecl_<0x005b4da0, int32_t>(result, 1);
        } else {
            gp4::cdecl_<0x005b4da0, int32_t>(result, 0);
        }
    }
}
GP4_IMPL(0x004fddd0, MenuBridge_SyncLegacyItemEnabledToGuiControl, "stdcall(ptr[0x100]:{0xc:u8[0..3], 0x1f:u8{=0,0x10,0x20,0x30}}) -> void; gfields={0x00aa2d38:nptr[0x100]:{0:u32[1..5], 4:u32[0..3], 8:u32[1..5], 0xc:u32[0..3], 0x10:u32{=0}}}")
