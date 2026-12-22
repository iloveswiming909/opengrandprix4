#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004505f0 {
    uint8_t Unknown00[0x14];
    int32_t Format14;
    uint32_t Width18;
    uint32_t Height1c;
    uint8_t IsCompressed20;
    uint8_t HasAlpha21;
    uint8_t Flag22;
    uint8_t Unknown23[5];
    uint32_t Flags28;
    uint8_t Unknown2c[8];
    int8_t Mode34;
    uint8_t Unknown35[3];
    IDirect3DTexture8* Texture38;
};
#pragma pack(pop)

// Reads the texture's level-0 description into the record, then classifies its format: sets +0x20 for
// the formats that report as one flag and +0x21 for the other (mode at +0x34 can force the choice).
// ecx is a hidden input, left as the original leaves it.
// FUNCTION: GP4 0x004505f0
void __cdecl Texture_ReadLevelDesc(gp4::Regs* r, Unknown_004505f0* self) {
    if (self->Texture38 != nullptr) {
        D3DSURFACE_DESC desc = {};
        self->Texture38->GetLevelDesc(0, &desc);
        self->Format14 = (int32_t)desc.Format;
        self->Width18 = desc.Width;
        self->Height1c = desc.Height;
        r->ecx = desc.Height;
    }
    self->Flag22 = 0;
    self->HasAlpha21 = 0;
    self->IsCompressed20 = 0;
    if (self->Texture38 == nullptr) return;
    if (self->Flags28 & 0x100) return;
    int8_t mode = self->Mode34;
    self->Flag22 = 0;
    self->IsCompressed20 = 0;
    self->HasAlpha21 = 0;
    if (mode != -1) {
        r->ecx = (r->ecx & 0xffffff00u) | 1;
        if (mode == 1) self->HasAlpha21 = 1;
        else if (mode > 1) self->IsCompressed20 = 1;
        return;
    }
    int32_t fmt = self->Format14;
    if (fmt > 0x33) {
        if (fmt > 0x33545844) {
            if (fmt == 0x34545844 || fmt == 0x35545844) self->IsCompressed20 = 1;
        } else if (fmt == 0x33545844 || fmt == 0x34) {
            self->IsCompressed20 = 1;
        } else if (fmt == 0x31545844) {
            self->HasAlpha21 = 1;
        } else if (fmt == 0x32545844) {
            self->IsCompressed20 = 1;
        }
    } else if (fmt == 0x33) {
        self->IsCompressed20 = 1;
    } else {
        switch (fmt) {
        case 0x15: case 0x1a: case 0x1c: case 0x1d: case 0x28:
            self->IsCompressed20 = 1;
            break;
        case 0x19:
            self->HasAlpha21 = 1;
            break;
        default:
            break;
        }
    }
}
GP4_IMPL(0x004505f0, Texture_ReadLevelDesc, "regs(ecx:u32, arg0:ptr[0x40]:{0x28:u32{=0,0x100}, 0x34:u8{=0xff,0xff,1,0,2}, 0x38:nptr[16]:com=IDirect3DTexture8}) -> (ecx); pop=4; globals=layout=d3ddev_00b2e808")
