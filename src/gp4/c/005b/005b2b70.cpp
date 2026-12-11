#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b2b70 {
    const uint32_t* Vptr00;
    uint8_t Unknown04[0xc];
    void* Object10;
    uint8_t Unknown14[0x22];
    uint16_t Count36;
    uint8_t Unknown38[4];
    uint8_t Flag3c;
    uint8_t Unknown3d[0x77];
    uint16_t Word_b4;
    uint16_t Word_b6;
    uint8_t Unknownb8[0xdc];
    uint8_t Flag194;
    uint8_t Flag195;
    uint8_t Unknown196[2];
    int32_t Arg198;
    int32_t* Array19c;
    uint8_t Flag1a0;
    uint8_t Unknown1a1[0x2b];
    int32_t Value1cc;
    uint8_t Unknown1d0[0x88];
    uint8_t Flag258;
    uint8_t Unknown259[3];
    int32_t* Array25c;
    int32_t* Array260;
    int32_t Value264;
    uint8_t Unknown268[0x98];
};
#pragma pack(pop)

// FUNCTION: GP4 0x005b2b70
Unknown_005b2b70* __fastcall FUN_005b2b70(Unknown_005b2b70* self, void* /*edx*/, int32_t a, int32_t b, int32_t c) {
    gp4::thiscall_<0x005a7f80, void>(self, a, b);
    self->Vptr00 = (const uint32_t*)0x005f9eb8;
    void* mem = gp4::cdecl_<0x00446a40, void*>(0x34u);
    void* obj = 0;
    if (mem != 0) {
        obj = (void*)gp4::thiscall_<0x005ae9c0, int32_t>(mem);
    }
    self->Object10 = obj;
    self->Flag195 = 1;
    self->Flag194 = 1;
    self->Flag3c = 1;
    self->Arg198 = c;
    self->Array25c = gp4::cdecl_<0x00446a40, int32_t*>((uint32_t)self->Count36 << 2);
    self->Array260 = gp4::cdecl_<0x00446a40, int32_t*>((uint32_t)self->Count36 << 2);
    self->Array19c = gp4::cdecl_<0x00446a40, int32_t*>((uint32_t)self->Count36 << 2);
    uint16_t i = 0;
    if (self->Count36 != 0) {
        do {
            uint32_t off = (uint32_t)i * 4;
            i = i + 1;
            *(int32_t*)((char*)self->Array25c + off) = 0;
            *(int32_t*)((char*)self->Array260 + off) = 0;
            *(int32_t*)((char*)self->Array19c + off) = 0;
        } while (i < self->Count36);
    }
    self->Flag1a0 = 0;
    self->Value264 = 1;
    self->Value1cc = 0;
    self->Flag258 = 0;
    self->Flag3c = 0;
    self->Word_b6 = 0x1a4;
    self->Word_b4 = 0;
    return self;
}
GP4_IMPL(0x005b2b70, FUN_005b2b70, "thiscall(ptr[0x300]:bytes, i32{=2}, i32{=0}, i32) -> i32; allocfail=@22; wall=900")
