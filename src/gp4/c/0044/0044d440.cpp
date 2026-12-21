#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Queued_0044d440 { uint32_t Value; uint8_t Index; uint8_t Sub; uint8_t Pad[2]; };
struct Unknown_0044d440 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0C[0x28];
    uint32_t StateValue[0x100];
    int8_t StateFlags[0x100];
    uint8_t Unknown534[0x40];
    uint8_t StateSeen[0x100];
    Queued_0044d440 StateQueue[0x100];
    uint8_t StateQueued;
    uint8_t Pad0E75[3];
    uint32_t StageValue[0x100];
    int8_t StageFlags[0x100];
    int32_t StageSlot[0x100];
    Queued_0044d440 StageQueue[0x100];
    uint8_t StageQueued;
    uint8_t Pad1F79[3];
    uint32_t Tex[8];
    uint8_t TexDirty[8];
    uint8_t TexAny;
    uint8_t Pad1FA5[3];
    uint32_t Extra;
    uint8_t ExtraDirty;
};
#pragma pack(pop)

// FUNCTION: GP4 0x0044d440
void __cdecl D3DStateCache_Flush(gp4::Regs* r) {
    Unknown_0044d440* self = (Unknown_0044d440*)r->ecx;
    uint32_t ecx = r->ecx;
    uint32_t edx = r->edx;
    uint32_t i;
    // eax/ecx/edx on exit are leftover register state that callers read, so they are tracked.
    uint32_t eax = r->eax;
    for (i = 0; i < self->StateQueued; i++) {
        Queued_0044d440* q = &self->StateQueue[i];
        uint32_t idx = q->Index;
        if (self->StateFlags[idx] < 0 || q->Value != self->StateValue[idx]) {
            self->StateValue[idx] = q->Value;
            self->Device->SetRenderState(q->Index, q->Value);
        }
        eax = q->Index;
        ecx = q->Index;
        self->StateSeen[q->Index] = 0xff;
        self->StateFlags[q->Index] = 0;
        edx = self->StateQueued;
    }
    self->StateQueued = 0;
    eax = (eax & ~0xffu) | self->TexAny;
    if (self->TexAny != 0) {
        self->TexAny = 0;
        for (uint32_t t = 0; t < 8; t++) {
            if (self->TexDirty[t] & 1) {
                self->TexDirty[t] = 0;
                eax = (uint32_t)self->Device->SetTexture(t, (IDirect3DBaseTexture8*)self->Tex[t]);
                ecx = 0;  // the call leaves ecx 0
                edx = 0;  // the call leaves edx 0
            }
        }
    }
    if (self->ExtraDirty & 1) {
        self->ExtraDirty = 0;
        eax = (uint32_t)self->Device->SetMaterial((const D3DMATERIAL8*)self->Extra);
        ecx = 0;  // the call leaves ecx 0
        edx = 0;  // the call leaves edx 0
    }
    eax = (eax & ~0xffu) | self->StageQueued;
    for (i = 0; i < self->StageQueued; i++) {
        Queued_0044d440* q = &self->StageQueue[i];
        int32_t k = q->Index * 0x20 + q->Sub;
        if (self->StageFlags[k] < 0 || q->Value != self->StageValue[k]) {
            self->StageValue[k] = q->Value;
            self->Device->SetTextureStageState(q->Index, q->Sub, q->Value);
        }
        eax = (uint32_t)self + q->Index * 0x20;
        ecx = self->StageQueued;
        edx = q->Sub;
        self->StageSlot[q->Index * 0x20 + q->Sub] = -1;
        self->StageFlags[q->Index * 0x20 + q->Sub] = 0;
    }
    self->StageQueued = 0;
    r->eax = eax;
    r->ecx = ecx;
    r->edx = edx;
}
GP4_IMPL(0x0044d440, D3DStateCache_Flush, "regs(eax:u32{=0,0x1234,0xffff00}, edx:u32{=0,0x1234,0xffff00}, ecx:ptr[0x2000]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8[0..3], 0x1fa4:u8[0..1], 0x1fac:u8[0..1], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31]}) -> (eax, ecx, edx)")
