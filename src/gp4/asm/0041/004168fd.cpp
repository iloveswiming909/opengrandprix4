#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


// esi = car record, ebp = the signed dword [0x00638ce0] (ecx = [0x00638cd8] is loaded as well).
// Byte +0x71 bit 2 mirrors "ebp < 0". Unless +0xff bit 0 is set: +0x21d bit 7 is raised when it is
// clear and either ebp >= 0x1d5, or (+0x26b bit 3 clear, signed byte +0xe4 outside 2..5 and either
// +0xce bit 6 or +0xff bit 3); ebp >= 0x75500 then sets +0xff bit 0 and +0x21d bit 7 as well.
// The routine ends in 0x0041ccd0, whose register results (eax, ebx, edx) and flags are the result.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004168fd
void __cdecl CarPhys_UpdateMoveFlags_ESI(gp4::Regs* r) {
    CarDynamicData* car = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));

    r->ecx = GP4_GLOBAL(uint32_t, 0x00638cd8);
    r->ebp = GP4_GLOBAL(uint32_t, 0x00638ce0);
    const int32_t value = static_cast<int32_t>(r->ebp);

    car->flags_0x71 &= 0xfbu;
    if (value < 0) {
        car->flags_0x71 |= 4u;
    }

    if ((car->flags_0x0FF & 1u) == 0u) {
        if ((car->unk_21d & 0x80u) == 0u) {
            bool raise = false;
            if (value >= 0x1d5) {
                raise = true;
            } else if ((car->unk_26b & 8u) == 0u) {
                if (static_cast<int8_t>(car->pitSeq) < 2 || static_cast<int8_t>(car->pitSeq) > 5) {
                    raise = (car->flags_0x0CE & 0x40u) != 0u || (car->flags_0x0FF & 8u) != 0u;
                }
            }
            if (raise) {
                car->unk_21d |= 0x80u;
            }
        }
        if (value >= 0x75500) {
            car->flags_0x0FF |= 1u;
            car->unk_21d |= 0x80u;
        }
    }

    gp4::Regs call = *r;
    call.st_in = 0;
    call.st_out = 0;
    gp4::call_regs(0x0041ccd0, call);

    r->eax = call.eax;
    r->ebx = call.ebx;
    r->ecx = call.ecx;
    r->edx = call.edx;
    r->ebp = call.ebp;
    r->eflags = (r->eflags & ~0x8d5u) | (call.eflags & 0x8d5u);
}
GP4_IMPL(0x004168fd, CarPhys_UpdateMoveFlags_ESI, "regs(esi:ptr[0x273]:layout=car_004168fd) -> (eax, ebx, ecx, edx, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=view_00609860+trig_00622e98+pos_0041ccd0")
