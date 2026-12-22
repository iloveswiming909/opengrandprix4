#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044acb0 {
    uint8_t Unknown00[0x434];
    uint32_t Block434[0x40];
    uint8_t Unknown534[0x40];
    uint32_t Block574[0x40];
    uint8_t Unknown674[0xe74 - 0x674];
    uint8_t Flag0e74;
    uint8_t Unknown0e75[0x1278 - 0xe75];
    uint32_t Block1278[0x40];
    uint32_t Block1378[0x100];
    uint8_t Unknown1778[0x1f78 - 0x1778];
    uint8_t Flag1f78;
    uint8_t Unknown1f79[0x1f9c - 0x1f79];
    uint32_t Fill1f9c[2];
    uint8_t Flag1fa4;
    uint8_t Unknown1fa5[3];
    uint32_t Zero1fa8;
    uint8_t Byte1fac;
    uint8_t Unknown1fad[3];
    uint32_t Zero1fb0[4];
    uint32_t Ones1fc0[4];
    uint32_t Zero1fd0[2];
    uint8_t Unknown1fd8[0x24a0 - 0x1fd8];
    uint32_t Zero24a0;
};
#pragma pack(pop)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0044acb0
void __fastcall D3DEngine_ResetStateCacheToDefaults(Unknown_0044acb0* self, void* /*edx*/) {
    self->Zero1fd0[0] = 0;
    self->Zero1fd0[1] = 0;
    for (int i = 0; i < 4; i++) {
        self->Zero1fb0[i] = 0;
        self->Ones1fc0[i] = 0xffffffffu;
    }
    for (int i = 0; i < 0x40; i++) self->Block434[i] = 0x80808080u;
    for (int i = 0; i < 0x40; i++) self->Block574[i] = 0xffffffffu;
    self->Flag0e74 = 0;
    for (int i = 0; i < 0x40; i++) self->Block1278[i] = 0x80808080u;
    for (int i = 0; i < 0x100; i++) self->Block1378[i] = 0xffffffffu;
    self->Fill1f9c[0] = 0x80808080u;
    self->Flag1f78 = 0;
    self->Fill1f9c[1] = 0x80808080u;
    self->Flag1fa4 = 0;
    self->Zero24a0 = 0;
    self->Zero1fa8 = 0;
    self->Byte1fac = 0x80;
}
GP4_IMPL(0x0044acb0, D3DEngine_ResetStateCacheToDefaults, "thiscall(ptr[0x24b0]:bytes) -> void")
