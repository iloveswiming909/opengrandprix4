#include <gp4/gp4.h>

#define DAT_00a58b20 GP4_GLOBAL(uint32_t, 0x00a58b20)
#define DAT_00a58440 GP4_GLOBAL(uint32_t, 0x00a58440)
#define DAT_00a58b2c GP4_GLOBAL(uint32_t, 0x00a58b2c)
#define DAT_00a58455 GP4_GLOBAL(uint8_t, 0x00a58455)
#define DAT_00a58450 GP4_GLOBAL(int32_t, 0x00a58450)
#define DAT_00a58b28 GP4_GLOBAL(uint32_t, 0x00a58b28)
#define DAT_00a58b1c GP4_GLOBAL(uint32_t, 0x00a58b1c)

static void ReleaseId(uint32_t handles, uint32_t id) {
    gp4::Regs c = {};
    c.ecx = handles;
    c.eax = id;
    const uint32_t args[1] = {id};
    gp4::call_regs_stdcall(0x00451220, c, args);
}

static __declspec(noinline) int32_t* IdTable() { return GP4_ARRAY(int32_t, 0x0064a908); }
static __declspec(noinline) uint8_t* SlotBlocks() { return GP4_ARRAY(uint8_t, 0x00a57fc0); }

// Releases the pool ids held in the globals (main id, extra table, slot blocks, default block).
// FUNCTION: GP4 0x004a1e40
void __cdecl CarTextures_FreePools() {
    const uint32_t handles = *reinterpret_cast<uint32_t*>(DAT_00a58b20 + 4);
    ReleaseId(handles, DAT_00a58440);
    if (DAT_00a58b2c != 0) {
        gp4::Regs c = {};
        c.ecx = *reinterpret_cast<uint32_t*>(DAT_00a58b20 + 4);
        const uint32_t args[1] = {0x00a58b2c};
        gp4::call_regs_stdcall(0x0044f350, c, args);
        DAT_00a58b2c = 0;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(DAT_00a58455); i++) {
        if (IdTable()[i] != -1) {
            ReleaseId(handles, static_cast<uint32_t>(IdTable()[i]));
        }
    }
    if (DAT_00a58b20 != 0) {
        const uint32_t h2 = *reinterpret_cast<uint32_t*>(DAT_00a58b20 + 4);
        while (DAT_00a58b28 != 0) {
            DAT_00a58b28 = DAT_00a58b28 - 1;
            gp4::cdecl_<0x004a1d70, int>(SlotBlocks() + DAT_00a58b28 * 0x3c);
        }
        gp4::cdecl_<0x004a1d70, int>(&GP4_ARRAY(uint8_t, 0x00a58ad4)[0]);
        if (DAT_00a58450 != -1) {
            ReleaseId(h2, static_cast<uint32_t>(DAT_00a58450));
            DAT_00a58450 = -1;
        }
        DAT_00a58b20 = 0;
    }
    if (DAT_00a58b1c != 0) {
        gp4::cdecl_<0x004b3890, int>(&GP4_ARRAY(uint8_t, 0x00a58b1c)[0]);
    }
}
GP4_IMPL(0x004a1e40, CarTextures_FreePools, "cdecl() -> void; globals=fuzz:i32; gfields={0x00a58b20:ptr[0x10]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 0x00a58440:u32{=0,1,2}, 0x00a58b2c:u32{=0,0x00a80100}, 0x00a58455:u8[0..4], 0x0064a908*4/4:i32{=-1,0,1}, 0x00a58b28:u32[0..3], 0x00a57fc0*0x2d/4:i32{=-1,0,1}, 0x00a58ad4*10/4:i32{=-1,0,1}, 0x00a58450:i32{=-1,0,1}, 0x00a58b1c:nptr[4]:layout=cell_004b3890, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
