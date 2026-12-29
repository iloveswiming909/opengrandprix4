#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct CrowdTarget_004d8020 {
    uint8_t pad00[0xa4];
    void* points;
    uint16_t pointCount;
};
struct CrowdOwner_004d8020 {
    uint8_t pad00[0x68];
    CrowdTarget_004d8020* target;
};
struct CrowdLoader_004d8020 {
    uint8_t pad00[0x1c];
    float points1c[40][3];
    uint16_t pointCount1fc;
    uint8_t pad1fe[0x224 - 0x1fe];
    CrowdOwner_004d8020* owner;
};
#pragma pack(pop)

// Kept out of line: with both seeks inlined the compiler forms the address of 0x4d4770 from that of 0x4d4720.
static __declspec(noinline) void Seek(void* file, int offset, int origin) {
    gp4::cdecl_<0x004d4720, int>(file, offset, origin);
}

// Loads the crowd data file named by `name` (the file handle helpers 0x4d4690..0x4d4790), parses it into
// the loader's point table with 0x4d7e50 and publishes the table pointer and count to the owner's target.
// FUNCTION: GP4 0x004d8020
void __fastcall FUN_004d8020(CrowdLoader_004d8020* self, void* /*edx*/, const char* name) {
    gp4::cdecl_<0x005ae990, void>();
    gp4::cdecl_<0x004d47d0, uint32_t>(GP4_ARRAY(void, 0x009fb2d4));
    void* file = gp4::cdecl_<0x004d4690, void*>(name, 0);
    if (file == nullptr) {
        return;
    }
    Seek(file, 0, 2);
    uint32_t size = gp4::cdecl_<0x004d4770, uint32_t>(file);
    Seek(file, 0, 0);
    void* buffer = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
    if (buffer != nullptr) {
        gp4::cdecl_<0x004d4790, uint32_t>(file, buffer, size);
        gp4::thiscall_<0x004d7e50, void>(self, buffer, size);
        CrowdTarget_004d8020* target = self->owner->target;
        target->points = self->points1c;
        target->pointCount = self->pointCount1fc;
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, buffer);
    }
    gp4::cdecl_<0x004d4710, int>(file);
}
GP4_IMPL(0x004d8020, FUN_004d8020, "thiscall(ptr[0x240]:{0x224:ptr[0x80]:{0x68:ptr[0xb0]:bytes}}, ptr[0x40]:{0:u8{=0x61,0x62,0x71}, 1:u8[0x61..0x7a], 2:u8[0x61..0x7a]}) -> void; allocfail=64#1; wall=1800; files={a*!:buf[64]:{0*4/16:u32{=0x2c322c31,0x2c302c37,0x2c392c2d,0x2c782c30}, 4*4/16:u32{=0x2c352e33,0x2c2e312d,0x2c336531,0x2c303532}, 8*4/16:u32{=0x352c342d,0x322c3031,0x392c352e}, 12*3/16:u32{=0x0a0d362c,0x0a0d392c}, 60:u32{=0x0000362c,0x0a0d362c}}, b*!:buf[16]:{0*1/16:u32{=0x2c322c31,0x2c302c37,0x2c392c2d,0x2c782c30}, 4*1/16:u32{=0x2c352e33,0x2c2e312d,0x2c336531,0x2c303532}, 8*1/16:u32{=0x352c342d,0x322c3031,0x392c352e}, 12:u32{=0x0000362c,0x0a0d362c}}, *!:buf[656]:{0*41/16:u32{=0x2c322c31,0x2c302c37,0x2c392c2d,0x2c782c30}, 4*41/16:u32{=0x2c352e33,0x2c2e312d,0x2c336531,0x2c303532}, 8*41/16:u32{=0x352c342d,0x322c3031,0x392c352e}, 12*40/16:u32{=0x0a0d362c,0x0a0d392c}, 652:u32{=0x0000362c,0x0a0d362c}}}")
