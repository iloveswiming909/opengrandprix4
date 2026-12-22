#include <gp4/gp4.h>
#include <gp4/flags.h>

// Fills free slots of the 0x140-entry, 0xe0-byte table at 0x00854414 with per-tick records
// copied from the emitter record eax selects at 0x00866248 (+ eax*0xe0) and the car record
// in esi, plus jitter drawn through the Rand2_NextByte_AL generator. Repeats while the countdown
// g_nParticleEmitter_SpawnCountLeft (seeded from rec+0x2c) lasts and rec+0x60 bit 0x40 is set; stops early with
// CF=1 when g_nParticles_FrameEndTime < rec+0x6c, car+0x7a bit 0x80 is set, or the table has no free slot.
// g_bParticleEmitter_SpawnedAny becomes 0xff once a slot was filled. pushal/popal preserve every GPR; the
// flags are those of `cmp byte [0x866e45],0xff` with CF replaced (clc completed, stc early).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bParticleEmitter_SpawnedAny, g_nParticleEmitter_SpawnCountLeft, g_nParticles_FrameEndTime.
// FUNCTION: GP4 0x0055278a
void __cdecl ParticleEmitter_SpawnParticles_EAX(gp4::Regs* r) {
    const uint32_t car = r->esi;
    uint8_t* const carP = GP4_ARRAY(uint8_t, car);

    gp4::Regs c = *r;   // register file handed to the original routines

    GP4_GLOBAL(uint8_t, 0x00866e45) = 0;
    uint32_t recAddr = 0x00866248 + r->eax * 0xe0u;
    GP4_GLOBAL(uint32_t, 0x00866dbc) = recAddr;
    uint8_t* rec = GP4_ARRAY(uint8_t, recAddr);
    GP4_GLOBAL(int32_t, 0x00866dc0) = GP4_FIELD(int32_t, rec, 0x2c);
    const int32_t clock = GP4_GLOBAL(int32_t, 0x0066d814);   // raceClock
    if (clock > GP4_FIELD(int32_t, rec, 0x6c))
        GP4_FIELD(int32_t, rec, 0x6c) = clock;

    uint32_t carry = 0;   // 0 = ran to completion (clc), 1 = early exit (stc)
    for (;;) {
        rec = GP4_ARRAY(uint8_t, recAddr = GP4_GLOBAL(uint32_t, 0x00866dbc));
        if (GP4_GLOBAL(int32_t, 0x00866db8) < GP4_FIELD(int32_t, rec, 0x6c) ||
            (carP[0x7a] & 0x80u) != 0) {
            carry = 1;
            break;
        }
        gp4::call_regs(0x00552762, c);   // first free slot: eax = index, edx = index*0xe0, CF = full
        if (c.eflags & gp4::flags::CF) {
            carry = 1;
            break;
        }
        const uint32_t entryAddr = 0x00854414 + c.edx;
        uint8_t* const entry = GP4_ARRAY(uint8_t, entryAddr);

        c.esi = car;
        gp4::call_regs(0x004045d3, c);
        GP4_GLOBAL(uint32_t, 0x00934df0) = c.eax;
        GP4_GLOBAL(uint32_t, 0x00934df4) = c.edx;
        gp4::call_regs(0x00402f8a, c);
        GP4_GLOBAL(uint32_t, 0x00934de8) = c.eax;
        GP4_GLOBAL(uint32_t, 0x00934df8) = c.edx;
        GP4_GLOBAL(uint16_t, 0x00934e88) = (uint16_t)c.ecx;

        GP4_FIELD(uint32_t, entry, 0x98) = GP4_FIELD(uint32_t, rec, 0x60);
        GP4_FIELD(uint32_t, entry, 0x74) = car;
        GP4_FIELD(uint32_t, entry, 0x84) = GP4_FIELD(uint32_t, carP, 0x1c);
        uint32_t w = GP4_FIELD(uint32_t, carP, 0x10);
        GP4_FIELD(uint32_t, entry, 0xc0) = w;
        GP4_GLOBAL(uint16_t, 0x007a8de2) = (uint16_t)(w >> 16);
        w = GP4_FIELD(uint32_t, carP, 0x0c);
        GP4_FIELD(uint32_t, entry, 0xc4) = w;
        GP4_GLOBAL(uint16_t, 0x007a8de0) = (uint16_t)(w >> 16);
        w = (uint32_t)GP4_GLOBAL(uint16_t, 0x00934e88) << 16;
        GP4_FIELD(uint32_t, entry, 0xc8) = w;
        GP4_GLOBAL(uint16_t, 0x007a8de4) = (uint16_t)(w >> 16);

        gp4::call_regs(0x00551880, c);
        gp4::call_regs(0x0051e841, c);

        GP4_FIELD(uint32_t, entry, 0xd8) = GP4_FIELD(uint32_t, rec, 0xd4);
        GP4_FIELD(uint32_t, entry, 0x78) = GP4_FIELD(uint32_t, rec, 0xb8);
        GP4_FIELD(uint32_t, entry, 0x7c) = GP4_FIELD(uint32_t, rec, 0xbc);
        GP4_FIELD(uint32_t, entry, 0x80) = GP4_FIELD(uint32_t, rec, 0xc0);
        GP4_FIELD(uint32_t, entry, 0xcc) = GP4_FIELD(uint32_t, rec, 0xc4);
        GP4_FIELD(uint32_t, entry, 0xd0) = GP4_FIELD(uint32_t, rec, 0xc8);
        GP4_FIELD(uint32_t, entry, 0xd4) = GP4_FIELD(uint32_t, rec, 0xcc);

        uint32_t eax = GP4_FIELD(uint32_t, rec, 0xcc);
        c.eax = eax;
        gp4::call_regs(0x004015dc, c);
        eax = ((c.eax & GP4_FIELD(uint32_t, rec, 0x0c)) + GP4_FIELD(uint32_t, rec, 0x18)
               + GP4_FIELD(uint32_t, rec, 0x00)) << 3;
        GP4_GLOBAL(uint32_t, 0x008754b8) = eax;
        GP4_FIELD(uint32_t, entry, 0xa8) = eax;

        c.eax = eax;
        gp4::call_regs(0x004015dc, c);
        eax = ((c.eax & GP4_FIELD(uint32_t, rec, 0x10)) + GP4_FIELD(uint32_t, rec, 0x1c)
               + GP4_FIELD(uint32_t, rec, 0x04)) << 3;
        GP4_GLOBAL(uint32_t, 0x008754bc) = eax;
        GP4_FIELD(uint32_t, entry, 0xac) = eax;

        c.eax = eax;
        gp4::call_regs(0x004015dc, c);
        eax = (c.eax & GP4_FIELD(uint32_t, rec, 0x14)) + GP4_FIELD(uint32_t, rec, 0x20)
            + GP4_FIELD(uint32_t, rec, 0x08);
        if (GP4_FIELD(uint32_t, rec, 0x60) & 0x20u) {
            const uint32_t partial = eax;
            c.eax = eax;
            gp4::call_regs(0x004015dc, c);
            c.edx = (c.eax & 0xffu) << 6;
            c.esi = car;
            gp4::call_regs(0x00408323, c);
            const int64_t p = (int64_t)(int32_t)(0u - c.eax) * (int64_t)(int32_t)c.edx;
            eax = partial + (uint32_t)(int32_t)(p >> 14);
        }
        eax <<= 3;
        GP4_GLOBAL(uint32_t, 0x008754c0) = eax;
        GP4_FIELD(uint32_t, entry, 0xb0) = eax;

        gp4::call_regs(0x0051eb1c, c);
        GP4_FIELD(int32_t, entry, 0x18) =
            (GP4_FIELD(int32_t, carP, 0x00) >> 5) + GP4_GLOBAL(int32_t, 0x008754ac);
        GP4_FIELD(int32_t, entry, 0x1c) =
            (GP4_GLOBAL(int32_t, 0x00934df8) >> 5) + GP4_GLOBAL(int32_t, 0x008754b0);
        GP4_FIELD(int32_t, entry, 0x20) =
            (GP4_FIELD(int32_t, carP, 0x04) >> 5) + GP4_GLOBAL(int32_t, 0x008754b4);

        c.esi = entryAddr;
        gp4::call_regs(0x00443dd1, c);
        c.esi = car;
        gp4::call_regs(0x00443db0, c);
        GP4_GLOBAL(uint32_t, 0x008754ac) = c.eax;
        GP4_GLOBAL(uint32_t, 0x008754b0) = c.edx;
        GP4_GLOBAL(uint32_t, 0x008754b4) = c.ecx;
        GP4_FIELD(int32_t, entry, 0x24) = GP4_GLOBAL(int32_t, 0x008754ac) >> 13;
        GP4_FIELD(int32_t, entry, 0x2c) = GP4_GLOBAL(int32_t, 0x008754b4) >> 13;
        eax = (uint32_t)(GP4_GLOBAL(int32_t, 0x008754b0) >> 13);
        GP4_FIELD(uint32_t, entry, 0x28) = eax;

        if (GP4_FIELD(uint32_t, rec, 0x60) & 0x80u) {
            c.eax = eax;
            gp4::call_regs(0x004015dc, c);
            int64_t p = (int64_t)(int32_t)((c.eax & 0xffu) << 6)
                      * (int64_t)GP4_FIELD(int32_t, rec, 0x80);
            eax = ((uint32_t)(int32_t)(p >> 14) + GP4_FIELD(uint32_t, rec, 0x8c)
                   + GP4_FIELD(uint32_t, rec, 0x74)) << 3;
            GP4_GLOBAL(uint32_t, 0x008754b8) = eax;

            c.eax = eax;
            gp4::call_regs(0x004015dc, c);
            p = (int64_t)(int32_t)((c.eax & 0xffu) << 6)
              * (int64_t)GP4_FIELD(int32_t, rec, 0x84);
            eax = ((uint32_t)(int32_t)(p >> 14) + GP4_FIELD(uint32_t, rec, 0x90)
                   + GP4_FIELD(uint32_t, rec, 0x78)) << 3;
            GP4_GLOBAL(uint32_t, 0x008754bc) = eax;

            c.eax = eax;
            gp4::call_regs(0x004015dc, c);
            p = (int64_t)(int32_t)((c.eax & 0xffu) << 6)
              * (int64_t)GP4_FIELD(int32_t, rec, 0x88);
            eax = ((uint32_t)(int32_t)(p >> 14) + GP4_FIELD(uint32_t, rec, 0x94)
                   + GP4_FIELD(uint32_t, rec, 0x7c)) << 3;
            GP4_GLOBAL(uint32_t, 0x008754c0) = eax;

            gp4::call_regs(0x0051eb1c, c);
            GP4_FIELD(int32_t, entry, 0x24) += GP4_GLOBAL(int32_t, 0x008754ac);
            eax = GP4_GLOBAL(uint32_t, 0x008754b0);
            GP4_FIELD(int32_t, entry, 0x28) += (int32_t)eax + GP4_FIELD(int32_t, rec, 0xd0);
            eax = GP4_GLOBAL(uint32_t, 0x008754b4);
            GP4_FIELD(int32_t, entry, 0x2c) += (int32_t)eax;
        }

        GP4_FIELD(uint32_t, entry, 0x9c) = 0;
        GP4_FIELD(uint32_t, entry, 0xa0) = 0;
        GP4_FIELD(uint32_t, entry, 0xa4) = 0;
        if (GP4_FIELD(uint32_t, rec, 0x60) & 0x100u) {
            c.eax = eax;
            gp4::call_regs(0x004015dc, c);
            int64_t p = (int64_t)(int32_t)((c.eax & 0xffu) << 6)
                      * (int64_t)GP4_FIELD(int32_t, rec, 0x98);
            eax = ((uint32_t)(int32_t)(p >> 14) + GP4_FIELD(uint32_t, rec, 0xa4)) << 8;
            GP4_GLOBAL(uint32_t, 0x008754b8) = eax;

            c.eax = eax;
            gp4::call_regs(0x004015dc, c);
            p = (int64_t)(int32_t)((c.eax & 0xffu) << 6)
              * (int64_t)GP4_FIELD(int32_t, rec, 0x9c);
            eax = ((uint32_t)(int32_t)(p >> 14) + GP4_FIELD(uint32_t, rec, 0xa8)) << 8;
            GP4_GLOBAL(uint32_t, 0x008754bc) = eax;

            c.eax = eax;
            gp4::call_regs(0x004015dc, c);
            p = (int64_t)(int32_t)((c.eax & 0xffu) << 6)
              * (int64_t)GP4_FIELD(int32_t, rec, 0xa0);
            eax = ((uint32_t)(int32_t)(p >> 14) + GP4_FIELD(uint32_t, rec, 0xac)) << 8;
            GP4_GLOBAL(uint32_t, 0x008754c0) = eax;

            gp4::call_regs(0x0051eb1c, c);
            GP4_FIELD(int32_t, entry, 0x9c) += GP4_GLOBAL(int32_t, 0x008754ac);
            GP4_FIELD(int32_t, entry, 0xa0) += GP4_GLOBAL(int32_t, 0x008754b0);
            eax = GP4_GLOBAL(uint32_t, 0x008754b4);
            GP4_FIELD(int32_t, entry, 0xa4) += (int32_t)eax;
        }

        c.eax = eax;
        gp4::call_regs(0x004015dc, c);
        int64_t q = (int64_t)(int32_t)(c.eax & 0xffu) * (int64_t)GP4_FIELD(int32_t, rec, 0x28);
        eax = (uint32_t)(int32_t)(q >> 8) + GP4_FIELD(uint32_t, rec, 0x24);
        q = (int64_t)(int32_t)eax * 0x10624e;
        eax = (uint32_t)(int32_t)(q >> 14);
        GP4_FIELD(uint32_t, entry, 0x50) = eax;
        GP4_FIELD(uint32_t, entry, 0x44) = eax;
        GP4_FIELD(uint8_t, entry, 0x54) = GP4_FIELD(uint8_t, rec, 0x30);
        GP4_FIELD(uint8_t, entry, 0x55) = GP4_FIELD(uint8_t, rec, 0x31);
        GP4_FIELD(uint16_t, entry, 0x56) = 0;

        c.ebx = recAddr;
        c.edi = entryAddr;
        gp4::call_regs(0x0055268f, c);
        gp4::call_regs(0x005526eb, c);   // eax input is the leftover c.eax

        GP4_FIELD(uint32_t, entry, 0x34) = GP4_FIELD(uint32_t, rec, 0x40);
        GP4_FIELD(uint32_t, entry, 0x6c) = GP4_FIELD(uint32_t, rec, 0x44);
        GP4_FIELD(uint32_t, entry, 0x70) = GP4_FIELD(uint32_t, rec, 0x48);
        GP4_FIELD(uint32_t, entry, 0x48) = GP4_FIELD(uint32_t, rec, 0x4c);
        GP4_FIELD(uint32_t, entry, 0xb8) = GP4_FIELD(uint32_t, rec, 0xb0);
        GP4_FIELD(uint32_t, entry, 0xbc) = GP4_FIELD(uint32_t, rec, 0xb4) << 3;
        GP4_FIELD(uint32_t, entry, 0x4c) |= 1u;
        GP4_GLOBAL(uint8_t, 0x00866e45) = 0xff;

        eax = GP4_FIELD(uint32_t, rec, 0xb0);
        c.eax = eax;
        gp4::call_regs(0x004015dc, c);
        q = (int64_t)(int32_t)(c.eax & 0xffu) * (int64_t)GP4_FIELD(int32_t, rec, 0x68);
        eax = (uint32_t)(int32_t)(q >> 8) + GP4_FIELD(uint32_t, rec, 0x64);
        GP4_FIELD(int32_t, rec, 0x6c) += (int32_t)eax;
        eax = GP4_FIELD(uint32_t, rec, 0x6c);
        if (GP4_FIELD(int32_t, rec, 0xdc) < (int32_t)eax)
            GP4_FIELD(uint32_t, rec, 0xdc) = eax;

        if (--GP4_GLOBAL(int32_t, 0x00866dc0) == 0)
            break;
        if ((GP4_FIELD(uint32_t, rec, 0x60) & 0x40u) == 0)
            break;
    }

    const uint32_t f = gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x00866e45), 0xffu);
    r->eflags = gp4::flags::merge(r->eflags, (f & ~gp4::flags::CF) | carry);
}
GP4_IMPL(0x0055278a, ParticleEmitter_SpawnParticles_EAX,
         "regs(eax:u32[0..12], esi:ptr[0xe0]:layout=fxowner_0055278a)"
         " -> (ecx, edx, cf, zf)"
         "; globals=layout=tbl_00854460+trackgeo_008943a0+tbl_00868598+state_0040705f"
         "+state_00407af6+state_0040759e+trackfar_008943a0+state_00406b0a+ring_00406ac7"
         "+bounds_00406a57+ring_00405a12+links_00405a12+pit_00406dbb+segflag_004381ab"
         "+w6_008943a0+fx_00866248")
