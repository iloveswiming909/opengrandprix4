#include <gp4/gp4.h>

#define g_bFileInfo_Valid GP4_GLOBAL(uint8_t, 0x00826d15)
#define g_dwFileInfo_ErrorTextId GP4_GLOBAL(uint32_t, 0x00826d16)
#define g_abFileIO_FileHeader_0x20 GP4_GLOBAL(uint32_t, 0x00826d25)
#define g_bFileIO_FileHeaderTypeByte GP4_GLOBAL(uint8_t, 0x00826d29)
#define g_abFileIO_FileHeaderInfo_27 GP4_ARRAY(uint8_t, 0x00826d2a)
#define g_nFileInfo_Left GP4_GLOBAL(uint32_t, 0x00826e2e)
#define g_nFileInfo_LineY GP4_GLOBAL(uint32_t, 0x00826e32)
#define g_nFileInfo_Right GP4_GLOBAL(uint32_t, 0x00826e36)
#define g_nFileInfo_Bottom GP4_GLOBAL(uint32_t, 0x00826e3a)

// Jump table of the per-type case bodies, indexed by file type (clamped to 0x13).
#define FILEINFO_TYPE_BODIES GP4_ARRAY(const uint32_t, 0x0052ee00)

// al = *esi++ (lodsb)
static inline uint8_t NextHeaderByte(gp4::Regs* r) {
    const uint8_t value = *reinterpret_cast<const uint8_t*>(r->esi);
    r->esi += 1;
    r->eax = (r->eax & 0xffffff00u) | value;
    return value;
}

static inline void PrintText(gp4::Regs* r, uint32_t textId) {
    r->esi = textId;
    gp4::call_regs(0x0054d1a2, *r);
}

// Draws the file dialog's information panel inside the rectangle at esi.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052ece5
void __cdecl FileDlg_DrawFileInfoPanel_ESI(gp4::Regs* r) {
    gp4::stdcall_<0x004fd700, void>(r->esi);
    const uint16_t* rect = reinterpret_cast<const uint16_t*>(r->esi);
    r->ebx = rect[2];
    r->eax = rect[3];
    r->ebp = rect[4];
    r->ecx = rect[5];
    gp4::call_regs(0x00549db9, *r);
    gp4::call_regs(0x0054a1d7, *r);
    g_nFileInfo_Left = r->ebx;
    g_nFileInfo_LineY = r->eax;
    g_nFileInfo_Right = r->ebp;
    g_nFileInfo_Bottom = r->ecx;
    gp4::call_regs(0x0054cb7e, *r);
    r->eax = 0;
    gp4::call_regs(0x0054cb71, *r);
    r->eax = 0x3ff;
    gp4::call_regs(0x0054cc96, *r);

    if (g_bFileInfo_Valid != 0xff) {
        r->esi = g_dwFileInfo_ErrorTextId;
        gp4::call_regs(0x0054d1a2, *r);
    } else {
        gp4::call_regs(0x0052ef44, *r);
        gp4::call_regs(0x0052f06d, *r);
        r->eax = g_bFileIO_FileHeaderTypeByte;
        if (r->eax != 0x20) {
            bool foreign = g_abFileIO_FileHeader_0x20 == 0x742cb2cf;
            if (!foreign && g_abFileIO_FileHeader_0x20 != 0xabadfeed) {
                const uint8_t kind = static_cast<uint8_t>(g_bFileIO_FileHeaderTypeByte & 0x3f);
                r->eax = kind;
                foreign = kind != 0x20 && kind != 2 && kind != 0x10 && kind != 0x11 && kind != 0xd;
            }
            if (foreign) {
                gp4::call_regs(0x0052f1f0, *r);
                PrintText(r, 0xb1f);
                gp4::call_regs(0x0052f1f0, *r);
                PrintText(r, 0xb20);
                gp4::call_regs(0x0052f1f0, *r);
                PrintText(r, 0xb21);
                gp4::call_regs(0x0052f1f0, *r);
            } else {
                gp4::call_regs(0x0052f1f0, *r);
                r->esi = (g_bFileIO_FileHeaderTypeByte & 0x7f) + 0x257;
                gp4::call_regs(0x0054d1ad, *r);
                r->ecx = 0x40;
                gp4::call_regs(0x0052f1c5, *r);
                gp4::call_regs(0x0052f1f0, *r);
                r->esi = reinterpret_cast<uint32_t>(&g_abFileIO_FileHeaderInfo_27[0]);
                r->ecx = 0x1b;
                r->eax = g_bFileIO_FileHeaderTypeByte & 0x7f;
                if (r->eax != 0x20) {
                    const uint32_t type = r->eax < 0x14 ? r->eax : 0x13;
                    r->eax = 0x0052ee00 + type * 4;
                    switch (FILEINFO_TYPE_BODIES[type]) {
                    case 0x0052ee64:  // track
                    case 0x0052eed9:
                    case 0x0052eee0:
                        gp4::call_regs(0x0052f092, *r);
                        break;
                    case 0x0052ee73:  // track, session
                        gp4::call_regs(0x0052f092, *r);
                        if (NextHeaderByte(r) == 0xff) {
                            gp4::call_regs(0x0052f0c6, *r);
                        }
                        break;
                    case 0x0052ee8b:  // track, players, session, laps, leader
                        gp4::call_regs(0x0052f092, *r);
                        gp4::call_regs(0x0052f1f0, *r);
                        gp4::call_regs(0x0052f14c, *r);
                        if (NextHeaderByte(r) == 0xff) {
                            gp4::call_regs(0x0052f0c6, *r);
                            gp4::call_regs(0x0052f114, *r);
                            gp4::call_regs(0x0052f1a5, *r);
                        }
                        break;
                    case 0x0052eeb4:  // as above, with the linked players' counts
                        gp4::call_regs(0x0052f092, *r);
                        gp4::call_regs(0x0052f1f0, *r);
                        gp4::call_regs(0x0052f16c, *r);
                        if (NextHeaderByte(r) == 0xff) {
                            gp4::call_regs(0x0052f0c6, *r);
                            gp4::call_regs(0x0052f114, *r);
                            gp4::call_regs(0x0052f1a5, *r);
                        }
                        break;
                    default:  // the other bodies print nothing more
                        break;
                    }
                }
            }
        }
    }

    gp4::cdecl_<0x004fd770, void>();
    r->eax = 0x7fff;
    gp4::call_regs(0x0054cc96, *r);
    r->eax = 1;
    gp4::call_regs(0x0054cb71, *r);
}
GP4_IMPL(0x0052ece5, FileDlg_DrawFileInfoPanel_ESI, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x40]:{*bytes, 0xc:u8{0,1,2,3}}, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=list_00549db9+script_0054d798+textout_0054d211+script_all_00835846+log_004fd730+tab_00835846+lim_0052f1f0; gfields={0x00aa2d38:u32{=0}, 0x00aa2e50*0x40/1:u8{=0x41,0x42,0x20,0x14,0x0a,0}, 0x00aa3574:u32[0..3], 0x009ed8d0:u8{=0,1,2,3}, 0x009ed8d1*3/1:u8{=0}, 0x00b2dd0c:ptr[0x2800]:bytes, 0x00b3d52c*4/4:ptr[0x80]:{0:ptr[0x80]:{0x5c:u32{=0x005cada0}}, 0x30:i32{=0,1}}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=3,3,5}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00826d15:u8{0xff,0xff,0xff,0}, 0x00826d16:u32[0..7], 0x00abc07c:u32{=0}, 0x008361a2*33/4:ptr[0x40]:u8{0,0x20,0x41,0x42,0x7f}, 0x008384c2*3/4:ptr[0x40]:u8{0,0x20,0x41,0x42,0x7f},0x00826d25:u32{0xabadfeed,0xabadfeed,0x742cb2cf,0}, 0x00826d29:u8{=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,31,32,160,130,145,13,13}, 0x00826d2a*27/1:u8{0,1,2,3,0xff,0xff,0xff,0xff}}")
