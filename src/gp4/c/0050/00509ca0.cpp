#include <gp4/gp4.h>

#define g_dwF1AudioDataReceiverPtr GP4_GLOBAL(uint32_t, 0x00b1d3d8)
#define DAT_007ab190 GP4_GLOBAL(uint8_t, 0x007ab190)
#define DAT_007ab191 GP4_GLOBAL(uint8_t, 0x007ab191)
#define DAT_007ab195 GP4_GLOBAL(uint8_t, 0x007ab195)

#pragma pack(push, 1)
// The seven byte outputs of 0x004d6330, in the original's stack order (byte 0 is not used).
struct AutoConfigFlags_00509ca0 {
    uint8_t Unused0;
    uint8_t Out4;       // no hardware flag at +0x148
    uint8_t Out5;       // no voices of the first kind (+0x138)
    uint8_t Out6;       // no voices of the second kind (+0x134)
    uint8_t Out3;
    uint8_t Out1;
    uint8_t Out0;
    uint8_t Out2;
};
#pragma pack(pop)

// Runs the sound auto-configuration on the game's audio driver (the pointer at +0x238 of the receiver's
// object): builds a temporary configuration object on the stack, detects (0x004d5140), copies three result
// flags to the settings bytes (0 when set, 0xff when not) and saves the result (0x004d5030), whose code is
// returned. Returns 0 when there is no driver or the detection fails.
// The caller reads edx too, so the registers are carried through the calls.
// FUNCTION: GP4 0x00509ca0
void __cdecl Sound_GetAutoConfigState_RetEAX(gp4::Regs* r) {
    const uint32_t holder = *reinterpret_cast<uint32_t*>(g_dwF1AudioDataReceiverPtr + 4);
    const uint32_t driver = *reinterpret_cast<uint32_t*>(holder + 0x238);
    r->ecx = holder;
    r->eax = driver;
    if (driver == 0) {
        return;
    }

    AutoConfigFlags_00509ca0 flags;
    uint32_t config[0x150 / 4];
    const uint32_t object = reinterpret_cast<uint32_t>(config);
    gp4::thiscall_<0x004d4f20, uint32_t>(config, reinterpret_cast<void*>(driver));

    gp4::Regs c = *r;
    c.ecx = object;
    gp4::call_regs(0x004d5140, c);
    if (c.eax != 0) {
        c.ecx = object;
        gp4::call_regs(0x004d4f80, c);
        r->eax = 0;
        r->ecx = c.ecx;
        r->edx = c.edx;
        return;
    }

    const uint32_t args[7] = {
        reinterpret_cast<uint32_t>(&flags.Out0), reinterpret_cast<uint32_t>(&flags.Out1),
        reinterpret_cast<uint32_t>(&flags.Out2), reinterpret_cast<uint32_t>(&flags.Out3),
        reinterpret_cast<uint32_t>(&flags.Out4), reinterpret_cast<uint32_t>(&flags.Out5),
        reinterpret_cast<uint32_t>(&flags.Out6)};
    c.ecx = object;
    gp4::call_regs_stdcall(0x004d6330, c, args);

    DAT_007ab190 = flags.Out5 != 1 ? 0xff : 0;
    DAT_007ab191 = flags.Out4 != 1 ? 0xff : 0;
    DAT_007ab195 = flags.Out6 != 1 ? 0xff : 0;

    c.ecx = object;
    gp4::call_regs(0x004d5030, c);
    const uint32_t result = c.eax;
    c.ecx = object;
    gp4::call_regs(0x004d4f80, c);

    r->eax = result;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
// The driver's voice slots are the small accepted stubs of the voice test 0x004d5540.
GP4_IMPL(0x00509ca0, Sound_GetAutoConfigState_RetEAX,
    "regs(edx:u32) -> (eax, ecx, edx); gfields={0x00b1d3d8:ptr[0x10]:{4:ptr[0x240]:{0x238:nptr[0x290]:{*bytes, "
    "0:ptr[0x140]:{0x2c:u32{=0x005a8270}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a8270}, "
    "0x80:u32{=0x005a8270}, 0x84:u32{=0x005a8350,0x005a8350,0x005a8350,0x005a9d40}, 0x9c:u32{=0x005a82a0}, "
    "0xa0:u32{=0x005a82a0}, 0xac:u32{=0x005ae580}, 0xbc:u32{=0x005cb680}}, 0x1a4:u32{=0,1,1,1}, 0x274:u8{=0,1}}}}, "
    "0x007ab190:u8, 0x007ab191:u8, 0x007ab195:u8}; env=dsound:usable; cases=24; maxinsn=64000000; wall=1800")
