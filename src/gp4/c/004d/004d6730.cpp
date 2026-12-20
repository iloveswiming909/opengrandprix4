#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef int32_t(__fastcall* Slot_t)(void* obj, void* edx, int32_t arg);

// Switches the audio object to 3D mode: when the driver (+0x234) is present, logs "GPAudio::To3D()",
// stores the mode argument at +0x260, releases the object at +0x24c (driver slot 0x1c, then its deleting
// destructor), rebuilds the sample banks through 0x004d6e30 and clears +0x230.
// FUNCTION: GP4 0x004d6730
void __fastcall GPAudio_To3D(uint8_t* self, void* /*edx*/, int32_t mode) {
    if (*reinterpret_cast<uint32_t*>(self + 0x234) == 0u) {
        return;
    }
    gp4::cdecl_<0x005ae990, int32_t>();
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)("GPAudio::To3D()\n");
    *reinterpret_cast<int32_t*>(self + 0x260) = mode;
    uint32_t child = *reinterpret_cast<uint32_t*>(self + 0x24c);
    if (child != 0u) {
        uint32_t driver = *reinterpret_cast<uint32_t*>(self + 0x238);
        uint32_t vtbl = *reinterpret_cast<uint32_t*>(driver);
        reinterpret_cast<Slot_t>(*reinterpret_cast<uint32_t*>(vtbl + 0x1c))(reinterpret_cast<void*>(driver), nullptr, static_cast<int32_t>(child));
        child = *reinterpret_cast<uint32_t*>(self + 0x24c);
        if (child != 0u) {
            uint32_t cvtbl = *reinterpret_cast<uint32_t*>(child);
            reinterpret_cast<Slot_t>(*reinterpret_cast<uint32_t*>(cvtbl))(reinterpret_cast<void*>(child), nullptr, 1);
        }
        *reinterpret_cast<uint32_t*>(self + 0x24c) = 0u;
    }
    gp4::thiscall_<0x004d6e30, int32_t>(self);
    *reinterpret_cast<uint32_t*>(self + 0x230) = 0u;
}
GP4_IMPL(0x004d6730, GPAudio_To3D, "thiscall(ptr[0x280]:{0:ptr[0x40]:{4:u32{=0x005a82a0}}, 0x234:u32{=0,1}, 0x238:ptr[0x10]:{0:ptr[0x80]:{0x1c:u32{=0x0046b3c0}}, 8:ptr[0x10]:bytes}, 0x244:ptr[0x10]:{0:ptr[0x40]:{4:u32{=0x005a82a0}}}, 0x24c:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}, ptr[0x40]:u8{=0x7a}) -> void")
