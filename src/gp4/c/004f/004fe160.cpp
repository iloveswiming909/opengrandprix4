#include <gp4/gp4.h>

#define g_nDatalogging_ForegroundLap GP4_GLOBAL(int32_t, 0x008312cc)
#define g_nDatalogging_BackgroundLap GP4_GLOBAL(int32_t, 0x008312d0)

// Picks the list of the lap slot passed in (foreground or background), empties it when the slot holds
// -1, else fills its first row from the record.
// FUNCTION: GP4 0x004fe160
void __stdcall FUN_004fe160(int32_t record, const int32_t* slot) {
    int32_t list = 0;
    if (slot == &g_nDatalogging_ForegroundLap) {
        list = 0x1317;
    } else if (slot == &g_nDatalogging_BackgroundLap) {
        list = 0x1318;
    }
    if (*slot == -1) {
        gp4::cdecl_<0x005b4650, void>(list);
        return;
    }
    if (list != 0) {
        gp4::stdcall_<0x004fe340, void>(list, record, 0);
    }
}
GP4_IMPL(0x004fe160, FUN_004fe160, "stdcall(u32, u32{=0x008312cc,0x008312d0,0x008312d4}) -> void; gfields={0x008312cc:i32{=-1,0,5}, 0x008312d0:i32{=-1,0,5}, 0x008312d4:i32{=-1,0,5}}; model=0x5b4650+0x4fe340")
