#include <gp4/gp4.h>
#include <string.h>

// Copies the string into the buffer at +0x2c0 (and, when asked, into the one at +0x2bc) and hands the
// +0x2c0 copy to the sub-object at +0xe0.
// FUNCTION: GP4 0x005d4480
void __fastcall FUN_005d4480(void* self, void* /*edx*/, const char* text, uint8_t alsoStore)
{
    uint8_t* obj = (uint8_t*)self;
    if (alsoStore)
        strcpy(*(char**)(obj + 0x2bc), text);
    strcpy(*(char**)(obj + 0x2c0), text);
    gp4::thiscall_<0x005da7f0, void>(obj + 0xe0, *(char**)(obj + 0x2c0));
}
GP4_IMPL(0x005d4480, FUN_005d4480, "thiscall(ptr[0x400]:{0x124:ptr[0x200]:bytes, 0x2bc:ptr[0x80]:bytes, 0x2c0:ptr[0x80]:bytes}, ptr[0x40]:{0*32/1:u8{=0,65,66}, 0x3f:u8{=0}}, u32{=0,1,0x100}) -> void; gfields={0x009ed5d4:ptr[0x40]:{0*16/1:u8{=0,65}, 0x3f:u8{=0}}}; emu=skip:win32 _BinkClose@4")
