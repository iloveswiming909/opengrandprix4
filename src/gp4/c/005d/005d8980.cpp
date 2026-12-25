#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Child_005d8980 {
    uint8_t Unknown00[0x14];
    uint32_t current;       // 0x14
    uint32_t Unknown18;
    uint32_t previous;      // 0x1c
};
struct Self_005d8980 {
    void** vtbl;            // 0x00
    uint8_t Unknown04[0xf4];
    uint8_t flagF8;         // 0xf8
    uint8_t Unknownf9[0x1f];
    uint8_t flag118;        // 0x118
    uint8_t Unknown119[3];
    Child_005d8980* child;  // 0x11c
    uint8_t Unknown120[0x10];
    uint8_t flag130;        // 0x130
    uint8_t flag131;        // 0x131
};
#pragma pack(pop)

typedef uint32_t(__fastcall* Step_005d8980)(Self_005d8980*, void*, int, int);

static void finish_005d8980(gp4::Regs* out, Self_005d8980* self, uint32_t eax) {
    gp4::Regs r = {};
    r.eax = eax;
    r.ecx = reinterpret_cast<uint32_t>(self);
    gp4::call_regs(0x005d8cd0, r);
    out->eax = r.eax & 0xffffff00u;
    out->ecx = r.ecx;
}

// Input handler: forwards the key to the child widget while it is open, otherwise steps the
// value (virtual slot +0x58) for keys 1..4 and redraws.
// FUNCTION: GP4 0x005d8980
void __cdecl FUN_005d8980(gp4::Regs* out, int key) {
    Self_005d8980* self = reinterpret_cast<Self_005d8980*>(out->ecx);
    uint32_t eax = out->eax;
    out->ecx = reinterpret_cast<uint32_t>(self->child);
    if (self->child) {
        if (!self->flagF8 && !self->flag131) {
            uint32_t result = gp4::thiscall_<0x005c1360, uint32_t>(self->child, key);
            gp4::Regs r = {};
            r.eax = result;
            r.ecx = reinterpret_cast<uint32_t>(self->child);
            gp4::call_regs(0x005c22a0, r);
            if (static_cast<uint8_t>(result)) {
                self->flag130 = 0;
                out->eax = (r.eax & 0xffffff00u) | static_cast<uint8_t>(result);
                out->ecx = r.ecx;
                return;
            }
            Child_005d8980* child = self->child;
            uint32_t previous = child->previous;
            child->current = previous;
            out->eax = r.eax & 0xffffff00u;
            out->ecx = previous;
            return;
        }
        eax = key;
        if (self->flag118) {
            if (key == 3) {
                eax = reinterpret_cast<Step_005d8980>(self->vtbl[0x58 / 4])(self, 0, -1, 1);
            } else if (key == 4) {
                eax = reinterpret_cast<Step_005d8980>(self->vtbl[0x58 / 4])(self, 0, 1, 1);
            }
        } else {
            if (key == 1) {
                eax = reinterpret_cast<Step_005d8980>(self->vtbl[0x58 / 4])(self, 0, key, 0);
            } else if (key == 2) {
                eax = reinterpret_cast<Step_005d8980>(self->vtbl[0x58 / 4])(self, 0, -1, 0);
            }
        }
        finish_005d8980(out, self, eax);
    }
}
GP4_IMPL(0x005d8980, FUN_005d8980, "regs(eax:u32, ecx:ptr[0x140]:{0:ptr[0x60]:{0x58:u32{=0x005a82a0}}, 0xe0:nptr[0x200]:{0x168:i32[0..3], 0x170:i32{=0,1}, 0x198:i32{=0,1}, 0x19c:i32{=0,1}}, 0xe4:nptr[0x200]:{0x168:i32[0..3], 0x170:i32{=0,1}, 0x198:i32{=0,1}, 0x19c:i32{=0,1}}, 0xf8:u8{=0,1}, 0x118:u8{=0,1}, 0x11c:ptr[0x60]:{0x10:u32{=0,1}, 0x14:nptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32[0..3], 0x18:u32[0..3], 0x1c:u32[0..3], 0x20:u32[0..3], 0x24:u32[0..3], 0x28:u32[0..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d0:u8{=0,1}, 0x5d1:u8{=0,1}, 0x5d4:u32{=0,1}}, 0x18:nptr[0x600]:{0:u32{=0x005fa138}, 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0xd8:u32{=0,1}, 0x5d4:u32{=0,1}}, 0x1c:nptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32[0..3], 0x18:u32[0..3], 0x1c:u32[0..3], 0x20:u32[0..3], 0x24:u32[0..3], 0x28:u32[0..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0x88:f32{=-50.0,-1.0,0.0,5.0,40.0}, 0x90:f32{=0.0,10.0,60.0,200.0}, 0xd8:u32{=0,1}, 0x5d0:u8{=0,1}, 0x5d1:u8{=0,1}, 0x5d4:u32{=0,1}}, 0x44:u32{=1,2}}, 0x131:u8{=0,1}}, arg0:i32{=1,2,3,4,0,5}) -> (eax, ecx); pop=4; gfields={0x00b3d52c:ptr[0x400]:{0x90:f32{=0.0,50.0,100.0}, 0x110:i32{=0,1065353216}, 0x114:f32{=-20.0,0.0,1.0,30.0}}, 0x00b3d530:ptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32{=0,2,3}, 0x18:u32{=0,2,3}, 0x1c:u32{=0,2,3}, 0x20:u32{=0,2,3}, 0x24:u32{=0,2,3}, 0x28:u32[1..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x110:i32{=0,1065353216}, 0x5d4:u32{=0,1}}, 0x00b3d534:ptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32{=0,3}, 0x18:u32{=0,3}, 0x1c:u32{=0,3}, 0x20:u32{=0,3}, 0x24:u32{=0,3}, 0x28:u32[1..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d4:u32{=0,1}}, 0x00b3d538:ptr[0x600]:{0:u32{=0x005fa138}, 0x28:u32[1..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d4:u32{=0,1}}, 0x009ed5b4:u32{=0,1,3}, 0x00b4763c:u32{=0,0,1}, 0x00b47648:u8{=0,1}, 0x00b47644:ptr[0x26a8]:{0x26a0:ptr[0x10]:bytes}}")
