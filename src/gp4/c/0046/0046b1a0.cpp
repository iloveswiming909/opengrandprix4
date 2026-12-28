#include <gp4/gp4.h>

#define DAT_00a05c28 GP4_GLOBAL(uint32_t, 0x00a05c28)
#define DAT_00a05c30 GP4_GLOBAL(uint32_t, 0x00a05c30)
#define DAT_00a05c38 GP4_GLOBAL(uint32_t, 0x00a05c38)

// When the wad flag at 0x00a05c28 is set, the name's part after its last backslash is compared
// against the 19-entry string table at 0x0063f740; a hit clears the wad flag and bumps the
// counter at 0x00a05c30. While that counter is zero the name is first offered to the wad index
// (0x0046b5c0); on failure - and always when the wad flag is clear - the file is opened from
// disk (fopen 0x005dc713) and, when the log stream at 0x00a05c38 is set, the name is logged.
// Callers read eax, ecx and edx, so the CRT callees run through one carried register file and
// their leftover registers are returned.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046b1a0
void __cdecl File_OpenFromWadOrDisk(gp4::Regs* r, const char* name, const char* mode) {
    gp4::Regs c = *r;
    char buf[0x400];
    uint32_t result;
    if (DAT_00a05c28 != 0) {
        const char* const* entry = GP4_ARRAY(const char*, 0x0063f740);
        const char* const* end = GP4_ARRAY(const char*, 0x0063f78c);
        for (; entry < end; ++entry) {
            uint32_t sa[2];
            sa[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
            sa[1] = 0x5c;
            gp4::call_regs_cdecl(0x005db3d0, c, sa);  // strrchr(name, '\\')
            const char* slash = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.eax));
            if (slash == nullptr) {
                continue;
            }
            c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(*entry));
            uint32_t ca[2];
            ca[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slash + 1));
            ca[1] = c.ecx;
            gp4::call_regs_cdecl(0x005dc930, c, ca);  // strcasecmp(slash + 1, table entry)
            if (c.eax == 0) {
                const uint32_t counter = DAT_00a05c30;
                DAT_00a05c28 = 0;
                DAT_00a05c30 = counter + 1;
                break;
            }
        }
        if (DAT_00a05c30 == 0) {
            uint32_t wa[2];
            wa[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
            wa[1] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mode));
            gp4::call_regs_stdcall(0x0046b5c0, c, wa);  // wad index open
            result = c.eax;
            uint32_t s1[3];
            s1[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
            s1[1] = 0x0063f8d4;
            s1[2] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
            gp4::call_regs_cdecl(0x005db088, c, s1);  // sprintf(buf, "%s\r\n", name)
            if (result != 0) {
                r->eax = result;
                r->ecx = c.ecx;
                r->edx = c.edx;
                return;
            }
        }
    }
    uint32_t fa[2];
    fa[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
    fa[1] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mode));
    gp4::call_regs_cdecl(0x005dc713, c, fa);  // fopen(name, mode)
    result = c.eax;
    if (result != 0 && DAT_00a05c38 != 0) {
        uint32_t s2[3];
        s2[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
        s2[1] = 0x0063f8cc;
        s2[2] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
        gp4::call_regs_cdecl(0x005db088, c, s2);  // sprintf(buf, "%s\r\r\n", name)
        c.edx = DAT_00a05c38;
        uint32_t fi[3];
        fi[0] = DAT_00a05c38;
        fi[1] = 0x0063e910;
        fi[2] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buf));
        gp4::call_regs_cdecl(0x005dca51, c, fi);  // fprintf(log, fmt, buf)
    }
    r->eax = result;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0046b1a0, File_OpenFromWadOrDisk, "regs(arg0:ptr[0x40]:{0:u8{0x41,0x42,0x5c},1:u8{0x41,0x42,0x5c,0x00},2:u8{0x41,0x42,0x5c,0x00},3:u8{0x41,0x42,0x5c,0x00}}, arg1:u32{=0x0063ea60,0x0063f5ac,0x0642dcc,0x0642dd0}) -> (eax, ecx, edx); pop=8; gfields={0x00a05c28:u32{=0,1}, 0x00a05c30:u32{=0,1,2}, 0x00a05c38:u32{=0,0x9edc80}, 0x00a05c2c:i32[0..3], 0x00a03a18:u32{=0x9edc80}, 0x00a03608:u32{=2,3,4}, 0x00a03612*8/1:u8{=65,66,0}, 0x00a03a1c:u32{=0}, 0x00a03a20:ptr[0x400]:{0*3/0x88:u8{=65,66,0}, 0x80*3/0x88:u32{=0,0xffffffff}}, 0x00a05c3c:u32{=0,1,2,3,4}}")
