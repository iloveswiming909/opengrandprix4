#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>

// Virtual slot 15: reads the ';'-terminated text at the stream position (at most 64 characters) into a new
// allocation stored in *out, or stores null when no ';' is found.
// FUNCTION: GP4 0x005afba0
void __fastcall FUN_005afba0(Class_005f9e28* self, void* /*edx*/, char** out) {
    int start = static_cast<int>(gp4::cdecl_<0x004d4770, uint32_t>(self->stream_030));
    for (int length = 0; length < 0x40; length++) {
        char c;
        gp4::cdecl_<0x004d4790, uint32_t>(self->stream_030, &c, 1);
        if (c == ';') {
            *out = reinterpret_cast<char*>(gp4::cdecl_<0x00446a40, int>(length + 1));
            gp4::cdecl_<0x004d4720, int>(self->stream_030, start, 0);
            gp4::cdecl_<0x004d4790, uint32_t>(self->stream_030, *out, length + 1);
            (*out)[length] = 0;
            return;
        }
    }
    *out = 0;
}
GP4_IMPL(0x005afba0, FUN_005afba0, "thiscall(ptr[0x40]:{0x30:u32{=0x9edc80}}, ptr[0x10]:bytes) -> void; gfields={0x009edc80:ptr[0x210]:{0*0x84/4:u32{=0x61616161,0x62626262,0x63636363,0x64646464,0x65656565,0x66666666,0x67676767,0x68686868,0x69696969,0x6a6a6a6a,0x6b6b6b6b,0x6c6c6c6c,0x3b616161,0x613b6161,0x61613b61,0x6161613b}}, 0x009edc84:u32{=0x209}, 0x009edc8c:u32{=0x108}, 0x009edc98:u32{=0x1000}}")
