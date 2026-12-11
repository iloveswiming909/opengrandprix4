#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005b9d80 {
    int32_t Value;
    Node_005b9d80* Next;
};
struct Unknown_005b9d80 {
    uint8_t Unknown00[0x84];
    Node_005b9d80* List84;
};
#pragma pack(pop)

// Finds the list value with the smallest (target - value); eax = that value (0 when none).
// Exit ecx is the last difference computed (the object pointer when the list is empty); callers read it.
// FUNCTION: GP4 0x005b9d80
void __cdecl FUN_005b9d80(gp4::Regs* r, int32_t target) {
    const Unknown_005b9d80* self = reinterpret_cast<const Unknown_005b9d80*>(r->ecx);
    int32_t best = 0;
    int32_t bestDiff = 99999;
    uint32_t lastDiff = r->ecx;
    for (const Node_005b9d80* n = self->List84; n != nullptr; n = n->Next) {
        int32_t d = target - n->Value;
        lastDiff = static_cast<uint32_t>(d);
        if (d < bestDiff) {
            best = n->Value;
            bestDiff = d;
        }
    }
    r->eax = static_cast<uint32_t>(best);
    r->ecx = lastDiff;
}
GP4_IMPL(0x005b9d80, FUN_005b9d80, "regs(ecx:ptr[0x100]:{0x84:nptr[0x10]:{0:i32[-100..100], 4:nptr[0x10]:{0:i32[-100..100], 4:u32{=0}}}}, eax:u32, edx:u32, arg0:i32[-100..100]) -> (eax, ecx); pop=4")
