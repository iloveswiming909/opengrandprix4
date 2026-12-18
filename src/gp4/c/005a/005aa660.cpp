#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/flags.h>
#include <string.h>

#pragma pack(push, 1)
struct Object_005aa660 {
    uint8_t Unknown00[0x1c];          // 0x00
    const uint32_t* const* Sound1c;   // 0x1c: sound object (vtable 0x005f9eb8)
    float Pos20;                      // 0x20..0x28: result position
    float Pos24;
    float Pos28;
    uint8_t Unknown2c[0x28];          // 0x2c..0x53
    uint16_t Id54;                    // 0x54
    uint8_t Flag56;                   // 0x56: 1 -> forward the position to the sound object
    uint8_t Unknown57[0x19];          // 0x57..0x6f
    uint16_t Id70;                    // 0x70: 0xffff selects slot 0x98 (with Id54)
    uint8_t Unknown72[0x1a];          // 0x72..0x8b
    int8_t Index8c;                   // 0x8c: -1 skips the recompute
};
#pragma pack(pop)

static uint32_t fbits(float f) { union { float f; uint32_t u; } v; v.f = f; return v.u; }

// Calls a one-float-argument x87 helper (0x005a7a30 sqrt, 0x005a7a20 atan, 0x005a79f0 sin,
// 0x005a7a00 cos) and returns its result at the original's full 80-bit precision. The callee's
// st0 survives gp4_call_regs_cdecl1 (which never touches the FPU); a second call to 0x005a7a20
// through gp4_call_regs pushes one level and captures both entries in st_xout, so st_xout[1]
// is the preserved value. The extra call goes to an address the original already calls.
static gp4::x87::Ext call_f32_ext(uint32_t addr, float arg) {
    gp4::Regs c = {};
    const uint32_t a[1] = {fbits(arg)};
    gp4::call_regs_cdecl(addr, c, a);
    gp4::Regs cap = {};
    cap.st_out = 2;
    gp4::call_regs(0x005a7a20, cap);
    return gp4::x87::out_st(cap, 1);
}

// Recomputes the position at +0x20 from the sound object's helpers: slot 0x11c (0x005aa050)
// fetches the indexed emitter position (+0x160+idx*0xc), 0x120 (0x005aa0a0) and 0x124
// (0x005aa0f0) fetch more per-channel vectors (+0x184/+0x16c..), 0xfc (0x005a92e0) fetches the
// reference position (+0x130), 0x104 (0x005a9340) and 0x10c (0x005a93c0) fetch vectors at
// +0x154/+0x13c. The getters only fill their slots when the channel byte < 1; the spec draws
// only index 0 so the slots are always written (the original otherwise reads uninitialised
// stack, which is an undeclared input). Distance via 0x005a7a30, three atan quadrant fixes via
// 0x005a7a20 (degrees, +/-180), angle re-scaled to radians, then 0x005a79f0 (sin) /
// 0x005a7a00 (cos) rotate. With Index8c == -1 the incoming position is kept. The three floats
// are stored at +0x20..0x28 and left in eax/ecx/edx, or forwarded to slot 0x48 (0x005a9d30)
// or 0x98 (0x005b3930, channel Id54) when Flag56 is 1; otherwise eax = 0.
// FUNCTION: GP4 0x005aa660
void __cdecl FUN_005aa660(gp4::Regs* r, float arg0, float arg1, float arg2) {
    Object_005aa660* self = reinterpret_cast<Object_005aa660*>(r->ecx);

    // Mirrors the original's frame: L[k] is the dword at S+4+4k; L[27..29] are the argument
    // slots (S+0x70..0x78) the original spills the results into.
    float L[30];
    memset(L, 0, sizeof(L));
    L[27] = arg0;
    L[28] = arg1;
    L[29] = arg2;
    // edi is restored to its entry value before the tail calls (pop edi at 0x5aa8ad).

    if (self->Index8c != -1) {
        const uint32_t* const vt = *self->Sound1c;
        const uint32_t snd = reinterpret_cast<uint32_t>(self->Sound1c);
        const uint32_t idx = static_cast<uint8_t>(self->Index8c);
        const uint32_t slf = reinterpret_cast<uint32_t>(self);
        gp4::Regs c;

        c = {};
        c.ecx = snd;
        c.eax = (r->eax & 0xffffff00u) | idx;
        c.edx = reinterpret_cast<uint32_t>(vt);
        c.esi = slf;
        c.edi = reinterpret_cast<uint32_t>(&L[3]);
        const uint32_t args11c[4] = {
            c.eax,
            reinterpret_cast<uint32_t>(&L[3]),
            reinterpret_cast<uint32_t>(&L[4]),
            reinterpret_cast<uint32_t>(&L[5])};
        gp4::call_regs_stdcall(vt[0x11c / 4], c, args11c);

        c = {};
        c.ecx = snd;
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = (reinterpret_cast<uint32_t>(&L[14]) & 0xffffff00u) | idx;
        c.esi = slf;
        c.edi = reinterpret_cast<uint32_t>(&L[3]);
        const uint32_t args120[4] = {
            c.edx,
            reinterpret_cast<uint32_t>(&L[14]),
            reinterpret_cast<uint32_t>(&L[13]),
            reinterpret_cast<uint32_t>(&L[12])};
        gp4::call_regs_stdcall(vt[0x120 / 4], c, args120);

        c = {};
        c.ecx = snd;
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = (reinterpret_cast<uint32_t>(&L[6]) & 0xffffff00u) | idx;
        c.esi = slf;
        c.edi = reinterpret_cast<uint32_t>(&L[3]);
        const uint32_t args124[7] = {
            c.edx,
            reinterpret_cast<uint32_t>(&L[6]),
            reinterpret_cast<uint32_t>(&L[18]),
            reinterpret_cast<uint32_t>(&L[0]),
            reinterpret_cast<uint32_t>(&L[17]),
            reinterpret_cast<uint32_t>(&L[16]),
            reinterpret_cast<uint32_t>(&L[15])};
        gp4::call_regs_stdcall(vt[0x124 / 4], c, args124);

        c = {};
        c.ecx = snd;
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = reinterpret_cast<uint32_t>(&L[8]);
        c.esi = slf;
        c.edi = reinterpret_cast<uint32_t>(&L[3]);
        const uint32_t argsfc[3] = {
            reinterpret_cast<uint32_t>(&L[8]),
            reinterpret_cast<uint32_t>(&L[11]),
            reinterpret_cast<uint32_t>(&L[9])};
        gp4::call_regs_stdcall(vt[0xfc / 4], c, argsfc);

        c = {};
        c.ecx = snd;
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = reinterpret_cast<uint32_t>(&L[21]);
        c.esi = slf;
        c.edi = reinterpret_cast<uint32_t>(&L[3]);
        const uint32_t args104[3] = {
            reinterpret_cast<uint32_t>(&L[21]),
            reinterpret_cast<uint32_t>(&L[20]),
            reinterpret_cast<uint32_t>(&L[19])};
        gp4::call_regs_stdcall(vt[0x104 / 4], c, args104);

        c = {};
        c.ecx = snd;
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = reinterpret_cast<uint32_t>(&L[7]);
        c.esi = slf;
        c.edi = reinterpret_cast<uint32_t>(&L[3]);
        const uint32_t args10c[6] = {
            reinterpret_cast<uint32_t>(&L[7]),
            reinterpret_cast<uint32_t>(&L[25]),
            reinterpret_cast<uint32_t>(&L[1]),
            reinterpret_cast<uint32_t>(&L[24]),
            reinterpret_cast<uint32_t>(&L[23]),
            reinterpret_cast<uint32_t>(&L[22])};
        gp4::call_regs_stdcall(vt[0x10c / 4], c, args10c);

        const float zero = GP4_GLOBAL(float, 0x005f0420);  // DAT_005f0420
        const float half = GP4_GLOBAL(float, 0x005f0a40);  // DAT_005f0a40 (180.0)
        const float degk = GP4_GLOBAL(float, 0x005f9bec);  // DAT_005f9bec (~57.47)
        const float norm = GP4_GLOBAL(float, 0x005f0e8c);  // DAT_005f0e8c (~0.0174)

        const float d0 = L[3] - arg0;
        L[27] = d0;
        const float d1 = L[4] - arg1;
        L[10] = d1;
        // The original stores d2 with FST: the extended difference stays in st0 and the
        // square is d2_ext * d2_f32, not d2_f32 * d2_f32.
        const gp4::x87::Ext d2e = gp4::x87::ext_f32(L[5]) - gp4::x87::ext_f32(arg2);
        const float d2 = gp4::x87::narrow_f32(d2e);
        L[29] = d2;
        const gp4::x87::Ext sum = gp4::x87::ext_f32(L[27]) * gp4::x87::ext_f32(L[27]) +
                                  d2e * gp4::x87::ext_f32(L[29]);
        const float dist = gp4::x87::narrow_f32(
            call_f32_ext(0x005a7a30, gp4::x87::narrow_f32(sum)));
        L[2] = dist;

        gp4::x87::Ext at1 = gp4::x87::ext_zero(), at2 = gp4::x87::ext_zero(),
                      at3 = gp4::x87::ext_zero();
        float acc1 = 0.0f;
        if (L[0] != zero) {
            at1 = call_f32_ext(0x005a7a20, static_cast<float>(L[6] / L[0]));
            acc1 = gp4::x87::narrow_f32(at1 * gp4::x87::ext_f32(degk));
        }
        if (L[0] < zero) {
            acc1 = gp4::x87::to_f32(acc1 + half);
        }
        L[28] = acc1;

        gp4::x87::Ext acc2 = gp4::x87::ext_f32(zero);
        if (d2 != zero) {
            at2 = call_f32_ext(0x005a7a20, static_cast<float>(d0 / d2));
            acc2 = at2 * gp4::x87::ext_f32(degk);
        }
        if (d2 < zero) {
            acc2 = acc2 + gp4::x87::ext_f32(half);
        }
        const float apart = gp4::x87::narrow_f32(acc2 - gp4::x87::ext_f32(acc1));
        L[29] = apart;

        gp4::x87::Ext acc3 = gp4::x87::ext_f32(zero);
        if (L[1] != zero) {
            at3 = call_f32_ext(0x005a7a20, static_cast<float>(L[7] / L[1]));
            acc3 = at3 * gp4::x87::ext_f32(degk);
            if (L[1] < zero) {
                acc3 = acc3 - gp4::x87::ext_f32(half);
            }
        }
        const float angle = gp4::x87::narrow_f32(
            (acc3 + gp4::x87::ext_f32(apart) + gp4::x87::ext_f32(half)) *
            gp4::x87::ext_f32(norm));
        L[29] = angle;

        const gp4::x87::Ext rc = call_f32_ext(0x005a79f0, angle);
        L[27] = gp4::x87::narrow_f32(rc * gp4::x87::ext_f32(dist) + gp4::x87::ext_f32(L[8]));
        const gp4::x87::Ext rs = call_f32_ext(0x005a7a00, angle);
        L[29] = gp4::x87::narrow_f32(rs * gp4::x87::ext_f32(dist) + gp4::x87::ext_f32(L[9]));
        L[28] = L[10] + L[11];
    }

    const uint32_t ox = fbits(L[27]);
    const uint32_t oy = fbits(L[28]);
    const uint32_t oz = fbits(L[29]);
    self->Pos20 = L[27];
    self->Pos24 = L[28];
    self->Pos28 = L[29];

    if (self->Flag56 == 1) {
        const uint32_t* const vt = *self->Sound1c;
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(self->Sound1c);
        c.edi = r->edi;
        if (self->Id70 == 0xffff) {
            c.eax = reinterpret_cast<uint32_t>(vt);
            c.edx = (ox & 0xffff0000u) | self->Id54;
            c.esi = reinterpret_cast<uint32_t>(self);
            const uint32_t a[4] = {c.edx, ox, oy, oz};
            gp4::call_regs_stdcall(vt[0x98 / 4], c, a);
        } else {
            c.eax = (ox & 0xffff0000u) | self->Id70;
            c.edx = reinterpret_cast<uint32_t>(vt);
            c.esi = ox;
            const uint32_t a[4] = {c.eax, ox, oy, oz};
            gp4::call_regs_stdcall(vt[0x48 / 4], c, a);
        }
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        r->eflags = c.eflags;
        return;
    }
    r->eax = 0;
    r->ecx = oy;
    r->edx = oz;
    r->eflags = gp4::flags::logic32(0);
}
GP4_IMPL(0x005aa660, FUN_005aa660,
         "regs(ecx:ptr[0x100]:{0x1c:ptr[0x290]:{0:u32{=0x5f9eb8}, 4:ptr[0x20]:layout=chan_005b2190, 0x2c:ptr[0x20]:zero, 0x130:f32[-1000..1000], 0x134:f32[-1000..1000], 0x138:f32[-1000..1000], 0x13c:f32[-1000..1000], 0x140:f32[-1000..1000], 0x144:f32[-1000..1000], 0x148:f32[-1000..1000], 0x14c:f32[-1000..1000], 0x150:f32[-1000..1000], 0x154:f32[-1000..1000], 0x158:f32[-1000..1000], 0x15c:f32[-1000..1000], 0x160:f32[-10000..10000], 0x164:f32[-10000..10000], 0x168:f32[-10000..10000], 0x16c:f32[-1000..1000], 0x170:f32[-1000..1000], 0x174:f32[-1000..1000], 0x178:f32[-1000..1000], 0x17c:f32[-1000..1000], 0x180:f32[-1000..1000], 0x184:f32[-1000..1000], 0x188:f32[-1000..1000], 0x18c:f32[-1000..1000], 0x25c:ptr[0x20]:layout=dsbtab_005adbd0, 0x260:ptr[0x20]:layout=dsbtab_005adbd0}, 0x54:u16{=0,1,7}, 0x56:u8{=0,1,2}, 0x70:u16{=0xffff,0,1,7}, 0x8c:u8{=0xff,0}}, eax:u32, arg0:f32[-10000..10000], arg1:f32[-10000..10000], arg2:f32[-10000..10000]) -> (eax, ecx, edx); pop=0xc")
