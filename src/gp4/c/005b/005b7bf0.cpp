#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7bf0 {
    Unknown_005b7bf0* Next00;
    uint32_t Value04;
    uint32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
    uint32_t Value14;
};
#pragma pack(pop)

// Callers can read more than eax after the call, so the outputs are the registers the original leaves.
// FUNCTION: GP4 0x005b7bf0
void __cdecl FUN_005b7bf0(gp4::Regs* r, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    auto* storage = gp4::cdecl_<0x00446a40, Unknown_005b7bf0*>(0x18);
    auto* record = storage ? gp4::thiscall_<0x005b7bb0, Unknown_005b7bf0*>(storage) : nullptr;
    record->Value04 = a;
    record->Value08 = b;
    record->Value0c = c;
    record->Value10 = d;
    record->Value14 = e;
    Unknown_005b7bf0* next = GP4_GLOBAL(Unknown_005b7bf0*, 0x00b47670);
    record->Next00 = next;
    GP4_GLOBAL(Unknown_005b7bf0*, 0x00b47670) = record;
    r->eax = reinterpret_cast<uint32_t>(record);
    r->ecx = e;
    r->edx = reinterpret_cast<uint32_t>(next);
}
GP4_IMPL(0x005b7bf0, FUN_005b7bf0, "regs(arg0:u32, arg1:u32, arg2:u32, arg3:u32, arg4:u32) -> (eax, ecx, edx); pop=0x14; globals=fuzz:i32")
