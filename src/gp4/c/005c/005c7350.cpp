#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa228.h>

// Truncating float-to-int conversion of the CRT (__ftol, 0x005daabc).
static int32_t Ftol(gp4::x87::Ext v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// Vtable slot 18: takes a point, stores it relative to the rectangle's origin (+0xfc, +0x100).
// While dragging (+0x380 and DAT_00b4764c) the edge being dragged is moved through 0x005c5eb0,
// swapping between the low and high edge when the pointer crosses it; otherwise the four hover
// bits at +0x37c are set for the edges within DAT_005fa124 of the point.
// FUNCTION: GP4 0x005c7350
uint8_t __fastcall FUN_005c7350(Class_005fa228* self, void* /*edx*/, float x, float y) {
    using namespace gp4::x87;
    const float lowX = narrow_f32((ext_f32(GP4_FIELD(float, self, 0x2c8)) - ext_f32(GP4_FIELD(float, self, 0x2b0))) *
                              ext_f32(self->field_8c) / ext_f32(GP4_FIELD(float, self, 0x2b4)));
    const float highX = narrow_f32((ext_f32(GP4_FIELD(float, self, 0x2c4)) - ext_f32(GP4_FIELD(float, self, 0x2c8))) *
                                   ext_f32(self->field_8c) / ext_f32(GP4_FIELD(float, self, 0x2b4)) +
                               ext_f32(lowX));
    const float lowY = narrow_f32((ext_f32(GP4_FIELD(float, self, 0x2b8)) - ext_f32(GP4_FIELD(float, self, 0x2cc))) *
                              ext_f32(self->field_90) / ext_f32(GP4_FIELD(float, self, 0x2c0)));
    const float highY = narrow_f32((ext_f32(GP4_FIELD(float, self, 0x2cc)) - ext_f32(GP4_FIELD(float, self, 0x2d0))) *
                                   ext_f32(self->field_90) / ext_f32(GP4_FIELD(float, self, 0x2c0)) +
                               ext_f32(lowY));
    const Ext dx = ext_f32(x) - ext_f32(self->field_84);
    const float dy = narrow_f32(ext_f32(y) - ext_f32(self->field_88));
    GP4_FIELD(float, self, 0xfc) = narrow_f32(dx);
    GP4_FIELD(float, self, 0x100) = dy;

    if (self->field_380 != 0 && GP4_GLOBAL(uint32_t, 0x00b4764c) != 0) {
        if (GP4_FIELD(uint8_t, self, 0x381) != 0) {
            const bool below = (fcom(dx, ext_f32(highX)) & 0x100) != 0;
            const Ext value = ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) * dx;
            if (!below) {
                gp4::thiscall_<0x005c5eb0, void>(self, 0, 1, Ftol(value));
                if (GP4_FIELD(uint8_t, self, 0x381) != 0) {
                    gp4::thiscall_<0x005c5eb0, void>(
                        self, 0, 0, Ftol(ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) * ext_f32(highX)));
                    GP4_FIELD(uint8_t, self, 0x381) = 0;
                }
            } else {
                gp4::thiscall_<0x005c5eb0, void>(self, 0, 0, Ftol(value));
            }
        } else {
            const bool notAbove = (fcom(dx, ext_f32(lowX)) & 0x4100) != 0;
            const Ext value = ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) * dx;
            if (notAbove) {
                gp4::thiscall_<0x005c5eb0, void>(self, 0, 0, Ftol(value));
                if (GP4_FIELD(uint8_t, self, 0x381) == 0) {
                    gp4::thiscall_<0x005c5eb0, void>(
                        self, 0, 1, Ftol(ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) * ext_f32(lowX)));
                    GP4_FIELD(uint8_t, self, 0x381) = 1;
                }
            } else {
                gp4::thiscall_<0x005c5eb0, void>(self, 0, 1, Ftol(value));
            }
        }

        if (GP4_FIELD(uint8_t, self, 0x383) != 0) {
            return 1;
        }
        if (GP4_FIELD(uint8_t, self, 0x382) != 0) {
            const bool below = (fcom(ext_f32(dy), ext_f32(highY)) & 0x100) != 0;
            const Ext value = (ext_f32(self->field_90) - ext_f32(dy)) * ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc));
            if (below) {
                gp4::thiscall_<0x005c5eb0, void>(self, 1, 0, Ftol(value));
                return 1;
            }
            gp4::thiscall_<0x005c5eb0, void>(self, 1, 1, Ftol(value));
            if (GP4_FIELD(uint8_t, self, 0x382) != 0) {
                gp4::thiscall_<0x005c5eb0, void>(
                    self, 1, 0,
                    Ftol((ext_f32(self->field_90) - ext_f32(highY)) * ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc))));
                GP4_FIELD(uint8_t, self, 0x382) = 0;
            }
            return 1;
        }
        const bool notAbove = (fcom(ext_f32(dy), ext_f32(lowY)) & 0x4100) != 0;
        const Ext value = (ext_f32(self->field_90) - ext_f32(dy)) * ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc));
        if (!notAbove) {
            gp4::thiscall_<0x005c5eb0, void>(self, 1, 1, Ftol(value));
            return 1;
        }
        gp4::thiscall_<0x005c5eb0, void>(self, 1, 0, Ftol(value));
        if (GP4_FIELD(uint8_t, self, 0x382) == 0) {
            gp4::thiscall_<0x005c5eb0, void>(
                self, 1, 1,
                Ftol((ext_f32(self->field_90) - ext_f32(lowY)) * ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc))));
            GP4_FIELD(uint8_t, self, 0x382) = 1;
        }
        return 1;
    }

    uint32_t& hover = GP4_FIELD(uint32_t, self, 0x37c);
#define MARGIN ext_f32(GP4_GLOBAL(float, 0x005fa124))
    if ((fcom(dx, ext_f32(lowX) - MARGIN) & 0x4100) == 0 && (fcom(dx, ext_f32(lowX) + MARGIN) & 0x100) != 0) {
        hover = hover | 1;
    } else if (hover & 1) {
        hover = hover ^ 1;
    }
    if ((fcom(dx, ext_f32(highX) - MARGIN) & 0x4100) == 0 && (fcom(dx, ext_f32(highX) + MARGIN) & 0x100) != 0) {
        hover = hover | 2;
    } else if (hover & 2) {
        hover = hover ^ 2;
    }
    if ((fcom(ext_f32(highY) - MARGIN, ext_f32(dy)) & 0x100) != 0 &&
        (fcom(ext_f32(highY) + MARGIN, ext_f32(dy)) & 0x4100) == 0) {
        hover = hover | 8;
    } else if (hover & 8) {
        hover = hover ^ 8;
    }
    if ((fcom(ext_f32(lowY) - MARGIN, ext_f32(dy)) & 0x100) != 0 &&
        (fcom(ext_f32(lowY) + MARGIN, ext_f32(dy)) & 0x4100) == 0) {
        hover = hover | 4;
    } else if (hover & 4) {
        hover = hover ^ 4;
    }
    return 1;
}
GP4_IMPL(0x005c7350, FUN_005c7350, "thiscall(ptr[0x400]:{*bytes, 0x84:f32{=0.0,1.0,10.0}, 0x88:f32{=0.0,1.0,10.0}, 0x8c:f32{=1.0,10.0,100.0}, 0x90:f32{=1.0,10.0,100.0}, 0x2b0:f32{=0.0,1.0}, 0x2b4:f32{=1.0,2.0,3.0}, 0x2b8:f32{=10.0,20.0}, 0x2bc:f32{=0.0,1.0}, 0x2c0:f32{=1.0,2.0,3.0}, 0x2c4:f32{=2.0,3.0}, 0x2c8:f32{=0.5,1.5}, 0x2cc:f32{=2.0,5.0}, 0x2d0:f32{=0.0,1.0}, 0x380:u8{=0,1}, 0x381:u8{=0,1}, 0x382:u8{=0,1}, 0x383:u8{=0,1}, 0x168:ptr[16]:com=IDirect3DVertexBuffer8, 0x178:i32{=0,1,2}, 0x17c:i32{=0}, 0x184:ptr[0x10]:f32, 0x190:i32{=0,64},0x1a8:i32{=0,1}, 0x1bc:f32[-100..100], 0x1c0:f32[-100..100], 0x1c8:ptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:i32{=0,1}, 0x1e8:f32[-100..100], 0x1ec:f32[-100..100], 0x1f4:ptr[16]:com=IDirect3DVertexBuffer8, 0x200:i32{=0,1}, 0x214:f32[-100..100], 0x218:f32[-100..100], 0x220:ptr[16]:com=IDirect3DVertexBuffer8, 0x22c:i32{=0,1}, 0x240:f32[-100..100], 0x244:f32[-100..100], 0x24c:ptr[16]:com=IDirect3DVertexBuffer8, 0x3ac:u32{=0}, 0x3b0:u32{=0}, 0x3c4:u32{=0}}, f32{=-10.0,0.0,0.5,1.0,2.0,5.0,10.0,11.0,20.0,50.0,100.0,110.0}, f32{=-10.0,0.0,0.5,1.0,2.0,5.0,10.0,11.0,20.0,50.0,100.0,110.0}) -> u8; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes},0x00b4764c:u32{=0,1}, 0x009ed5b8:i32[1..2000], 0x009ed5bc:i32[1..2000]}")
