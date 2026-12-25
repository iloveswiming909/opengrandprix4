#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bMusicVolumePct GP4_GLOBAL(uint8_t, 0x007ab184)
#define g_bMenu_RedrawAllItems GP4_GLOBAL(uint8_t, 0x0081e4fb)
#define g_nSelectedDriveListIndex GP4_GLOBAL(uint32_t, 0x00824712)
#define g_dwListBufEnd GP4_GLOBAL(uint32_t, 0x00826b70)
#define g_pListBufWrite GP4_GLOBAL(uint8_t*, 0x00826b74)
#define g_dwFindHandle GP4_GLOBAL(uint32_t, 0x00826cca)

static uint32_t driveType(uint32_t letter) {
    uint32_t i = (letter - 0x61u) & 0xffu;
    if (i > 0x19u) i = 0x19u;
    return GP4_ARRAY(const uint8_t, 0x0081ea08)[i];
}

// Rebuilds the file dialog's entry list from the current folder (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052e58f
void __cdecl FileDlg_ScanCurrentFolderIntoList(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0052e4a4, c);
    gp4::call_regs(0x0053ee6e, c);

    c.eax = (c.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x0081e7f2);
    gp4::call_regs(0x0054d755, c);
    uint32_t idx = (c.eax - 0x61u) & 0xffu;
    if (idx > 0x19u) idx = 0x19u;
    const uint8_t type = GP4_ARRAY(const uint8_t, 0x0081ea08)[idx];
    c.eax = (idx & 0xffffff00u) | type;

    bool scanned = false;
    if (type != 0) {
        if (g_bMusicVolumePct != 0) {
            if (type == 2) {
                gp4::call_regs(0x005ae9a0, c);
                gp4::call_regs(0x005ae990, c);
            } else {
                gp4::call_regs(0x005ae990, c);
            }
        }
        c.eax = gp4::stdcall_<0x005a48a6, uint32_t>(GP4_ARRAY(const char, 0x0081e7f2));
        if (c.eax == 1u) {
            scanned = true;
            uint8_t* out = g_pListBufWrite;
            c.edi = reinterpret_cast<uint32_t>(out);
            g_dwFindHandle = 0xffffffffu;
            uint8_t* const findData = GP4_ARRAY(uint8_t, 0x00826b7c);
            c.eax = gp4::stdcall_<0x005a48dc, uint32_t>(GP4_ARRAY(const char, 0x00826b78), findData);
            if (c.eax != 0xffffffffu) {
                g_dwFindHandle = c.eax;
                c.esi = reinterpret_cast<uint32_t>(findData);
                do {
                    c.esi = reinterpret_cast<uint32_t>(findData);
                    uint8_t entryType = 0;
                    if (*reinterpret_cast<uint32_t*>(findData) & 0x10u) {
                        if (findData[0x2c] != '.') entryType = 2;
                    } else if ((*reinterpret_cast<uint32_t*>(findData) & 0x106u) == 0) {
                        gp4::call_regs(0x0052e7ac, c);
                        if ((c.eflags & 1u) == 0) entryType = 3;
                    }
                    if (entryType != 0) {
                        c.eax = (c.eax & 0xffffff00u) | entryType;
                        uint8_t* const list = GP4_ARRAY(uint8_t, 0x00824b60);
                        uint32_t* const count = reinterpret_cast<uint32_t*>(list + 4);
                        c.ebx = 0x00824b60u;
                        if (*count < 0x800u) {
                            c.ebx += 0xcu + *count * 4u;
                            const uint32_t n = *count;
                            ++*count;
                            *reinterpret_cast<uint8_t**>(list + 0xc + n * 4) = out;
                            *out++ = entryType;
                            const uint8_t* src = findData + 0x2c;
                            int left = 0x104;
                            uint8_t ch;
                            do {
                                ch = *src++;
                                *out++ = ch;
                            } while (--left != 0 && ch != 0);
                            c.esi = reinterpret_cast<uint32_t>(src);
                            c.ecx = static_cast<uint32_t>(left);
                            c.eax = (c.eax & 0xffffff00u) | ch;
                        }
                    }
                    c.eax = reinterpret_cast<uint32_t>(out) + 0x105u;
                    if (c.eax > g_dwListBufEnd) break;
                    c.eax = gp4::stdcall_<0x005a490c, uint32_t>(g_dwFindHandle, findData);
                } while (c.eax == 1u);
            }
            g_pListBufWrite = out;
            c.edi = reinterpret_cast<uint32_t>(out);
            c.ebx = 0x00824b60u;
            gp4::call_regs(0x0052f506, c);
            uint8_t* const list = GP4_ARRAY(uint8_t, 0x00824b60);
            gp4::stdcall_<0x004fe030, void>(*reinterpret_cast<uint32_t*>(list + 4), list + 0xc);
        }
    }

    if (!scanned) {
        uint8_t letter = 'c';
        for (;;) {
            const uint8_t cur = letter;
            ++letter;
            c.eax = (c.eax & 0xffffff00u) | cur;
            c.ebx = (c.ebx & 0xffffff00u) | letter;
            if (letter == 'z') break;
            uint32_t i = (static_cast<uint32_t>(cur) - 0x61u) & 0xffu;
            if (i > 0x19u) i = 0x19u;
            const uint8_t t = GP4_ARRAY(const uint8_t, 0x0081ea08)[i];
            c.eax = (i & 0xffffff00u) | t;
            if (t == 0) continue;

            const gp4::Regs saved = c;
            g_nSelectedDriveListIndex = (static_cast<uint32_t>(letter) - 2u - 0x61u) & 0xffu;
            c.ebx = g_nSelectedDriveListIndex;
            c.eax = g_nSelectedDriveListIndex;
            gp4::call_regs(0x0052f408, c);
            GP4_GLOBAL(uint8_t, 0x00826e3f) = static_cast<uint8_t>(c.eax);
            c.eax = (c.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x0081e7f2);
            gp4::call_regs(0x0052f44d, c);
            c.eax = (c.eax & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x00826e3f);
            gp4::call_regs(0x0052f4b8, c);
            uint32_t node = 0x00845192u;
            for (int k = 0xd; k != 0; --k) node = *reinterpret_cast<const uint32_t*>(node);
            c.esi = node;
            c.ecx = 0;
            c.eax = g_nSelectedDriveListIndex;
            gp4::call_regs(0x0052d5f8, c);
            g_bMenu_RedrawAllItems = 0xff;
            c = saved;
            gp4::call_regs(0x0053ee5c, c);
            c.esi = 0x00826d46u;
            gp4::call_regs(0x0053c8c8, c);
            break;
        }
    }

    if (g_dwFindHandle != 0xffffffffu) {
        c.eax = gp4::stdcall_<0x005a4948, uint32_t>(g_dwFindHandle);
        g_dwFindHandle = 0xffffffffu;
    }
    gp4::call_regs(0x0053ee5c, c);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x0052e58f, FileDlg_ScanCurrentFolderIntoList, "regs() -> (eax, ebx, ecx, edx, esi, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846; gfields={0x00826d11:ptr[0x80]:{0x44:i32{=-100,0,0x20}, 0x48:i32{=0x20,100,200}, 0x53:u8{=0,0xff}, 0x54:u8{=0,0xff}, 0x56:u8{=0,0xff}}, 0x00826cd6:u8{=0,0xff}, 0x00826cd2:u32{=0,1,3}, 0x00826dbe*32/1:u8{=0x3f,0x3f,0x3f,0x74},0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00826b6c:ptr[0x4000]:bytes, 0x007ab184:u8{=0,1}, 0x0081ea08*26/1:u8{=0,0,1,2,3}, 0x0081e7f2:u8{=0x43,0x63,0x64,0x7a,0x30}, 0x00845192:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[0x40]:{*bytes, 0:u32{=0}, 0xe:ptr[8]:bytes, 0x16:u32{=0x53b297,0x53ddba}, 0x1e:u8{=0,1}, 0x1f:u8{=0,0x40}, 0x26:ptr[16]:bytes}}}}}}}}}}}}}}; emu=skip:win32 PeekMessageA")
