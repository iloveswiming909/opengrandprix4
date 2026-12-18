#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Rec40_00b475c8.h>

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)

static uint32_t Bits(const float& f) { return *reinterpret_cast<const uint32_t*>(&f); }

// Pushes a new clip rectangle on the viewport stack at +0x24: the current rectangle (+0x28..+0x3c) is
// saved in a freshly allocated 0x1c-byte node, the requested rectangle (x, y, width, height, and two
// trailing offsets) is clipped against 0 and the saved size, stored back at +0x28..+0x3c and applied
// through 0x005cc9f0 (flag nonzero) or 0x005cc820.
// FUNCTION: GP4 0x005b9ea0
void __fastcall FUN_005b9ea0(Rec40_00b475c8* self, void* /*edx*/, float x, float y, float w, float h, float c, float d, uint8_t flag) {
    using namespace gp4::x87;
    int mem = gp4::cdecl_<0x00446a40, int>(0x1c);
    Rec40_00b475c8_Node* node;
    if (mem == 0) {
        node = nullptr;
    } else {
        node = reinterpret_cast<Rec40_00b475c8_Node*>(gp4::thiscall_<0x005b9dc0, uint32_t>(reinterpret_cast<void*>(mem)));
    }
    node->field_00 = self->field_28;
    node->field_04 = self->field_2c;
    node->field_08 = self->field_30;
    node->field_0c = self->field_34;
    node->field_10 = self->field_38;
    node->field_14 = self->field_3c;
    node->field_18 = self->field_24;
    self->field_24 = node;

    Ext ex = ext_f32(x) + ext_f32(node->field_10);
    x = narrow_f32(ex);
    if (fcom(ex, ext_f32(DAT_005fa0c4)) & 0x0100) {
        c = narrow_f32(ext_f32(x) + ext_f32(c));
        x = 0.0f;
    }
    if (!(fcom(ext_f32(x) + ext_f32(w), ext_f32(node->field_08)) & 0x4100)) {
        w = narrow_f32(ext_f32(node->field_08) - ext_f32(x));
    }
    Ext ey = ext_f32(y) + ext_f32(node->field_14);
    if (fcom(ey, ext_f32(DAT_005fa0c4)) & 0x0100) {
        d = narrow_f32(ey + ext_f32(d));
        ey = ext_f32(DAT_005fa0c4);
    }
    if (!(fcom(ey + ext_f32(h), ext_f32(node->field_0c)) & 0x4100)) {
        h = narrow_f32(ext_f32(node->field_0c) - ey);
    }
    Ext ex2 = ext_f32(x) + ext_f32(self->field_28);
    self->field_30 = w;
    self->field_38 = c;
    self->field_28 = narrow_f32(ex2);
    self->field_34 = h;
    self->field_3c = d;
    self->field_2c = narrow_f32(ey + ext_f32(self->field_2c));
    if (flag == 0) {
        gp4::thiscall_<0x005cc820, int>(self, Bits(self->field_28), Bits(self->field_2c), Bits(w), Bits(h), Bits(c), Bits(d));
    } else {
        gp4::thiscall_<0x005cc9f0, int>(self, Bits(self->field_28), Bits(self->field_2c), Bits(w), Bits(h), Bits(c), Bits(d));
    }
}
GP4_IMPL(0x005b9ea0, FUN_005b9ea0, "thiscall(u32{=0x00b475c8}, f32[-30..120], f32[-30..120], f32[0..900], f32[0..900], f32[-30..120], f32[-30..120], u32{=0,1}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8")
