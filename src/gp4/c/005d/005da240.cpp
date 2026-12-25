#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005da240 {
    void* Bink;                     // 0x00: HBINK
    IDirect3DVertexBuffer8* Vb;     // 0x04: quad vertex buffer for the textured path
    IDirect3DTexture8* Tex;         // 0x08: frame texture
    uint8_t Unknown0c[8];           // 0x0c
    uint32_t PosX;                  // 0x14: float bits, arg2 to the matrix builder 0x55cd4b
    uint32_t PosY;                  // 0x18: float bits, arg3
    uint8_t Unknown1c[8];           // 0x1c
    uint32_t BinkFlags;             // 0x24: BinkCopyToBuffer flags
    uint32_t Width;                 // 0x28: video width
    uint32_t Height;                // 0x2c: video height
    uint8_t Unknown30[8];           // 0x30
    uint32_t Mode;                  // 0x38: 0 idle, 1 wait/play, 2 multi-step, 3 goto
    uint32_t Frame;                 // 0x3c: current frame counter
    int32_t Steps;                  // 0x40: frame step count (signed loop bound)
    uint8_t Unknown44[0x10c];       // 0x44
    uint8_t Flag150;                // 0x150: nonzero = blit straight to the back buffer
    uint8_t Unknown151[0xf];        // 0x151
};
#pragma pack(pop)

// BINK header prefix (bink.h layout): done when FrameNum reaches Frames.
struct BinkHdr_005da240 {
    uint32_t Width;     // +0x00
    uint32_t Height;    // +0x04
    uint32_t Frames;    // +0x08
    uint32_t FrameNum;  // +0x0c
};

typedef int32_t(__stdcall* BinkWait_t)(void*);
typedef void(__stdcall* BinkService_t)(void*);
typedef void(__stdcall* BinkDoFrame_t)(void*);
typedef void(__stdcall* BinkNextFrame_t)(void*);
typedef void(__stdcall* BinkGoto_t)(void*, uint32_t, uint32_t);
typedef void(__stdcall* BinkCopyToBuffer_t)(void*, void*, int32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// FUNCTION: GP4 0x005da240
int __fastcall BinkVideo_UpdateFrame(Unknown_005da240* self, void* /*edx*/) {
    uint8_t done = 0;
    if (self->Mode != 0 && self->Bink != nullptr) {
        if (self->Mode == 1 && GP4_IAT(BinkWait_t, 0x5f03c4)(self->Bink) != 0) {
            GP4_IAT(BinkService_t, 0x5f03dc)(self->Bink);
        } else {
            GP4_IAT(BinkDoFrame_t, 0x5f03d8)(self->Bink);
            if (self->Tex != nullptr) {
                D3DLOCKED_RECT lr;
                if (self->Tex->LockRect(0, &lr, nullptr, 0) < 0) {
                    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x009edbd8));
                }
                GP4_IAT(BinkCopyToBuffer_t, 0x5f03d4)(self->Bink, lr.pBits, lr.Pitch,
                                                    self->Height, 0, 0, self->BinkFlags);
                self->Tex->UnlockRect(0);
            }
            BinkHdr_005da240* bink = (BinkHdr_005da240*)self->Bink;
            if (bink->FrameNum >= bink->Frames) done = 1;
            if (self->Mode == 1) {
                GP4_IAT(BinkNextFrame_t, 0x5f03e8)(self->Bink);
                self->Frame++;
            } else if (self->Mode == 2) {
                for (int32_t i = 0; i < self->Steps; i++) {
                    GP4_IAT(BinkNextFrame_t, 0x5f03e8)(self->Bink);
                    GP4_IAT(BinkDoFrame_t, 0x5f03d8)(self->Bink);
                    bink = (BinkHdr_005da240*)self->Bink;
                    if (bink->FrameNum >= bink->Frames) done = 1;
                }
            } else if (self->Mode == 3) {
                GP4_IAT(BinkGoto_t, 0x5f03d0)(self->Bink, self->Frame - self->Steps, 0);
            }
        }
    }
    if (self->Flag150 == 0) {
        if (self->Vb != nullptr) {
            D3DMATRIX mtx;
            gp4::stdcall_<0x0055cd4b, int32_t>(&mtx, self->PosX, self->PosY, 0);
            gp4::stdcall_<0x0055c3ee, int32_t>(&mtx, &mtx, GP4_ARRAY(D3DMATRIX, 0x00b2e7c8));
            GP4_D3D_DEVICE->SetTransform(0x100, &mtx);
            gp4::thiscall_<0x005b8490, void>((void*)0x00b2dd20, 1);
            gp4::thiscall_<0x005b8290, void>((void*)0x00b2dd20, 0);
            if (self->Tex != nullptr)
                GP4_D3D_DEVICE->SetTexture(0, self->Tex);
            GP4_D3D_DEVICE->SetStreamSource(0, self->Vb, 0x18);
            GP4_D3D_DEVICE->SetVertexShader(0x142);
            GP4_D3D_DEVICE->DrawPrimitive(5, 0, 2);
            const int32_t hr = GP4_D3D_DEVICE->SetTexture(0, nullptr);
            if (self->Flag150 == 0)
                return (int32_t)((uint32_t)hr & 0xffffff00u | done);
        } else if (self->Flag150 == 0) {
            return (int32_t)(uint32_t)done;
        }
    }
    IDirect3DSurface8* surf;
    GP4_D3D_DEVICE->GetBackBuffer(0, 0, &surf);
    D3DSURFACE_DESC desc;
    surf->GetDesc(&desc);
    D3DLOCKED_RECT lr;
    if (surf->LockRect(&lr, nullptr, 0) >= 0) {
        GP4_IAT(BinkCopyToBuffer_t, 0x5f03d4)(
            self->Bink, lr.pBits, lr.Pitch, self->Height,
            (desc.Width - self->Width) >> 1, (desc.Height - self->Height) >> 1,
            self->BinkFlags | 0x80000000u);
        surf->UnlockRect();
    }
    const uint32_t rel = surf->Release();
    return (int32_t)(rel & 0xffffff00u | done);
}
GP4_IMPL(0x005da240, BinkVideo_UpdateFrame, "thiscall(ptr[0x160]:{0:ptr[0x100]:bink,4:nptr[16]:com=IDirect3DVertexBuffer8,8:nptr[16]:com=IDirect3DTexture8,0x14:f32[-1024..1024],0x18:f32[-1024..1024],0x24:u32,0x28:u32[0..256],0x2c:u32[0..256],0x38:u32{=0,0,1,2,3},0x3c:u32[0..16],0x40:i32[-1..4],0x150:u8{=0,1}}) -> i32; globals=layout=d3ddev_00b2e808; gfields={0x00b2dd20:u32{=0,1,2,3},0x00b2dd24:u32{=0,1,2,3,4,5,6,99},0x00b2e7c8*16/4:f32[-4..4]}; comfail=off:IDirect3DDevice8::GetBackBuffer+LockRect")

// Lane A2 probe: texture/surface LockRect failure leaves undefined input residue here.

// Lane A2 retry: the backbuffer path has no null-Bink guard, so a valid input needs a non-null handle.

// Lane A2 retry after deterministic surface GetDesc failure output.
