#include <gp4/gp4.h>

// Draws "<lap counter>/<total laps>" right to left (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x004c3750
// Callers read ecx: the saved-ecx slot, whose low word was overwritten with the lap total.
void __cdecl CGP4TVOverlay_AddLapCounter(gp4::Regs* r, float x, float y, int32_t lap) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    const uint8_t type = GP4_GLOBAL(uint8_t, 0x007c2ea9);
    int16_t laps;
    if (type == 0x44 || type == 1 || type == 3 || type == 0)
        laps = GP4_GLOBAL(int16_t, 0x007c2e98);
    else
        laps = GP4_GLOBAL(int16_t, 0x007c2e96);
    r->ecx = (r->ecx & 0xffff0000u) | static_cast<uint16_t>(laps);

    if (GP4_GLOBAL(uint8_t, 0x0088ff46) == 0 && laps < 999) {
        int16_t rest = laps;
        do {
            int value = rest;
            rest = static_cast<int16_t>(value / 10);
            int digit = value % 10;
            if (digit > 10)
                digit = 0;
            x = gp4::thiscall_<0x004bf160, float>(self, 9, x, y, self + 0x1630 + digit * 32, 0);
        } while (rest != 0);
        x = gp4::thiscall_<0x004bf160, float>(self, 9, x, y, self + 0x1910, 0);
        int number = lap;
        if (number > laps)
            number = laps;
        do {
            int next = number / 10;
            int digit = number % 10;
            if (digit > 10)
                digit = 0;
            x = gp4::thiscall_<0x004bf160, float>(self, 9, x, y, self + 0x1630 + digit * 32, 0);
            number = next;
        } while (number != 0);
    }
}
GP4_IMPL(0x004c3750, CGP4TVOverlay_AddLapCounter, "regs(ecx:ptr[0x1930]:{0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f9c:u8{=0,1,0x80}}, 0x24:i32{=0,1,2}, 0x28:i32{=0,1,2}, 0x64:ptr[0x800]:bytes, 0x68:f32{=1.0,0.7,1.25,0.1}, 0xe40:u32, 0xe44:u32, 0xe48:u32, 0x1630*192/4:f32{=0.0,1.0,0.5,0.25}}, arg0:f32{=0.0,1.5,-3.25,640.0}, arg1:f32{=0.0,2.5,480.0}, arg2:i32[-20..1200]) -> (ecx); pop=12; globals=fuzz:i32; gfields={0x007c2ea9:u8{=0,1,3,0x44,2}, 0x007c2e96:i16[0..1100], 0x007c2e98:u8[0..200], 0x0088ff46:u8{=0,0,1}}")
