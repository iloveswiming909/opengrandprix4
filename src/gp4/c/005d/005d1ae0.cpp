#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d1ae0 {
    uint8_t Unknown00[0x10];
    int32_t Type10;
    int32_t Value14;
    int32_t SubType18;
    int32_t Value1c;
    int32_t Value20;
    int32_t Value24;
    int32_t Value28;
    int32_t Value2c;
    int32_t Value30;
    uint8_t* Data34;
    int32_t Value38;
    int32_t Value3c;
    int32_t Value40;
    int32_t Value44;
    uint8_t Flag48; uint8_t Unknown49[3];
    int32_t Value4c;
    int32_t Value50;
    uint8_t Flag54; uint8_t Unknown55[3];
    int32_t Value58;
    int32_t Value5c;
    int32_t Value60;
    int32_t Value64;
    int32_t Value68;
    int32_t Value6c;
    uint8_t Flag70; uint8_t Unknown71[3];
    int32_t Value74;
    uint8_t Flag78; uint8_t Unknown79[7];
};
#pragma pack(pop)

#define g_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

static inline void Read(void* dest, int32_t size, int32_t count, int32_t handle) {
    gp4::cdecl_<0x005c2890, uint32_t>(dest, size, count, handle);
}

// Reads a versioned record from stream `handle`: header (type, value, subtype, version-gated extras),
// then type-specific fields, then a trailing flag for versions >= 0x415.
// FUNCTION: GP4 0x005d1ae0
void __fastcall FUN_005d1ae0(Unknown_005d1ae0* self, void* /*edx*/, int32_t handle) {
    Read(&self->Type10, 4, 1, handle);
    Read(&self->Value14, 4, 1, handle);
    Read(&self->SubType18, 4, 1, handle);
    if (g_FileVersion >= 0x3f8) {
        Read(&self->Value1c, 4, 1, handle);
        if (g_FileVersion >= 0x3fa) Read(&self->Value20, 4, 1, handle);
    }
    switch (self->Type10) {
    case 9:
        Read(&self->Value24, 4, 1, handle);
        break;
    case 10:
        Read(&self->Value28, 4, 1, handle);
        break;
    case 0xb:
        Read(&self->Value2c, 4, 1, handle);
        Read(&self->Value30, 4, 1, handle);
        break;
    case 0xd:
        Read(&self->Value38, 4, 1, handle);
        Read(&self->Value3c, 4, 1, handle);
        break;
    case 0xe:
    case 0xf:
        Read(&self->Value40, 4, 1, handle);
        Read(&self->Value44, 4, 1, handle);
        Read(&self->Flag48, 1, 1, handle);
        Read(&self->Value4c, 4, 1, handle);
        break;
    case 0x10:
    case 0x13:
        Read(&self->Value60, 4, 1, handle);
        Read(&self->Value64, 4, 1, handle);
        Read(&self->Value68, 4, 1, handle);
        Read(&self->Value6c, 4, 1, handle);
        Read(&self->Flag70, 1, 1, handle);
        if (g_FileVersion >= 0x402) Read(&self->Flag78, 1, 1, handle);
        if (g_FileVersion >= 0x411) Read(&self->Value74, 4, 1, handle);
        break;
    case 0x14:
        if (g_FileVersion >= 0x412) {
            Read(&self->Value64, 4, 1, handle);
            Read(&self->Value50, 4, 1, handle);
        }
        break;
    case 0x20:
        if (g_FileVersion >= 0x429) {
            if (self->SubType18 == 3) {
                gp4::cdecl_<0x005c2910, int32_t>(&self->Value58, 4, 1, handle);
            } else if (self->SubType18 == 0xd) {
                gp4::cdecl_<0x005c2910, int32_t>(&self->Value5c, 4, 1, handle);
            }
        }
        break;
    case 0x21:
        if (g_FileVersion < 0x453) break;
        // fall through
    case 0xc: {
        uint8_t* data = gp4::cdecl_<0x00446a40, uint8_t*>(0x40);
        self->Data34 = data;
        Read(data, 1, 0x40, handle);
        break;
    }
    }
    if (g_FileVersion >= 0x415) Read(&self->Flag54, 1, 1, handle);
}
GP4_IMPL(0x005d1ae0, FUN_005d1ae0, "thiscall(ptr[0x88]:bytes, i32[0..7]) -> void; gfields={0x00b2ec24:i32{=0x3f7,0x3f8,0x3f9,0x3fa,0x401,0x402,0x410,0x411,0x412,0x414,0x415,0x428,0x429,0x452,0x453}, 0x00b47670*8/4:ptr[0x200]:{*bytes, 0:i32{=9,10,11,12,13,14,15,16,19,20,32,33,5}, 8:i32{=3,13,0}}, 0x00b476b0*8/4:i32{=0x200}, 0x00b476d0*8/4:i32{=0}, 0x00b4771b*8/1:u8{=0}, 0x00b476f8*8/4:ptr[0x60]:{0:ptr[0x40]:bytes, 4:i32{=0,2,8}, 8:ptr[0x40]:bytes, 0xc:u32{=0x1,0x9}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}}; emu=skip:win32 EnterCriticalSection+LeaveCriticalSection")
