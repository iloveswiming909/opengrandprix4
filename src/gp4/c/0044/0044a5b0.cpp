#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* ptr);
typedef void (__thiscall *DelFn)(void* obj, int flags);

// Replays the queued render states, textures, material and texture-stage states through the device and
// empties the lists. The destructor inlines it twice (before the state reset and after the defaults pass).
static __forceinline void FlushQueues(Class_005f04b8* self) {
    for (uint32_t i = 0; i < self->statePendingCount_e74; i++) {
        PendingRenderState_005f04b8* q = &self->statePending_674[i];
        if (self->stateFlags_434[q->state] < 0 || q->value != self->stateCurrent_034[q->state]) {
            self->stateCurrent_034[q->state] = q->value;
            self->device_008->SetRenderState(q->state, q->value);
        }
        self->stateSlot_574[q->state] = 0xff;
        self->stateFlags_434[q->state] = 0;
    }
    self->statePendingCount_e74 = 0;
    if (self->texturesDirty_1fa4 != 0) {
        self->texturesDirty_1fa4 = 0;
        for (uint32_t t = 0; t < 8; t++) {
            if (self->textureFlags_1f9c[t] & 1) {
                self->textureFlags_1f9c[t] = 0;
                self->device_008->SetTexture(t, self->stageTexture_1f7c[t]);
            }
        }
    }
    if (self->materialDirty_1fac & 1) {
        self->materialDirty_1fac = 0;
        self->device_008->SetMaterial(self->material_1fa8);
    }
    for (uint32_t j = 0; j < self->tssPendingCount_1f78; j++) {
        PendingStageState_005f04b8* q = &self->tssPending_1778[j];
        int k = q->stage * 0x20 + q->type;
        if (self->tssFlags_1278[k] < 0 || q->value != (uint32_t)self->tssCurrent_e78[k]) {
            self->tssCurrent_e78[k] = q->value;
            self->device_008->SetTextureStageState(q->stage, q->type, q->value);
        }
        self->tssSlot_1378[q->stage * 0x20 + q->type] = -1;
        self->tssFlags_1278[q->stage * 0x20 + q->type] = 0;
    }
    self->tssPendingCount_1f78 = 0;
}

// FUNCTION: GP4 0x0044a5b0
int __fastcall D3DEngine_Destructor(Class_005f04b8* self, void* /*edx*/) {
    self->vtable = &GP4_GLOBAL(void*, 0x005f04b8);
    gp4::thiscall_<0x0044d190, int>(self, GP4_ARRAY(const char, 0x0063e344), 1);
    FlushQueues(self);
    gp4::thiscall_<0x0044acb0, void>(self);
    gp4::thiscall_<0x0044cc80, int>(self);
    FlushQueues(self);
    self->device_008->SetRenderTarget(nullptr, nullptr);
    gp4::cdecl_<0x0045ee80, int>();
    if (self->node_2ac8 != 0) {
        gp4::thiscall_<0x0044f350, int>(self->handles_004, &self->node_2ac8);
    }
    gp4::thiscall_<0x00450ff0, int>(self->handles_004);
    gp4::cdecl_<0x0045ebc0, void>();
    void* handles = self->handles_004;
    if (handles != nullptr) {
        (*reinterpret_cast<DelFn**>(handles))[0](handles, 1);
    }
    self->d3d_00c->Release();
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    if (self->queueBlock_24b0 != nullptr) {
        heapFree(getProcessHeap(), 0, self->queueBlock_24b0);
        self->queueBlock_24b0 = nullptr;
    }
    int result = (int)self->queueIndex_24b4;
    if (result != 0) {
        result = heapFree(getProcessHeap(), 0, self->queueIndex_24b4);
        self->queueIndex_24b4 = nullptr;
    }
    return result;
}
GP4_IMPL(0x0044a5b0, D3DEngine_Destructor, "thiscall(ptr[0x2ba0]:{*bytes, 4:ptr[0xbb8]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}, 8:u32[0..3], 0x24:ptr[0x100]:{4*3/0x4c:nptr[0x10]:bytes}, 0x28:nptr[0x10]:bytes, 0x2c:ptr[0x40]:{0*3/4:nptr[0x40]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0x44:u32[0..3], 0x90c*20/0x14:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0xb7c:u8[0..20], 0xb80:u32[0..3], 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8*3/0xc:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0xba0:u32[0..4], 0xba8:nptr[0x10]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0xc:ptr[16]:com=IDirect3D8, 0x34*256/4:u32{=0,1}, 0x434*256/1:i8[-1..1], 0x534*8/4:u32{=0,1}, 0x559:u8[0..2], 0x55c*4/4:u32[0..4], 0x574*256/1:u8{=0xff,0xff,0,1,2}, 0x674*256/8:u32{=0,1}, 0x678*256/8:u8, 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1}, 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], 0x1f7c*8/4:nptr[16]:com=IDirect3DTexture8, 0x1f9c*8/1:u8[0..3], 0x1fa4:u8[0..1], 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8[0..1], 0x1fb0*4/4:u32{=0,1}, 0x1fc0*4/4:u32{=0,0xffffffff}, 0x1fd0*2/4:u32{=0,1}, 0x24b0:u32{=0,0x1234}, 0x24b4:u32{=0,0x1234}, 0x2ac8:u32{=0,0x00a80100,0x00a80200}}) -> i32; gfields={0x009fb3f8*20/4:nptr[8]:{0:ptr[16]:{4:u32{=0x005cb680}, 8:u32{=0x0046b3c0}}}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
