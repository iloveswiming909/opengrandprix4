#include <gp4/gp4.h>

// Routes one drawn text line for the console/diagnostic feed: when the capture index 0x00669ed8 is
// armed (!= -1) the line is appended to the capture buffer 0x00aa2e50 (with a newline first when the
// row key 0x00aa2d48 changes). Otherwise it dispatches on the kind the session layer reports for the
// row id 0x00aa357c (0x005b4ce0): kind 15 maintains the per-row value queue 0x00aa3550 (reset when the
// row changes, growing slot 0x00aa3588 toward the high-water row key 0x00aa3594) and registers it with
// 0x005b4620; kind 10 pushes every id of the row's list whose own kind is 3; kind 3 pushes the row's
// keyed text (with the one-shot 0x00669e58 == 1 latch and the append mode extending 0x00aa2d50 and
// re-terminating it with the word 0x00643550). eax at return is whatever the tail work left, as the
// callers' cf read proves the dead paths harmless.
// FUNCTION: GP4 0x004fd820
int __stdcall Console_RouteTextLine(const char* text, int32_t value, uint32_t rowKey) {
    char buf[0x200];
    uint32_t eaxOut;
    if (GP4_GLOBAL(int32_t, 0x00abc07c) == 0) {
        return 0;
    }
    int32_t index = GP4_GLOBAL(int32_t, 0x00669ed8);
    if (index != -1) {
        if (GP4_GLOBAL(int32_t, 0x00aa2d48) != (int32_t)rowKey && index > 0) {
            GP4_ARRAY(uint8_t, 0x00aa2e50)[index] = 0x0a;
            index++;
            GP4_GLOBAL(int32_t, 0x00669ed8) = index;
        }
        GP4_GLOBAL(int32_t, 0x00aa2d48) = (int32_t)rowKey;
        const char* src = text;
        char ch;
        do {
            ch = *src;
            GP4_ARRAY(char, 0x00aa2e50)[index + (int32_t)(src - text)] = ch;
            src++;
        } while (ch != '\0');
        index += (int32_t)(src - text) - 1;
        GP4_GLOBAL(int32_t, 0x00669ed8) = index;
        return 0;
    }
    int32_t key = GP4_GLOBAL(int32_t, 0x00aa357c);
    if (key == 0 || key == -1 || key > 0xffff) {
        return key;
    }
    gp4::stdcall_<0x004fdd40, void>(text, buf, 0x100, 0);
    uint32_t kind;
    {
        gp4::Regs c{};
        c.eax = (uint32_t)(uintptr_t)text & 0xffffff00u;
        const uint32_t a[1] = {(uint32_t)key};
        gp4::call_regs_cdecl(0x005b4ce0, c, a);
        kind = c.eax;
    }
    if (kind == 0xf) {
        int32_t key2 = GP4_GLOBAL(int32_t, 0x00aa357c);
        switch (key2) {
        case 0x14de: case 0x12d0: case 0x16bb: case 0x8b6: case 0xeb8: case 0x8bf: case 0x1533:
        case 0x1544: case 0x8c4: case 0x10db: case 0xec3: case 0x8c5: case 0xec4: case 0x15e1:
            eaxOut = kind;
            goto rowdone;
        default:
            break;
        }
        if (GP4_GLOBAL(int32_t, 0x00aa3584) != key2) {
            GP4_GLOBAL(int32_t, 0x00aa3550) = 0;
            GP4_GLOBAL(int32_t, 0x00aa3554) = 0;
            GP4_GLOBAL(int32_t, 0x00aa3558) = 0;
            GP4_GLOBAL(int32_t, 0x00aa355c) = 0;
            GP4_GLOBAL(int32_t, 0x00aa3560) = 0;
            GP4_GLOBAL(int32_t, 0x00aa3588) = 0;
            GP4_GLOBAL(int32_t, 0x00aa358c) = 0;
            GP4_GLOBAL(int32_t, 0x00aa3594) = (int32_t)rowKey;
            {
                gp4::Regs c{};
                c.eax = 0;
                const uint32_t a[1] = {(uint32_t)key2};
                gp4::call_regs_cdecl(0x005b4650, c, a);
            }
            key2 = GP4_GLOBAL(int32_t, 0x00aa357c);
        }
        int32_t esi_v, count, idx;
        if (rowKey > (uint32_t)GP4_GLOBAL(int32_t, 0x00aa3594)) {
            GP4_GLOBAL(int32_t, 0x00aa3594) = (int32_t)rowKey;
            esi_v = GP4_GLOBAL(int32_t, 0x00aa3588);
            if (esi_v == 0) {
                count = GP4_GLOBAL(int32_t, 0x00aa358c);
                idx = 0;
                esi_v = 1;
                GP4_GLOBAL(int32_t, 0x00aa3590) = count;
                GP4_GLOBAL(int32_t, 0x00aa358c) = 0;
                GP4_GLOBAL(int32_t, 0x00aa3588) = 1;
            } else {
                count = GP4_GLOBAL(int32_t, 0x00aa3590);
                idx = 0;
                esi_v++;
                GP4_GLOBAL(int32_t, 0x00aa358c) = 0;
                GP4_GLOBAL(int32_t, 0x00aa3588) = esi_v;
            }
        } else {
            esi_v = GP4_GLOBAL(int32_t, 0x00aa3588);
            idx = GP4_GLOBAL(int32_t, 0x00aa358c);
            count = GP4_GLOBAL(int32_t, 0x00aa3590);
        }
        if (esi_v == 0) {
            GP4_ARRAY(int32_t, 0x00aa3550)[idx] = value;
        } else {
            idx = 0;
            GP4_GLOBAL(int32_t, 0x00aa358c) = 0;
            if (count <= 0) {
                idx = count - 1;
                GP4_GLOBAL(int32_t, 0x00aa358c) = idx;
            } else {
                while (GP4_ARRAY(int32_t, 0x00aa3550)[idx] != value) {
                    idx++;
                    if (idx >= count) {
                        GP4_GLOBAL(int32_t, 0x00aa358c) = count;
                        idx = count - 1;
                        GP4_GLOBAL(int32_t, 0x00aa358c) = idx;
                        goto queued;
                    }
                }
                GP4_GLOBAL(int32_t, 0x00aa358c) = idx;
                if (idx >= count) {
                    idx = count - 1;
                    GP4_GLOBAL(int32_t, 0x00aa358c) = idx;
                }
            }
        }
    queued:
        if (GP4_GLOBAL(int32_t, 0x00aa3580) != 0) {
            gp4::Regs c{};
            c.eax = (uint32_t)idx;
            c.edx = (uint32_t)key2;
            const uint32_t a[3] = {(uint32_t)key2, (uint32_t)esi_v,
                                   (uint32_t)GP4_GLOBAL(int32_t, 0x00aa3580) | 0xff000000u};
            gp4::call_regs_cdecl(0x005b4e30, c, a);
            key2 = GP4_GLOBAL(int32_t, 0x00aa357c);
            esi_v = GP4_GLOBAL(int32_t, 0x00aa3588);
            idx = GP4_GLOBAL(int32_t, 0x00aa358c);
            GP4_GLOBAL(int32_t, 0x00aa3580) = 0;
        }
        GP4_GLOBAL(int32_t, 0x00aa358c) = idx + 1;
        {
            gp4::Regs c{};
            c.eax = (uint32_t)(uintptr_t)buf;
            const uint32_t a[4] = {(uint32_t)key2, (uint32_t)esi_v, (uint32_t)idx,
                                   (uint32_t)(uintptr_t)buf};
            gp4::call_regs_cdecl(0x005b4620, c, a);
            eaxOut = c.eax;
        }
        goto rowdone;
    }
    if (kind == 0xa) {
        int32_t* p = gp4::cdecl_<0x005b4d40, int32_t*>(GP4_GLOBAL(int32_t, 0x00aa357c));
        eaxOut = (uint32_t)*p;
        while (eaxOut != 0) {
            if (gp4::cdecl_<0x005b4d60, uint32_t>((int32_t)eaxOut) == 3) {
                gp4::Regs c{};
                c.eax = (uint32_t)*p;
                const uint32_t a[2] = {(uint32_t)*p, (uint32_t)(uintptr_t)buf};
                gp4::call_regs_cdecl(0x005b4b50, c, a);
                eaxOut = c.eax;
            }
            p++;
            eaxOut = (uint32_t)*p;
        }
        goto rowdone;
    }
    if (kind == 3) {
        int32_t key2 = GP4_GLOBAL(int32_t, 0x00aa357c);
        if (key2 == 0x29c) {
            uint32_t slot = GP4_ARRAY(uint32_t, 0x00669e60)[GP4_GLOBAL(int32_t, 0x00aa3564)];
            {
                gp4::Regs c{};
                c.eax = slot;
                const uint32_t a[2] = {slot, (uint32_t)(uintptr_t)buf};
                gp4::call_regs_cdecl(0x005b4b50, c, a);
                eaxOut = c.eax;
            }
            key2 = GP4_GLOBAL(int32_t, 0x00aa357c);
            GP4_GLOBAL(int32_t, 0x00aa3564) = GP4_GLOBAL(int32_t, 0x00aa3564) + 1;
            eaxOut = (uint32_t)GP4_GLOBAL(int32_t, 0x00aa3564);
        } else {
            GP4_GLOBAL(int32_t, 0x00aa3564) = 0;
            eaxOut = kind;
        }
        if (key2 == 0x165b) {
            gp4::Regs c{};
            c.eax = eaxOut;
            const uint32_t a[2] = {0x2adu, (uint32_t)(uintptr_t)buf};
            gp4::call_regs_cdecl(0x005b4b50, c, a);
            eaxOut = c.eax;
            key2 = GP4_GLOBAL(int32_t, 0x00aa357c);
        }
        if (key2 == 0x829) {
            goto rowdone;
        }
        if (GP4_GLOBAL(uint32_t, 0x0082fd34) == 0x852837u && GP4_GLOBAL(int32_t, 0x00669e58) != -1) {
            if (GP4_GLOBAL(int32_t, 0x00669e58) == 1) {
                int32_t* p = gp4::cdecl_<0x005b4d40, int32_t*>(key2);
                eaxOut = (uint32_t)*p;
                if (eaxOut != 0) {
                    gp4::Regs c{};
                    c.eax = eaxOut;
                    const uint32_t a[2] = {eaxOut, (uint32_t)(uintptr_t)GP4_ARRAY(char, 0x00aa2d50)};
                    gp4::call_regs_cdecl(0x005b4b50, c, a);
                    eaxOut = c.eax;
                }
                GP4_GLOBAL(int32_t, 0x00669e58) = -1;
                GP4_GLOBAL(uint8_t, 0x00aa2d50) = 0;
            } else if (buf[0] != '\0') {
                GP4_GLOBAL(int32_t, 0x00aa3584) = key2;
                char* dst = GP4_ARRAY(char, 0x00aa2d50);
                while (*dst != '\0') {
                    dst++;
                }
                const char* src = buf;
                char ch;
                do {
                    ch = *src;
                    *dst = ch;
                    dst++;
                    src++;
                } while (ch != '\0');
                *reinterpret_cast<uint16_t*>(dst - 1) = GP4_GLOBAL(uint16_t, 0x00643550);
                return (int32_t)(uint16_t)GP4_GLOBAL(uint16_t, 0x00643550);
            } else {
                /* latch != 1 and empty buf: falls to epilogue with eax = latch value */
                eaxOut = (uint32_t)GP4_GLOBAL(int32_t, 0x00669e58);
            }
        } else {
            int32_t* p = gp4::cdecl_<0x005b4d40, int32_t*>(key2);
            eaxOut = (uint32_t)*p;
            if (eaxOut != 0) {
                gp4::Regs c{};
                c.eax = eaxOut;
                const uint32_t a[2] = {eaxOut, (uint32_t)(uintptr_t)buf};
                gp4::call_regs_cdecl(0x005b4b50, c, a);
                eaxOut = c.eax;
            }
        }
        goto rowdone;
    }
    eaxOut = kind;
rowdone:
    GP4_GLOBAL(int32_t, 0x00aa3584) = GP4_GLOBAL(int32_t, 0x00aa357c);
    return (int)eaxOut;
}
GP4_IMPL(0x004fd820, Console_RouteTextLine, "stdcall(ptr[0x100]:u8{=0,0x0a,0x14,0x15,0x16,0x1f,0x20,0x41,0x42,0x61,0x7f}, i32{=0,1,7,305419896}, i32{=0,1,5,256,-1,-1}) -> i32; cases=1500; globals=fuzz:i32; gfields={0x00abc07c:u32{=0,1,1}, 0x00669ed8:i32{=-1,-1,-1,0,0,1,2,7,64,159}, 0x00aa357c:i32{=-1,-1,0,131072,668,668,5723,5723,2089,2089,5342,5342,4816,4816,5819,5819,2230,2230,3768,3768,2239,2239,5427,5427,5444,5444,2244,2244,4315,4315,3779,3779,2245,2245,3780,3780,5601,5601,65,65,7,7,3,3}, 0x00aa3584:i32{=668,668,5723,5723,2089,65,7,3,0,5342}, 0x00aa3580:u32{=0,1,1}, 0x00aa3588:i32{=0,0,1,2,5}, 0x00aa358c:i32{=-1,1,2,2,5,15}, 0x00aa3590:i32{=-1,1,2,2,5,20}, 0x00aa3594:i32{=0,0,1,-1,0x100}, 0x00aa3564:i32[0..8], 0x00669e58:i32{=-1,0,1,2}, 0x0082fd34:u32{=0,1,8726583,8726583}, 0x00643550:u16, 0x00aa2d48:i32{=0,1,7}, 0x00aa2d50*0x40/1:u8{=0,0x20,0x41,0x42}, 0x00aa3550*5/4:i32{=0,1,5,256,-1,305419896}, 0x00669e60*8/4:i32[1..56], 0x00b2dd0c:nptr[0x2800]:{0*0xa00/4:i32{=0}}, 0x00b36b0c*8/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3ab10:i32[0..40], 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=3,4,5,0xa,0xf}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:nptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b3d52c*8/4:nptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0,1,3,0xa,0xa,0xf,0x11}, 0x3c4:i32{=-2}}, 0x00b3d630*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=3,3,0xa,0xf}, 0x3c4:i32{=-2}}, 0x00b3df9c*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=3,3,0xa,0xf}, 0x3c4:i32{=-2}}, 0x00b42e98*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=3,3,0xa,0xf}, 0x3c4:i32{=-2}}, 0x00b3f5d0*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=3,3,0xa,0xf}, 0x3c4:i32{=-2}}, 0x00b428a4*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b4206c*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b43018*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b3f804*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b4100c*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b3f828*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b429f8*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b42a3c*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b3f83c*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b41898*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b41038*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b3f840*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b4103c*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}, 0x00b42cb0*1/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x0046b3c0}}, 0x30:i32{=0xf,0xf,0xa,3}, 0x3c4:i32{=-2}}}")
