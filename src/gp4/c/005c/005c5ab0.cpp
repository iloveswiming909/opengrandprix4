#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

typedef void(__fastcall* Slot1c_005c5ab0)(void* self);

static __forceinline void ReleaseList(uint8_t* node) {
    for (; node != nullptr; node = *(uint8_t**)(node + 0x30)) {
        void* object = *(void**)(node + 0x2c);
        if (object != nullptr) {
            ((Slot1c_005c5ab0)(*(void***)object)[7])(object);
        }
        gp4::thiscall_<0x005bca90, void>(node);  // LineBuffer_Release
    }
}

// Releases the object's buffers: the 0x005c6400 list and slots, two image buffers, five line buffers, the two
// lists at +0x28c and +0x290, and frees the nodes of the list at +0x104.
// FUNCTION: GP4 0x005c5ab0
void __fastcall FUN_005c5ab0(Class_005fa228* self, void* /*edx*/) {
    gp4::thiscall_<0x005c6400, void>(self);
    GP4_FIELD(uint8_t, self, 0x378) = 0;
    gp4::thiscall_<0x005cd720, int>(&self->member_128);  // ImageBuffer_Release
    gp4::thiscall_<0x005cd720, int>(&self->member_168);
    gp4::thiscall_<0x005bca90, void>(&self->member_1a8);  // LineBuffer_Release
    gp4::thiscall_<0x005bca90, void>(&self->member_1d4);
    gp4::thiscall_<0x005bca90, void>(&self->member_200);
    gp4::thiscall_<0x005bca90, void>(&self->member_22c);
    gp4::thiscall_<0x005bca90, void>(&self->member_260);
    ReleaseList(GP4_FIELD(uint8_t*, self, 0x28c));
    ReleaseList(GP4_FIELD(uint8_t*, self, 0x290));
    uint8_t* node = GP4_FIELD(uint8_t*, self, 0x104);
    while (node != nullptr) {
        uint8_t* next = *(uint8_t**)(node + 0x3c);
        gp4::thiscall_<0x005c47c0, void>(node);
        if (node != nullptr) {
            gp4::thiscall_<0x005ae990, void>(node);
            gp4::cdecl_<0x00446a60, int>(node);
        }
        node = next;
    }
    GP4_FIELD(uint8_t*, self, 0x104) = nullptr;
}
#define VB_ "nptr[16]:com=IDirect3DVertexBuffer8"
#define IMG_(a, b, c) a ":" VB_ ", " b ":u32{=0,1,2}, " c ":nptr[0x40]:bytes"
#define OBJ_ "nptr[0x40]:{0:ptr[0x40]:{0x1c:u32{=0x005cb680}}}"
#define NODE_(next) "nptr[0x40]:{0:u32, 0x20:" VB_ ", 0x2c:" OBJ_ ", 0x30:" next "}"
#define LIST_ NODE_(NODE_("u32{=0}"))
#define P_ "nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}"
GP4_IMPL(0x005c5ab0, FUN_005c5ab0, "thiscall(ptr[0x400]:{0x104:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:nptr[0x80]:{0:nptr[0x80]:{8:u32{=0}}, 0x3c:u32{=0}}}, " IMG_("0x128", "0x13c", "0x144") ", " IMG_("0x168", "0x17c", "0x184") ", 0x1c8:" VB_ ", 0x1f4:" VB_ ", 0x220:" VB_ ", 0x24c:" VB_ ", 0x280:" VB_ ", 0x28c:" LIST_ ", 0x290:" LIST_ ", 0x2e4:" P_ ", 0x2e8:" P_ ", 0x2f0:" P_ ", 0x2f4:" P_ "}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")
