#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00409793
void __cdecl Car_SetJacksDown_ESI(gp4::Regs* r) {
    CarDynamicData* body = reinterpret_cast<CarDynamicData*>(r->esi);
    body->unk_280 = 0;
    body->unk_27e = 0;
    body->unk_27a = 0;
    body->unk_278 = 0;
    body->unk_282 = 0;
    body->unk_27c = 0;
    r->eax = 0;
}
GP4_IMPL(0x00409793, Car_SetJacksDown_ESI, "regs(esi:ptr[0x28a]:bytes) -> (eax)")
