#include <gp4/gp4.h>

#define DAT_009fb034 GP4_GLOBAL(uint32_t, 0x009fb034)
#define DAT_00a05c34 GP4_GLOBAL(int32_t, 0x00a05c34)

static __declspec(noinline) uint8_t* InitStackBase_0046b080() {
    return GP4_ARRAY(uint8_t, 0x00a03a28);
}

// FUNCTION: GP4 0x0046b080
void __cdecl InitStep_Enter(gp4::Regs* r) {
    const uint32_t fmt = GP4_REGS_ARG(0, uint32_t);
    const int32_t depth = DAT_00a05c34;
    if (depth >= 0x20) {
        r->eax = static_cast<uint32_t>(depth);
        return;
    }
    char text[1024];
    gp4::cdecl_<0x005dca00, int>(text, reinterpret_cast<const char*>(fmt), GP4_REGS_ARG_SLOT(1));
    uint8_t* const rec = InitStackBase_0046b080() + static_cast<uint32_t>(depth) * 0x110;
    gp4::cdecl_<0x005dba30, int>(rec, text, 0xff);
    rec[0xff] = 0;
    *reinterpret_cast<uint32_t*>(rec + 0x100) = gp4_frame_base() - 0x400;
    *reinterpret_cast<uint32_t*>(rec + 0x10c) = DAT_009fb034;
    DAT_00a05c34 = depth + 1;
    r->eax = static_cast<uint32_t>(depth + 1);
    r->edx = DAT_009fb034;
}
GP4_IMPL(0x0046b080, InitStep_Enter,
         "regs(edx:u32, arg0:ptr[0x20]:{0:u8{=65},1:u8{=0}}, arg1:u32, arg2:u32, arg3:u32, arg4:u32) -> (eax, edx); gfields={0x00a05c34:i32[0..32], 0x009fb034:u32}")
