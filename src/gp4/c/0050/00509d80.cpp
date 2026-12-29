#include <gp4/gp4.h>

#define g_dwF1AudioDataReceiverPtr GP4_GLOBAL(uint32_t, 0x00b1d3d8)
#define DAT_007ab18e GP4_GLOBAL(uint8_t, 0x007ab18e)
#define DAT_007ab18f GP4_GLOBAL(uint8_t, 0x007ab18f)
#define DAT_007ab190 GP4_GLOBAL(uint8_t, 0x007ab190)
#define DAT_007ab191 GP4_GLOBAL(uint8_t, 0x007ab191)
#define DAT_007ab192 GP4_GLOBAL(uint8_t, 0x007ab192)
#define DAT_007ab195 GP4_GLOBAL(uint8_t, 0x007ab195)
#define DAT_007ab196 GP4_GLOBAL(uint8_t, 0x007ab196)

// Runs the sound auto-configuration wizard action: build the temporary configuration object for the
// receiver's audio driver, detect the device, commit and apply the result, copy the seven result flags
// to the sound settings bytes, refresh the sound system and destroy the temporary object. Returns with
// the detection failure path when the driver or detection is absent. Callers read edx, not eax, so the
// register residue is carried through the original callees.
// FUNCTION: GP4 0x00509d80
void __cdecl Sound_RunAutoConfigure(gp4::Regs* r) {
    const uint32_t holder = *reinterpret_cast<uint32_t*>(g_dwF1AudioDataReceiverPtr + 4);
    const uint32_t driver = *reinterpret_cast<uint32_t*>(holder + 0x238);
    r->ecx = holder;
    r->eax = driver;
    if (driver == 0) {
        return;
    }

    uint32_t config[0x150 / 4];
    const uint32_t object = reinterpret_cast<uint32_t>(config);
    gp4::thiscall_<0x004d4f20, uint32_t>(config, reinterpret_cast<void*>(driver));

    gp4::Regs c = *r;
    c.ecx = object;
    gp4::call_regs(0x004d5140, c);
    if (c.eax != 0) {
        c.ecx = object;
        gp4::call_regs(0x004d4f80, c);
        r->edx = c.edx;
        return;
    }

    c.ecx = object;
    gp4::call_regs(0x004d5030, c);
    c.ecx = object;
    gp4::call_regs(0x004d5bf0, c);

    uint8_t out0 = 0, out1 = 0, out2 = 0, out3 = 0, out4 = 0, out5 = 0, out6 = 0;
    const uint32_t args[7] = {
        reinterpret_cast<uint32_t>(&out0), reinterpret_cast<uint32_t>(&out1),
        reinterpret_cast<uint32_t>(&out2), reinterpret_cast<uint32_t>(&out3),
        reinterpret_cast<uint32_t>(&out4), reinterpret_cast<uint32_t>(&out5),
        reinterpret_cast<uint32_t>(&out6)};
    c.ecx = object;
    gp4::call_regs_stdcall(0x004d6330, c, args);

    DAT_007ab18e = out3 != 1 ? 0 : 0xff;
    DAT_007ab18f = out0 != 1 ? 0 : 0xff;
    DAT_007ab192 = out1 != 1 ? 0 : 0xff;
    DAT_007ab190 = out5 != 1 ? 0xff : 0;
    DAT_007ab191 = out4 != 1 ? 0xff : 0;
    DAT_007ab195 = out6 != 1 ? 0xff : 0;
    DAT_007ab196 = out2 != 1 ? 0 : 0xff;

    c.eax = out2 != 1 ? 0 : 0xff;
    c.ecx = out4 != 1 ? 0xff : 0;
    c.edx = out6 != 1 ? 0xff : 0;
    gp4::call_regs(0x00503430, c);
    gp4::call_regs(0x005015e0, c);
    c.ecx = object;
    gp4::call_regs(0x004d4f80, c);
    r->edx = c.edx;
}
// The driver layout is the one proven by 0x004d5140 and 0x00509ca0: its voice slots are the small
// accepted stubs of the voice test, +0x1a4 chooses between the no-DirectSound failure and real detection.
GP4_IMPL(0x00509d80, Sound_RunAutoConfigure,
    "regs(edx:u32) -> (edx); gfields={0x00b1d3d8:ptr[0x10]:{4:ptr[0x240]:{0x238:nptr[0x290]:{*bytes, "
    "0:ptr[0x140]:{0x2c:u32{=0x005a8270}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a8270}, "
    "0x80:u32{=0x005a8270}, 0x84:u32{=0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a9d40}, 0x8c:u32{=0x005a82a0}, "
    "0x90:u32{=0x005a82a0}, 0x94:u32{=0x005a9d30}, 0x98:u32{=0x005a9d30}, 0x9c:u32{=0x005a82a0}, "
    "0xa0:u32{=0x005a82a0}, 0xa4:u32{=0x005a82a0}, 0xac:u32{=0x005ae580}, 0xbc:u32{=0x005cb680}, "
    "0xf8:u32{=0x005a8350}, 0x100:u32{=0x005a8350}, 0x138:u32{=0x005cb680}}, 0x20:u32{=0}, "
    "0x1a4:u32{=0,1,1,1}, 0x274:u8{=0,1}}}}, "
    "0x007ab18e:u8, 0x007ab18f:u8, 0x007ab190:u8, 0x007ab191:u8, 0x007ab192:u8, 0x007ab195:u8, 0x007ab196:u8}; "
    "env=dsound:usable+tick:wide; cases=24; seed=13813; maxinsn=64000000; wall=1800")
