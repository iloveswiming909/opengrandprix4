#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// Record in the table at the container's +0x1b4: +8 points to an object whose +0x14
// is a vertex block; +0xc is the slot index inside that block (stride 0x24).
struct Rec_004c6550 {
    uint8_t Unknown00[8];
    uint8_t* Obj08;
    uint32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct Obj_004c6550 {
    uint8_t Unknown00[0x14];
    uint8_t* Buf14;
};
struct Container_004c6550 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Rec_004c6550* Records1b4;
};
#pragma pack(pop)

#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_0065f074 GP4_GLOBAL(uint32_t, 0x0065f074)
#define DAT_0065f078 GP4_GLOBAL(uint32_t, 0x0065f078)
#define DAT_00a716e8 GP4_ARRAY(uint32_t, 0x00a716e8)
#define DAT_00a71768 GP4_GLOBAL(uint32_t, 0x00a71768)
#define DAT_00a7176c GP4_GLOBAL(uint32_t, 0x00a7176c)
#define DAT_00a71770 GP4_GLOBAL(uint32_t, 0x00a71770)
#define DAT_00a71774 GP4_GLOBAL(uint32_t, 0x00a71774)
#define DAT_00a71778 GP4_GLOBAL(uint32_t, 0x00a71778)
#define DAT_00a7177c GP4_GLOBAL(uint32_t, 0x00a7177c)
#define DAT_00a71780 GP4_GLOBAL(uint32_t, 0x00a71780)
#define DAT_00a71784 GP4_GLOBAL(uint32_t, 0x00a71784)
#define DAT_00a71788 GP4_GLOBAL(uint32_t, 0x00a71788)
#define DAT_00a7178c GP4_GLOBAL(uint32_t, 0x00a7178c)
#define DAT_00a71788f GP4_GLOBAL(float, 0x00a71788)
#define DAT_00a7178cf GP4_GLOBAL(float, 0x00a7178c)
#define DAT_00a71790 GP4_GLOBAL(uint32_t, 0x00a71790)
#define DAT_00a71794 GP4_GLOBAL(uint32_t, 0x00a71794)
#define DAT_00a71798 GP4_GLOBAL(uint32_t, 0x00a71798)
#define DAT_00a7179c GP4_GLOBAL(uint32_t, 0x00a7179c)
#define DAT_00a717a0 GP4_GLOBAL(uint32_t, 0x00a717a0)
#define DAT_00a717a4 GP4_GLOBAL(uint32_t, 0x00a717a4)
#define DAT_00a717a8 GP4_GLOBAL(uint32_t, 0x00a717a8)
#define DAT_00a717ad GP4_GLOBAL(uint8_t, 0x00a717ad)
#define DAT_00a717b4 GP4_GLOBAL(uint32_t, 0x00a717b4)
#define DAT_00a717d8 GP4_GLOBAL(uint32_t, 0x00a717d8)

// Refreshes the shared parameter block at 0xa71768 and writes its seven dwords into
// slot `Index0c` of every listed object. With DAT_00a717ad clear it first re-registers
// DAT_0065f074/DAT_0065f078 through UnkMaterialFunction (ecx = container, callee pops
// the three stack dwords) and derives two floats from DAT_00a717d8 (remainder and
// quotient over 4, scaled by DAT_005f06b4); set, the fields get fixed defaults.
// Returns the entry count DAT_00a717b4 in eax, like the original.
// FUNCTION: GP4 0x004c6550
int __cdecl FUN_004c6550() {
    if (DAT_00a717ad == 0) {
        gp4::Regs c = {};
        c.ecx = DAT_00a717a8;
        const uint32_t args[3] = {DAT_0065f074, DAT_0065f078, 0};
        gp4::call_regs_stdcall(0x00459290, c, args);
        DAT_00a717a0 = 0;
        DAT_00a7179c = 0;
        DAT_00a71798 = 0;
        DAT_00a71794 = 0;
        const uint32_t v = DAT_00a717d8;
        const uint32_t q = v >> 2;
        DAT_00a71788f = gp4::x87::narrow_f32(
            gp4::x87::ext_i64(static_cast<int64_t>(v - q * 4)) * gp4::x87::ext_f32(DAT_005f06b4));
        DAT_00a71784 = 0;
        DAT_00a71780 = 0;
        DAT_00a71778 = 0;
        DAT_00a71774 = 0;
        DAT_00a71770 = 0;
        DAT_00a7176c = 0;
        DAT_00a717a4 = 0x3f800000;
        DAT_00a71790 = 0x3f800000;
        DAT_00a7178cf = gp4::x87::narrow_f32(
            gp4::x87::ext_i64(static_cast<int64_t>(q)) * gp4::x87::ext_f32(DAT_005f06b4));
        DAT_00a71768 = 0x3e800000;
        DAT_00a7177c = 0x3e800000;
    } else {
        DAT_00a717a0 = 0;
        DAT_00a7179c = 0;
        DAT_00a71798 = 0;
        DAT_00a71794 = 0;
        DAT_00a7178cf = 0.0f;
        DAT_00a71788f = 0.0f;
        DAT_00a71784 = 0;
        DAT_00a71780 = 0;
        DAT_00a71778 = 0;
        DAT_00a71774 = 0;
        DAT_00a71770 = 0;
        DAT_00a7176c = 0;
        DAT_00a717a4 = 0x3f800000;
        DAT_00a71790 = 0x3f800000;
        DAT_00a7177c = 0x3f800000;
        DAT_00a71768 = 0x3f800000;
    }
    uint32_t i = 0;
    if (DAT_00a717b4 != 0) {
        do {
            Container_004c6550* cont =
                reinterpret_cast<Container_004c6550*>(static_cast<uintptr_t>(DAT_00a717a8));
            const uint32_t idx = DAT_00a716e8[i];
            Rec_004c6550* rec;
            if (idx < cont->Count1b0) {
                rec = cont->Records1b4 + idx;
            } else {
                rec = nullptr;
            }
            i = i + 1;
            uint32_t* dst = reinterpret_cast<uint32_t*>(
                reinterpret_cast<Obj_004c6550*>(rec->Obj08)->Buf14 + rec->Index0c * 0x24 + 4);
            dst[0] = DAT_0065f074;
            dst[1] = DAT_00a71768;
            dst[2] = DAT_00a7176c;
            dst[3] = DAT_00a71778;
            dst[4] = DAT_00a7177c;
            dst[5] = DAT_00a71788;
            dst[6] = DAT_00a7178c;
        } while (i < DAT_00a717b4);
    }
    return static_cast<int>(DAT_00a717b4);
}
GP4_IMPL(0x004c6550, FUN_004c6550,
         "cdecl() -> i32; gfields={0x00a717ad:u8{=0,1}, 0x00a717b4:u32{=0,1,2,3}, 0x00a716e8*4/4:u32[0..3], 0x00a717d8:u32, 0x0065f074:i32[0..3], 0x0065f078:i32, 0x00a717a8:ptr[0x210]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{8*4/0x34:ptr[0x18]:{0x14:ptr[0xa0]:bytes}, 0xc*4/0x34:u32[0..3]}, 0x20c:ptr[0x20]:bytes}}")
