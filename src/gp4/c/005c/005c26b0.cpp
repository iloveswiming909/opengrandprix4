#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c26b0 {
    uint8_t Unknown00[0x40];
    float F40;
    float F44;
    uint8_t Unknown48[4];
    float F4c;
    float F50;
};
#pragma pack(pop)

#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)
#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)
#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_005fa1d0 GP4_GLOBAL(double, 0x005fa1d0)
#define DAT_005fa1d8 GP4_GLOBAL(double, 0x005fa1d8)
#define DAT_005fa1e0 GP4_GLOBAL(double, 0x005fa1e0)
#define DAT_005fa1e8 GP4_GLOBAL(double, 0x005fa1e8)

static int32_t Bits(const float* p) { return *reinterpret_cast<const int32_t*>(p); }

// FUNCTION: GP4 0x005c26b0
uint32_t __fastcall Gadget_TrackPointerDelta(Unknown_005c26b0* self, void* /*edx*/, int x, int y) {
    using namespace gp4::x87;
    uint8_t changed = 0;
    uint32_t r;
    self->F4c = narrow_f32(ext_i32(x) / ext_i32(DAT_009ed5b8));
    Ext ny = ext_i32(y) / ext_i32(DAT_009ed5bc);
    self->F50 = narrow_f32(ny);
    Ext dxe = ext_f32(self->F40) - ext_f32(self->F4c);
    float dx = narrow_f32(dxe);
    bool out = false;
    if (!(fcom(dxe,ext(DAT_005fa1e8)) & 0x4100)) out = true;
    else {
        Ext dy = ext_f32(self->F44) - ny;
        if (!(fcom(dy, ext(DAT_005fa1e0)) & 0x4100)) out = true;
        else if (fcom(ext_f32(dx), ext(DAT_005fa1d8)) & 0x100) out = true;
        else if (fcom(dy, ext(DAT_005fa1d0)) & 0x100) out = true;
    }
    if (out) {
        changed = 1;
        self->F40 = self->F4c;
        self->F44 = self->F50;
    }
    if (fcom(ext_f32(self->F4c), ext_f32(DAT_005fa0c4)) & 0x100) self->F4c = 0;
    else if (!(fcom(ext_f32(self->F4c), ext_f32(DAT_005fa0d0)) & 0x4100)) self->F4c = 1.0f;
    if (fcom(ext_f32(self->F50), ext_f32(DAT_005fa0c4)) & 0x100) {
        self->F50 = 0;
        r = gp4::thiscall_<0x005cd400, uint32_t>(self, Bits(&self->F4c), 0);
    } else {
        if (!(fcom(ext_f32(self->F50), ext_f32(DAT_005fa0d0)) & 0x4100)) self->F50 = 1.0f;
        r = gp4::thiscall_<0x005cd400, uint32_t>(self, Bits(&self->F4c), Bits(&self->F50));
    }
    return (r & ~0xffu) | changed;
}
GP4_IMPL(0x005c26b0, Gadget_TrackPointerDelta, "thiscall(ptr[0x100]:bytes, i32, i32) -> i32")
