#include <gp4/gp4.h>

// Points item 3 of the menu at 0x0084335a at the current control set's 0x34-byte name record and runs
// the menu. Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052b67f
void __cdecl ControlSet_RunEditNameMenu(gp4::Regs* r) {
    r->eax = static_cast<uint32_t>(GP4_GLOBAL(uint8_t, 0x007ab544)) * 0x34u + 0x007ab5d5u;
    uint8_t* node = GP4_ARRAY(uint8_t, 0x0084335a);
    for (uint32_t link = 3; link != 0; --link) {
        node = *reinterpret_cast<uint8_t**>(node);
    }
    *reinterpret_cast<uint32_t*>(node + 0xe) = r->eax;
    r->ecx = 0u;
    r->edi = reinterpret_cast<uint32_t>(node);
    r->esi = 0x0084335au;
    gp4::call_regs(0x0053c8af, *r);
}
GP4_IMPL(0x0052b67f, ControlSet_RunEditNameMenu, "regs() -> (); globals=layout=texttable_00835846; gfields={0x007ab544:u8[0..7]}; model=0x53c8af")
