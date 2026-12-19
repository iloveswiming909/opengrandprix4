#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b81e0Node {
    uint32_t Unknown00;
    Unknown_005b81e0Node* Next04;
};
struct Unknown_005b81e0 {
    uint8_t Unknown00[4];
    Unknown_005b81e0Node* Head04;
    Unknown_005b81e0Node* Cursor08;
    uint8_t Unknown0c[0x20c - 0xc];
    int32_t Count20c;
    uint8_t* Records210;
};
#pragma pack(pop)

// The allocator 0x00446a60 as the original calls it: edx flows through (callers read the leftover).
static void FreeBlock(gp4::Regs& c, void* p)
{
    const uint32_t args[1] = {(uint32_t)p};
    gp4::call_regs_cdecl(0x00446a60, c, args);
}

// Frees the per-record buffers at +0x14 of the 0x2c-byte records (all but the last), destroys and
// frees every node of the list at +4, then frees the record table.
// FUNCTION: GP4 0x005b81e0
void __cdecl FUN_005b81e0(gp4::Regs* r)
{
    Unknown_005b81e0* self = (Unknown_005b81e0*)r->ecx;
    gp4::Regs c = *r;
    self->Cursor08 = self->Head04;
    for (int i = 0; i < self->Count20c - 1; ++i) {
        if (self->Records210) {
            FreeBlock(c, *(void**)(self->Records210 + i * 0x2c + 0x14));
            *(uint32_t*)(self->Records210 + i * 0x2c + 0x14) = 0;
        }
    }
    Unknown_005b81e0Node* node = self->Cursor08;
    while (node) {
        self->Cursor08 = node->Next04;
        if (node) {
            c.ecx = (uint32_t)node;
            gp4::call_regs(0x005cbe90, c);
            FreeBlock(c, node);
        }
        node = self->Cursor08;
    }
    self->Cursor08 = 0;
    self->Head04 = 0;
    if (self->Records210) {
        FreeBlock(c, self->Records210);
        self->Records210 = 0;
    }
    r->edx = c.edx;
}
GP4_IMPL(0x005b81e0, FUN_005b81e0, "regs(ecx:ptr[0x218]:{4:nptr[0x118]:{4:nptr[0x118]:{4:u32{=0}, 0:nptr[16]:com=IDirect3DTexture8, 0x10c:i32{=0,1,2,3,-1}, 0x114:u32[0..63]}, 0:nptr[16]:com=IDirect3DTexture8, 0x10c:i32{=0,1,2,3,-1}, 0x114:u32[0..63]}, 0x20c:i32[0..3], 0x210:nptr[0x100]:{0x14:nptr[0x40]:bytes, 0x40:nptr[0x40]:bytes}}, edx:u32) -> (edx); globals=layout=d3ddev_00b2e808; comfail=off")
