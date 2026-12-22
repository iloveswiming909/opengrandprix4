#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005ba130 {
    uint8_t Unknown00[8];
    int32_t Index08;
    uint32_t Format0c;
};
struct Unknown_005bcd00 {
    uint8_t Unknown00[4];
    int32_t Type04;
};
#pragma pack(pop)

#define FMT_INT GP4_ARRAY(const char, 0x00642998)
#define ImperialUnits GP4_GLOBAL(uint8_t, 0x00b47660)
#define SPRINTF gp4::cdecl_<0x005db088, int>

static __forceinline int32_t Widen(int16_t* dest, const char* text, int32_t count) {
    return gp4::stdcall_<0x005ba0d0, int32_t>(dest, text, count);
}

static __forceinline int32_t FloatToInt(float value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(value));
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

static __forceinline int32_t CopyWide(int16_t* dest, const uint16_t* source) {
    int32_t count = 0;
    uint16_t ch = *source;
    if (ch != 0) {
        do {
            ++source;
            *dest = (int16_t)ch;
            ++count;
            ++dest;
            ch = *source;
        } while (ch != 0);
    }
    return count;
}

// Formats the value of the item's variable (integer, float, wide string, language string or boolean)
// into the u16 buffer `dest`, according to the item's format (+0x0c).
// FUNCTION: GP4 0x005ba130
int32_t __fastcall FUN_005ba130(Unknown_005ba130* self, void* /*edx*/, int16_t* dest) {
    char text[64] = {0};
    int32_t length = 0;
    Unknown_005bcd00* var = (Unknown_005bcd00*)gp4::thiscall_<0x005bcd00, int32_t>(
        GP4_GLOBAL(void*, 0x00b471c4), self->Index08);
    if (var == 0) {
        return 0;
    }
    switch (var->Type04) {
    case 1: {
        int32_t value = gp4::thiscall_<0x005cb680, int32_t>(var);
        switch (self->Format0c) {
        case 0:
            SPRINTF(text, FMT_INT, value);
            if (text[0] != 0) {
                const char* p = text;
                do {
                    ++p;
                    ++length;
                } while (*p != 0);
            }
            Widen(dest, text, length);
            return length;
        case 6: {
            int32_t hours = value / 3600;
            int32_t minutes = (value - hours * 3600) / 60;
            int32_t seconds = value - (hours * 60 + minutes) * 60;
            if (minutes < 10) {
                if (seconds < 10) {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed710), hours, minutes, seconds);
                } else {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed704), hours, minutes, seconds);
                }
            } else {
                if (seconds < 10) {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed6f8), hours, minutes, seconds);
                } else {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed6ec), hours, minutes, seconds);
                }
            }
            Widen(dest, text, length);
            return length;
        }
        case 2:
            if (ImperialUnits) {
                SPRINTF(text, FMT_INT, value * GP4_GLOBAL(double, 0x005fa108));
                strcat(text, GP4_ARRAY(const char, 0x009ed6e4));
            } else {
                SPRINTF(text, FMT_INT, value);
                strcat(text, GP4_ARRAY(const char, 0x009ed6e0));
            }
            break;
        case 3:
            if (ImperialUnits) {
                SPRINTF(text, FMT_INT, value * GP4_GLOBAL(double, 0x005fa100));
                strcat(text, GP4_ARRAY(const char, 0x009ed6dc));
            } else {
                SPRINTF(text, FMT_INT, value);
                strcat(text, GP4_ARRAY(const char, 0x009ed6d8));
            }
            break;
        case 4:
            if (ImperialUnits) {
                SPRINTF(text, FMT_INT, value * GP4_GLOBAL(double, 0x005fa0f8));
                strcat(text, GP4_ARRAY(const char, 0x009ed6d4));
            } else {
                SPRINTF(text, FMT_INT, value);
                strcat(text, GP4_ARRAY(const char, 0x009ed6d0));
            }
            break;
        case 1:
            if (ImperialUnits) {
                SPRINTF(text, FMT_INT, value * GP4_GLOBAL(double, 0x005fa108));
                strcat(text, GP4_ARRAY(const char, 0x009ed6cc));
            } else {
                SPRINTF(text, FMT_INT, value);
                strcat(text, GP4_ARRAY(const char, 0x009ed6c8));
            }
            break;
        }
        Widen(dest, text, length);
        return length;
    }
    case 2: {
        float value = gp4::thiscall_<0x005cb2e0, float>(var);
        switch (self->Format0c) {
        case 0:
            SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c4), (double)value);
            gp4::stdcall_<0x005ba100, uint32_t>(text);
            break;
        case 2:
            if (ImperialUnits) {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), value * GP4_GLOBAL(double, 0x005fa108));
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6e4));
            } else {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), (double)value);
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6e0));
            }
            break;
        case 3:
            if (ImperialUnits) {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), value * GP4_GLOBAL(double, 0x005fa100));
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6dc));
            } else {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), (double)value);
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6d8));
            }
            break;
        case 4:
            if (ImperialUnits) {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), value * GP4_GLOBAL(double, 0x005fa0f8));
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6d4));
            } else {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), (double)value);
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6d0));
            }
            break;
        case 1:
            if (ImperialUnits) {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), value * GP4_GLOBAL(double, 0x005fa108));
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6cc));
            } else {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6c0), (double)value);
                gp4::stdcall_<0x005ba100, uint32_t>(text);
                strcat(text, GP4_ARRAY(const char, 0x009ed6c8));
            }
            break;
        case 6: {
            int32_t total = FloatToInt(value);
            int32_t hours = total / 3600;
            int32_t minutes = (total - hours * 3600) / 60;
            int32_t seconds = total - (hours * 60 + minutes) * 60;
            if (minutes < 10) {
                if (seconds < 10) {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed710), hours, minutes, seconds);
                } else {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed704), hours, minutes, seconds);
                }
            } else {
                if (seconds < 10) {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed6f8), hours, minutes, seconds);
                } else {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed6ec), hours, minutes, seconds);
                }
            }
            break;
        }
        case 7: {
            int32_t minutes = FloatToInt(value) / 60;
            gp4::x87::Ext seconds = gp4::x87::ext_f32(value) - gp4::x87::ext_i32(minutes * 60);
            if (gp4::x87::fcom(seconds, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0f0))) & 0x100) {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6b8), minutes, gp4::x87::narrow(seconds));
            } else {
                SPRINTF(text, GP4_ARRAY(const char, 0x009ed6b0), minutes, gp4::x87::narrow(seconds));
            }
            break;
        }
        case 8: {
            int32_t total = FloatToInt(value);
            int32_t hours = total / 3600;
            int32_t minutes = (total - hours * 3600) / 60;
            gp4::x87::Ext seconds = gp4::x87::ext_f32(value) - gp4::x87::ext_i32(hours * 3600) -
                                    gp4::x87::ext_i32(minutes * 60);
            float ten = GP4_GLOBAL(float, 0x005fa0f0);
            if (gp4::x87::fcom(gp4::x87::ext_i32(minutes), gp4::x87::ext_f32(ten)) & 0x100) {
                if (gp4::x87::fcom(seconds, gp4::x87::ext_f32(ten)) & 0x100) {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed6a4), hours, minutes, gp4::x87::narrow(seconds));
                } else {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed698), hours, minutes, gp4::x87::narrow(seconds));
                }
            } else {
                if (gp4::x87::fcom(seconds, gp4::x87::ext_f32(ten)) & 0x100) {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed68c), hours, minutes, gp4::x87::narrow(seconds));
                } else {
                    SPRINTF(text, GP4_ARRAY(const char, 0x009ed680), hours, minutes, gp4::x87::narrow(seconds));
                }
            }
            break;
        }
        }
        if (text[0] != 0) {
            const char* p = text;
            do {
                ++p;
                ++length;
            } while (*p != 0);
        }
        Widen(dest, text, length);
        return length;
    }
    case 3: {
        const uint16_t* source = (const uint16_t*)gp4::thiscall_<0x005cb4c0, int32_t>(var);
        return CopyWide(dest, source);
    }
    case 4: {
        uint32_t index = gp4::thiscall_<0x005cbb50, uint32_t>(var);
        const uint16_t* source = (const uint16_t*)gp4::thiscall_<0x005b8f60, int32_t>(
            GP4_ARRAY(uint8_t, 0x00b36ac0), index);
        if (source == 0) {
            return 0;
        }
        return CopyWide(dest, source);
    }
    case 5:
        if (gp4::thiscall_<0x005cbd90, uint8_t>(var) == 1) {
            strcpy(text, GP4_ARRAY(const char, 0x009ed678));
            length = 4;
        } else {
            strcpy(text, GP4_ARRAY(const char, 0x009ed670));
            length = 5;
        }
        Widen(dest, text, length);
        return length;
    }
    return 0;
}
GP4_IMPL(0x005ba130, FUN_005ba130, "thiscall(ptr[0x10]:{8:i32{=0,1,2,3,4,5,6,7}, 0xc:u32{=0,1,2,3,4,5,6,7,8,9}}, ptr[0x200]:bytes) -> i32; gfields={0x00b47660:u8{=0,1}, 0x00b471c4:ptr[0x40]:{0x14:ptr[0x40]:{4:u32{=1}, 0x20:i32{=0,5,59,65,605,3605,3665,4210,36610,0xfffffff0}}, 0x18:ptr[0x40]:{4:u32{=2}, 0x20:f32{=0.25,5.5,9.5,10.5,75.25,605.0,665.75,3605.5,3665.25,36610.5,-3.5}}, 0x1c:ptr[0x40]:{4:u32{=3}, 0x24:ptr[0x40]:{0*8/2:u16{=0,0x41,0x42}}}, 0x20:ptr[0x40]:{4:u32{=4}, 0x24:i32{=0,1}, 0x28:ptr[0x10]:{0*2/4:i32{=0,1,2}}}, 0x24:ptr[0x40]:{4:u32{=5}, 0x18:u8{=0,1}}, 0x28:ptr[0x40]:{4:u32{=2}, 0x20:f32{=7.0,61.5,599.0,3599.5,4210.75}}, 0x2c:ptr[0x40]:{4:u32{=0,6}}}, 0x00b36b0c*3/4:nptr[0x20]:{0:ptr[0x40]:{0*8/2:u16{=0,0x41,0x42}}}}")
