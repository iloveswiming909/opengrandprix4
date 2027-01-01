#include <gp4/gp4.h>
#include <gp4/flags.h>

// One menu frame with a network link: without the turn token send idle; with it poll the input devices
// and send one packet (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0054a894
void __cdecl NetLink_MenuFrame_SendInputOrIdle_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    if (GP4_GLOBAL(uint8_t, 0x007aafd3) >= 0xffu) {
        if (GP4_GLOBAL(uint8_t, 0x007aafd9) != 0xffu) {
            c.eax = (c.eax & 0xffffff00u) | 3u;
        } else {
            c.eax = (c.eax & 0xffff0000u) | 2u;
            if (GP4_GLOBAL(uint8_t, 0x007aafe0) == 0xffu) {
                c.eax = 1;
            } else if (GP4_GLOBAL(uint8_t, 0x007ab1a0) != 0xffu) {
                c.eax &= 0xffff0000u;
            }
            GP4_GLOBAL(uint16_t, 0x007a9476) = static_cast<uint16_t>(c.eax);

            bool polled = false;
            do {
                gp4::call_regs(0x0053c394, c);
                if (!(c.eflags & 1u)) {
                    polled = true;
                    break;
                }
                gp4::call_regs(0x005281fe, c);
                gp4::call_regs(0x00549e2c, c);
            } while (GP4_GLOBAL(uint16_t, 0x007a9476) != 0);

            if (!polled) {
                c.eax = (c.eax & 0xffffff00u) | 3u;
            } else {
                gp4::call_regs(0x0054b0c8, c);
                if (!(c.eflags & 1u) && (GP4_GLOBAL(uint8_t, 0x0082fd6a) & 1)) {
                    const uint16_t key = GP4_GLOBAL(uint16_t, 0x007ab00e);
                    c.eax = (c.eax & 0xffff0000u) | key;
                    if (key == 0x844d) {
                        if (GP4_GLOBAL(uint8_t, 0x0082fd6c) == 0) {
                            gp4::call_regs(0x0053c374, c);
                            gp4::call_regs(0x0054aa42, c);
                            gp4::call_regs(0x0054ac83, c);
                            goto done;
                        }
                        goto input;
                    }
                    if (key == 0x8452) {
                        if (GP4_GLOBAL(uint8_t, 0x0082fd6c) != 0) {
                            goto input;
                        }
                        if (GP4_GLOBAL(uint8_t, 0x007ab1a0) == 0xffu && GP4_GLOBAL(uint8_t, 0x007aafda) == 0 &&
                            GP4_GLOBAL(uint8_t, 0x007aafe0) != 0xffu) {
                            gp4::call_regs(0x0053c374, c);
                            gp4::call_regs(0x0054aa76, c);
                            gp4::call_regs(0x0054ac83, c);
                            goto done;
                        }
                    }
                    if (key == 0x8448 && GP4_GLOBAL(uint32_t, 0x0082fd34) != 0x008479aeu &&
                        GP4_GLOBAL(uint8_t, 0x0082fd6c) == 0) {
                        gp4::call_regs(0x0053c374, c);
                        c.eax = (c.eax & 0xffffff00u) | 0xbu;
                        gp4::call_regs(0x0054ac8b, c);
                        gp4::call_regs(0x0054a2c3, c);
                        c.eax = (c.eax & 0xffffff00u) | 0xffu;
                        gp4::call_regs(0x0054aab4, c);
                        gp4::call_regs(0x0054ac83, c);
                        goto done;
                    }
                }
            input:
                if (GP4_GLOBAL(uint8_t, 0x007aafe0) == 0xffu) {
                    c.eax = (c.eax & 0xffffff00u) | 3u;
                } else if (GP4_GLOBAL(uint8_t, 0x007ab1a0) != 0xffu) {
                    gp4::Regs saved = c;
                    gp4::call_regs(0x005016b0, c);
                    saved.eflags = c.eflags;
                    c = saved;
                    gp4::call_regs(0x0053c374, c);
                    c.eax = (c.eax & 0xffffff00u) | 3u;
                } else {
                    uint8_t* packet = GP4_ARRAY(uint8_t, 0x007a97b2);
                    c.edi = 0x007a97b2u;
                    const uint8_t joy = static_cast<uint8_t>(GP4_GLOBAL(uint8_t, 0x007aaffc) & 0x1f);
                    const uint8_t bits = static_cast<uint8_t>((GP4_GLOBAL(uint8_t, 0x0082fd6a) & 7) << 5);
                    packet[0] = static_cast<uint8_t>(joy | bits);
                    const uint32_t code = GP4_GLOBAL(uint32_t, 0x0082fd9c);
                    uint32_t x = GP4_GLOBAL(uint32_t, 0x0082fd94);
                    x &= 0xffff03ffu;
                    uint32_t y = GP4_GLOBAL(uint32_t, 0x0082fd98);
                    const uint8_t yHigh = static_cast<uint8_t>(((y >> 8) & 3) << 2);
                    y = (y & 0xffff00ffu) | (static_cast<uint32_t>(yHigh) << 8);
                    packet[1] = static_cast<uint8_t>(((code & 0xf) << 4) | ((x >> 8) & 0xff) | yHigh);
                    packet[2] = static_cast<uint8_t>(x);
                    packet[3] = static_cast<uint8_t>(y);
                    *reinterpret_cast<uint16_t*>(packet + 4) = GP4_GLOBAL(uint16_t, 0x007ab00e);
                    c.ebx = x;
                    c.edx = y;
                    c.eax = (code & 0xffff0000u) | 6u;
                }
            }
        }
        gp4::call_regs(0x0054ac8b, c);
    }
done:
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x007aafd3), 0xffu));
    *r = c;
}
GP4_IMPL(0x0054a894, NetLink_MenuFrame_SendInputOrIdle_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=state_0054b978+mode_007aafd3+keyq_008245c0+menu_0084300a+state_0053d9a6+mouse_0053c500+sel_0053d8c5+key_0053c600+ctl_007ab548+mask_005345c1+hot_0054ede8+tip_0054ee4f+pool_00538a24+hover_0054ec8b+list_00549db9+pool_00549db9+surfcopy_00549d55; gfields={0x00b1c8c8:u32{=1,2}, 0x0082fd34:u32{=0,0xa38000}, 0x0082fd49:u8{=0}, 0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007aafd9:u8{=0xff,0xff,0xff,0}, 0x007aafe0:u8{=0xff,0,0}, 0x007ab1a0:u8{=0xff,0xff,0}, 0x007aafda:u8{=0,0,1}, 0x0082fd6a:u8{=1,0xff,3,4}, 0x0082fd6c:u8{=0,0,1}, 0x0082fd6b:u8{=7},0x007ab00e:u16{=0x8452,0x8452,0x8448,0x1234}, 0x008331d8:i32{=-1,0}, 0x008331e0:u32[0..0x3ff], 0x008331e4:u32[0..0x3ff], 0x00833190:i32{=-1,0}, 0x00833198:u32[0..0x3ff], 0x0083319c:u32[0..0x3ff], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0,0,0x1234}}; corr={0x007ab00e:const_if_nonzero[0x00b2cf04,0x844d,2], 0x0082fd6c:const_if_nonzero[0x00b2cf04,1,1]}; wall=3600")
