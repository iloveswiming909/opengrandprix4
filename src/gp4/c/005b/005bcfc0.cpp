#include <gp4/gp4.h>

#pragma pack(push, 1)
struct SavedValue_005bcfc0 {
    uint32_t Type00;    // 1 or 4 choice index, 2 float bits, 3 UTF-16 string, 5 byte
    uint32_t Id04;      // element id
    const void* Data08;
};
#pragma pack(pop)

typedef void(__fastcall* SetValue_005bcfc0)(void* element, void* /*edx*/, uint32_t value, int32_t, int32_t);

#define DAT_00b304d4 GP4_ARRAY(uint8_t, 0x00b304d4)     // per element id: value changed
#define DAT_00b2f494 GP4_ARRAY(uint32_t, 0x00b2f494)    // per element id: control that changed it

// Pops the next record of the save stream (0x005bbca0 on the reader at 0x00b36ab0), null at the end.
static __forceinline SavedValue_005bcfc0* NextValue_005bcfc0(gp4::Regs& c) {
    c.ecx = 0x00b36ab0;
    gp4::call_regs(0x005bbca0, c);
    return reinterpret_cast<SavedValue_005bcfc0*>(c.eax);
}

// Loads the saved menu values: for each record of the stream, sets the element with that id through the setter of
// the record's type (slots +0x18, +0x14, +0x10, or 0x005cb550 for a string) and marks it changed. Callers read edx.
// FUNCTION: GP4 0x005bcfc0
void __cdecl FUN_005bcfc0(gp4::Regs* r) {
    void* self = reinterpret_cast<void*>(r->ecx);
    gp4::Regs c = *r;
    for (SavedValue_005bcfc0* saved = NextValue_005bcfc0(c); saved != nullptr; saved = NextValue_005bcfc0(c)) {
        void* element = gp4::thiscall_<0x005bcd00, void*>(self, saved->Id04);
        switch (saved->Type00) {
        case 1:
        case 4:
            (*reinterpret_cast<SetValue_005bcfc0**>(element))[0x18 / 4](
                element, nullptr, *static_cast<const uint32_t*>(saved->Data08), 1, 0);
            break;
        case 2:
            (*reinterpret_cast<SetValue_005bcfc0**>(element))[0x14 / 4](
                element, nullptr, *static_cast<const uint32_t*>(saved->Data08), 1, 0);
            break;
        case 3:
            gp4::thiscall_<0x005cb550, void>(element, saved->Data08, 1);
            break;
        case 5: {
            // only the low byte is the value: the original leaves the pointer's upper bytes above it
            const uint32_t value = (reinterpret_cast<uint32_t>(saved->Data08) & 0xffffff00u) |
                                   *static_cast<const uint8_t*>(saved->Data08);
            (*reinterpret_cast<SetValue_005bcfc0**>(element))[0x10 / 4](element, nullptr, value, 1, 0);
            break;
        }
        }
        DAT_00b304d4[saved->Id04] = 1;
        DAT_00b2f494[saved->Id04] = 9999;
        const uint32_t args[2] = {saved->Id04, 0};
        c.eax = saved->Id04;
        c.edx = saved->Id04;
        c.ecx = 0x00b348f8;
        gp4::call_regs_stdcall(0x005bb130, c, args);
    }
    r->edx = c.edx;
}
GP4_IMPL(0x005bcfc0, FUN_005bcfc0,
         "regs(ecx:ptr[0x100]:{0x10*3/4:ptr[0x40]:{0:u32{=0x005fa544}, 4:u32{=3}, 8:i32[1..0x38], 0x18*2/4:i32[0..8], "
         "0x20:i32[0..5], 0x24:ptr[0x40]:{0*8/2:u16{=0,1,0x41}}}, "
         "0x1c*54/4:ptr[0x40]:{0:u32{=0x005fa3e8,0x005fa4d0,0x005fa5b8,0x005fa62c,0x005fa45c}, 4:u32{=1,2,4,5,6}, "
         "8:i32[1..0x38], 0x18*2/4:i32[0..4], 0x20:i32[-1..4], 0x24:i32[0..7], 0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}}, "
         "edx:u32) -> (edx); globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; "
         "comfail=off; gfields={0x00b36ab0:nptr[0x20]:{8:nptr[0x40]:bytes}, 0x00b36ab4:u32{=0,1,2,3,3,2}, "
         "0x00b47670*32/4:ptr[0x40]:{0:u32{=1,2,4}, 4:u32[3..0x38], 8:u32{=0,1,2,3}, "
         "0xc:u32{=3}, 0x10:u32{=1,2}, 0x14:u32{=1,0x41,0x7f}, "
         "0x18:u32{=1,2,4}, 0x1c:u32[3..0x38], 0x20:u32{=0,1,2,3}, "
         "0x24:u32{=5,5,1,2,4,6,0}, 0x28:u32[3..0x38], 0x2c:u32{=0,1,2,3}}, "
         "0x00b476b0*32/4:i32{=0,12,24,36,48,48,48}, 0x00b476d0*32/4:i32{=0}, 0x00b476f3*8/1:u8{=0}, 0x00b4771b*8/1:u8{=0}}")
