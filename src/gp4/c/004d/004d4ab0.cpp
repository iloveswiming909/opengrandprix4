#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d4ab0_Table { uint32_t* Vtable00; uint16_t Count04; };
struct Unknown_004d4ab0 {
    uint8_t Unknown00[0x54];
    Unknown_004d4ab0_Table* Table54;
};
#pragma pack(pop)

typedef int(__fastcall* FetchFn)(void* self, void* edx, int index, void** out, void* extra);
typedef int(__fastcall* ReleaseFn)(void* self, void* edx);

// Walks the entries of the table at +0x54: asks each (slot +8) for its object and calls that object's slot +4.
// Always returns 0.
// FUNCTION: GP4 0x004d4ab0
int __fastcall FUN_004d4ab0(Unknown_004d4ab0* self, void* /*edx*/) {
    uint8_t extra[2];
    gp4::cdecl_<0x005ae990, void>();
    Unknown_004d4ab0_Table* t = self->Table54;
    for (uint16_t i = 0; i < t->Count04; ) {
        void** obj = nullptr;
        ((FetchFn)t->Vtable00[2])(t, nullptr, i, (void**)&obj, extra);
        if (obj != nullptr) {
            ((ReleaseFn)(*(uint32_t**)obj)[1])(obj, nullptr);
        }
        t = self->Table54;
        i = (uint16_t)(i + 1);
    }
    return 0;
}
GP4_IMPL(0x004d4ab0, FUN_004d4ab0, "thiscall(ptr[0x60]:{0x54:ptr[0x40]:{0:u32{=0x005f9c4c}, 4:u16[0..3], 6:u16[0..3], 8:ptr[0x40]:{0*8/4:nptr[0x40]:{0:ptr[0x40]:{4:u32{=0x005cb680}}}}, 0xc:ptr[0x20]:bytes}}) -> i32")
