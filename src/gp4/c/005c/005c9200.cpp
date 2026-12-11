#include <gp4/gp4.h>
#include <gp4/types/Class_005fa2f8.h>

// Destructor body of the class with vtable 0x005fa2f8: stamps the vtable, frees the four owned blocks
// at +0x3c8..+0x3d4 (0x00446a60, clearing each pointer), runs the destructor body of the member at
// +0x180 (0x005d45d0), the two members at +0x120 and +0xe0 (0x005ae990), then the base body 0x005ce1a0.
// FUNCTION: GP4 0x005c9200
void __fastcall FUN_005c9200(Class_005fa2f8* self) {
    self->vtable = (const void*)0x005fa2f8;
    void*& block0 = self->field_3c8;
    if (block0 != 0) {
        gp4::cdecl_<0x00446a60, int>(block0);
        block0 = 0;
    }
    void*& block1 = GP4_FIELD(void*, self, 0x3cc);
    if (block1 != 0) {
        gp4::cdecl_<0x00446a60, int>(block1);
        block1 = 0;
    }
    void*& block2 = GP4_FIELD(void*, self, 0x3d0);
    if (block2 != 0) {
        gp4::cdecl_<0x00446a60, int>(block2);
        block2 = 0;
    }
    void*& block3 = GP4_FIELD(void*, self, 0x3d4);
    if (block3 != 0) {
        gp4::cdecl_<0x00446a60, int>(block3);
        block3 = 0;
    }
    gp4::thiscall_<0x005d45d0, void>(&self->member_180);
    gp4::thiscall_<0x005ae990, void>(&self->member_120);
    gp4::thiscall_<0x005ae990, void>(&self->member_0e0);
    gp4::thiscall_<0x005ce1a0, void>(self);
}
GP4_IMPL(0x005c9200, FUN_005c9200, "thiscall(ptr[0x400]:{0xd0:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x250:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x3c8:nptr[0x40]:bytes, 0x3cc:nptr[0x40]:bytes, 0x3d0:nptr[0x40]:bytes, 0x3d4:nptr[0x40]:bytes}) -> void")
