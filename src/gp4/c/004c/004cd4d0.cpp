#include <gp4/gp4.h>

// Resolves the renderer's helper pointers (+0x58 -> +0x6c -> ... into +0x68..+0x7c), returning 1 as soon as
// one is missing; otherwise registers two id ranges (0x46..0x59 and 0xb4..0xc1) in +0x80/+0xd0 and
// initialises each through the slot object at +0x7c.
// FUNCTION: GP4 0x004cd4d0
int32_t __fastcall FUN_004cd4d0(uint8_t* self, void* /*edx*/) {
    uint8_t* p = GP4_FIELD(uint8_t*, self, 0x58);
    GP4_FIELD(uint8_t*, self, 0x68) = p;
    if (p == nullptr) return 1;
    uint8_t* q = GP4_FIELD(uint8_t*, p, 0x6c);
    GP4_FIELD(uint8_t*, self, 0x6c) = q;
    if (q == nullptr) return 1;
    uint32_t r = GP4_FIELD(uint32_t, q, 0x258) + 0x14;
    GP4_FIELD(uint32_t, self, 0x70) = r;
    if (r == 0) return 1;
    uint8_t* s = GP4_FIELD(uint8_t*, GP4_FIELD(uint8_t*, self, 0x6c), 0x238);
    GP4_FIELD(uint8_t*, self, 0x78) = s;
    if (s == nullptr) return 1;
    uint8_t* t = GP4_FIELD(uint8_t*, s, 8);
    GP4_FIELD(uint8_t*, self, 0x7c) = t;
    if (t == nullptr) return 1;
    uint32_t u = GP4_FIELD(uint32_t, GP4_FIELD(uint8_t*, self, 0x6c), 0x248);
    GP4_FIELD(uint32_t, self, 0x74) = u;
    if (u == 0) return 1;
    gp4::thiscall_<0x004d4bc0, int32_t>(self);
    uint32_t* slot = reinterpret_cast<uint32_t*>(self + 0x80);
    int32_t id = 0x46;
    for (;;) {
        *slot = id;
        gp4::thiscall_<0x005a7820, int32_t>(GP4_FIELD(uint8_t*, self, 0x7c), id, 0);
        int32_t v = gp4::thiscall_<0x005a79d0, int32_t>(GP4_FIELD(uint8_t*, self, 0x7c), id);
        gp4::thiscall_<0x004d4b80, int32_t>(self, v);
        slot++;
        id++;
        if (static_cast<uint16_t>(id) > 0x59) break;
    }
    slot = reinterpret_cast<uint32_t*>(self + 0xd0);
    id = 0xb4;
    for (;;) {
        *slot = id;
        gp4::thiscall_<0x005a7820, int32_t>(GP4_FIELD(uint8_t*, self, 0x7c), id, 0);
        int32_t v = gp4::thiscall_<0x005a79d0, int32_t>(GP4_FIELD(uint8_t*, self, 0x7c), id);
        gp4::thiscall_<0x004d4b80, int32_t>(self, v);
        slot++;
        id++;
        if (static_cast<uint16_t>(id) > 0xc1) break;
    }
    GP4_FIELD(uint32_t, self, 0x110) = 0;
    return 0;
}
GP4_IMPL(0x004cd4d0, FUN_004cd4d0, "thiscall(ptr[0x120]:{0x54:ptr[0x10]:{4:u16{=0}}, 0x60:ptr[0x100]:bytes, 0x64:u8[0..16], 0x58:nptr[0x100]:{0x6c:nptr[0x300]:{0x238:nptr[0x10]:{8:nptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16[0..8], 8:ptr[0x40]:{0x10:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}}}, 0xc:ptr[0x20]:bytes}}}}, 0x248:u32{=0,1}, 0x258:u32{=0xffffffec,1}}}}) -> i32")
