#include <gp4/gp4.h>

struct Obj_004d4b00;
struct Child_004d4b00;
typedef void(__fastcall* ChildSlot8)(Child_004d4b00*);
typedef void(__stdcall* ListGetSlot8)(Obj_004d4b00*, int, Child_004d4b00**, void*);

#pragma pack(push, 1)
struct Child_004d4b00 { void** Vtbl; };
struct Obj_004d4b00 { void** Vtbl; uint16_t Count; };
struct Unknown_004d4b00 { uint8_t Unknown00[0x54]; Obj_004d4b00* List54; };
#pragma pack(pop)

// Calls FUN_005ae990, then for each entry of the list at +0x54 fetches a child object through
// vtable slot +8 and, when one comes back, calls its slot +8.
// FUNCTION: GP4 0x004d4b00
int __fastcall FUN_004d4b00(Unknown_004d4b00* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    Obj_004d4b00* list = self->List54;
    uint16_t i = 0;
    while (i < list->Count) {
        Child_004d4b00* child = nullptr;
        uint16_t tmp[1];
        typedef void(__fastcall * Get)(Obj_004d4b00*, void*, int, Child_004d4b00**, uint16_t*);
        ((Get)list->Vtbl[2])(list, nullptr, i, &child, tmp);
        if (child != nullptr) {
            ((ChildSlot8)child->Vtbl[2])(child);
        }
        list = self->List54;
        ++i;
    }
    return 0;
}
GP4_IMPL(0x004d4b00, FUN_004d4b00, "thiscall(ptr[0x114]:layout=type_Class_005f0e3c+kids_004d4b00) -> i32")
