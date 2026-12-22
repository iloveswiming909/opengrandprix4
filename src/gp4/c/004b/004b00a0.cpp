#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004b0a0Owner {
    uint8_t Unknown00[4];
    uint8_t* Unknown04;
    uint8_t Unknown08[0x1f7c - 8];
    uint32_t Value1f7c;
    uint8_t Unknown1f80[0x1f9c - 0x1f80];
    int8_t Flag1f9c;
    uint8_t Unknown1f9d[7];
    uint8_t Flag1fa4;
};
struct Unknown_004b00a0 {
    uint32_t Vtable00;
    Unknown_004b0a0Owner* Owner04;
    uint8_t Unknown08[4];
    IUnknown_* Object0c;
    IUnknown_* Object10;
    IUnknown_* Object14;
    uint8_t Unknown18[0x30 - 0x18];
    IUnknown_* Object30;
    IUnknown_* Object34;
    IUnknown_* Object38;
    uint8_t Unknown3c[0x58 - 0x3c];
    uint32_t Slot58;
    uint8_t Unknown5c[0xf0 - 0x5c];
    uint32_t Slotf0;
    uint8_t Unknownf4[0x100 - 0xf4];
    void* Block100;
    uint8_t Unknown104[0x120 - 0x104];
    void* Block120;
    void* Block124;
    void* Block128;
    void* Block12c;
    void* Block130;
    void* Block134;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004b00a0
uint32_t __fastcall CReflectedScene_Destructor(Unknown_004b00a0* self) {
    self->Vtable00 = 0x005f0b48;
    if (self->Block128 != 0) gp4::cdecl_<0x005dc114, int>(self->Block128);
    if (self->Block12c != 0) gp4::cdecl_<0x005dc114, int>(self->Block12c);
    if (self->Block130 != 0) gp4::cdecl_<0x005dc114, int>(self->Block130);
    if (self->Block134 != 0) gp4::cdecl_<0x005dc114, int>(self->Block134);
    if (self->Block120 != 0) gp4::cdecl_<0x005dc114, int>(self->Block120);
    if (self->Block124 != 0) gp4::cdecl_<0x005dc114, int>(self->Block124);
    if (self->Block100 != 0) gp4::cdecl_<0x005dc114, int>(self->Block100);
    Unknown_004b0a0Owner* owner = self->Owner04;
    if (owner->Flag1f9c < 0 || owner->Value1f7c != 0) {
        owner->Value1f7c = 0;
        owner->Flag1f9c = 1;
        owner->Flag1fa4 = 1;
    }
    if (self->Object0c != 0) self->Object0c->Release();
    if (self->Object14 != 0) self->Object14->Release();
    if (self->Object10 != 0) self->Object10->Release();
    uint32_t result = (uint32_t)&self->Slotf0;
    if (self->Slotf0 != 0) {
        gp4::Regs r = {};
        r.eax = result;
        const uint32_t args[1] = {result};
        r.ecx = *(uint32_t*)((uint8_t*)self->Owner04 + 4);
        gp4::call_regs_stdcall(0x0044f350, r, args);
        result = r.eax;
    }
    if (self->Object30 != 0) self->Object30->Release();
    if (self->Object34 != 0) self->Object34->Release();
    if (self->Object38 != 0) self->Object38->Release();
    result = (uint32_t)&self->Slot58;
    if (self->Slot58 != 0) {
        gp4::Regs r = {};
        r.eax = result;
        const uint32_t args[1] = {result};
        r.ecx = *(uint32_t*)((uint8_t*)self->Owner04 + 4);
        gp4::call_regs_stdcall(0x0044f350, r, args);
        result = r.eax;
    }
    return result;
}
GP4_IMPL(0x004b00a0, CReflectedScene_Destructor, "thiscall(ptr[0x140]:{0x4:ptr[0x2000]:{0x4:ptr[0x40]:bytes, 0x1f7c:u32{=0,1}, 0x1f9c:u8{=0,1,0x80}}, 0xc*3/4:nptr[16]:com=IDirect3DTexture8, 0x30*3/4:nptr[16]:com=IDirect3DTexture8, 0x58:u32{=0,1}, 0xf0:u32{=0,1}, 0x100:nptr[0x40]:bytes, 0x120*6/4:nptr[0x40]:bytes}) -> i32")
