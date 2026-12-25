#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Rect_0045e4d0 {
    int32_t left, top, right, bottom;
};
struct Entry_0045e4d0 {
    int32_t Width;
    int32_t Height;
    int32_t Unknown08[2];
    int32_t X;
    int32_t Y;
    int32_t Image;
};
struct Image_0045e4d0 {
    uint8_t Unknown00[0x18];
    int32_t Width;
    int32_t Height;
    uint8_t Unknown20[0x2c];
};
struct ImageTable_0045e4d0 {
    uint8_t Unknown00[0x24];
    Image_0045e4d0* Images;
};
struct Owner_0045e4d0 {
    uint32_t Unknown00;
    ImageTable_0045e4d0* Table;
    IDirect3DDevice8* Device;
};
struct Self_0045e4d0 {
    uint32_t Unknown00;
    Owner_0045e4d0* Owner;
    uint32_t Unknown08;
    Entry_0045e4d0* Entries;
    uint32_t Unknown10;
    int32_t* Indices;
    uint32_t Count18;
    uint32_t Depth1c;
    uint32_t Stack20[8];
};
#pragma pack(pop)

// Pops the last mark off the stack at +0x20 and draws every queued entry from that mark to the end
// onto the back buffer, then truncates the queue to the mark.
// FUNCTION: GP4 0x0045e4d0
void __fastcall FUN_0045e4d0(Self_0045e4d0* self, void* /*edx*/) {
    if (self->Depth1c != 0) {
        uint32_t depth = self->Depth1c - 1;
        self->Depth1c = depth;
        uint32_t start = self->Stack20[depth];
        if (self->Count18 > start) {
            IDirect3DSurface8* surface;
            uint32_t i = start;
            if (self->Owner->Device->GetBackBuffer(0, 0, &surface) >= 0) {
                for (; i < self->Count18; i++) {
                    Entry_0045e4d0* entry = &self->Entries[self->Indices[i]];
                    Rect_0045e4d0 dest;
                    dest.left = entry->X;
                    dest.top = entry->Y;
                    dest.right = entry->Width + entry->X;
                    dest.bottom = entry->Height + entry->Y;
                    Image_0045e4d0* image;
                    if (entry->Image == -1) {
                        image = 0;
                    } else {
                        image = &self->Owner->Table->Images[entry->Image];
                    }
                    Rect_0045e4d0 source;
                    source.left = 0;
                    source.top = 0;
                    source.right = image->Width;
                    source.bottom = image->Height;
                    gp4::thiscall_<0x00451460, int>(self->Owner->Table, entry->Image, surface,
                                                    &dest, &source, -1);
                }
                self->Count18 = start;
                surface->Release();
            }
        }
    }
}
GP4_IMPL(0x0045e4d0, FUN_0045e4d0, "thiscall(ptr[0x48]:{4:ptr[0x10]:{4:ptr[0x40]:{4:ptr[0x40]:{8:ptr[16]:com=IDirect3DDevice8},0x24:ptr[0xe8]:{0x18*3/0x4c:u32[0..64], 0x1c*3/0x4c:u32[0..64], 0x38*3/0x4c:ptr[16]:com=IDirect3DTexture8}}, 8:ptr[16]:com=IDirect3DDevice8}, 0xc:ptr[0x80]:{0*28/4:i32[0..100], 0x18*4/0x1c:u32{=0,1,2}}, 0x14:ptr[0x20]:u32[0..3], 0x18:u32[0..3], 0x1c:u32[0..8], 0x20*8/4:u32[0..2]}) -> void")
