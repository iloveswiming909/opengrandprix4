#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TimeText_004bf8b0 {
    uint8_t Unknown00[0x1ad0];
    char Text1ad0[0x20];
    char Text1af0[0x20];
};
#pragma pack(pop)

// Formats a time in milliseconds into one of the overlay's two text buffers, with an optional
// leading sign. The sign string is built in the time argument's own stack slot.
// FUNCTION: GP4 0x004bf8b0
void __fastcall CGP4TVOverlay_FormatTimeMsToString(TimeText_004bf8b0* self, void* /*edx*/, int timeMs,
                                                   char showSign, int secondBuffer) {
    int ms = timeMs;
    int hours = 0;
    int minutes = 0;
    int seconds;
    if (showSign) {
        gp4::cdecl_<0x005db088, int>((char*)&timeMs,
                                     ms < 0 ? GP4_ARRAY(const char, 0x0065ef8c)
                                            : GP4_ARRAY(const char, 0x0065ef90));
    }
    if (ms < 0) {
        ms = -ms;
    }
    if (ms > 3600000) {
        hours = ms / 3600000;
        ms %= 3600000;
    }
    if (ms > 60000) {
        minutes = ms / 60000;
        ms %= 60000;
    }
    if (ms >= 1000) {
        seconds = ms / 1000;
        ms %= 1000;
    } else {
        seconds = 0;
    }
    char* text = secondBuffer ? self->Text1af0 : self->Text1ad0;
    if (hours > 0) {
        gp4::cdecl_<0x005db088, int>(text, "%1d:%02d:%02d.%03d", hours, minutes, seconds, ms);
    } else if (minutes != 0) {
        if (showSign) {
            gp4::cdecl_<0x005db088, int>(text, "%s%1d:%02d.%03d", (char*)&timeMs, minutes, seconds, ms);
        } else {
            gp4::cdecl_<0x005db088, int>(text, "%1d:%02d.%03d", minutes, seconds, ms);
        }
    } else {
        if (showSign) {
            gp4::cdecl_<0x005db088, int>(text, "%s%2d.%03d", (char*)&timeMs, seconds, ms);
        } else {
            gp4::cdecl_<0x005db088, int>(text, "%2d.%03d", seconds, ms);
        }
    }
}
GP4_IMPL(0x004bf8b0, CGP4TVOverlay_FormatTimeMsToString, "thiscall(ptr[0x1b10]:bytes, u32{0,5,999,1000,1001,59999,60000,60001,61234,754321,3599999,3600000,3600001,7265432,0xfffffc18,0xfffe1dc0,0xff000000}, u32{0,1}, u32{0,1}) -> void")
