#include <gp4/gp4.h>

#define DAT_00b2e810 GP4_GLOBAL(uint8_t*, 0x00b2e810)

// Loads the three environment-map textures of the object: "EnvFace%s.tga" from the objects
// directory, then two 256x256 render textures, and finishes with 0x005d9540.
// FUNCTION: GP4 0x005d9680
void __fastcall FUN_005d9680(uint8_t* self, void* /*edx*/) {
    uint8_t* manager = *(uint8_t**)(DAT_00b2e810 + 4);
    manager[0x8ec] = 1;
    gp4::thiscall_<0x0044f5c0, void>(manager);
    gp4::thiscall_<0x0044f4f0, void>(manager, GP4_ARRAY(const char, 0x009edb74));
    *(int*)(self + 0x14) = gp4::thiscall_<0x00450710, int>(manager, GP4_ARRAY(const char, 0x0064aa98), 0x102, 0x7fffffff, 0x7fffffff, 0, 0, 0);
    *(int*)(self + 0x10) = gp4::thiscall_<0x00450710, int>(manager, 0, 0x102, 0x16, 0x7fffffff, 0, 0x100, 0x100);
    *(int*)(self + 0x18) = gp4::thiscall_<0x00450710, int>(manager, 0, 0x102, 0x16, 0x7fffffff, 0, 0x100, 0x100);
    gp4::thiscall_<0x005d9540, void>(self);
}
GP4_IMPL(0x005d9680, FUN_005d9680, "thiscall(ptr[0x20]:bytes) -> void; gfields={0x00b2e810:ptr[0x10]:{4:ptr[0x1000]:{0x14b*260/1:u8{=0,0x41}, 0x24e:u8{=0}}}}; emu=skip:win32 GetFullPathNameA")
