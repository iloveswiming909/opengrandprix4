#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Obj_005c87a0 {
    uint8_t Unknown00[0x24];
    uint16_t Key24;
    uint8_t Flag26;
    uint8_t Unknown27[0x19];
    uint32_t* Record40;
    uint8_t Unknown44[0x58];
    float Timer9c;
    float StampA0;
};
#pragma pack(pop)

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)

// Under a scoped lock (0x0050a0a0/0x005ae990): ages the +0x9c timer by the elapsed
// 0x005c0260 time, then dispatches the queued key record at +0x40 (kind +4:
// 0x100/0x101/0x102, key +8) to the handler at this+8 and frees the record.
// FUNCTION: GP4 0x005c87a0
int __fastcall Input_NotifyKeyRecord(Obj_005c87a0* self, void* /*edx*/) {
    uint32_t guard[8];
    gp4::thiscall_<0x0050a0a0, uint32_t>(guard);

    gp4::x87::Ext now = gp4::x87::ext(gp4::cdecl_<0x005c0260, double>());
    gp4::x87::Ext aged = gp4::x87::ext_f32(self->Timer9c) - (now - gp4::x87::ext_f32(self->StampA0));
    self->Timer9c = gp4::x87::narrow_f32(aged);
    self->StampA0 = gp4::x87::narrow_f32(now);

    uint32_t* rec = self->Record40;
    if (rec) {
        int code = 0;
        uint32_t wbuf = 0;
        uint32_t kind = rec[1];
        if (kind == 0x101) {
            self->Flag26 = 0;
            switch (rec[2]) {
            case 0x09: code = 5; break;
            case 0x0d: code = 7; break;
            case 0x1b: code = 0x11; break;
            case 0x20:
                code = 7;
                self->Key24 = 0x20;
                *reinterpret_cast<uint16_t*>(&wbuf) = 0x20;
                break;
            case 0xbe:
                code = 9;
                *reinterpret_cast<uint16_t*>(&wbuf) = 0x2e;
                gp4::cdecl_<0x005ec522, int>((int)(uintptr_t)&wbuf);
                break;
            default: break;
            }
        } else if (kind == 0x100) {
            switch (rec[2]) {
            case 0x0d:
            case 0x20:
                if (self->Flag26 == 0) {
                    self->Flag26 = 1;
                    code = 8;
                }
                break;
            case 0x25:
                if (gp4::x87::fcom(gp4::x87::ext_f32(self->Timer9c), gp4::x87::ext_f32(DAT_005fa0c4)) & 0x4100) {
                    code = 3;
                    self->Timer9c = 0.2f;
                }
                break;
            case 0x26:
                if (gp4::x87::fcom(gp4::x87::ext_f32(self->Timer9c), gp4::x87::ext_f32(DAT_005fa0c4)) & 0x4100) {
                    code = 1;
                    self->Timer9c = 0.2f;
                }
                break;
            case 0x27:
                if (gp4::x87::fcom(gp4::x87::ext_f32(self->Timer9c), gp4::x87::ext_f32(DAT_005fa0c4)) & 0x4100) {
                    code = 4;
                    self->Timer9c = 0.2f;
                }
                break;
            case 0x28:
                if (gp4::x87::fcom(gp4::x87::ext_f32(self->Timer9c), gp4::x87::ext_f32(DAT_005fa0c4)) & 0x4100) {
                    code = 2;
                    self->Timer9c = 0.2f;
                }
                break;
            case 0x2e: code = 0xd; break;
            default: break;
            }
        } else if (kind == 0x102) {
            uint32_t k = rec[2];
            if (k == 8) {
                code = 0xc;
            } else if (k != 0x0d && k != 0x20 && k != 0x2e) {
                code = 9;
                *reinterpret_cast<uint16_t*>(&wbuf) = (uint16_t)k;
                gp4::cdecl_<0x005ec522, int>((int)(uintptr_t)&wbuf);
            }
        }
        gp4::thiscall_<0x005c7a20, void>(reinterpret_cast<uint8_t*>(self) + 8,
                                         code, 0, 0, (int)(wbuf & 0xffff));
    }

    uint32_t ax = 0;
    if (self->Record40) {
        ax = (uint32_t)gp4::cdecl_<0x00446a60, int>((int)(uintptr_t)self->Record40);
        self->Record40 = nullptr;
    }
    gp4::Regs r{};
    r.ecx = (uint32_t)(uintptr_t)guard;
    r.eax = ax;
    gp4::call_regs(0x005ae990, r);
    return (int)r.eax;
}
GP4_IMPL(0x005c87a0, Input_NotifyKeyRecord, "thiscall(ptr[0x100]:{8:i32[1..8], 0xc:ptr[0x200]:bytes, 0x10:i32[0..9], 0x18:i32[0..5], 0x26:u8{=0,1}, 0x40:nptr[0x40]:{4:u32{0x100,0x101,0x102}, 8:u32{=8,9,0xd,0x1b,0x20,0x25,0x26,0x27,0x28,0x2e,0xbe,0x41}}, 0x9c:f32{=-1.0,0.0,0.5,1.0,10.0}, 0xa0:f32{=-1000000.0,-1.0,0.0,1.0,1000000.0}}) -> i32")
