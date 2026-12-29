#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/ResourceCache.h>

#pragma pack(push, 1)
// One loaded menu image (built by 0x005cbe70, loaded by 0x005cbea0).
struct ResourceBlock {
    IDirect3DTexture8* Texture00;
    ResourceBlock* Next04;
    ResourceBlock* Previous08;
    uint8_t Unknown0c[0x100];
    int32_t ReferenceCount10c;
    uint8_t Unknown110[4];
    int32_t ImageId114;
    float ScaleU118;  // the larger side of the power-of-two texture over its width
    float ScaleV11c;  // and over its height
};
struct ImageItem_005b7db0 {  // a rectangle of the image in texture coordinates
    float Top00;
    float Left04;
    float Bottom08;
    float Right0c;
};
#pragma pack(pop)

static_assert(sizeof(ResourceBlock) == 0x120, "image block size");
static_assert(sizeof(ImageItem_005b7db0) == 0x10, "image item stride");

static __forceinline float Scaled(float value, float factor) {
    return gp4::x87::narrow_f32(gp4::x87::ext_f32(value) * gp4::x87::ext_f32(factor));
}

// Returns the texture of a menu image (1-based id). An image that is already loaded gets one more reference;
// otherwise "Images\<id>.gpi" is loaded into a new block at the head of the list, and at the image's first
// load the rectangles in its record are scaled to the texture.
// FUNCTION: GP4 0x005b7db0
IDirect3DTexture8* __fastcall ResourceCache_GetImage(ResourceCache* self, void* /*edx*/, int32_t imageId) {
    IDirect3DTexture8* texture = nullptr;
    bool isLoaded = false;
    self->cursor = self->blocks;
    while (self->cursor != nullptr) {
        ResourceBlock* block = self->cursor;
        if (block->ImageId114 == imageId) {
            texture = block->Texture00;
            isLoaded = true;
            block->ReferenceCount10c++;
            self->cursor = nullptr;
        } else {
            self->cursor = block->Next04;
        }
    }
    if (isLoaded) {
        return texture;
    }

    self->flags[imageId] = 1;
    ResourceBlock* block = gp4::cdecl_<0x00446a40, ResourceBlock*>(sizeof(ResourceBlock));  // Mem_HeapAlloc
    if (block != nullptr) {
        block = gp4::thiscall_<0x005cbe70, ResourceBlock*>(block);
    }
    const int32_t index = imageId - 1;
    gp4::thiscall_<0x005cbea0, void>(block, imageId, self->records[index].unk_008, self->records[index].unk_00c);
    block->ImageId114 = imageId;
    block->Next04 = self->blocks;
    if (self->blocks != nullptr) {
        self->blocks->Previous08 = block;
    }
    self->blocks = block;

    ResourceRecord* record = &self->records[index];
    if (record->pad_028[0] == 0) {       // rectangles not scaled yet
        for (int32_t i = 0; i <= record->pad_000[4]; i++) {  // the number of the last rectangle
            ImageItem_005b7db0* item = reinterpret_cast<ImageItem_005b7db0*>(record->base) + i;
            item->Bottom08 = Scaled(item->Bottom08, block->ScaleV11c);
            item->Top00 = Scaled(item->Top00, block->ScaleV11c);
            item->Left04 = Scaled(item->Left04, block->ScaleU118);
            item->Right0c = Scaled(item->Right0c, block->ScaleU118);
        }
        record->pad_028[0] = 1;
    }
    return self->blocks->Texture00;
}
// Four images of 2 to 8 texels a side; the file of the fourth is empty, so its open fails.
#define BLOCK "0:u32, 0x10c:i32[1..9], 0x114:i32{=1,2,3,4}"
#define RECORD(count, width, height, items, scaled) count ":u8[0..2], " width ":i32[2..8], " height ":i32[2..8], " \
    items ":ptr[0x30]:f32[-4..4], " scaled ":u8{=0,1}"
GP4_IMPL(0x005b7db0, ResourceCache_GetImage,
    "thiscall(ptr[0x218]:{4:nptr[0x120]:{" BLOCK ", 4:nptr[0x120]:{" BLOCK ", 4:nptr[0x120]:{" BLOCK "}}}, 8:u32, "
    "0x210:ptr[0xb0]:{" RECORD("4", "8", "0xc", "0x14", "0x28") ", " RECORD("0x30", "0x34", "0x38", "0x40", "0x54") ", "
    RECORD("0x5c", "0x60", "0x64", "0x6c", "0x80") ", " RECORD("0x88", "0x8c", "0x90", "0x98", "0xac") "}}, i32[1..4]) -> i32; "
    "globals=layout=d3ddev_00b2e808; comfail=off:IDirect3DTexture8::LockRect; "
    "gfields={0x00b2e594:u32{=0x1a,0x15}, 0x009ed5d4:ptr[0x10]:{0:u8{=0,0x43}, 1:u8{=0x5c}}, 0x00b3d32c*8/1:u8{=0,1}}; "
    "files={4.gpi!:empty, *!:buf[0x110]:{0*0x44/4:u32}}")
