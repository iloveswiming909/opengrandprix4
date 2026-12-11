#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Unknown_0045df90 {
    const void* vtable;     // 0x005f05f0
    uint8_t* owner;         // +8 holds the Direct3D device
    uint32_t field_08;
    void* block_0c;
    uint32_t count_10;
    void* block_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint8_t pad_20[0x20];
    int32_t field_40;
    uint8_t pad_44[0xc0];
    uint8_t flag_104;
    uint8_t pad_105[3];
    uint32_t width_108;
    uint32_t height_10c;
    void* cells_110;
};
#pragma pack(pop)

// Constructor: allocates the 0xe0-byte block, a table of count_10 32-byte entries and a zeroed byte grid whose size
// is the back buffer size divided by 32 (20 x 15 when GetBackBuffer fails). Returns this.
// FUNCTION: GP4 0x0045df90
Unknown_0045df90* __fastcall FUN_0045df90(Unknown_0045df90* self, void* /*edx*/, uint8_t* owner) {
    GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    self->vtable = reinterpret_cast<const void*>(0x005f05f0);
    self->owner = owner;
    self->field_08 = 0;
    self->count_10 = 1;
    self->block_0c = heapAlloc(getHeap(), 0, 0xe0);
    self->field_1c = 0;
    self->field_40 = -1;
    self->flag_104 = 1;
    self->field_18 = 0;
    self->block_14 = heapAlloc(getHeap(), 0, self->count_10 << 5);
    self->field_1c = 0;
    IDirect3DSurface8* surface;
    IDirect3DDevice8* device = *reinterpret_cast<IDirect3DDevice8**>(self->owner + 8);
    if (device->GetBackBuffer(0, 0, &surface) < 0) {
        self->width_108 = 0x14;
        self->height_10c = 0xf;
    } else {
        D3DSURFACE_DESC desc;
        surface->GetDesc(&desc);
        surface->Release();
        self->width_108 = desc.Width >> 5;
        self->height_10c = desc.Height >> 5;
    }
    uint32_t bytes = self->width_108 * self->height_10c;
    uint8_t* cells = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, bytes));
    bytes = self->width_108 * self->height_10c;
    self->cells_110 = cells;
    for (uint32_t i = 0; i < bytes; i++) {
        cells[i] = 0;
    }
    return self;
}
GP4_IMPL(0x0045df90, FUN_0045df90, "thiscall(ptr[0x120]:bytes, ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}) -> u32; comfail=off:IDirect3DSurface8::GetDesc")
