#include <gp4/gp4.h>

#define g_dwF1AudioDataTransferPtr GP4_GLOBAL(uint32_t, 0x00b1d3dc)
#define g_bAudioBridge_StartSound20On GP4_GLOBAL(uint8_t, 0x00b1d3e0)

// FUNCTION: GP4 0x00509ee0
void __cdecl FUN_00509ee0() {
    const uint32_t object = g_dwF1AudioDataTransferPtr;
    if (object == 0) {
        return;
    }
    g_bAudioBridge_StartSound20On = 0;
    gp4::thiscall_<0x004cb7a0, int32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(object)));
}
GP4_IMPL(0x00509ee0, FUN_00509ee0, "cdecl() -> void; gfields={0x00b1d3dc:nptr[0x100]:{*bytes, 0:ptr[0x24]:{4:u32{=0x005cb680}, 0x20:u32{=0x005cb680}}}, 0x00b1d3e0:u8[0..1]}")
