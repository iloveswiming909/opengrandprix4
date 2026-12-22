#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7680Obj {
    uint32_t** Vtable00;
    int32_t Kind04;
};
struct Unknown_005b7680 {
    uint8_t Unknown00[0x684];
    uint32_t Out684;
    uint32_t Out688;
    uint8_t Out68c;
};
#pragma pack(pop)

typedef void(__fastcall* Slot_005b7680)(Unknown_005b7680Obj*, void*, void*);

// Clears the three output cells at +0x684/+0x688/+0x68c, looks up object `index` in the table at 0x00b471c4
// and, by its kind (+4), fills the matching cell through the object's virtual method (+0x44, +0x40, +0x3c) or
// calls 0x005cb4c0 (kind 3). Returns the cell address (or the callee's result), 0 if none.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005b7680
uint32_t __fastcall GuiMgr_GetControlValuePtr(Unknown_005b7680* self, void* /*edx*/, int32_t index) {
    uint32_t* cell4 = &self->Out684;
    uint32_t* cell8 = &self->Out688;
    uint8_t* cellc = &self->Out68c;
    *cell4 = 0;
    *cell8 = 0;
    *cellc = 0;
    Unknown_005b7680Obj* obj = (Unknown_005b7680Obj*)gp4::thiscall_<0x005bcd00, int>(GP4_GLOBAL(void*, 0x00b471c4), index);
    if (obj != nullptr) {
        switch (obj->Kind04) {
        case 1:
            ((Slot_005b7680)*(uint32_t*)((uint8_t*)obj->Vtable00 + 0x44))(obj, nullptr, cell4);
            return (uint32_t)cell4;
        case 2:
            ((Slot_005b7680)*(uint32_t*)((uint8_t*)obj->Vtable00 + 0x40))(obj, nullptr, cell8);
            return (uint32_t)cell8;
        case 3:
            return gp4::thiscall_<0x005cb4c0, int>(obj);
        case 4:
            ((Slot_005b7680)*(uint32_t*)((uint8_t*)obj->Vtable00 + 0x44))(obj, nullptr, cell4);
            return (uint32_t)cell4;
        case 5:
            ((Slot_005b7680)*(uint32_t*)((uint8_t*)obj->Vtable00 + 0x3c))(obj, nullptr, cellc);
            return (uint32_t)cellc;
        }
    }
    return 0;
}
GP4_IMPL(0x005b7680, GuiMgr_GetControlValuePtr, "thiscall(ptr[0x700]:bytes, i32[0..0x38]) -> u32; gfields={0x00b471c4:ptr[0x100]:{0x14*0x38/4:nptr[0x40]:{0:ptr[0x50]:{0x3c:u32{=0x0046b3c0},0x40:u32{=0x0046b3c0},0x44:u32{=0x0046b3c0}}, 4:u32[0..6]}}}")
