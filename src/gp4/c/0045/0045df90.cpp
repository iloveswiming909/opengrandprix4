#include <gp4/gp4.h>
#include <gp4/types/RenderTextureManager.h>
#include <gp4/d3d8.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);


// Constructor: allocates the 0xe0-byte block, a table of count_10 32-byte entries and a zeroed byte grid whose size
// is the back buffer size divided by 32 (20 x 15 when GetBackBuffer fails). Returns this.
// FUNCTION: GP4 0x0045df90
RenderTextureManager* __fastcall RenderTextureManager_Constructor(RenderTextureManager* self, void* /*edx*/, uint8_t* owner) {
    GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    self->vtable = reinterpret_cast<const void*>(0x005f05f0);
    (*reinterpret_cast<uint8_t**>(const_cast<void*>(static_cast<const void*>(&self->manager_004)))) = owner;
    self->count_008 = 0;
    self->cap_010 = 1;
    self->records_00c = heapAlloc(getHeap(), 0, 0xe0);
    self->field_01c = 0;
    self->field_040 = -1;
    self->flag_104 = 1;
    self->field_018 = 0;
    self->block_014 = heapAlloc(getHeap(), 0, self->cap_010 << 5);
    self->field_01c = 0;
    IDirect3DSurface8* surface;
    IDirect3DDevice8* device = *reinterpret_cast<IDirect3DDevice8**>((*reinterpret_cast<uint8_t**>(const_cast<void*>(static_cast<const void*>(&self->manager_004)))) + 8);
    if (device->GetBackBuffer(0, 0, &surface) < 0) {
        self->tilesX_108 = 0x14;
        self->tilesY_10c = 0xf;
    } else {
        D3DSURFACE_DESC desc;
        surface->GetDesc(&desc);
        surface->Release();
        self->tilesX_108 = desc.Width >> 5;
        self->tilesY_10c = desc.Height >> 5;
    }
    uint32_t bytes = self->tilesX_108 * self->tilesY_10c;
    uint8_t* cells = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, bytes));
    bytes = self->tilesX_108 * self->tilesY_10c;
    (*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->cells_110)))) = cells;
    for (uint32_t i = 0; i < bytes; i++) {
        cells[i] = 0;
    }
    return self;
}
GP4_IMPL(0x0045df90, RenderTextureManager_Constructor, "thiscall(ptr[0x120]:bytes, ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}) -> u32; comfail=off:IDirect3DSurface8::GetDesc")
