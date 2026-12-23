#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
// The fields of DirectInput's DIDEVICEOBJECTINSTANCEA that the callback reads.
struct DIDEVICEOBJECTINSTANCEA {
    uint32_t dwSize;
    uint32_t guidType[4];
    uint32_t dwOfs;
    uint32_t dwType;
    uint32_t dwFlags;
};
#pragma pack(pop)

#define g_abDInput_JoyNameHasThrustmaster_4 GP4_ARRAY(uint8_t, 0x00ae6968)
#define g_abDInput_JoyIsThrustmasterFF_4 GP4_ARRAY(uint8_t, 0x00ae6a14)
#define g_abDInput_JoyHasSlider_4 GP4_ARRAY(uint8_t, 0x00ae6ac8)
#define g_anDInput_JoyFFAxisCount_4 GP4_ARRAY(uint32_t, 0x00ae6acc)
#define DAT_005f6410 GP4_ARRAY(const uint32_t, 0x005f6410)

// DirectInput object enumeration callback: counts the force-feedback actuators of the joystick whose index
// pvRef points at (marking a Thrustmaster one), notes a slider object, and caps the count at 2.
// Returns DIENUM_CONTINUE; ecx, edx and the flags of the last compare are left for the caller.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005066e0
void __cdecl DInput_EnumObjectsCallback_CountFFAxes(gp4::Regs* r, const DIDEVICEOBJECTINSTANCEA* object,
                                                    const uint32_t* context) {
    const uint32_t joy = *context;
    if (object->dwFlags & 1) {
        ++g_anDInput_JoyFFAxisCount_4[joy];
        if (g_abDInput_JoyNameHasThrustmaster_4[joy] != 0) {
            g_abDInput_JoyIsThrustmasterFF_4[joy] = 1;
        }
    }
    const uint32_t* type = reinterpret_cast<const uint32_t*>(&object->guidType);
    int i = 0;
    while (i < 4 && type[i] == DAT_005f6410[i]) {
        ++i;
    }
    if (i == 4) {
        g_abDInput_JoyHasSlider_4[joy] = 1;
    }
    const uint32_t count = g_anDInput_JoyFFAxisCount_4[joy];
    if (count > 2) {
        g_anDInput_JoyFFAxisCount_4[joy] = 2;
    }
    r->eax = 1;
    r->ecx = 2;
    r->edx = joy;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(count, 2));
}
GP4_IMPL(0x005066e0, DInput_EnumObjectsCallback_CountFFAxes, "regs(arg0:ptr[0x20]:{4:u32{=0xa36d02e4,0xa36d02e4,0xa36d02e4,0}, 8:u32{=0x11cfc9f3,0x11cfc9f3,0x11cfc9f3,0}, 0xc:u32{=0x4544c7bf,0x4544c7bf,0x4544c7bf,0}, 0x10:u32{=0x5453,0x5453,0x5453,0}, 0x1c:u32[0..3]}, arg1:ptr[0x10]:{0:u32[0..3]}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=8; gfields={0x00ae6968*4:u8{=0,1}, 0x00ae6a14*4:u8{=0,1}, 0x00ae6ac8*4:u8{=0,1}, 0x00ae6acc*4/4:u32{=0,1,2,3,0xffffffff}}")
