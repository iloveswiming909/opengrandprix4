#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwJamLoad_BufStart GP4_GLOBAL(uint32_t, 0x006975d4)
#define g_dwJamLoad_BufSize GP4_GLOBAL(uint32_t, 0x006975d8)
#define g_bFileLoad_ErrorFlag GP4_GLOBAL(uint8_t, 0x007a93e6)
#define g_bGfx_D3DModeFlag GP4_GLOBAL(uint8_t, 0x007ad869)
#define g_dwJam_CurFileNamePtr GP4_GLOBAL(uint32_t, 0x00965994)
#define g_bFile_LastExtType GP4_GLOBAL(uint8_t, 0x009e1b1c)
#define g_dwFileLoad_LastSize GP4_GLOBAL(uint32_t, 0x009e7d3c)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_nJam_HiColourLoadResult GP4_GLOBAL(int32_t, 0x00a6fe64)

static const uint8_t kExtJam = 0x00;
static const uint8_t kExtJip = 0x0a;
static const uint32_t kCommandLoadFile = 0x3a;      // esi = name, edx = buffer; returns the file's size

static inline bool Carry(const gp4::Regs& c) {
    return (c.eflags & gp4::flags::CF) != 0u;
}

// `and al, 0` once esi is past the name's end, then clc or stc: carry as given, zero flag set.
static void FinishPastName(gp4::Regs* r, const gp4::Regs& c, uint32_t carry) {
    *r = c;
    const char* name = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.esi));
    while (*name++ != '\0') {
    }
    r->esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
    r->eax = c.eax & 0xffffff00u;
    r->eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(0u) | carry);
}

// `or al, 0xff; stc`: the file is no .jam or .jip.
static void FinishWrongType(gp4::Regs* r, const gp4::Regs& c) {
    *r = c;
    r->eax = c.eax | 0xffu;
    r->eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(0xffu) | gp4::flags::CF);
}

// Loads the picture sheet named by esi (.jam or .jip) into the buffer eax..edx, descrambles it and registers its
// pictures; when the high-colour version failed to load, the bitmap version is tried first. Carry clear: done, or the
// high-colour loader needs no 8-bit sheet. Carry set: the file is missing (zero flag set) or has another extension
// (zero flag clear). esi ends behind the name, except for a wrong extension. The original compares the file's size
// with the buffer's, but both outcomes go on (after gp4-decomp's note, deoka31).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0051cd93
void __cdecl Jam_LoadAndRegisterFile_ESIname_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0051cd18, c);                  // Jam_PrepareLoadViaCpp_ESIname_CF
    if (Carry(c)) {
        FinishPastName(r, c, 0u);
        return;
    }
    g_dwJam_CurFileNamePtr = c.esi;
    g_dwJamLoad_BufStart = c.eax;
    c.edx -= c.eax;
    g_dwJamLoad_BufSize = c.edx;

    c.eax = c.esi;
    gp4::call_regs(0x0051d108, c);                  // File_LookupExtensionType_EAXname_CF
    if (Carry(c) || (g_bFile_LastExtType != kExtJip && g_bFile_LastExtType != kExtJam)) {
        FinishWrongType(r, c);
        return;
    }

    c.edx = g_dwJamLoad_BufStart;
    c.eax = kCommandLoadFile;
    gp4::call_regs(0x00531f9c, c);                  // DispatchCommand_ByOpcodeTable
    g_dwFileLoad_LastSize = c.eax;
    if (g_bFileLoad_ErrorFlag == 0xffu) {
        g_bFileLoad_ErrorFlag = 0u;
        FinishPastName(r, c, gp4::flags::CF);
        return;
    }

    c.ecx = g_dwFileLoad_LastSize + 4u;
    gp4::call_regs(0x0051cf39, c);                  // Jam_XorDescrambleBuffer_EDX_ECX
    if (Carry(c)) {
        FinishWrongType(r, c);
        return;
    }
    c.eax = g_dwJamLoad_BufStart;
    if (g_bGfx_D3DModeFlag != 0u && g_nJam_HiColourLoadResult == -1) {
        g_dwBridgeVar_87C = c.eax;
        gp4::cdecl_<0x004a8db0, int>();             // D3D_LoadTexture_Jam
    }
    gp4::call_regs(0x0051c058, c);                  // Jam_RegisterLoadedFile_EAX
    FinishPastName(r, c, 0u);
}
// The names are "gamejams\abc", "aaaajams\abc" and the like with .jam, .jip or an unknown extension. The file is
// scrambled with the key stream 1, 5, 25, 125, ... (0x0096a364 is 0 or 1): one picture record and 0, 1 or 3 rows.
// The bitmap versions are empty files, so they do not load. Only "fbc.jip" asks for faded mip levels (bits 4 and
// 0x20 of the word at +0x1e): that needs a .jip's level table, and a picture small enough not to overlap it.
#define SHEET "buf[0x4e4]:{*bytes, 0:u32{=0,0x00010000,0x00030000}, 4:u16[0..0x2ff], 6:u16{=0}, " \
    "8:u16{=0x11,0x39,0x09}, 0xa:u16{=1,8,0x20}, 0x10:u16[0..0x3ff], 0x12:u16{=0}, " \
    "0x14:u16{=0xc35,0xc25,0xc15,0xc75}, 0x16:u16{=0x120,0x121,0x122,0x123,0x124,0,1,0x6ff}, " \
    "0x18:u16{=0x3d09,0x3d08,0x2d09,0x3d0d,0x3d89,0x3d01}, 0x1a:u8{=0,1,2,3,0xff}, 0x1b:u8{=0,1,2,3,0xff}, " \
    "0x1e:u16{=1,5,0x21,0x2001}"
GP4_IMPL(0x0051cd93, Jam_LoadAndRegisterFile_ESIname_CF,
    "regs(eax:ptr[0x1000]:bytes, ebx:u32, ecx:u32, edx:u32, "
    "esi:ptr[0x40]:{0:u32{=0x656d6167,0x61616161,0x61616161,0x62616161}, 4:u32{=0x736d616a}, 8:u32{=0x6362615c,0x6362615c,0x6362665c}, "
    "0xc:u32{=0x6d616a2e,0x6d616a2e,0x70696a2e,0x70696a2e,0x7a79782e}, 0x10:u32{=0}}, edi:u32, ebp:u32) "
    "-> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, zf, sf, of); "
    "gfields={0x007ad869:u8{=0,1}, 0x007ad894:u32[0..16], 0x007c2ea9:u8{=0,1}, 0x00937de0:u8[0..3], "
    "0x007a93e6:u8{=0,0,0,1}, 0x0096a364:u32{=0,1}, 0x0096a370:u32, "
    "0x006975dc:u32{=0x6975ec,0x69760c,0x6976ec,0x69baec,0x6a74ec}, 0x006975e0:ptr[0x4000]:bytes, "
    "0x007a8e36:u32[0..0x20000000], 0x007a8e3a:u32{=0x21003000,0x40000000,0x7fffffff}, 0x009e1628*8/4:u32{=0,0x20,0x40,0x200}, "
    "0x009e1b20*0x700/2:u16{=0xffff,0xffff,0,0x20,0x1234}, "
    "0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, 0x00a6e204:ptr[16]:com=IDirect3DSurface8{fmt=21|22|23|24|25}, "
    "0x00a05c28:u32{=0}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}}; "
    "files={*.bmp:empty, f*.jip:" SHEET ", 0:u32{=0x00030000}, 4:u16[0..0x3f], 0xa:u16{=1}, 0x18:u16{=0x2d09,0x3d0d}, 0x1e:u16{=0x25}}, "
    "*:" SHEET "}}")
