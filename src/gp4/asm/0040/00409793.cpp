#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


// FUNCTION: GP4 0x00409793
void __cdecl FUN_00409793(gp4::Regs* r) {
    CarDynamicData* body = reinterpret_cast<CarDynamicData*>(r->esi);
    body->unk_280 = 0;
    body->unk_27e = 0;
    body->unk_27a = 0;
    body->unk_278 = 0;
    body->unk_282 = 0;
    body->unk_27c = 0;
    r->eax = 0;
}
GP4_IMPL(0x00409793, FUN_00409793, "regs(esi:ptr[0x28a]:bytes) -> (eax)")
