#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>
#include <gp4/types/Class_005f0504.h>

const uint32_t kCubeMap = 0x100;

#pragma pack(push, 1)
// One 0x4c-byte record of the texture manager's pool_024.
struct TextureSlot_0044b400 {
    uint8_t Unknown00[0x28];
    uint32_t Flags28;
    uint8_t Unknown2c[0xc];
    IDirect3DBaseTexture8* Texture38;
    uint8_t Unknown3c[4];
    IDirect3DSurface8* Surface40;
    void* RenderTo44;        // ID3DXRenderToSurface, or ID3DXRenderToEnvMap for a cube map
    int32_t DepthIndex48;    // depth buffer of the manager's table at +0x90c, -1: the screen's
};
struct DepthBuffer_0044b400 {
    IDirect3DSurface8* Surface00;
    uint8_t Unknown04[0x10];
};
#pragma pack(pop)
static_assert(sizeof(TextureSlot_0044b400) == 0x4c, "slot stride");
static_assert(sizeof(DepthBuffer_0044b400) == 0x14, "depth buffer stride");

typedef void (__stdcall* OutputDebugStringA_t)(const char*);
typedef int32_t (__stdcall* RenderToSurface_BeginScene_t)(void*, IDirect3DSurface8*, const D3DVIEWPORT8*);
typedef int32_t (__stdcall* RenderToEnvMap_BeginCube_t)(void*, IDirect3DBaseTexture8*);
typedef int32_t (__stdcall* RenderToEnvMap_Face_t)(void*, uint32_t);

static __forceinline TextureSlot_0044b400* TargetSlot(Class_005f04b8* self, int32_t index) {
    return static_cast<TextureSlot_0044b400*>(self->handles_004->pool_024) + index;
}

// Sends the queued render states, textures, material and texture-stage states to the device.
static __forceinline void FlushQueues(Class_005f04b8* self) {
    for (uint32_t i = 0; i < self->statePendingCount_e74; i++) {
        PendingRenderState_005f04b8* entry = &self->statePending_674[i];
        if (self->stateFlags_434[entry->state] < 0 || entry->value != self->stateCurrent_034[entry->state]) {
            self->stateCurrent_034[entry->state] = entry->value;
            self->device_008->SetRenderState(entry->state, entry->value);
        }
        self->stateSlot_574[entry->state] = 0xff;
        self->stateFlags_434[entry->state] = 0;
    }
    self->statePendingCount_e74 = 0;

    if (self->texturesDirty_1fa4 != 0) {
        self->texturesDirty_1fa4 = 0;
        for (uint32_t stage = 0; stage < 8; stage++) {
            if ((self->textureFlags_1f9c[stage] & 1) != 0) {
                self->textureFlags_1f9c[stage] = 0;
                self->device_008->SetTexture(stage, self->stageTexture_1f7c[stage]);
            }
        }
    }
    if ((self->materialDirty_1fac & 1) != 0) {
        self->materialDirty_1fac = 0;
        self->device_008->SetMaterial(self->material_1fa8);
    }

    for (uint32_t i = 0; i < self->tssPendingCount_1f78; i++) {
        PendingStageState_005f04b8* entry = &self->tssPending_1778[i];
        const int32_t key = entry->stage * 0x20 + entry->type;
        if (self->tssFlags_1278[key] < 0 || entry->value != static_cast<uint32_t>(self->tssCurrent_e78[key])) {
            self->tssCurrent_e78[key] = static_cast<int32_t>(entry->value);
            self->device_008->SetTextureStageState(entry->stage, entry->type, entry->value);
        }
        self->tssSlot_1378[entry->stage * 0x20 + entry->type] = -1;
        self->tssFlags_1278[entry->stage * 0x20 + entry->type] = 0;
    }
    self->tssPendingCount_1f78 = 0;
}

static __forceinline void FlushAndResetStates(Class_005f04b8* self) {
    FlushQueues(self);
    gp4::thiscall_<0x0044acb0, void>(self);
    gp4::thiscall_<0x0044cc80, int32_t>(self);
    gp4::thiscall_<0x0044d440, void>(self);
}

// Texture transform for reflections: the camera's rotation (inverse view without its translation), turned to the
// light's heading, mapped to 0..1 in u and v and scaled by 0.85.
static __forceinline void UpdateReflectionMatrix(Class_005f04b8* self, const D3DMATRIX* view) {
    D3DMATRIX inverseView = *view;
    gp4::stdcall_<0x0055c8fa, int>(&inverseView, 0, &inverseView);          // D3DXMatrixInverse
    GP4_FIELD(D3DMATRIX, self, 0x2420) = inverseView;
    inverseView.m[3][2] = 0.0f;
    inverseView.m[3][1] = 0.0f;
    inverseView.m[3][0] = 0.0f;

    D3DLIGHT8 light;    // left unset when no light is cached, as in the original
    if (self->lightCached_20d8 != 0) light = self->light0_20e0;
    const float heading = gp4::x87::narrow_f32(gp4::x87::fpatan(
        gp4::x87::fchs(gp4::x87::ext_f32(light.Direction.x)), gp4::x87::fchs(gp4::x87::ext_f32(light.Direction.z))));
    D3DMATRIX rotation;
    gp4::stdcall_<0x0055ce65, int>(&rotation, heading);                      // D3DXMatrixRotationY
    gp4::stdcall_<0x0055c3ee, int>(&inverseView, &inverseView, &rotation);   // D3DXMatrixMultiply

    D3DMATRIX textureMatrix = {{{0.5f, 0.0f, 0.0f, 0.0f},
                                {0.0f, 0.0f, 0.0f, 0.0f},
                                {0.0f, 0.5f, 1.0f, 0.0f},
                                {0.5f, 0.0f, 0.0f, 1.0f}}};
    D3DMATRIX scale;
    gp4::stdcall_<0x0055ccbb, int>(&scale, 0.85f, 0.85f, 0.85f);             // D3DXMatrixScaling
    gp4::stdcall_<0x0055c3ee, int>(&textureMatrix, &inverseView, &textureMatrix);
    gp4::stdcall_<0x0055c3ee, int>(&textureMatrix, &scale, &textureMatrix);
    GP4_FIELD(D3DMATRIX, self, 0x2460) = textureMatrix;
}

// Starts rendering into texture slot `index` (face `face` of a cube map): flushes the queued states, opens the slot's
// render target with its own depth buffer if it has one, restores the transforms, resets the state cache and clears
// the viewport when `clearFlags` is set. A null viewport means the whole texture. Returns 0 when the slot is not a
// render target or cannot be opened. EndRender 0x0044c4c0 closes it.
//
// Spec: the engine sits at the fixed address 0x00a52000 because the texture manager points back to it. The rebuild
// 0x00450fa0 leaves states queued through its meshes: the mesh callback 0x00448130 queues render and stage states on
// the engine at 0x009fb3e4, and the released mesh member is a stand-in whose slot 0 is 0x004beb50 (same arity), which
// queues a texture and a material. No texture slot is rebuilt there: a render-target slot would call this function
// again with flag_24a4 still set, without end.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0044b400
uint8_t __fastcall BeginRenderToRenderTarget(Class_005f04b8* self, void* /*edx*/, int32_t index,
                                             const D3DVIEWPORT8* viewport, uint32_t clearFlags, uint32_t clearColor,
                                             float clearZ, uint32_t clearStencil, uint32_t face) {
    FlushQueues(self);
    TextureSlot_0044b400* slot = TargetSlot(self, index);
    if (slot->RenderTo44 == nullptr) return 0;
    const bool isCube = (slot->Flags28 & kCubeMap) != 0;

    D3DVIEWPORT8 area;
    if (viewport == nullptr) {
        D3DSURFACE_DESC desc;
        slot->Surface40->GetDesc(&desc);
        area = self->viewport_01c;
        area.X = 0;
        area.Y = 0;
        area.Width = desc.Width;
        area.Height = desc.Height;
    } else {
        area = *viewport;
    }
    D3DRECT clearRect;
    clearRect.x1 = area.X;
    clearRect.y1 = area.Y;
    clearRect.x2 = area.Width + area.X;
    clearRect.y2 = area.Height + area.Y;

    IDirect3DSurface8** savedDepth = reinterpret_cast<IDirect3DSurface8**>(&self->field_24c0);
    *savedDepth = nullptr;
    if (TargetSlot(self, index)->DepthIndex48 != -1) {
        self->device_008->GetDepthStencilSurface(savedDepth);
        const DepthBuffer_0044b400* depthBuffers = &GP4_FIELD(DepthBuffer_0044b400, self->handles_004, 0x90c);
        self->device_008->SetRenderTarget(nullptr, depthBuffers[TargetSlot(self, index)->DepthIndex48].Surface00);
    }

    slot = TargetSlot(self, index);
    void* renderTo = slot->RenderTo44;
    void** methods = *static_cast<void***>(renderTo);
    int32_t hr;
    if (isCube) {
        hr = reinterpret_cast<RenderToEnvMap_BeginCube_t>(methods[5])(renderTo, slot->Texture38);
        if (hr >= 0) hr = reinterpret_cast<RenderToEnvMap_Face_t>((*static_cast<void***>(renderTo))[9])(renderTo, face);
    } else {
        hr = reinterpret_cast<RenderToSurface_BeginScene_t>(methods[5])(renderTo, slot->Surface40, &area);
    }
    if (hr < 0) {
        if (*savedDepth != nullptr) self->device_008->SetRenderTarget(nullptr, *savedDepth);
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0063e350));
        return 0;
    }

    self->viewport_01c = area;
    self->device_008->SetViewport(&area);
    const D3DMATRIX* projection = &GP4_FIELD(D3DMATRIX, self, 0x2098);
    self->device_008->SetTransform(3, projection);
    const D3DMATRIX* view = &GP4_FIELD(D3DMATRIX, self, 0x2058);
    UpdateReflectionMatrix(self, view);
    self->device_008->SetTransform(2, view);

    if (self->flag_24a4 != 0) {
        gp4::thiscall_<0x00450fa0, void>(self->handles_004);
        FlushAndResetStates(self);
        self->flag_24a4 = 0;
    }
    FlushAndResetStates(self);
    self->field_24a8 = 0;
    self->flag_24b8 = 1;
    self->flag_24ba = 1;
    self->field_24bc = index;
    if (clearFlags != 0) self->device_008->Clear(1, &clearRect, clearFlags, clearColor, clearZ, clearStencil);
    return 1;
}
GP4_IMPL(0x0044b400, BeginRenderToRenderTarget,
         "thiscall(u32{=0x00a52000}, i32{=0,1}, nptr[0x18]:bytes, u32{=0,1,3}, u32, u32{=0x3f800000,0}, u32, u32{=0x00a56000}) -> u8; "
         "gfields={0x00a52000:u32{=0x004beb50}, "
         "0x00a52004:ptr[0xa00]:{4:u32{=0x00a52000}, 8:u32{=0}, 0x24:ptr[0x98]:{0x28:u32{=0}, 0x38:u32[0..100], 0x40:ptr[16]:com=IDirect3DSurface8, 0x44:nptr[16]:com=IDirectSound8, "
         "0x48:u32{=0xffffffff,0,1}, 0x74:u32{=0x100}, 0x84:u32[0..100], 0x8c:ptr[16]:com=IDirect3DSurface8, 0x90:nptr[16]:com=IDirect3DDevice8, 0x94:u32{=0xffffffff,0,1}}, "
         "0x2c:ptr[8]:{0*2/4:nptr[0x2a0]:{0x1a4:u32{=0,0x00448130,0x00448130}, 0x1f0:nptr[0xe50]:{0:u32{=0x00a52000}, 0x3c:u32{=0,0x1000}, 0xe4c:u8{=0,1}}}}, 0x44:u32[0..2], "
         "0x90c:u32{=0,0x1000}, 0x920:u32{=0,0x2000}}, "
         "0x00a52008:ptr[16]:com=IDirect3DDevice8, 0x00a5201c*4/4:u32[0..640], 0x00a5202c*2/4:f32{=0.0,0.5,1.0}, "
         "0x00a52034*256/4:u32{=0,1}, 0x00a52434*256/1:u8{=0,0,0x80}, 0x00a52554:u32{=1,2,3}, 0x00a52559:u8{=0,1,2}, 0x00a5255c*4/4:u32[0..3], 0x00a5256c*2/1:u8{=0,1}, "
         "0x00a52574*256/1:u8{=0xff,0xff,0xff,0}, 0x00a52674*4/8:u32{=0,1}, 0x00a52678*4/8:u8, 0x00a52e74:u8{=0,1,2,3}, "
         "0x00a52e78*256/4:u32{=0,1}, 0x00a53278*256/1:u8{=0,0,0x80}, 0x00a53378*256/4:u32{=0xffffffff,0xffffffff,0xffffffff,0}, "
         "0x00a53778*4/8:u32{=0,1}, 0x00a5377c*4/8:u8[0..7], 0x00a5377d*4/8:u8[0..31], 0x00a53f78:u8{=0,1,2,3}, "
         "0x00a53f7c*8/4:u32{=0,0x1000}, 0x00a53f9c*8/1:u8{=0,1,0x80}, 0x00a53fa4:u8{=0,1}, 0x00a53fa8:ptr[0x50]:bytes, 0x00a53fac:u8{=0,1,0x80}, "
         "0x00a53fb0:u32{=0,0x1000}, 0x00a53fc0:u32{=0,0x1c}, 0x00a54058*16/4:f32, 0x00a54098*16/4:f32, 0x00a540d8:u8{=1,2}, 0x00a540e0*26/4:f32, "
         "0x00a544a4:u8{=0,1}, 0x00a544a8:u32, 0x00a544b8*3/1:u8{=0,1}, 0x00a544bc*2/4:u32, "
         "0x009fb3e4:u32{=0x00a52000}, 0x009fa994:u32{=0,1}}; "
         "comfail=off:IDirect3DSurface8::GetDesc")
