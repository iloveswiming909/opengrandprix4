#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa138.h>

using gp4::x87::Ext;

// Slot 2 of the 0x005fa138 vtable: per-frame update. Refreshes the sub-objects at +0x154 and +0xf4, and when
// this object is the active one (0x00b47650 equals +0x28) tracks the clock value from 0x005c0260 in the
// member at +0xe0 (+0xe4 last stamp, +0xe8 now, +0xec elapsed, +0xf0 flag) with two thresholds.
// FUNCTION: GP4 0x005bdff0
void __fastcall FUN_005bdff0(Class_005fa138* self)
{
    if (GP4_GLOBAL(uint8_t, 0x00b4764a) == 0) {
        typedef void(__fastcall * Slot25)(Class_005fa138*);
        reinterpret_cast<Slot25>(((uint32_t*)self->vtable)[0x64 / 4])(self);
    }
    if (self->field_154 != 0) {
        gp4::thiscall_<0x005cd4d0, void>(self->field_154);
    }
    gp4::thiscall_<0x005cf360, void>(&self->member_0f4);
    uint32_t active = GP4_GLOBAL(uint32_t, 0x00b47650);
    if (active == 0 || active != (uint32_t)self->field_28) {
        return;
    }
    if (GP4_GLOBAL(uint8_t, 0x009ed5cd) == 0) {
        gp4::thiscall_<0x005cfd90, void>(GP4_FIELD(void*, self, 0x158));
        return;
    }
    void* object = GP4_FIELD(void*, self, 0x150);
    if (object == 0) {
        return;
    }
    gp4::Regs r = {};
    r.ecx = (uint32_t)&self->member_0e0;
    r.st_out = 1;                       // 0x005c0260 returns the time on the x87 stack
    gp4::call_regs(0x005c0260, r);
    Ext now = gp4::x87::out_st(r, 0);
    uint8_t* m = (uint8_t*)&self->member_0e0;
    float* last = (float*)(m + 4);
    *(float*)(m + 8) = gp4::x87::narrow_f32(now);
    uint8_t armed = m[0x10];
    Ext elapsed = now - gp4::x87::ext_f32(*last);
    *(float*)(m + 0xc) = gp4::x87::narrow_f32(elapsed);
    if (armed != 0) {
        uint16_t c = gp4::x87::fcom(elapsed, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa11c)));
        if ((c & 0x4100) != 0) {
            gp4::thiscall_<0x005cd4d0, void>(object);
            return;
        }
        m[0x10] = 0;
        *last = gp4::x87::narrow_f32(now);
        gp4::thiscall_<0x005cd4d0, void>(object);
        return;
    }
    uint16_t c = gp4::x87::fcom(elapsed, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa120)));
    if ((c & 0x4100) == 0) {
        *last = gp4::x87::narrow_f32(now);
        m[0x10] = 1;
    }
}
#define V_ "{0x24*5/0x5e0:u32{=0x005fa138}, 0x15c*5/0x5e0:ptr[0x21490]:{0x21480:f32}, 0x1e0*5/0x5e0:f32}"
GP4_IMPL(0x005bdff0, FUN_005bdff0, "thiscall(ptr[0x5e0]:{0:ptr[0x80]:{0x64:u32{=0x005cb680}}, 0x28:u32{=5}, 0xe4:f32[-10..10], 0xf0:u8{=0,1}, 0xf4:u32{=0}, 0x150:nptr[0x40]:{0x30:u32{=1}}, 0x154:nptr[0x40]:{0x30:u32{=1}}, 0x158:ptr[0x1d90]:" V_ "}) -> void; gfields={0x00b4764a:u8{=0,1}, 0x00b47650:u32{=0,5}, 0x009ed5cd:u8{=0,1}, 0x00b308e0:nptr[0x18]:{0x10:nptr[0xc]:{0:nptr[0xc]:{0:u32{=0},8:u32[0..255]},8:u32[0..255]}}, 0x00b304d4*256/1:u8}")
