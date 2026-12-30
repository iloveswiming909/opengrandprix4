#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004fcdb0 { uint8_t Unknown00[0xe8]; uint32_t* Ptr0e8; uint8_t Unknown0ec[0x630 - 0xec]; int32_t ShadowTexture630; void* Base634; };
#pragma pack(pop)

// Loads the generic shadow texture "Shadow_generic.tga" from the skins directory.
// FUNCTION: GP4 0x004fcdb0
int __fastcall FUN_004fcdb0(Unknown_004fcdb0* self, void* /*edx*/, int /*arg*/) {
    void* base = reinterpret_cast<void*>(self->Ptr0e8[1]);
    self->ShadowTexture630 = -1;
    self->Base634 = base;
    gp4::thiscall_<0x0044f4f0, void>(base, GP4_ARRAY(const char, 0x0066705c));
    self->ShadowTexture630 = gp4::thiscall_<0x00450710, int>(self->Base634, GP4_ARRAY(const char, 0x00667048), 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
    return 0;
}
// The texture file exists but is empty (the image loader has its own spec at 0x00450370).
GP4_IMPL(0x004fcdb0, FUN_004fcdb0,
         "thiscall(ptr[0x700]:{*bytes, 0xe8:ptr[0x20]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=3}, 0x18:u32{=0,8}, 0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,3}, "
         "0x004:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x31}}, 0x050:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x32}}, "
         "0x09c:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x33}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=8}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}}}, "
         "i32{=0x666a34}) -> i32; "
         "gfields={0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; files={*!:empty}; wall=1800")
