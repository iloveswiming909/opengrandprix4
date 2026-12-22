#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b8d30_Entry {
    uint8_t Unknown00[0xc];
    uint8_t Used0c;
    uint8_t Unknown0d[3];
    void* Next10;
};
struct Unknown_005b8d30 {
    Unknown_005b8d30_Entry* Head00;
    uint8_t Unknown04[4];
    int32_t Count08;
    uint8_t Unknown0c[0x40];
    Unknown_005b8d30_Entry* Slots4c[0x1001];
    int32_t Next4050;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005b8d30
int32_t __fastcall MenuNameTable_Add(Unknown_005b8d30* self, void* /*edx*/, const char* name) {
    int32_t length = 0;
    const char* p = name;
    while (*p != 0) {
        p++;
        length++;
    }
    int32_t index = self->Next4050;
    if (index > self->Count08) {
        index = self->Count08 + 1;
        self->Count08 = index;
    }
    gp4::thiscall_<0x005baf00, void>(reinterpret_cast<void*>(0x00b308d8), index);
    void* mem = gp4::cdecl_<0x00446a40, void*>(0x14);
    Unknown_005b8d30_Entry* entry = nullptr;
    if (mem != nullptr) {
        entry = gp4::thiscall_<0x005b8bb0, Unknown_005b8d30_Entry*>(mem);
    }
    gp4::thiscall_<0x005b8c30, void>(entry, index, name, length);
    entry->Used0c = 1;
    entry->Next10 = self->Head00;
    self->Head00 = entry;
    self->Slots4c[index] = entry;
    if (self->Slots4c[self->Next4050] != nullptr) {
        int32_t i = self->Next4050;
        while (i < 0x1000) {
            i++;
            self->Next4050 = i;
            if (self->Slots4c[i] == nullptr) {
                break;
            }
        }
    }
    if (self->Next4050 >= 0x1000) {
        self->Next4050 = 0;
        if (self->Slots4c[0] != nullptr) {
            int32_t i = self->Next4050;
            while (i < 0x1000) {
                i++;
                self->Next4050 = i;
                if (self->Slots4c[i] == nullptr) {
                    break;
                }
            }
        }
    }
    return index;
}
GP4_IMPL(0x005b8d30, MenuNameTable_Add, "thiscall(ptr[0x4060]:{0x4c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x400c*0x10/4:nptr[0x10]:{0:u32{=0}}, 8:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x4050:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}},ptr[0x20]:u8{0,0,0x41,0x42}) -> i32; gfields={0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
