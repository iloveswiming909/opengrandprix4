#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ModeEntry_004fd4a0 {
    uint32_t Key;
    uint32_t Value;
    uint32_t Extra;
};
#pragma pack(pop)

#define DAT_00aa2d38 GP4_GLOBAL(uint32_t, 0x00aa2d38)
#define DAT_00aa2d3c GP4_GLOBAL(uint32_t, 0x00aa2d3c)
#define DAT_00aa2d40 GP4_GLOBAL(uint32_t, 0x00aa2d40)
#define DAT_00aa2d44 GP4_GLOBAL(uint32_t, 0x00aa2d44)
#define DAT_00aa3570 GP4_GLOBAL(uint8_t, 0x00aa3570)
#define DAT_00aa357c GP4_GLOBAL(uint32_t, 0x00aa357c)
#define DAT_00abc08c GP4_GLOBAL(uint32_t, 0x00abc08c)

// Selects the entry whose key equals `key` in the 116-entry table at 0x006698e8, makes it current
// (saving the previous one) and returns its value. Re-selecting the current key returns 0 unless it is
// one of six fixed keys.
// FUNCTION: GP4 0x004fd4a0
int __stdcall FUN_004fd4a0(uint32_t key) {
    uint32_t previous = DAT_00aa2d40;
    if (previous == key && key != 0x84d602 && key != 0x84d2aa && key != 0x84ca00 && key != 0x847d3b &&
        key != 0x84ad3c && key != 0x84ae00) {
        return 0;
    }
    const ModeEntry_004fd4a0* table = GP4_ARRAY(ModeEntry_004fd4a0, 0x006698e8);
    for (uint32_t i = 0; i < 0x570 / 0xc; i++) {
        if (key == table[i].Key) {
            DAT_00aa2d44 = previous;
            DAT_00aa2d40 = key;
            DAT_00aa357c = 0;
            uint32_t value = table[i].Value;
            DAT_00aa2d38 = table[i].Extra;
            if (DAT_00aa3570 == 0) {
                gp4::cdecl_<0x005b4d80, void>(DAT_00abc08c, 1);
                DAT_00abc08c = 0;
            }
            DAT_00aa2d3c = value;
            return static_cast<int>(value);
        }
    }
    DAT_00aa2d3c = 0;
    return 0;
}
GP4_IMPL(0x004fd4a0, FUN_004fd4a0, "stdcall(u32{0x847d3b,0x84ad3c,0x84ae00,0x84ca00,0x84d2aa,0x84d602}) -> i32; globals=fuzz:i32; gfields={0x00aa2d40:u32{0x847d3b,0x84ad3c,0x84ae00,0x84ca00,0x84d2aa,0x84d602,0x1234}, 0x00aa3570:u8{=0,1}, 0x00abc08c:u32{=0,1,2,3}}")
