#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046fdc0 {
    uint8_t Unknown00[0x44];
    float Value44;
    uint8_t Unknown48[0xc74];
    uint32_t StoredSecondMatrix0cbc[16];
    uint32_t StoredFirstMatrix0cfc[16];
    uint8_t UnknownD3c[0x4c];
    uint8_t* Mesh0d88;
    uint8_t* Mesh0d8c;
};
#pragma pack(pop)

// For each of the two wheel meshes: build the matrix from this wheel's static translation
// triplet, multiply it by the second argument's matrix and, for the second wheel, also by
// a yaw/pitch/roll rotation from the cockpit tilt global and the float at +0x44; then set
// and update the mesh transform. Finally stores both argument matrices at +0xcbc/+0xcfc.
// FUNCTION: GP4 0x0046fdc0
void __fastcall CockpitSetMeshTransforms(Unknown_0046fdc0* self, void* /*edx*/, uint32_t* firstMatrix, uint32_t* secondMatrix) {
    if ((GP4_GLOBAL(uint8_t, 0x00a4a204) & 1) == 0) {
        GP4_GLOBAL(uint8_t, 0x00a4a204) |= 1;
        GP4_GLOBAL(uint32_t, 0x00a4a1ec) = 0xbbc49ba6u;
        GP4_GLOBAL(uint32_t, 0x00a4a1f0) = 0x3d4ccccdu;
        GP4_GLOBAL(uint32_t, 0x00a4a1f4) = 0xbba3d70au;
        GP4_GLOBAL(uint32_t, 0x00a4a1f8) = 0xbbc49ba6u;
        GP4_GLOBAL(uint32_t, 0x00a4a1fc) = 0x3cf5c28fu;
        GP4_GLOBAL(uint32_t, 0x00a4a200) = 0xbee66666u;
        gp4::cdecl_<0x005daa79, int32_t>(0x0046fef0);
    }
    float* wheelOffsets = GP4_ARRAY(float, 0x00a4a1ec);
    uint32_t localMatrix[16];
    uint32_t tiltMatrix[16];
    for (int32_t i = 0; i < 2; i++) {
        gp4::stdcall_<0x0055cd4b, uint32_t>(localMatrix, wheelOffsets[i * 3], wheelOffsets[i * 3 + 1], wheelOffsets[i * 3 + 2]);
        gp4::stdcall_<0x0055c3ee, uint32_t>(localMatrix, localMatrix, secondMatrix);
        if (i == 1) {
            gp4::stdcall_<0x0055d1c9, uint32_t>(tiltMatrix, 0.0f, GP4_GLOBAL(float, 0x006418b8), self->Value44);
            gp4::stdcall_<0x0055c3ee, uint32_t>(localMatrix, tiltMatrix, localMatrix);
        }
        uint8_t* mesh = (i == 0) ? self->Mesh0d88 : self->Mesh0d8c;
        gp4::thiscall_<0x004578c0, int32_t>(mesh, localMatrix, -1);
        gp4::thiscall_<0x00457e70, void>(mesh, -1, 0);
    }
    for (int32_t j = 0; j < 16; j++) {
        self->StoredSecondMatrix0cbc[j] = secondMatrix[j];
    }
    for (int32_t j = 0; j < 16; j++) {
        self->StoredFirstMatrix0cfc[j] = firstMatrix[j];
    }
}
GP4_IMPL(0x0046fdc0, CockpitSetMeshTransforms, "thiscall(ptr[0xd90]:{0x44:f32[-1..1], 0xd88:ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{8*3/0x34:ptr[0x40]:{0:ptr[0x40]:bytes, 4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1bc:ptr[0xc0]:bytes, 0x1c0:ptr[0x1c8]:f32[-10..10], 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}, 4*3/0xc:i32{=-1}, 8*3/0xc:i32{=-1}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}, 0xd8c:ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{8*3/0x34:ptr[0x40]:{0:ptr[0x40]:bytes, 4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1bc:ptr[0xc0]:bytes, 0x1c0:ptr[0x1c8]:f32[-10..10], 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}, 4*3/0xc:i32{=-1}, 8*3/0xc:i32{=-1}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}}, ptr[0x40]:f32[-10..10], ptr[0x40]:f32[-10..10]) -> void; gfields={0x00a4a1ec:f32[-1..1], 0x00a4a1f0:f32[-1..1], 0x00a4a1f4:f32[-1..1], 0x00a4a1f8:f32[-1..1], 0x00a4a1fc:f32[-1..1], 0x00a4a200:f32[-1..1], 0x00a4a204:u8{=0,1}, 0x006418b8:f32[-1..1]}")
