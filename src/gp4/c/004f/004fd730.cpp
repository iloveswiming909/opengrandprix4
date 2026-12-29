#include <gp4/gp4.h>
#include <gp4/flags.h>

// Appends one character to the text-capture buffer 0x00aa2e50 (capture index 0x00669ed8, -1 = off).
// When the row key differs from the last one stored in 0x00aa2d48 and characters are already
// captured, a newline (0x0a) is inserted first; the row key is then remembered.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// The caller can read the flags after the call: those of the comparison with -1, or of the last index
// increment (which keeps the clear carry of the tests before it).
// FUNCTION: GP4 0x004fd730
void __cdecl MenuBridge_CollectCharIntoTextBuffer(gp4::Regs* r, uint8_t ch, uint32_t /*unused*/, int rowKey) {
    int index = GP4_GLOBAL(int, 0x00669ed8);
    if (index == -1) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(static_cast<uint32_t>(index), 0xffffffffu));
        return;
    }
    if (GP4_GLOBAL(int, 0x00aa2d48) != rowKey && index > 0) {
        GP4_ARRAY(uint8_t, 0x00aa2e50)[index] = 0x0a;
        index++;
    }
    GP4_GLOBAL(int, 0x00aa2d48) = rowKey;
    GP4_ARRAY(uint8_t, 0x00aa2e50)[index] = ch;
    GP4_GLOBAL(int, 0x00669ed8) = index + 1;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::inc32(static_cast<uint32_t>(index), 0));
}
GP4_IMPL(0x004fd730, MenuBridge_CollectCharIntoTextBuffer, "regs(arg0:u8, arg1:u32, arg2:i32{0,1,2,7}) -> (cf, pf, af, zf, sf, of); pop=12; globals=fuzz:i32+layout=log_004fd730")
