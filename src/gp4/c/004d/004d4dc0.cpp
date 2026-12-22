#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d4dc0_Child {
    uint8_t Unknown00[0x8c];
    uint8_t Value8c;
};
struct Unknown_004d4dc0_List {
    void** Vtable00;
    uint16_t Count04;
};
struct Unknown_004d4dc0 {
    uint8_t Unknown00[0x54];
    Unknown_004d4dc0_List* List54;
    uint8_t Unknown58[8];
    Unknown_004d4dc0_Child** Children60;
    uint8_t ChildCount64;
    uint8_t Unknown65;
    uint8_t Value66;
};
#pragma pack(pop)

typedef int(__fastcall* ListEnumFn)(Unknown_004d4dc0_List* list, void* edx, int index, int* outItem, int* arg);

// Sets the byte value (0x66) on this node, on every child in the pointer array at +0x60, and recurses
// into each item the list at +0x54 reports through its enumeration slot (+8); skipped if unchanged.
// FUNCTION: GP4 0x004d4dc0
int __fastcall ObjectTree_SetFlagRecursive(Unknown_004d4dc0* self, void* /*edx*/, int value) {
    gp4::cdecl_<0x005ae990, void>();
    const uint8_t b = (uint8_t)value;
    if (b != self->Value66) {
        int i = 0;
        if (self->ChildCount64 != 0) {
            do {
                Unknown_004d4dc0_Child* child = self->Children60[i];
                if (child != 0) {
                    child->Value8c = b;
                }
                ++i;
            } while (i < (int)self->ChildCount64);
        }
        Unknown_004d4dc0_List* list = self->List54;
        uint16_t idx = 0;
        if (list->Count04 != 0) {
            do {
                int item = 0;
                int arg = value;
                ((ListEnumFn)list->Vtable00[2])(list, 0, idx, &item, &arg);
                if (item != 0) {
                    gp4::thiscall_<0x004d4dc0, int>((void*)(uintptr_t)item, value);
                }
                list = self->List54;
                ++idx;
            } while (idx < list->Count04);
        }
    }
    self->Value66 = b;
    return 0;
}
GP4_IMPL(0x004d4dc0, ObjectTree_SetFlagRecursive, "thiscall(ptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0,1,2,3}, 6:u16{=3}, 8:ptr[0xc]:{0*3/4:nptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}, 6:u16{=0}, 8:ptr[0x20]:bytes, 0xc:ptr[0x20]:bytes}, 0x60:ptr[0x20]:u32{=0}, 0x64:u8{=0}, 0x66:u8{=0,1,2}}}, 0xc:ptr[6]:{0*3/2:u16}}, 0x60:ptr[0x20]:{0*4/4:nptr[0x90]:bytes}, 0x64:u8{=0,1,2}, 0x66:u8{=0,1,2}}, i32{=0,1,2}) -> i32")
