#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046f3d0 {
    uint8_t Unknown00[0x20];
    int Count20;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Sets up each sky vertex set; reports a debug string on the first failure.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046f3d0
void __fastcall CSkyDome_RefreshAllLevelVertices(Unknown_0046f3d0* self, void* /*edx*/) {
    if (self->Count20 > 0) {
        int i = 0;
        do {
            if (gp4::thiscall_<0x0046e560, int>(self, i) == 0) {
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00641188));
                return;
            }
            i++;
        } while (i < self->Count20);
    }
}
GP4_IMPL(0x0046f3d0, CSkyDome_RefreshAllLevelVertices, "thiscall(ptr[0x100]:{0x20:i32[0..1], 0:f32[0.25..64], 4:f32[-4..4], 8:f32[-4..4], 0x14:f32[-8..8], 0x18:f32[-8..8], 0x1c:f32[-8..8]}) -> void; maxinsn=200000000; wall=1800; gfields={0x00a53348:ptr[0x54]:{0x3c:f32[-8..8],0x40:i32,0x4c:i32,0x50:i32}, 0x00a49ad4:ptr[0x40]:com=IDirect3DVertexBuffer8}")
