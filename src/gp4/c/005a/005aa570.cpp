#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void(__stdcall* OutputDebugStringFn)(const char*);

#pragma pack(push, 1)
struct Object_005aa570 {
    uint8_t Unknown00[0x14];
    void* Source14;
    uint8_t Unknown18[4];
    const uint32_t* const* Sound1c;
    uint8_t Unknown20[0x34];
    uint8_t Unknown54[2];
    uint8_t Flag56;
    uint8_t Flag57;
};
#pragma pack(pop)

// Pushes a queried value (from the object at +0x14) to the sound object at +0x1c through its slot 0x84.
// Returns 6000 when 0x005aaf70 reports 1, 4 when nothing is queried or no sound object exists (the latter logs
// "Where'd the audio driver go??"), else the slot's result; on success sets +0x56 and clears +0x57.
// Callers read eax, ecx and edx as the helpers left them.
// FUNCTION: GP4 0x005aa570
void __cdecl FUN_005aa570(gp4::Regs* r) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    gp4::Regs h = {};
    h.eax = r->eax;
    h.edx = r->edx;
    h.ecx = r->ecx;
    gp4::call_regs(0x005aaf70, h);
    if ((uint8_t)h.eax == 1) {
        r->eax = 6000;
        r->ecx = h.ecx;
        r->edx = h.edx;
        return;
    }
    uint32_t local8 = 0;
    uint32_t localc;  // left unwritten by 0x005ab630 unless the record kind is 1, as in the original
    gp4::Regs q = {};
    q.eax = h.eax;
    q.edx = h.edx;
    q.ecx = *reinterpret_cast<uint32_t*>(self + 0x14);
    const uint32_t qargs[2] = {4, reinterpret_cast<uint32_t>(&local8)};
    gp4::call_regs_stdcall(0x005ac770, q, qargs);
    q.ecx = local8;  // the original reloads ecx from the out-parameter
    if (local8 != 0) {
        gp4::Regs v = {};
        v.eax = q.eax;
        v.ecx = local8;
        v.edx = reinterpret_cast<uint32_t>(&localc);
        const uint32_t vargs[1] = {reinterpret_cast<uint32_t>(&localc)};
        gp4::call_regs_stdcall(0x005ab630, v, vargs);
        q = v;
        const uint32_t* const* sound = *reinterpret_cast<const uint32_t* const* const*>(self + 0x1c);
        if (sound != nullptr) {
            gp4::Regs f = {};
            f.eax = q.eax;
            f.ecx = q.ecx;
            f.edx = q.edx;
            float value;
            *reinterpret_cast<uint32_t*>(&value) = localc;
            f.st_in = 1;
            gp4::x87::set_in_st(f, 0, gp4::x87::ext_f32(value));
            gp4::call_regs(0x005daabc, f);
            gp4::Regs c = {};
            c.eax = f.eax;
            c.edx = f.edx;
            c.ecx = reinterpret_cast<uint32_t>(sound);
            const uint32_t cargs[3] = {r->ecx, f.eax, r->ecx + 0x54};
            gp4::call_regs_stdcall((*sound)[0x84 / 4], c, cargs);
            if (c.eax == 0) {
                self[0x56] = 1;
                self[0x57] = (uint8_t)c.eax;
            }
            r->eax = c.eax;
            r->ecx = c.ecx;
            r->edx = c.edx;
            return;
        }
        gp4::Regs d = {};
        d.eax = q.eax;
        d.ecx = q.ecx;
        d.edx = q.edx;
        const uint32_t dargs[1] = {reinterpret_cast<uint32_t>(&GP4_ARRAY(const char, 0x009eced4)[0])};
        gp4::call_regs_stdcall(GP4_IAT(uint32_t, 0x5f0290), d, dargs);
        q = d;
    }
    r->eax = 4;
    r->ecx = q.ecx;
    r->edx = q.edx;
}
GP4_IMPL(0x005aa570, FUN_005aa570, "regs(eax:u32, edx:u32, ecx:ptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16, 6:u16[0..8], 8:ptr[0x14]:{0*5/4:ptr[0x18]:{0x10:u32{=1}, 0x14:f32{=0.0,1.0,100.0,100000.0}}}, 0xc:ptr[0xa]:{0*5/2:u16}}, 0x1c:nptr[0x40]:{0*4/4:ptr[0x100]:{0x2c:u32{=0x005a82b0,0x005a8270}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}, 0x84:u32{=0x005a8350,0x005a9d40}}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,1,2}, 0x56:u8{=0,1}}) -> (eax, ecx, edx); corr={ecx+0x56:nonzero_if[ecx+0x1c,1]}")
