#include <gp4/gp4.h>

const uint32_t kUsageDynamicWriteOnly = 0x208;
const uint32_t kFormatIndex16 = 0x65;
const uint32_t kShareByName = 2;           // GetTextureIndex: reuse a loaded texture of the same name
const uint32_t kUseDefault = 0x7fffffff;

#pragma pack(push, 1)
struct RenderEngine_004b3e50 {
    uint8_t Unknown00[4];
    void* Manager04;                       // textures, vertex and index buffers
};
#pragma pack(pop)

#define DAT_0065e370 GP4_GLOBAL(int32_t, 0x0065e370)       // texture index of the start light
#define DAT_00a66958 GP4_GLOBAL(void*, 0x00a66958)         // vertex buffer
#define DAT_00a6695c GP4_GLOBAL(void*, 0x00a6695c)         // index buffer

// Creates the vertex and index buffers of the start lights and loads their texture. Without an index buffer the
// vertex buffer is released again.
// FUNCTION: GP4 0x004b3e50
void __cdecl FUN_004b3e50(RenderEngine_004b3e50* engine) {
    const char* const tag = GP4_ARRAY(const char, 0x0065e398);     // "HW_STARTLIGHTS.CPP"
    if (gp4::thiscall_<0x0044f0a0, int32_t>(engine->Manager04, 0x3c0, kUsageDynamicWriteOnly, 0x142, 0, &DAT_00a66958,
                                            tag) < 0)
        return;
    if (gp4::thiscall_<0x0044f220, int32_t>(engine->Manager04, 0x78, kUsageDynamicWriteOnly, kFormatIndex16, 0,
                                            &DAT_00a6695c, tag) < 0) {
        gp4::thiscall_<0x0044f350, void>(engine->Manager04, &DAT_00a66958);
        DAT_00a66958 = nullptr;
        return;
    }
    gp4::thiscall_<0x0044f5c0, void>(engine->Manager04);
    gp4::thiscall_<0x0044f4f0, void>(engine->Manager04, GP4_ARRAY(const char, 0x0065e384));      // ".\maps\resources\"
    DAT_0065e370 = gp4::thiscall_<0x00450710, int32_t>(engine->Manager04, GP4_ARRAY(const char, 0x0065e374),
                                                       kShareByName, kUseDefault, kUseDefault, 0, 0, 0);
    gp4::thiscall_<0x0044f5e0, void>(engine->Manager04);
}
// The names of the texture table: "\maps\resources\", "\GP4\maps\resources\" and "\Games\maps\resources\" (the
// current directories of the model) + startlight.tga; a slot out of use makes the texture load from an empty file.
GP4_IMPL(0x004b3e50, FUN_004b3e50,
         "cdecl(ptr[0x10]:{4:ptr[0xbb0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=3}, 0x18:u32{=0,8}, 0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,3}, "
         "0x004:ptr[0x30]:{0:u32{=0x70616d5c}, 4:u32{=0x65725c73}, 8:u32{=0x72756f73}, 0xc:u32{=0x5c736563}, 0x10:u32{=0x72617473}, 0x14:u32{=0x67696c74}, 0x18:u32{=0x742e7468}, 0x1c:u32{=0x6167}}, "
         "0x050:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x70616d5c}, 8:u32{=0x65725c73}, 0xc:u32{=0x72756f73}, 0x10:u32{=0x5c736563}, 0x14:u32{=0x72617473}, 0x18:u32{=0x67696c74}, 0x1c:u32{=0x742e7468}, 0x20:u32{=0x6167}}, "
         "0x09c:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x6d5c7365}, 8:u32{=0x5c737061}, 0xc:u32{=0x6f736572}, 0x10:u32{=0x65637275}, 0x14:u32{=0x74735c73}, 0x18:u32{=0x6c747261}, 0x1c:u32{=0x74686769}, 0x20:u32{=0x6167742e}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=8}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "0xb80:u32{=1,2,3}, 0xb84:u32{=2}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, "
         "0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}, 0xb9c:i32{=-1,0,1}}}) -> void; "
         "gfields={0x0065e370:u32, 0x00a66958:u32{=0,0x1111}, 0x00a6695c:u32{=0,0x2222}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; "
         "files={*.tga!:empty}; wall=1800")
