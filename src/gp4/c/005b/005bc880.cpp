#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005bc880_Node {
    int32_t FirstQuad00;
    uint8_t Unknown04[4];
    D3DMATERIAL8 Material08;
    Unknown_005bc880_Node* Next4c;
};

struct Unknown_005bc880 {
    int32_t Count00;
    float X04;
    float Y08;
    uint8_t Unknown0c[0x14];
    IDirect3DVertexBuffer8* Buffer20;
    int32_t Mode24;
    Unknown_005bc880_Node* Materials28;
};
#pragma pack(pop)

// Draws the object's vertex buffer at (+4, +8): as one line strip when +0x24 is below 2,
// otherwise as quads, switching material at each node of the +0x28 list.
// FUNCTION: GP4 0x005bc880
void __fastcall FUN_005bc880(Unknown_005bc880* self) {
    gp4::thiscall_<0x005b8490, void>(&GP4_GLOBAL(uint8_t, 0x00b2dd20), 2);
    gp4::thiscall_<0x005b8290, void>(&GP4_GLOBAL(uint8_t, 0x00b2dd20), 1);
    GP4_D3D_DEVICE->SetTexture(0, nullptr);
    if (self->Buffer20 != nullptr) {
        if (self->Mode24 > 1) {
            GP4_D3D_DEVICE->SetRenderState(0x8b, 0xffffffff);
            GP4_D3D_DEVICE->SetRenderState(0x94, 0);
            GP4_D3D_DEVICE->SetRenderState(0x89, 1);
            GP4_D3D_DEVICE->SetTexture(0, nullptr);
        }
        D3DMATRIX world;
        gp4::stdcall_<0x0055cd4b, int>(&world, self->X04, self->Y08, 0);
        gp4::stdcall_<0x0055c3ee, int>(&world, &world, &GP4_GLOBAL(D3DMATRIX, 0x00b2e7c8));
        GP4_D3D_DEVICE->SetTransform(0x100, &world);
        GP4_D3D_DEVICE->SetStreamSource(0, self->Buffer20, 0x10);
        GP4_D3D_DEVICE->SetVertexShader(0x42);
        int32_t done = 0;
        if (self->Mode24 > 1) {
            Unknown_005bc880_Node* node = self->Materials28;
            if (node != nullptr && self->Count00 >= 1) {
                GP4_D3D_DEVICE->SetMaterial(&node->Material08);
                int32_t n = node->Next4c != nullptr ? node->Next4c->FirstQuad00 : self->Count00;
                while (node != nullptr) {
                    if (n > 0) {
                        int32_t vertex = done * 4;
                        done += n;
                        do {
                            GP4_D3D_DEVICE->DrawPrimitive(5, vertex, 2);
                            vertex += 4;
                        } while (--n != 0);
                    }
                    node = node->Next4c;
                    if (node == nullptr) {
                        break;
                    }
                    GP4_D3D_DEVICE->SetMaterial(&node->Material08);
                    n = node->Next4c != nullptr ? node->Next4c->FirstQuad00 - done : self->Count00 - done;
                }
            }
        } else {
            int32_t count = self->Count00;
            if (count >= 1) {
                GP4_D3D_DEVICE->DrawPrimitive(3, 0, count);
            }
        }
    }
    GP4_D3D_DEVICE->SetRenderState(0x89, 0);
    GP4_D3D_DEVICE->SetRenderState(0x8b, 0);
    GP4_D3D_DEVICE->SetRenderState(0x94, 0);
}
GP4_IMPL(0x005bc880, FUN_005bc880, "thiscall(ptr[0x30]:{0:i32[-1..4], 4:f32[-100..100], 8:f32[-100..100], 0x20:nptr[16]:com=IDirect3DVertexBuffer8, 0x24:i32[0..3], 0x28:nptr[0x50]:{*bytes, 0:i32[-1..4], 0x4c:nptr[0x50]:{*bytes, 0:i32[-1..6], 0x4c:nptr[0x50]:{*bytes, 0:i32[-1..8], 0x4c:u32{=0}}}}}) -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b2dd20:i32{=0,1,2,3}, 0x00b2dd24:i32{=0,1,2,3,4,5,6,99}, 0x00b2e7c8*16/4:f32[-100..100]}; comfail=off")
