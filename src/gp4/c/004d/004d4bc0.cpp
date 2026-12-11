#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Obj_004d4bc0 { void** Vtbl; uint16_t Count; };
struct Unknown_004d4bc0 { uint8_t Unknown00[0x54]; Obj_004d4bc0* List54; uint8_t Unknown58[8]; uint32_t* Items60; uint8_t Capacity64; uint8_t Count65; };
#pragma pack(pop)

// Calls FUN_005ae990, clears the dword list at +0x60 (capacity byte +0x64), resets the count at +0x65, then for each
// entry of the child list at +0x54 fetches a child through vtable slot +8 and recurses into it.
// FUNCTION: GP4 0x004d4bc0
int __fastcall FUN_004d4bc0(Unknown_004d4bc0* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    for (int i = 0; i < (int)self->Capacity64; i++) {
        self->Items60[i] = 0;
    }
    Obj_004d4bc0* list = self->List54;
    self->Count65 = 0;
    uint16_t i = 0;
    while (i < list->Count) {
        void* child = nullptr;
        uint16_t tmp[1];
        typedef void(__fastcall * Get)(Obj_004d4bc0*, void*, int, void**, uint16_t*);
        ((Get)list->Vtbl[2])(list, nullptr, i, &child, tmp);
        if (child != nullptr) {
            gp4::thiscall_<0x004d4bc0, int>(child);
        }
        list = self->List54;
        ++i;
    }
    return 0;
}
GP4_IMPL(0x004d4bc0, FUN_004d4bc0, "thiscall(ptr[0x114]:layout=type_Class_005f0e3c+kids_004d4b00) -> i32")
