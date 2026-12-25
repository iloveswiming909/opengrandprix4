#include <gp4/gp4.h>
#include <string.h>

// Copies `text` over the buffer at +0x3a0 (and, if `keep`, over the saved copy at +0x39c), then
// hands the buffer to the sub-object at +0xe0 and fills its vertex range.
// The spec pins the text to "None", the callee's short path: longer copies are not exercised.
// FUNCTION: GP4 0x005d26a0
uint64_t __fastcall FUN_005d26a0(uint8_t* self, void* /*edx*/, const char* text, char keep) {
    strcpy(GP4_FIELD(char*, self, 0x3a0), text);
    if (keep) {
        strcpy(GP4_FIELD(char*, self, 0x39c), text);
    }
    // edx still holds `self` at this call and reaches the callee.
    // The edx it leaves reaches FillRange, which can return it unchanged to a caller that reads it.
    typedef uint64_t(__fastcall * SetName_t)(void*, void*, const char*);
    typedef uint64_t(__fastcall * Fill_t)(void*, uint32_t, float, float, int);
    const uint64_t named =
        reinterpret_cast<SetName_t>(0x005d9ca0)(self + 0xe0, self, GP4_FIELD(char*, self, 0x3a0));
    return reinterpret_cast<Fill_t>(0x005d9f20)(self + 0xe0, static_cast<uint32_t>(named >> 32), 0.0f, 0.5f, -1);
}
GP4_IMPL(0x005d26a0, FUN_005d26a0, "thiscall(ptr[0x3a8]:{*bytes, 0xe8:nptr[16]:com=IDirect3DVertexBuffer8, 0x110:u8{=0,1}, 0x114:u32[0..8], 0x39c:ptr[0x40]:bytes, 0x3a0:ptr[0x40]:bytes}, ptr[8]:{0:u32{=0x656e6f4e}, 4:u32{=0}}, i32{0,1}) -> void; gfields={0x009ed5d4:ptr[0x40]:u8{=0x41,0x5c,0x2e,0}}")
