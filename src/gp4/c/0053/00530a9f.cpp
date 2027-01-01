#include <gp4/gp4.h>
#include <gp4/flags.h>

// Walks the three 0x3c-byte calibration records; a record with status 5 (testing) becomes 3
// (failed) and gconfig.txt is saved.
// FUNCTION: GP4 0x00530a9f
void __cdecl GfxCalib_MarkTestingRecordsFailed(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    uint32_t record = 0x00827160u;
    uint32_t remaining = 3u;
    uint32_t arith = 0u;
    do {
        uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(record));
        if (p[5] == 5u) {
            p[5] = 3u;
            c.ebx = record;
            c.ecx = remaining;
            gp4::call_regs(0x0053118d, c);
        }
        arith = gp4::flags::add32(record, 0x3cu);
        record += 0x3cu;
        remaining -= 1u;
    } while (remaining != 0u);
    c.ebx = record;
    c.ecx = 0u;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(1u, arith));
    *r = c;
}
GP4_IMPL(0x00530a9f, GfxCalib_MarkTestingRecordsFailed, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x00822258:ptr[0xe5a00]:bytes, 0x00833f1c:ptr[0x40]:bytes,0x00827165*3/0x3c:u8{=0,1,2,3,4,5}, 0x00838786*8/4:ptr[0x40]:u8{=0,1,2,3,5,6,7,8,9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x20,0x41,0x7f,0x80,0xff}, 0x00827166*4/0x3c:u8, 0x00827164*4/0x3c:u8, 0x00827167*4/0x3c:u8, 0x00827188*4/0x3c:u32, 0x0082718c*4/0x3c:u32, 0x00827190*4/0x3c:u32, 0x00827194*4/0x3c:u32, 0x00827198*4/0x3c:u32, 0x0082719c*4/0x3c:u32, 0x00826d11:ptr[0x80]:{0*0x14/1:u8{0x41,0x42,0x43}, 0x34:u32[0..0x3ff], 0x38:ptr[0x100]:u8{=0,0,0,1,2}, 0x3c:u32[1..0x40], 0x44:i32[-0x100..0x100], 0x48:i32[-0x100..0x100], 0x50:u8[0..0x24], 0x53:u8{=0xff,0,1}, 0x54:u8{=0xff,0,1}, 0x55:u8{0,1,2,3,4,5,6,7,8,0xff}, 0x56:u8{=0xff,0,1}}, 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00829704:u32{=0xfffffffe}}; wall=900; maxinsn=20000000")
