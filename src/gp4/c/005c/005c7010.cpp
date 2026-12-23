#include <gp4/gp4.h>
#include <gp4/x87.h>

// Returns the scroll ratio of a gadget on x87 ST0 (0x005d4fa0).
static gp4::x87::Ext GadgetRatio(int32_t id) {
    gp4::Regs c{};
    c.ecx = GP4_ARRAY(uint32_t, 0x00b3d52c)[id];
    c.st_out = 1;
    gp4::call_regs(0x005d4fa0, c);
    return gp4::x87::out_st(c, 0);
}

// Updates the two scroll ranges of a scrolling view from its scroll bar gadgets (+0x3ac, +0x3b0)
// and from the two buttons (+0x3b4, +0x3b8) while held, then reports to the gadget at +0x3c8.
// FUNCTION: GP4 0x005c7010
int __fastcall FUN_005c7010(void* self) {
    using namespace gp4::x87;
    bool moved = false;
    if (GP4_FIELD(int32_t, self, 0x3ac) != 0) {
        const Ext ratio = GadgetRatio(GP4_FIELD(int32_t, self, 0x3ac));
        if ((fcom(ratio, ext_f32(GP4_FIELD(float, self, 0x2b0))) & 0x4000) == 0) {
            const float span = narrow_f32(ext_f32(GP4_FIELD(float, self, 0x2ac)) - ext_f32(GP4_FIELD(float, self, 0x2b0)));
            const Ext value = GadgetRatio(GP4_FIELD(int32_t, self, 0x3ac));
            GP4_FIELD(float, self, 0x2b0) = narrow_f32(value);
            GP4_FIELD(float, self, 0x2ac) = narrow_f32(value + ext_f32(span));
            gp4::thiscall_<0x005c6460, int>(self);
        }
    }
    if (GP4_FIELD(int32_t, self, 0x3b0) != 0) {
        const Ext first = ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) - GadgetRatio(GP4_FIELD(int32_t, self, 0x3b0));
        if ((fcom(first, ext_f32(GP4_FIELD(float, self, 0x2b8))) & 0x4000) == 0) {
            const float span = narrow_f32(ext_f32(GP4_FIELD(float, self, 0x2b8)) - ext_f32(GP4_FIELD(float, self, 0x2bc)));
            const Ext ratio = GadgetRatio(GP4_FIELD(int32_t, self, 0x3b0));
            const Ext value = ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) - ratio;
            GP4_FIELD(float, self, 0x2b8) = narrow_f32(value);
            GP4_FIELD(float, self, 0x2bc) = narrow_f32(value - ext_f32(span));
            gp4::thiscall_<0x005c6460, int>(self);
        }
    }
    const int32_t up = GP4_FIELD(int32_t, self, 0x3b4);
    if (up != 0) {
        uint8_t* button = reinterpret_cast<uint8_t*>(GP4_ARRAY(uint32_t, 0x00b3d52c)[up]);
        if (button != nullptr && GP4_ARRAY(uint8_t, 0x00b304d4)[GP4_FIELD(int32_t, button, 0x1f50)] != 0) {
            Ext target;
            if ((fcom(ext_f32(GP4_FIELD(float, button, 0x1f3c)), ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4000) != 0) {
                target = ext_f32(GP4_GLOBAL(float, 0x005fa0d0));
            } else {
                target = ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) /
                         (ext_f32(GP4_FIELD(float, button, 0x1f3c)) * ext_f32(GP4_GLOBAL(float, 0x005fa2f0)) +
                          ext_f32(GP4_GLOBAL(float, 0x005fa0d0)));
            }
            const Ext step = (ext_f32(GP4_FIELD(float, self, 0x2b4)) - target) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
            const Ext high = ext_f32(GP4_FIELD(float, self, 0x2ac)) - step;
            GP4_FIELD(float, self, 0x2ac) = narrow_f32(high);
            if ((fcom(high, ext_f32(GP4_GLOBAL(float, 0x005fa0d0))) & 0x4100) == 0) {
                GP4_FIELD(uint32_t, self, 0x2ac) = 0x3f800000;
            }
            const Ext low = step + ext_f32(GP4_FIELD(float, self, 0x2b0));
            GP4_FIELD(float, self, 0x2b0) = narrow_f32(low);
            if ((fcom(low, ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x100) != 0) {
                GP4_FIELD(uint32_t, self, 0x2b0) = 0;
            }
            GP4_FIELD(float, self, 0x2b4) =
                narrow_f32(ext_f32(GP4_FIELD(float, self, 0x2ac)) - ext_f32(GP4_FIELD(float, self, 0x2b0)));
            if ((fcom(ext_f32(GP4_FIELD(float, self, 0x2c8)), ext_f32(GP4_FIELD(float, self, 0x2b0))) & 0x100) != 0) {
                GP4_FIELD(uint32_t, self, 0x2c8) = GP4_FIELD(uint32_t, self, 0x2b0);
            }
            if ((fcom(ext_f32(GP4_FIELD(float, self, 0x2c4)), ext_f32(GP4_FIELD(float, self, 0x2ac))) & 0x4100) == 0) {
                GP4_FIELD(uint32_t, self, 0x2c4) = GP4_FIELD(uint32_t, self, 0x2ac);
            }
            moved = true;
        }
    }
    const int32_t down = GP4_FIELD(int32_t, self, 0x3b8);
    if (down != 0) {
        uint8_t* button = reinterpret_cast<uint8_t*>(GP4_ARRAY(uint32_t, 0x00b3d52c)[down]);
        if (button != nullptr && GP4_ARRAY(uint8_t, 0x00b304d4)[GP4_FIELD(int32_t, button, 0x1f50)] != 0) {
            Ext target;
            if ((fcom(ext_f32(GP4_FIELD(float, button, 0x1f3c)), ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4000) != 0) {
                target = ext_f32(GP4_GLOBAL(float, 0x005fa0d0));
            } else {
                target = ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) /
                         (ext_f32(GP4_FIELD(float, button, 0x1f3c)) * ext_f32(GP4_GLOBAL(float, 0x005fa2f0)) +
                          ext_f32(GP4_GLOBAL(float, 0x005fa2ec))) *
                         ext_f32(GP4_GLOBAL(float, 0x005fa2ec));
            }
            const Ext step = (ext_f32(GP4_FIELD(float, self, 0x2c0)) - target) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
            const Ext high = ext_f32(GP4_FIELD(float, self, 0x2b8)) - step;
            GP4_FIELD(float, self, 0x2b8) = narrow_f32(high);
            if ((fcom(high, ext_f32(GP4_GLOBAL(float, 0x005fa0d0))) & 0x4100) == 0) {
                GP4_FIELD(uint32_t, self, 0x2b8) = 0x3f800000;
            }
            const Ext low = step + ext_f32(GP4_FIELD(float, self, 0x2bc));
            GP4_FIELD(float, self, 0x2bc) = narrow_f32(low);
            if ((fcom(low, ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x100) != 0) {
                GP4_FIELD(uint32_t, self, 0x2bc) = 0;
            }
            GP4_FIELD(float, self, 0x2c0) =
                narrow_f32(ext_f32(GP4_FIELD(float, self, 0x2b8)) - ext_f32(GP4_FIELD(float, self, 0x2bc)));
            if ((fcom(ext_f32(GP4_FIELD(float, self, 0x2d0)), ext_f32(GP4_FIELD(float, self, 0x2bc))) & 0x100) != 0) {
                GP4_FIELD(uint32_t, self, 0x2d0) = GP4_FIELD(uint32_t, self, 0x2bc);
            }
            if ((fcom(ext_f32(GP4_FIELD(float, self, 0x2cc)), ext_f32(GP4_FIELD(float, self, 0x2b8))) & 0x4100) == 0) {
                GP4_FIELD(uint32_t, self, 0x2cc) = GP4_FIELD(uint32_t, self, 0x2b8);
            }
            moved = true;
        }
    }
    uint8_t* owner = reinterpret_cast<uint8_t*>(GP4_ARRAY(uint32_t, 0x00b3d52c)[GP4_FIELD(int32_t, self, 0x3c8)]);
    if (owner != nullptr) {
        const int32_t slot = GP4_FIELD(int32_t, owner, 0x738);
        if (GP4_ARRAY(uint8_t, 0x00b304d4)[slot] != 0) {
            void* target = reinterpret_cast<void*>(
                gp4::thiscall_<0x005bcd00, int>(reinterpret_cast<void*>(GP4_GLOBAL(uint32_t, 0x00b471c4)), slot));
            typedef void(__fastcall * Slot)(void*, void*, const void*);
            (*reinterpret_cast<Slot**>(target))[0x3c / 4](target, nullptr, static_cast<uint8_t*>(self) + 0x383);
        }
    }
    if (moved) {
        gp4::thiscall_<0x005c64a0, int>(self);
        gp4::thiscall_<0x005c6f50, int>(self);
    }
    return gp4::thiscall_<0x005cebf0, int>(self);
}
GP4_IMPL(0x005c7010, FUN_005c7010,
         "thiscall(ptr[0x400]:{0x4c:u32{=0}, 0x8c:f32{=1.0,100.0,640.0}, 0x90:f32{=1.0,100.0,480.0}, 0x9c:u32{=0}, 0x104:u32{=0}, 0x2ac:f32{=0.0,0.25,0.5,1.0,1.5}, 0x2b0:f32{=0.0,0.25,0.5,1.0}, 0x2b4:f32{=0.25,0.5,1.0,2.0}, 0x2b8:f32{=0.0,0.25,0.5,1.0,1.5}, 0x2bc:f32{=0.0,0.25,0.5,1.0}, 0x2c0:f32{=0.25,0.5,1.0,2.0}, 0x2c4:f32{=0.0,0.5,1.0}, 0x2c8:f32{=0.0,0.5,1.0}, 0x2cc:f32{=0.0,0.5,1.0}, 0x2d0:f32{=0.0,0.5,1.0}, 0x28c:u32{=0}, 0x290:u32{=0}, 0x1c8:ptr[0x40]:com=IDirect3DVertexBuffer8, 0x1f4:ptr[0x40]:com=IDirect3DVertexBuffer8, 0x220:ptr[0x40]:com=IDirect3DVertexBuffer8, 0x24c:ptr[0x40]:com=IDirect3DVertexBuffer8, 0x383:u8[1..127],0x388:u32{=0}, 0x38c:u32{=0}, 0x3bc:u32{=0}, 0x3c0:u32{=0}, 0x3cc:u8{=1},0x3ac:u32{=0,1,2}, 0x3b0:u32{=0,1,2}, 0x3b4:u32{=0,1,2,3}, 0x3b8:u32{=0,1,2,3}, 0x3c8:u32{=0,1,2}}) -> i32; comfail=off; globals=layout=d3ddev_00b2e808; gfields={0x00b2e7c0:ptr[0x220]:{0x210:ptr[0x400]},0x00b3d52c:u32{=0}, 0x00b3d530*2/4:ptr[0x2000]:{0:u32{=0x005fa138}, 0x8c:f32{=1.0,100.0,640.0}, 0x90:f32{=1.0,100.0,480.0}, 0x170:u32{=0,1,2}, 0x174:f32{=0.0,0.5,100.0,200.0}, 0x1a8:f32{=0.0,4.0}, 0x1ac:f32{=0.0,4.0}, 0x738:u32{=1,2,3}, 0x1f3c:f32{=0.0,1.0,0.5,3.0}, 0x1f50:u32[0..3]}, 0x00b3d538:nptr[0x2000]:{0x738:u32{=1,2,3}, 0x1f3c:f32{=0.0,1.0,3.0}, 0x1f50:u32[0..3]}, 0x00b304d4:u8{=0,1}, 0x00b304d5:u8{=1}, 0x00b304d6:u8{=0,1}, 0x00b304d7:u8{=0,1}, 0x00b471c4:ptr[0x40]:{0x14*3/4:ptr[0x40]:{0:ptr[0x100]:{0x3c:u32{=0x005a82b0}}}}}")
