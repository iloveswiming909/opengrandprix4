#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Entry_005b8e10 {
    uint8_t Unknown00[0xc];
    uint8_t Active0c;
    uint8_t Unknown0d[3];
    Entry_005b8e10* Next10;
};
struct Unknown_005b8e10 {
    int32_t Count00;
    Entry_005b8e10* FreeList04;
    uint8_t Unknown08[0x44];
    Entry_005b8e10* Entries4c[0x1000];
};
#pragma pack(pop)

// FUNCTION: GP4 0x005b8e10
void __fastcall FUN_005b8e10(Unknown_005b8e10* self, void* /*edx*/, int8_t releaseAll) {
    self->FreeList04 = nullptr;
    for (int i = 0; i < 0x1000; i++) {
        Entry_005b8e10* e = self->Entries4c[i];
        if (releaseAll != 0) {
            if (e != nullptr) {
                gp4::thiscall_<0x005b8bc0, void>(e);
                gp4::cdecl_<0x00446a60, int>(e);
                self->Entries4c[i] = nullptr;
            }
        } else if (e != nullptr) {
            if (e->Active0c != 0) {
                e->Next10 = self->FreeList04;
                self->FreeList04 = e;
            } else {
                gp4::thiscall_<0x005b8bc0, void>(e);
                gp4::cdecl_<0x00446a60, int>(e);
                self->Entries4c[i] = nullptr;
            }
        }
    }
    self->Count00 = 0;
}
GP4_IMPL(0x005b8e10, FUN_005b8e10, "thiscall(ptr[0x4060]:{0x4c*8/4:nptr[0x20]:{0:u32{=0,0x12345678,0x0a000000}, 0xc:u8{=0,1}}}, i32{=0,1}) -> void")
