#include <gp4/gp4.h>
#include <gp4/types/Class_005f0e54.h>

#define DAT_007ad898 GP4_GLOBAL(uint32_t, 0x007ad898)
#define DAT_00a71878 GP4_GLOBAL(uint8_t, 0x00a71878)

typedef void(__fastcall* VcallD8)(uint8_t* self, void* /*edx*/);

// Slot 3 of the 0x005f0e54 object: arms flag_3cd and writes a parameter profile into the held
// object (+0x74) through 0x005a9060/0x005a8fa0. Game mode 4 uses the class default profile once.
// Otherwise it scans the 21 member_078 slots for the first record whose [lo,hi] window (margin 10
// when the record kind is 2, else 4) contains the active counter (block[idx]==0x80 reads the u16
// mark array at +0x6c, else +0x68); the matched kind drives the profile: jump-table order in the
// original is kind 1->[esp+0x15] block, kind 2->[esp+0x14] block, kind 3->+0x16, kind 4->+0x17.
// Each kind's trailing cls switch: {0,0xa0,0xb0,0xc0} add 0x258 (kind 2) or 0x4b0 (kinds 1,3,4)
// to dist*300, cls 0x80 adds nothing but still emits, other cls emits nothing.
// FUNCTION: GP4 0x004cd760
int32_t __fastcall FUN_004cd760(Class_005f0e54* self, void* /*edx*/) {
    uint8_t* held = reinterpret_cast<uint8_t*>(self->held_074);
    uint8_t* block = static_cast<uint8_t*>(self->block_070);
    const uint32_t idx = DAT_00a71878;
    if (DAT_007ad898 == 4) {
        if (self->flag_3cd != 0) {
            return 0;
        }
        gp4::thiscall_<0x005a9060, int32_t>(held, 5, 0);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 6, 0x3d23d70a);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 3, 0x40400000);
        gp4::thiscall_<0x005a9060, int32_t>(held, 1, 0);
        gp4::thiscall_<0x005a9060, int32_t>(held, 7, 0);
        const uint32_t cls4 = *reinterpret_cast<uint32_t*>(block + idx * 4);
        switch (cls4) {
            case 0x00: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0x1770); break;
            case 0x80: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0x640); break;
            case 0xa0:
            case 0xb0: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0x1388); break;
            case 0xc0: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0xfa0); break;
            default: break;
        }
        reinterpret_cast<VcallD8>((*reinterpret_cast<void***>(held))[0xd8 / 4])(held, nullptr);
        self->flag_3cd = 1;
        return 0;
    }

    // Entered with eax still holding g_nGameMode; FUN_005ae990 consumes eax.
    gp4::Regs r = {};
    r.eax = DAT_007ad898;
    gp4::call_regs(0x005ae990, r);

    const uint32_t cls = *reinterpret_cast<uint32_t*>(block + idx * 4);
    const bool useBlockBounds = block[0x78 + idx] != 0;
    const bool bypass = block[0x7a] == 1;
    uint32_t edi;
    if (cls == 0x80) {
        edi = *reinterpret_cast<uint16_t*>(block + 0x6c + idx * 2);
    } else {
        edi = *reinterpret_cast<uint16_t*>(block + 0x68 + idx * 2);
    }
    int32_t s11 = 0, s12 = 0;
    int32_t matched = 0;
    bool fNone = true;
    const uint8_t count = GP4_FIELD(uint8_t, &self->member_078, 0x04); // record count at member_078+4
    for (uint32_t i = 0; i < count; i++) {
        if (bypass) {
            fNone = false;
            continue;
        }
        int32_t iVar10;
        if (useBlockBounds) {
            iVar10 = 3;
            s11 = *reinterpret_cast<int16_t*>(block + 0x74);
            s12 = *reinterpret_cast<int16_t*>(block + 0x76);
        } else {
            s11 = static_cast<int16_t>(self->member_078.words_05c[i]);
            s12 = static_cast<int16_t>(self->member_078.words_086[i]);
            iVar10 = static_cast<int32_t>(self->member_078.values_008[i]);
        }
        const int32_t margin = (iVar10 == 2) ? 10 : 4;
        if (s11 - margin <= static_cast<int32_t>(edi) &&
            static_cast<int32_t>(edi) <= s12 + margin) {
            matched = iVar10;
            fNone = false;
            break;
        }
    }

    int32_t dist = 0;
    if (static_cast<int32_t>(edi) > s12) dist = static_cast<int32_t>(edi) - s12;
    if (static_cast<int32_t>(edi) < s11) dist = s11 - static_cast<int32_t>(edi);
    dist *= 300;

    if (bypass) {
        gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0x3e8);
        gp4::thiscall_<0x005a9060, int32_t>(held, 1, 0x4b0);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 2, 0);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 3, 0x3fbeb852);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 4, 0x3f0a3d71);
        gp4::thiscall_<0x005a9060, int32_t>(held, 5, 0x172);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 6, 0x3be56042);
        gp4::thiscall_<0x005a9060, int32_t>(held, 7, -1030);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 8, 0x3c343958);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 9, 0x42c80000);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 10, 0x42700000);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 11, 0x459c4000);
    } else if (matched == 2) {
        gp4::thiscall_<0x005a9060, int32_t>(held, 5, 0x3e8);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 6, 0x3df5c28f);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 3, 0x40600000);
        gp4::thiscall_<0x005a9060, int32_t>(held, 1, 0);
        gp4::thiscall_<0x005a9060, int32_t>(held, 7, 0);
        bool emit = true;
        switch (cls) {
            case 0x00:
            case 0xa0:
            case 0xb0:
            case 0xc0: dist += 0x258; break;
            case 0x80: break;
            default: emit = false; break;
        }
        if (emit) gp4::thiscall_<0x005a9060, int32_t>(held, 0, dist);
    } else if (matched == 1) {
        gp4::thiscall_<0x005a9060, int32_t>(held, 5, 0);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 6, 0x3df5c28f);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 3, 0x3fc00000);
        gp4::thiscall_<0x005a9060, int32_t>(held, 1, 0);
        gp4::thiscall_<0x005a9060, int32_t>(held, 7, 0);
        bool emit = true;
        switch (cls) {
            case 0x00:
            case 0xa0:
            case 0xb0:
            case 0xc0: dist += 0x4b0; break;
            case 0x80: break;
            default: emit = false; break;
        }
        if (emit) gp4::thiscall_<0x005a9060, int32_t>(held, 0, dist);
    } else if (matched == 3) {
        gp4::thiscall_<0x005a9060, int32_t>(held, 5, 0);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 6, 0x3d4ccccd);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 3, 0x3ecccccd);
        gp4::thiscall_<0x005a9060, int32_t>(held, 1, 0);
        gp4::thiscall_<0x005a9060, int32_t>(held, 7, 0);
        bool emit = true;
        switch (cls) {
            case 0x00:
            case 0xa0:
            case 0xb0:
            case 0xc0: dist += 0x4b0; break;
            case 0x80: break;
            default: emit = false; break;
        }
        if (emit) gp4::thiscall_<0x005a9060, int32_t>(held, 0, dist);
    } else if (matched == 4) {
        gp4::thiscall_<0x005a9060, int32_t>(held, 5, 0x12c);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 6, 0x3dcccccd);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 3, 0x3e99999a);
        gp4::thiscall_<0x005a9060, int32_t>(held, 1, 0);
        gp4::thiscall_<0x005a9060, int32_t>(held, 7, 0);
        bool emit = true;
        switch (cls) {
            case 0x00:
            case 0xa0:
            case 0xb0:
            case 0xc0: dist += 0x4b0; break;
            case 0x80: break;
            default: emit = false; break;
        }
        if (emit) gp4::thiscall_<0x005a9060, int32_t>(held, 0, dist);
    } else if (fNone) {
        gp4::thiscall_<0x005a9060, int32_t>(held, 5, 0);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 6, 0x3d23d70a);
        gp4::thiscall_<0x005a8fa0, int32_t>(held, 3, 0x40400000);
        gp4::thiscall_<0x005a9060, int32_t>(held, 1, 0);
        gp4::thiscall_<0x005a9060, int32_t>(held, 7, 0);
        switch (cls) {
            case 0x00: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0x1770); break;
            case 0x80: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0x640); break;
            case 0xa0:
            case 0xb0: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0x1388); break;
            case 0xc0: gp4::thiscall_<0x005a9060, int32_t>(held, 0, 0xfa0); break;
            default: break;
        }
    }
    self->flag_3cd = 1;
    reinterpret_cast<VcallD8>((*reinterpret_cast<void***>(held))[0xd8 / 4])(held, nullptr);
    return 0;
}
GP4_IMPL(0x004cd760, FUN_004cd760, "thiscall(ptr[0x3d0]:{*bytes, 0x70:ptr[0x180]:{0*8/4:u32{0,0x80,0xa0,0xb0,0xc0,0x40,0x100}, 0x68*4/2:u16{0,4,8,12,40000}, 0x70*2/2:u16{0,4,8,12,40000}, 0x74:i16[-10..30], 0x76:i16[-10..30], 0x78*8/1:u8{0,1}}, 0x74:ptr[0x100]:{0:ptr[0xe0]:{0xd8:u32{=0x005ae990}}}, 0x7c:u8{0,1,2,3}, 0x80*21/4:u32{=1,2,3,4,7}, 0xd4*21/2:i16[-10..30], 0xfe*21/2:i16[-10..30], 0x3cd:u8{0,1}}) -> i32; gfields={0x007ad898:u32{=4,1}, 0x00a71878:u32{0,1,2}}")
