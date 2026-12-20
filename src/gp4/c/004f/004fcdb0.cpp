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
GP4_IMPL(0x004fcdb0, FUN_004fcdb0, "thiscall(ptr[0x700]:{0xe8:ptr[0x20]:{4:ptr[0x300]:bytes}}, i32{=0x666a34}) -> i32; emu=skip:win32 GetFullPathNameA")
