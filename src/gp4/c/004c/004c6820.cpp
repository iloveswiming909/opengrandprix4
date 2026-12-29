#include <gp4/gp4.h>

const uint32_t kFormatR5G6B5 = 0x17;
const uint32_t kDepthFormatD16 = 0x50;

#pragma pack(push, 1)
struct TextureSlot_004c6820 {
    uint8_t Unknown00[0x18];
    int32_t Width18;
    int32_t Height1c;
    uint8_t Unknown20[0x2c];
};
struct TextureManager_004c6820 {
    uint8_t Unknown00[0x24];
    TextureSlot_004c6820* Slots24;
};
struct RenderEngine_004c6820 {
    uint8_t Unknown00[4];
    TextureManager_004c6820* Manager04;
};
struct Rect_004c6820 {
    int32_t Left, Top, Right, Bottom;
};
#pragma pack(pop)
static_assert(sizeof(TextureSlot_004c6820) == 0x4c, "slot stride");

#define g_pD3DEngine GP4_GLOBAL(void*, 0x00a4dc28)
#define DAT_00a717ac GP4_GLOBAL(uint8_t, 0x00a717ac)       // screen textures in use
#define DAT_00a717b0 GP4_GLOBAL(void*, 0x00a717b0)
#define DAT_00a717c0 GP4_GLOBAL(uint32_t, 0x00a717c0)
#define DAT_00a717c4 GP4_ARRAY(int32_t, 0x00a717c4)        // two cells; [2] is the overlay below
#define DAT_00a717cc GP4_GLOBAL(void*, 0x00a717cc)         // the screen overlay
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)

static TextureSlot_004c6820* CellTexture(RenderEngine_004c6820* engine, void* renderTextures, int32_t cell) {
    TextureManager_004c6820* manager = engine->Manager04;
    const int32_t texture = gp4::thiscall_<0x0045e770, int32_t>(renderTextures, cell);
    return texture == -1 ? nullptr : &manager->Slots24[texture];
}

// Creates the two render textures of the trackside screens, with the largest power of two below the wanted size (0:
// in proportion to 0x00ae6620, 128 at 600), and the overlay "maps\resources\screenoverlay.tga".
// The rectangle of the overlay comes from the cell after the two that were made, as in the original: that dword is
// the overlay pointer itself, 0 on the first run. The spec keeps it a valid cell; a cell without a texture faults.
// FUNCTION: GP4 0x004c6820
void __cdecl FUN_004c6820(RenderEngine_004c6820* engine, void* renderTextures, uint8_t enabled, uint32_t wantedSize) {
    DAT_00a717b0 = renderTextures;
    DAT_00a717ac = enabled;
    if (enabled == 0) return;

    if (wantedSize == 0) wantedSize = (DAT_00ae6620 << 7) / 600;
    uint32_t size = 1;
    while (size < wantedSize) size += size;
    size >>= 1;

    for (int32_t i = 0; i < 2; i++) {
        const int32_t cell =
            gp4::thiscall_<0x0045e2d0, int32_t>(renderTextures, size, size, kFormatR5G6B5, kDepthFormatD16, 0);
        DAT_00a717c4[i] = cell;
        if (cell == -1) {
            DAT_00a717c0 = 0;
            DAT_00a717ac = 0;
            return;
        }
    }
    DAT_00a717c0 = 0;

    Rect_004c6820 rect;
    rect.Right = CellTexture(engine, renderTextures, DAT_00a717c4[2])->Width18;
    rect.Bottom = CellTexture(engine, renderTextures, DAT_00a717c4[2])->Height1c;
    rect.Left = 0;
    rect.Top = 0;
    DAT_00a717cc = gp4::cdecl_<0x0045b7a0, void*>(g_pD3DEngine, &rect, GP4_ARRAY(const char, 0x0065f09c), 0xffffffffu);
}
GP4_IMPL(0x004c6820, FUN_004c6820,
         "cdecl(ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0x980]:u32[1..1024]}}, "
         "ptr[0x118]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x24c8]:{4:ptr[0x30]:{0x24:ptr[0x98]:{0x44:u32{=0}}}, 8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=0,1}, 0x20:u8{=0,1}, 0x24:ptr[0x1300]:{0:u32{=1}}@heap, 0x30:u32{=0xffffffff}, 0x3c:u32{=64}, 0x8ec:u8{=0,1}, 0x8f0:u32{=0xffffffff}, 0x8f4:u32{=0xffffffff}}}, "
         "8:u32{=0}, 0xc:u32{=0}, 0x10:u32{=0}, 0x14:u32{=0}, 0x104:u8{=0,1}, 0x108:u32{=32}, 0x10c:u32{=0,4,8,16,32}, 0x110:ptr[0x2000]:{0*32/1:u8{=0,0,0,1}}}, "
         "u32{=0,1,1,1,0x100,0xff}, u32{=0,0,1,2,3,16,31,32,33,64,100}) -> void; "
         "gfields={0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=3}, 0x18:u32{=0,8}, 0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,3}, "
         "0x004:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x31}}, 0x050:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x32}}, "
         "0x09c:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x33}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=8}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}}, "
         "0x00a717ac:u8, 0x00a717b0:u32, 0x00a717c0:u32, 0x00a717c4*2/4:u32, 0x00a717cc:u32{=0,1}, 0x00ae6620:u32{=75,150,300,480,600}, "
         "0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; "
         "files={*!:empty}; comfail=off; wall=1800")
