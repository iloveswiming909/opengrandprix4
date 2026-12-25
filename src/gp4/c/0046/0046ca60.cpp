#include <gp4/gp4.h>

#pragma pack(push, 1)
struct CrowdManager_0046ca60 {
    void* Object00;
    uint32_t Cleared04[0x14];
    uint8_t Flag54;
    uint8_t Flag55;
    uint8_t Flag56;
    uint8_t Unknown57[0x514 - 0x57];
    int32_t Arg514;
    uint8_t Unknown518[4];
    uint32_t Unknown51c;
    uint32_t Unknown520;
    uint8_t Unknown524[0x7524 - 0x524];
    uint32_t Unknown7524;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

#define SessionType GP4_GLOBAL(uint8_t, 0x007c2ea9)

// FUNCTION: GP4 0x0046ca60
int __fastcall CCrowdManager_Ctor(CrowdManager_0046ca60* self, void* /*edx*/, int32_t arg1, int32_t arg2) {
    self->Arg514 = arg1;
    self->Unknown51c = 0;
    self->Unknown7524 = 0;
    self->Flag55 = 0;
    if (SessionType == 0) self->Flag55 = 1;
    self->Flag54 = 0;
    if (SessionType == 1) self->Flag55 = 1;
    if (SessionType == 3) self->Flag55 = 1;
    self->Object00 = 0;
    void* mem = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x4e4);
    void* obj = 0;
    if (mem) obj = (void*)gp4::thiscall_<0x0046c3f0, int>(mem, arg2, self->Arg514);
    self->Object00 = obj;
    self->Unknown520 = 0;
    self->Flag56 = 0;
    for (int i = 0; i < 0x14; i++) self->Cleared04[i] = 0;
    return (int)self;
}
GP4_IMPL(0x0046ca60, CCrowdManager_Ctor, "thiscall(ptr[0x7528]:bytes, i32, ptr[0x40]:{4:ptr[0x80]:{4:ptr[0x200]:{4:ptr[0x800]:u8{=0}}, 0x2c:ptr[0x40]:u32{=0}, 0x38:u32{=0,1}, 0x44:u32{=16}}}) -> i32; gfields={0x007c2ea9:u8{0,1,2,3}}; allocfail=1; emu=skip:win32 GetFullPathNameA")
