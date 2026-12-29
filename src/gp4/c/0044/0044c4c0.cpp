#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct RenderTargetSlot {          // 0x4c-byte record
    uint8_t Unknown00[8];
    uint8_t MipLevels;             // +0x08
    uint8_t Unknown09[0x1f];
    uint32_t Flags;                // +0x28, bit 8: cube/environment map target
    uint8_t Unknown2c[0x0c];
    void* Texture;                 // +0x38
    uint8_t Unknown3c[8];
    void* Renderer;                // +0x44, ID3DXRenderToSurface or ID3DXRenderToEnvMap
    uint8_t Unknown48[4];
};

struct RenderTargetOwner {
    uint8_t Unknown00[0x24];
    RenderTargetSlot* Slots;       // +0x24
    uint8_t Unknown28[0x8d0];
    uint32_t MipFilter;            // +0x8f8
};

struct QueuedRenderState {
    uint32_t Value;
    uint8_t State;
    uint8_t Pad[3];
};

struct QueuedStageState {
    uint32_t Value;
    uint8_t Stage;
    uint8_t Type;
    uint8_t Pad[2];
};

struct D3DEngine {
    uint8_t Unknown00[4];
    RenderTargetOwner* Targets;            // +0x04
    IDirect3DDevice8* Device;              // +0x08
    uint8_t Unknown0c[0x28];
    uint32_t RenderStateCache[0x100];      // +0x34
    int8_t RenderStateForce[0x140];        // +0x434
    uint8_t RenderStateSlot[0x100];        // +0x574
    QueuedRenderState RenderQueue[0x100];  // +0x674
    uint8_t RenderQueueCount;              // +0xe74
    uint8_t Unknowne75[3];
    uint32_t StageStateCache[0x100];       // +0xe78
    int8_t StageStateForce[0x100];         // +0x1278
    uint32_t StageStateSlot[0x100];        // +0x1378
    QueuedStageState StageQueue[0x100];    // +0x1778
    uint8_t StageQueueCount;               // +0x1f78
    uint8_t Unknown1f79[3];
    void* Textures[8];                     // +0x1f7c
    uint8_t TextureDirty[8];               // +0x1f9c
    uint8_t TexturesDirty;                 // +0x1fa4
    uint8_t Unknown1fa5[3];
    void* Material;                        // +0x1fa8
    uint8_t MaterialDirty;                 // +0x1fac
    uint8_t Unknown1fad[0x50b];
    uint8_t InRender;                      // +0x24b8
    uint8_t InFrame;                       // +0x24b9
    uint8_t ToTexture;                     // +0x24ba
    uint8_t Unknown24bb;
    uint32_t TargetIndex;                  // +0x24bc
    void* SavedDepthStencil;               // +0x24c0
};
#pragma pack(pop)

static __forceinline void FlushStates(D3DEngine* self) {
    for (uint32_t i = 0; i < self->RenderQueueCount; i++) {
        uint32_t state = self->RenderQueue[i].State;
        if (self->RenderStateForce[state] < 0 ||
            self->RenderQueue[i].Value != self->RenderStateCache[state]) {
            self->RenderStateCache[state] = self->RenderQueue[i].Value;
            self->Device->SetRenderState(self->RenderQueue[i].State,
                                         self->RenderQueue[i].Value);
        }
        self->RenderStateSlot[self->RenderQueue[i].State] = 0xff;
        self->RenderStateForce[self->RenderQueue[i].State] = 0;
    }
    self->RenderQueueCount = 0;

    if (self->TexturesDirty != 0) {
        self->TexturesDirty = 0;
        for (uint32_t i = 0; i < 8; i++) {
            if (self->TextureDirty[i] & 1) {
                self->TextureDirty[i] = 0;
                self->Device->SetTexture(i, (IDirect3DBaseTexture8*)self->Textures[i]);
            }
        }
    }
    if (self->MaterialDirty & 1) {
        self->MaterialDirty = 0;
        self->Device->SetMaterial((const D3DMATERIAL8*)self->Material);
    }

    for (uint32_t i = 0; i < self->StageQueueCount; i++) {
        uint32_t index = self->StageQueue[i].Stage * 32 + self->StageQueue[i].Type;
        if (self->StageStateForce[index] < 0 ||
            self->StageQueue[i].Value != self->StageStateCache[index]) {
            self->StageStateCache[index] = self->StageQueue[i].Value;
            self->Device->SetTextureStageState(self->StageQueue[i].Stage,
                                               self->StageQueue[i].Type,
                                               self->StageQueue[i].Value);
        }
        self->StageStateSlot[self->StageQueue[i].Stage * 32 + self->StageQueue[i].Type] = 0xffffffff;
        self->StageStateForce[self->StageQueue[i].Stage * 32 + self->StageQueue[i].Type] = 0;
    }
    self->StageQueueCount = 0;
}

// Returns the queue count after an append, otherwise the state number (what is left in eax).
static __forceinline uint32_t QueueRenderState(D3DEngine* self, uint32_t state, uint32_t value) {
    uint8_t slot = self->RenderStateSlot[state];
    if (slot == 0xff) {
        if (self->RenderStateForce[state] < 0 || self->RenderStateCache[state] != value) {
            self->RenderStateSlot[state] = self->RenderQueueCount;
            self->RenderQueue[self->RenderQueueCount].State = (uint8_t)state;
            self->RenderQueue[self->RenderQueueCount].Value = value;
            return ++self->RenderQueueCount;
        }
    } else {
        self->RenderQueue[slot].Value = value;
    }
    return state;
}

typedef long (__stdcall* EndMethod_t)(void*);

// Calls a one-argument stdcall routine with the live registers.
static void CallWithArg(gp4::Regs* r, uint32_t routine, uint32_t arg) {
    const uint32_t args[1] = {arg};
    gp4::call_regs_stdcall(routine, *r, args);
}

// Ends the current render: flushes queued state, closes the off-screen target (or EndScene) and
// re-enables depth testing and depth writes.
// Callers can read eax and edx after the call. The flush 0x0044c080 leaves both alone when nothing is
// queued, so they are inputs and are carried through the calls.
// FUNCTION: GP4 0x0044c4c0
void __cdecl D3DEngine_EndRender(gp4::Regs* r, int32_t endScene) {
    D3DEngine* self = reinterpret_cast<D3DEngine*>(r->ecx);
    if (self->InFrame == 0) {
        CallWithArg(r, GP4_IAT(uint32_t, 0x005f0290), 0x0063e3e0);  // OutputDebugStringA
        return;
    }
    if (self->InRender == 0) {
        CallWithArg(r, GP4_IAT(uint32_t, 0x005f0290), 0x0063e380);  // OutputDebugStringA
        return;
    }
    gp4::call_regs(0x0044c080, *r);
    self->InRender = 0;
    if (self->ToTexture != 1) {
        r->eax = (r->eax & 0xffffff00u) | self->ToTexture;
        if (static_cast<uint8_t>(endScene) != 0) {
            const uint32_t* deviceMethods = *reinterpret_cast<const uint32_t* const*>(self->Device);
            CallWithArg(r, deviceMethods[0x8c / 4], reinterpret_cast<uint32_t>(self->Device));  // EndScene
        }
        return;
    }

    void* renderer = self->Targets->Slots[self->TargetIndex].Renderer;
    if ((self->Targets->Slots[self->TargetIndex].Flags >> 8) & 1) {
        ((EndMethod_t*)*(void**)renderer)[10](renderer);   // ID3DXRenderToEnvMap::End
    } else {
        ((EndMethod_t*)*(void**)renderer)[6](renderer);    // ID3DXRenderToSurface::EndScene
    }
    RenderTargetSlot* slot = &self->Targets->Slots[self->TargetIndex];
    if (slot->MipLevels > 1) {
        gp4::stdcall_<0x0055fec0, int>((int)slot->Texture, 0, 0, (int)self->Targets->MipFilter);
    }
    if (self->SavedDepthStencil != 0) {
        self->Device->SetRenderTarget(0, (IDirect3DSurface8*)self->SavedDepthStencil);
        self->SavedDepthStencil = 0;
    }
    self->ToTexture = 0;

    FlushStates(self);
    gp4::thiscall_<0x0044acb0, void>(self);
    gp4::thiscall_<0x0044cc80, int>(self);
    FlushStates(self);

    struct { uint32_t state; uint32_t value; } restore[2] = {{7, 1}, {14, 1}};
    uint32_t result = 0;
    for (uint32_t i = 0; i < 2; i++) {
        result = QueueRenderState(self, restore[i].state, restore[i].value);
    }
    r->eax = result;
    r->edx = restore[1].value;
}
GP4_IMPL(0x0044c4c0, D3DEngine_EndRender, "regs(eax:u32, edx:u32, ecx:ptr[0x24c8]:{4:ptr[0x900]:{0x24:ptr[0x98]:{8:u8[0..3], 0x28:u32{=0,0x100}, 0x38:ptr[16]:com=IDirect3DTexture8, 0x44:ptr[16]:{0:ptr[0x40]:{0x18:u32{=0x005a8270}, 0x28:u32{=0x005a82b0}}}, 0x54:u8[0..3], 0x74:u32{=0,0x100}, 0x84:ptr[16]:com=IDirect3DTexture8, 0x90:ptr[16]:{0:ptr[0x40]:{0x18:u32{=0x005a8270}, 0x28:u32{=0x005a82b0}}}}, 0x8f8:u32[0..5]}, 8:ptr[16]:com=IDirect3DDevice8, 0x34*16/4:u32[0..2], 0x434*16/1:u8{=0,0,0x80}, 0x559:u8[0..8], 0x55c*4/4:u32[0..3], 0x574*16/1:u8{=0xff,0xff,0,1},0x674*4/8:u32[0..2], 0x678*4/8:u8[0..15], 0xe74:u8[0..4], 0xe78*64/4:u32[0..2], 0x1278*64/1:u8{=0,0,0x80}, 0x1778*4/8:u32[0..2], 0x177c*4/8:u8[0..1], 0x177d*4/8:u8[0..3], 0x1f78:u8[0..4], 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f9c*8/1:u8[0..1], 0x1fa4:u8[0..1], 0x1fa8:ptr[0x44]:bytes, 0x1fac:u8[0..1], 0x24b8:u8{=1,1,1,0}, 0x24b9:u8{=1,1,1,0}, 0x24ba:u8{=1,1,0}, 0x24bc:u32[0..1], 0x24c0:nptr[16]:com=IDirect3DSurface8}, arg0:i32{=0,1}) -> (eax, edx); pop=4")
