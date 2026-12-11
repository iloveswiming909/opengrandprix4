#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005aec30 {
    uint32_t Vptr00;
    uint8_t Unknown04[4];
    int32_t CountA;
    int32_t CountB;
    uint8_t Unknown10[4];
    int32_t CountC;
    uint8_t Unknown18[8];
    uint32_t** Rows20;
    uint32_t** Lists24;
    uint32_t Buffer28;
    uint32_t Buffer2c;
};
#pragma pack(pop)

// Destructor body: stamps the vtable, then frees the owned tables (rows of three pointers, three
// pointer lists and the buffers at +0x28 / +0x2c).
// FUNCTION: GP4 0x005aec30
void __fastcall FUN_005aec30(Unknown_005aec30* self) {
    self->Vptr00 = 0x005f9e28;
    if (self->Rows20 != 0) {
        for (int i = 0; i < self->CountC; i++) {
            uint32_t* row = (uint32_t*)((uint8_t*)self->Rows20 + i * 0x10);
            gp4::cdecl_<0x00446a60, int>((void*)row[0]);
            gp4::cdecl_<0x00446a60, int>((void*)((uint32_t*)((uint8_t*)self->Rows20 + i * 0x10))[1]);
            gp4::cdecl_<0x00446a60, int>((void*)((uint32_t*)((uint8_t*)self->Rows20 + i * 0x10))[2]);
        }
        gp4::cdecl_<0x00446a60, int>(self->Rows20);
    }
    if (self->Lists24 != 0) {
        for (int i = 0; i < self->CountA; i++) {
            void* p = (void*)(*(uint32_t**)self->Lists24)[i];
            if (p != 0) {
                gp4::cdecl_<0x00446a60, int>(p);
            }
        }
        for (int i = 0; i < self->CountB; i++) {
            void* p = (void*)((uint32_t**)self->Lists24)[1][i];
            if (p != 0) {
                gp4::cdecl_<0x00446a60, int>(p);
            }
        }
        for (int i = 0; i < self->CountC; i++) {
            void* p = (void*)((uint32_t**)self->Lists24)[2][i];
            if (p != 0) {
                gp4::cdecl_<0x00446a60, int>(p);
            }
        }
        gp4::cdecl_<0x00446a60, int>(((uint32_t**)self->Lists24)[0]);
        gp4::cdecl_<0x00446a60, int>(((uint32_t**)self->Lists24)[1]);
        gp4::cdecl_<0x00446a60, int>(((uint32_t**)self->Lists24)[2]);
        gp4::cdecl_<0x00446a60, int>(self->Lists24);
    }
    gp4::cdecl_<0x00446a60, int>((void*)self->Buffer2c);
    gp4::cdecl_<0x00446a60, int>((void*)self->Buffer28);
}
GP4_IMPL(0x005aec30, FUN_005aec30, "thiscall(ptr[0x40]:{8:i32[0..2], 0xc:i32[0..2], 0x14:i32[0..2], 0x20:nptr[0x40]:{0:nptr[0x20]:bytes, 4:nptr[0x20]:bytes, 8:nptr[0x20]:bytes, 0x10:nptr[0x20]:bytes, 0x14:nptr[0x20]:bytes, 0x18:nptr[0x20]:bytes}, 0x24:nptr[0x20]:{0:ptr[0x20]:{0:nptr[0x20]:bytes, 4:nptr[0x20]:bytes}, 4:ptr[0x20]:{0:nptr[0x20]:bytes, 4:nptr[0x20]:bytes}, 8:ptr[0x20]:{0:nptr[0x20]:bytes, 4:nptr[0x20]:bytes}}, 0x28:nptr[0x20]:bytes, 0x2c:nptr[0x20]:bytes}) -> void")
