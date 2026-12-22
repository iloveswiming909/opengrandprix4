#include <gp4/gp4.h>
#include <gp4/flags.h>

// One latched edge pair: when `held` the latch bit of [0x00852df7] is released and the cl
// accumulator gets bit 7; when not held and the latch bit is clear, the key byte
// [0x0066d7a6] toggles the bit, the latch sets it and cl clears.
static void key_edge(uint8_t held, uint8_t bit, gp4::Regs& c) {
    if (held != 0u) {
        GP4_GLOBAL(uint8_t, 0x00852df7) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00852df7) & ~bit);
        c.ecx |= 0x80u;
    } else if ((GP4_GLOBAL(uint8_t, 0x00852df7) & bit) == 0u) {
        GP4_GLOBAL(uint8_t, 0x0066d7a6) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x0066d7a6) ^ bit);
        GP4_GLOBAL(uint8_t, 0x00852df7) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00852df7) | bit);
        c.ecx &= 0xffffff00u;
    }
}

// Per-view keyboard/state poll. cl (low byte of ecx) is a cross-call accumulator: a still-held
// source sets bit 7, a fresh edge clears it; the callers read ecx back.
//   - [0x006f3b7a] = 0; while [0x007ad88e] bit 7 and (no session [0x00a53ad0] or
//     view [0x00645950] == 1) the pick 0x00525a8c runs (esi = record into the car table);
//     a pending [0x00852d5e] runs the retry step 0x005244db (it returns ecx);
//   - a pending car select [0x00852d3c] is moved to [0x00679d30], the mode/key bytes
//     [0x00852d57]/[0x00852d5c] go to [0x0066d7a4]/[0x0066d7a6] (the mode byte also to
//     [0x00a6e21c]); mode bit 0x40 with [0x00679bdc] == 0xb clears the key word after
//     [0x006f3a38] = 0xb, [0x009e8570] = 0xff; then 0x00524b3d commits it;
//   - in single view with a zero mode byte, or with the 0x10 key lit in disallowed states,
//     the state resets (mode byte 0, key word = 1, [0x00679bdc] = [0x006f3a38] = 0xb,
//     [0x009e8570] = 0xff) unless bit 7 of [0x007ad88e] is set;
//   - while [0x007c2e82] != 0xff, six latched edge pairs (toggle/latch bits
//     0x08,0x80,0x40,0x20,0x04,0x02; sources [0x00679d1a] bits 2,4,1 and [0x00679d19] bits
//     0x80,0x40,0x20) plus bit 1 driven by the key test 0x00510e04 (cl = 0x21) build the
//     low key byte;
//   - a nonzero key byte clears bit 7 of [0x007ad88e] directly ([0x0088ff45] =
//     [0x006f3b7c] = 0xff) or through 0x00524b3d;
//   - the tail dispatches on word [0x0066d7a8] and the viewed car's byte +0x7a: key byte
//     0x40 or 4 with 0x00524b3d, the 0x8001 mark + 0x00524c8c on a negative result, the
//     routine 0x004080eb under bit 0x20; mode byte > 1 runs 0x00524f38; always 0x005252cf;
//     and when [0x006f3b7a] == 0xff with key bit 1 clear, 0x0048caf0 runs inside
//     pushal/popal.
//   - the spec pins the mode byte to 0..1 so the 0x00524f38 branch is never taken:
//     down its chain (0x52537b -> 0x525581 -> 0x526da3) sits the still-TODO 0x00525752,
//     whose 'idiv ebp' faults on generated input. The call block and the mode-0x40
//     sub-blocks are untested by the harness.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00524568
void __cdecl View_UpdatePerFrame_KeysAndRequests(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    uint8_t* body;

    GP4_GLOBAL(uint8_t, 0x006f3b7a) = 0u;
    if ((GP4_GLOBAL(uint8_t, 0x007ad88e) & 0x80u) != 0u
        && (GP4_GLOBAL(uint32_t, 0x00a53ad0) == 0u
            || GP4_GLOBAL(uint32_t, 0x00645950) == 1u)) {
        gp4::call_regs(0x00525a8c, c);
    }
    if (GP4_GLOBAL(uint8_t, 0x00852d5e) != 0u) {
        gp4::call_regs(0x005244db, c);
    }
    if (GP4_GLOBAL(uint32_t, 0x00852d3c) != 0u) {
        GP4_GLOBAL(uint32_t, 0x00679d30) = GP4_GLOBAL(uint32_t, 0x00852d3c);
        c.eax = (c.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x00852d57);
        GP4_GLOBAL(uint8_t, 0x0066d7a4) = GP4_GLOBAL(uint8_t, 0x00852d57);
        GP4_GLOBAL(uint8_t, 0x00a6e21c) = GP4_GLOBAL(uint8_t, 0x0066d7a4);
        c.eax = (c.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x00852d5c);
        GP4_GLOBAL(uint8_t, 0x0066d7a6) = GP4_GLOBAL(uint8_t, 0x00852d5c);
        if ((GP4_GLOBAL(uint8_t, 0x0066d7a4) & 0x40u) != 0u
            && GP4_GLOBAL(uint32_t, 0x00679bdc) == 0xbu) {
            GP4_GLOBAL(uint32_t, 0x00679bdc) = 0xbu;
            GP4_GLOBAL(uint32_t, 0x006f3a38) = 0xbu;
            GP4_GLOBAL(uint8_t, 0x009e8570) = 0xffu;
            GP4_GLOBAL(uint16_t, 0x0066d7a6) = 0u;
        }
        gp4::call_regs(0x00524b3d, c);
        GP4_GLOBAL(uint32_t, 0x00852d3c) = 0u;
    }
    GP4_GLOBAL(uint8_t, 0x0066d7a6) = 0u;

    if (GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0u
        && GP4_GLOBAL(uint32_t, 0x00645950) == 1u
        && GP4_GLOBAL(uint8_t, 0x0066d7a4) == 0u) {
        goto reset;
    }
    if (static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x00645950)) > 2) {
        goto tail;
    }
    if (GP4_GLOBAL(uint32_t, 0x00645950) == 2u
        && GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0u
        && GP4_GLOBAL(uint32_t, 0x00645954) != 0u) {
        goto tail;
    }

    key_edge(static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00679d19) & 0x10u), 0x10u, c);

    if ((GP4_GLOBAL(uint8_t, 0x0066d7a6) & 0x10u) != 0u) {
        if (GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0u
            && GP4_GLOBAL(uint32_t, 0x00645950) == 1u) {
            if ((GP4_GLOBAL(uint8_t, 0x0066d7a4) & 0x40u) == 0u
                || GP4_GLOBAL(uint32_t, 0x00679bdc) != 0xbu) {
                goto reset;
            }
            GP4_GLOBAL(uint8_t, 0x0066d7a6) = 0u;
        } else {
            GP4_GLOBAL(uint8_t, 0x009e8570) = static_cast<uint8_t>(~GP4_GLOBAL(uint8_t, 0x009e8570));
            if (GP4_GLOBAL(uint8_t, 0x009e8570) != 0u) {
                goto reset;
            }
        }
    }
    goto keys;

reset:
    if ((GP4_GLOBAL(uint8_t, 0x007ad88e) & 0x80u) == 0u) {
        GP4_GLOBAL(uint8_t, 0x0066d7a4) = 0u;
        GP4_GLOBAL(uint16_t, 0x0066d7a6) = 0u;
        GP4_GLOBAL(uint8_t, 0x0066d7a6) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x0066d7a6) | 1u);
        GP4_GLOBAL(uint32_t, 0x00679bdc) = 0xbu;
        GP4_GLOBAL(uint32_t, 0x006f3a38) = 0xbu;
        GP4_GLOBAL(uint8_t, 0x009e8570) = 0xffu;
    }

keys:
    if (GP4_GLOBAL(uint8_t, 0x007c2e82) != 0xffu) {
        key_edge(static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00679d1a) & 2u), 0x08u, c);
        key_edge(static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00679d19) & 0x80u), 0x80u, c);
        key_edge(static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00679d19) & 0x40u), 0x40u, c);
        key_edge(static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00679d19) & 0x20u), 0x20u, c);
        key_edge(static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00679d1a) & 4u), 0x04u, c);
        key_edge(static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00679d1a) & 1u), 0x02u, c);
        c.ecx = (c.ecx & 0xffffff00u) | 0x21u;
        gp4::call_regs(0x00510e04, c);
        if ((c.eflags & gp4::ZF) == 0u) {
            GP4_GLOBAL(uint8_t, 0x00852df7) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00852df7) & 0xfeu);
            c.ecx |= 0x80u;
        } else if ((GP4_GLOBAL(uint8_t, 0x00852df7) & 1u) == 0u) {
            GP4_GLOBAL(uint8_t, 0x0066d7a6) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x0066d7a6) ^ 1u);
            GP4_GLOBAL(uint8_t, 0x00852df7) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x00852df7) | 1u);
            c.ecx &= 0xffffff00u;
        }
    }

tail:
    if (GP4_GLOBAL(uint8_t, 0x0066d7a6) != 0u) {
        if ((GP4_GLOBAL(uint8_t, 0x007ad88e) & 0x80u) != 0u
            && (GP4_GLOBAL(uint32_t, 0x00a53ad0) == 0u
                || GP4_GLOBAL(uint32_t, 0x00645950) == 1u)) {
            GP4_GLOBAL(uint8_t, 0x0088ff45) = 0xffu;
            GP4_GLOBAL(uint8_t, 0x007ad88e) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x007ad88e) & 0x7fu);
            GP4_GLOBAL(uint8_t, 0x006f3b7c) = 0xffu;
        } else {
            gp4::call_regs(0x00524b3d, c);
        }
    }
    if (GP4_GLOBAL(uint16_t, 0x0066d7a8) != 0u) {
        goto mode40;
    }
    c.esi = GP4_GLOBAL(uint32_t, 0x00679d30);
    body = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(c.esi));
    if ((GP4_FIELD(uint8_t, body, 0x7a) & 0x80u) != 0u) {
        goto mode40;
    }
    if ((GP4_FIELD(uint8_t, body, 0x7a) & 0x20u) == 0u) {
        goto fin;
    }
    gp4::call_regs(0x004080eb, c);
    if ((c.eflags & gp4::CF) != 0u) {
        goto mode40;
    }
    if ((GP4_FIELD(uint8_t, body, 0x7a) & 0x40u) != 0u) {
        goto mode40;
    }
    if ((GP4_GLOBAL(uint8_t, 0x0066d7a4) & 0x40u) == 0u
        && GP4_GLOBAL(uint8_t, 0x0066d7a4) > 1u) {
        goto fin;
    }
    GP4_GLOBAL(uint8_t, 0x0066d7a6) = 0u;
    GP4_GLOBAL(uint8_t, 0x0066d7a6) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x0066d7a6) | 4u);
    gp4::call_regs(0x00524b3d, c);
    if ((c.eflags & gp4::SF) == 0u) {
        goto fin;
    }
    goto mark;
mode40:
    GP4_GLOBAL(uint8_t, 0x0066d7a6) = 0u;
    GP4_GLOBAL(uint8_t, 0x0066d7a6) = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x0066d7a6) | 0x40u);
    gp4::call_regs(0x00524b3d, c);
    if ((c.eflags & gp4::SF) == 0u) {
        goto fin;
    }
mark:
    if (GP4_GLOBAL(uint16_t, 0x0066d7a8) == 0u) {
        GP4_GLOBAL(uint16_t, 0x0066d7a8) = 0x8001u;
        gp4::call_regs(0x00524c8c, c);
    }
fin:
    if (GP4_GLOBAL(uint8_t, 0x0066d7a4) > 1u) {
        gp4::call_regs(0x00524f38, c);
    }
    gp4::call_regs(0x005252cf, c);
    {
        const uint8_t pending = GP4_GLOBAL(uint8_t, 0x006f3b7a);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(pending, 0xffu));
        if (pending == 0xffu) {
            const uint8_t bit1 = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x0066d7a6) & 1u);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(bit1));
            if (bit1 == 0u) {
                gp4::Regs s = c;
                gp4::call_regs(0x0048caf0, s);
                c.eflags = s.eflags;
            }
        }
    }

    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x00524568, View_UpdatePerFrame_KeysAndRequests, "regs(ecx:u32, esi:rec[0x66fef0,0x41c,0..21]) -> (eax, ecx, edx, esi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=carbg_0066fef0+mode_00430c8e+cars_0066fef0+cars_004362a9+list_0066fe3c+cursor_006043fc+save_00510309+order_00418f8f+carno_0066ff6c+clock_0066d814+state_0062d1b4+mode_00874f0c+mode_00526020+ptrtab_00524fa4+ptrs_006f2f6c+ring_00525205+pos_00525073+key_00524a08+dw_00532d48+keys_008245a0+gate_00524f0f+ptr_00679d30+gate_00524f4b+state_0040f5f3+tabs_00525595+state_0044334d+lap_0043b482+scan_00409aec+objs_00524f38; gfields={0x00874f4c*10/8:ptr[0x40]:{*bytes, 0:u32[2..4096], 4:u32[2..300], 8:i32[2..65536], 0xc:i32[1..65536], 0x18:u32{=0xffffffff,0,1,0x100}}, 0x00874f50*10/8:u32{=0xffffffff,0,1}, 0x007ad869:u8{=0,1}, 0x007a8ea6:i32{=480,600,768,1200}, 0x007a8ea2:u32{=640,800,1024,1600}, 0x008751a8:i32{=-1,0,1,3,8}, 0x00954224:i32{=-1,0,5,0x20}, 0x007ad844:u8{=0,0xff}, 0x0088f6e1:u8{=0,1}, 0x007ad868:u8{=0,1}, 0x00679d30:u32{=0x66fef0,0x67030c,0x670728,0x670b44}, 0x00852d34:u32{=0,0x66fef0,0x67030c,0x670728,0x670b44}, 0x0066d820:u32{=0x66fef0,0x67030c,0x670728,0x670b44}, 0x00852d3c:u32{=0,0x66fef0,0x67030c,0x670728,0x670b44}, 0x00645950:u32{=1,2,3}, 0x00a53ad0:u32{=0,1}, 0x00645954:u32{=0,1}, 0x007c2e82:u8{=0,1,0xff}, 0x00679bdc:u32{=0,0xb}, 0x0066d7a4:u8{=0,1}, 0x00852d57:u8{=0,1}, 0x0066d7a8:u32{=0,1}, 0x009e8570:u8{=0,0xff,1}, 0x00852d5e:u8{=0,1}, 0x007ad88e:u8{=0,0x80,0xff}, 0x006f3b0c:i32[0..600000], 0x006f39a8:u32{=1}, 0x006f3c00:u8{=0xff}, 0x006f3ae0:u32[0..0x7fffffff]}; wall=1200")
