#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005bb3b0 { int32_t Value00; uint8_t Unknown04[4]; Node_005bb3b0* Next08; };
struct Unknown_005bb3b0 { uint8_t Unknown00[4]; Node_005bb3b0* Current04; };
#pragma pack(pop)

// Advances Current to its Next link when that is set, then returns the first dword of Current; 0 when null.
// FUNCTION: GP4 0x005bb3b0
int32_t __fastcall FUN_005bb3b0(Unknown_005bb3b0* self, void* /*edx*/) {
    Node_005bb3b0* cur = self->Current04;
    if (cur != nullptr) {
        Node_005bb3b0* next = cur->Next08;
        if (next == nullptr) {
            return 0;
        }
        self->Current04 = next;
    }
    cur = self->Current04;
    if (cur == nullptr) {
        return 0;
    }
    return cur->Value00;
}
GP4_IMPL(0x005bb3b0, FUN_005bb3b0, "thiscall(ptr[0x10]:{4:nptr[0x10]:{8:nptr[0x10]:{8:nptr[0x10]:bytes}}}) -> i32")
