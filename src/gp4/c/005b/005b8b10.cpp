#include <gp4/gp4.h>

#define DAT_00b2e808 GP4_GLOBAL(void**, 0x00b2e808)

typedef int32_t(__stdcall* CreateTextureFn)(void* dev, uint32_t w, uint32_t h, uint32_t levels, uint32_t usage,
                                            uint32_t format, uint32_t pool, void** out);
typedef uint32_t(__stdcall* ReleaseFn)(void* obj);

#pragma pack(push, 1)
struct Unknown_005b8b10 {
    uint8_t Unknown00[0x864];
    uint8_t TextureOk864;
    uint8_t Unknown865[3];
    uint32_t Format868;
    uint32_t Format86c;
    uint32_t Format870;
    uint32_t Format874;
};
#pragma pack(pop)

// Hand-written routine (ecx = this, ecx also read after the call). Probes whether the D3D device (0x00b2e808)
// can create a 2x2 managed texture of format 0x15 (A8R8G8B8): the probe texture is released again and the
// result stored at +0x864. The four format dwords at +0x868..+0x874 are set to 0x1a,0x1a,0x17,0x17 on success
// and 0x15,0x15,0x15,0x16 otherwise. ecx returns the texture pointer when creation succeeded (the original
// reloads it from the stack slot the call filled), else its input.
// FUNCTION: GP4 0x005b8b10
void __cdecl FUN_005b8b10(gp4::Regs* r) {
    Unknown_005b8b10* self = reinterpret_cast<Unknown_005b8b10*>(r->ecx);
    void** dev = DAT_00b2e808;
    void* texture = reinterpret_cast<void*>(r->ecx);
    const int32_t hr = reinterpret_cast<CreateTextureFn>((*reinterpret_cast<void***>(dev))[0x50 / 4])(dev, 2, 2, 1, 0, 0x15, 1, &texture);
    if (hr != 0) {
        self->TextureOk864 = 1;
    } else {
        self->TextureOk864 = 0;
        reinterpret_cast<ReleaseFn>((*reinterpret_cast<void***>(texture))[2])(texture);
    }
    if (self->TextureOk864 != 0) {
        self->Format868 = 0x1a;
        self->Format86c = 0x1a;
        self->Format870 = 0x17;
        self->Format874 = 0x17;
    } else {
        self->Format868 = 0x15;
        self->Format86c = 0x15;
        self->Format870 = 0x15;
        self->Format874 = 0x16;
    }
    r->ecx = reinterpret_cast<uint32_t>(texture);
}
GP4_IMPL(0x005b8b10, FUN_005b8b10, "regs(ecx:ptr[0x880]:bytes) -> (ecx); globals=layout=d3ddev_00b2e808")
