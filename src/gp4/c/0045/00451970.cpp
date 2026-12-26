#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00451970_Slot {
    uint8_t Unknown00[4];
    void* HeapPtr04;
    uint8_t Unknown08[4];
    int32_t Size0c;
    uint8_t Unknown10[4];
    int32_t Field14;
    int32_t Field18;
    int32_t Field1c;
    uint8_t Unknown20[8];
    uint32_t Flags28;
    int32_t Field2c;
    int32_t Field30;
    uint8_t Unknown34[4];
    IDirect3DBaseTexture8* Texture38;
    uint8_t Unknown3c[0x10];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Unknown_00451970 {
    uint8_t Unknown00[0x24];
    Unknown_00451970_Slot* Entries24;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int32_t(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// If the slot's size changed, frees its heap block, rebuilds the texture and copies the old
// texture's surfaces into the new one (per face for cube textures, per mip level otherwise).
// The spec pins the deferred rebuild callee's plain path (slot fields +0x18/+0x1c zero, flags
// without the render-to-target bits) and disables COM failures: the original dereferences a
// null surface pointer when the first GetSurfaceLevel/GetCubeMapSurface call fails.
// FUNCTION: GP4 0x00451970
void __cdecl ResizeAndRebuildTextureSlot(gp4::Regs* r, int32_t index, int32_t param3) {
    Unknown_00451970* self = (Unknown_00451970*)(uintptr_t)r->ecx;
    if (index == -1) {
        return;
    }
    Unknown_00451970_Slot* entry = self->Entries24 + index;
    if (param3 == entry->Field14) {
        r->eax = (uint32_t)(uintptr_t)entry;
        return;
    }
    IDirect3DBaseTexture8* oldTex = entry->Texture38;
    if (oldTex == nullptr) {
        r->eax = (uint32_t)(uintptr_t)entry;
        return;
    }
    if (entry->HeapPtr04 != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, entry->HeapPtr04);
    }
    entry->HeapPtr04 = nullptr;
    entry->Field2c = entry->Field18;
    entry->Field30 = entry->Field1c;
    entry->Texture38 = nullptr;
    entry->Size0c = param3;
    gp4::thiscall_<0x0044f5f0, void>(self, index);
    IDirect3DBaseTexture8* newTex = entry->Texture38;
    bool isCube = (entry->Flags28 & 0x100) != 0;
    uint32_t faces = isCube ? 6u : 1u;
    uint32_t levelCount = isCube
        ? ((IDirect3DCubeTexture8*)newTex)->GetLevelCount()
        : ((IDirect3DTexture8*)newTex)->GetLevelCount();
    IDirect3DSurface8* newSurf = nullptr;
    IDirect3DSurface8* oldSurf = nullptr;
    int32_t lastHr = 0;
    int32_t face = (int32_t)faces;
    uint32_t remaining = faces;
    do {
        face--;
        for (uint32_t level = 0; level < levelCount; level++) {
            bool cubeNow = (entry->Flags28 & 0x100) != 0;
            int32_t hr1;
            if (cubeNow) {
                hr1 = ((IDirect3DCubeTexture8*)entry->Texture38)->GetCubeMapSurface((uint32_t)face, level, &newSurf);
            } else {
                hr1 = ((IDirect3DTexture8*)entry->Texture38)->GetSurfaceLevel(level, &newSurf);
            }
            if (hr1 >= 0) {
                int32_t hr2;
                if (cubeNow) {
                    hr2 = ((IDirect3DCubeTexture8*)oldTex)->GetCubeMapSurface((uint32_t)face, level, &oldSurf);
                } else {
                    hr2 = ((IDirect3DTexture8*)oldTex)->GetSurfaceLevel(level, &oldSurf);
                }
                lastHr = hr2;
                if (hr2 >= 0) {
                    gp4::stdcall_<0x0055fc94, int32_t>(newSurf, 0, 0, oldSurf, 0, 0, 1, 0);
                }
                newSurf->Release();
            }
            if (lastHr >= 0) {
                oldSurf->Release();
            }
        }
    } while (--remaining != 0);
    r->eax = oldTex->Release();
}
GP4_IMPL(0x00451970, ResizeAndRebuildTextureSlot, "regs(ecx:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0x20:u8{=0,1}, 0x24:ptr[0x100]:{0*2/0x4c:u32{=0,1}, 4*2/0x4c:nptr[0x10]:bytes, 8*2/0x4c:u8{=1}, 0xc*2/0x4c:i32{=16,32}, 0x10*2/0x4c:i32{=16}, 0x14*2/0x4c:i32{=16,32}, 0x18*2/0x4c:i32{=16}, 0x1c*2/0x4c:i32{=16}, 0x24*2/0x4c:i32{=0}, 0x28*2/0x4c:u32{=0,0x100}, 0x2c*2/0x4c:i32{=0}, 0x30*2/0x4c:i32{=0}, 0x34*2/0x4c:u8{=0xff,1,0}, 0x28:u32{=0}, 0x74:u32{=0x100}, 0x38:nptr[16]:com=IDirect3DTexture8, 0x84:nptr[16]:com=IDirect3DCubeTexture8}, 0x8f8:u32{=0,1}}, eax:u32, arg0:i32{=0xffffffff,0,1}, arg1:i32{=16,32}) -> (eax); pop=8; comfail=off; maxinsn=64000000")
