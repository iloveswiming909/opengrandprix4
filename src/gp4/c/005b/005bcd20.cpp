#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bcd20_Item {
    void* const* vtable;
    int32_t Type04;
    int32_t Index08;
    uint8_t Unknown0c[4];
    Unknown_005bcd20_Item* Next10;
    Unknown_005bcd20_Item* Prev14;
};
struct Unknown_005bcd20 {
    int32_t Count00;
    int32_t Unknown04;
    Unknown_005bcd20_Item* First08;
    Unknown_005bcd20_Item* Last0c;
    Unknown_005bcd20_Item* Table10[1];
};
#pragma pack(pop)

typedef void(__fastcall* Load_t)(Unknown_005bcd20_Item*, void*, int32_t);

// Loads the object list from the stream (builds from 0x3ff on): a count and a dword, then per item a type
// (1..6) that selects the Class_005fa374 subclass to allocate and construct; the item loads itself through
// vtable slot +0x34, is appended to the doubly linked list and entered in the table by its index.
// FUNCTION: GP4 0x005bcd20
void __fastcall Class_005fa374_CreateByType(Unknown_005bcd20* self, void* /*edx*/, int32_t stream) {
    Unknown_005bcd20_Item* item = 0;
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) < 0x3ff) {
        return;
    }
    gp4::cdecl_<0x005c2890, uint32_t>(&self->Count00, 4, 1, stream);
    gp4::cdecl_<0x005c2890, uint32_t>(&self->Unknown04, 4, 1, stream);
    for (int32_t i = 0; i < self->Count00; i++) {
        int32_t type;
        gp4::cdecl_<0x005c2890, uint32_t>(&type, 4, 1, stream);
        void* memory;
        switch (type) {
        case 1:
            memory = gp4::cdecl_<0x00446a40, void*>(0x24);
            item = memory ? gp4::thiscall_<0x005cae50, Unknown_005bcd20_Item*>(memory) : 0;
            break;
        case 2:
            memory = gp4::cdecl_<0x00446a40, void*>(0x24);
            item = memory ? gp4::thiscall_<0x005cb150, Unknown_005bcd20_Item*>(memory) : 0;
            break;
        case 3:
            memory = gp4::cdecl_<0x00446a40, void*>(0x28);
            item = memory ? gp4::thiscall_<0x005cb440, Unknown_005bcd20_Item*>(memory) : 0;
            break;
        case 4:
            memory = gp4::cdecl_<0x00446a40, void*>(0x34);
            item = memory ? gp4::thiscall_<0x005cb940, Unknown_005bcd20_Item*>(memory) : 0;
            break;
        case 5:
            memory = gp4::cdecl_<0x00446a40, void*>(0x1c);
            item = memory ? gp4::thiscall_<0x005cbd10, Unknown_005bcd20_Item*>(memory) : 0;
            break;
        case 6:
            memory = gp4::cdecl_<0x00446a40, void*>(0x20);
            item = memory ? gp4::thiscall_<0x005cb080, Unknown_005bcd20_Item*>(memory) : 0;
            break;
        }
        item->Type04 = type;
        reinterpret_cast<Load_t>(item->vtable[0x34 / 4])(item, 0, stream);
        if (self->Last0c != 0) {
            item->Prev14 = self->Last0c;
            self->Last0c->Next10 = item;
        } else {
            self->First08 = item;
        }
        self->Last0c = item;
        self->Table10[item->Index08] = item;
    }
}
GP4_IMPL(0x005bcd20, Class_005fa374_CreateByType, "thiscall(ptr[0x100]:{0:i32[0..3], 8:u32{=0}, 0xc:nptr[0x40]:bytes}, i32{=0}) -> void; gfields={0x00b2ec24:i32{=0x3fe,0x3ff,0x400,0x401,0x402}, 0x00b47670:ptr[0x400]:{0*256/4:u32{=1,2,3,4,5,6,1,2,3,4,5,6,1,2,3,4,5,6,1,2,3,4,5,6,7}, 0:u32{=0,1,2,2,2}, 8:u32{=1,2,3,4,6}}, 0x00b476b0:i32{=0x400}, 0x00b476d0:i32{=0}, 0x00b4771b:u8{=0}}")
