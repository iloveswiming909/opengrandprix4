#include <gp4/gp4.h>
#include <string.h>

#define g_nMenuEventCurrentScreenID GP4_GLOBAL(int32_t, 0x0066a200)
#define g_bSession_ExitReasonBits GP4_GLOBAL(uint8_t, 0x007c2ead)
#define g_dwDPlay_AddressNameCount GP4_GLOBAL(uint32_t, 0x0082915a)
#define g_dwMenu_CurrentMenuDefPtr GP4_GLOBAL(uint32_t, 0x0082fd34)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwMenuInit_FirstInitDone GP4_GLOBAL(uint32_t, 0x00abc078)
#define g_dwMenuInit_CdDriveLetterStrPtr GP4_GLOBAL(uint32_t, 0x00abc0a8)
#define DAT_00abc09c GP4_GLOBAL(uint8_t, 0x00abc09c)
#define DAT_00abbf58 GP4_GLOBAL(int32_t, 0x00abbf58)
#define DAT_00a5b458 GP4_GLOBAL(uint32_t, 0x00a5b458)
#define DAT_00ae673c GP4_GLOBAL(uint32_t, 0x00ae673c)

typedef unsigned long(__stdcall* GetCurrentDirectoryA_t)(unsigned long, char*);

static inline void SetScreen(gp4::Regs* out, uint32_t eax, int id)
{
    gp4::Regs r = {};
    r.eax = eax;
    const uint32_t args[2] = {(uint32_t)id, 0};
    gp4::call_regs_cdecl(0x005b4ac0, r, args);
    out->ecx = r.ecx;
    out->edx = r.edx;
}

// The GUI manager pointer (0x00b2dd0c) is pinned non-null in the spec: 0x005b4780 then returns at once,
// so its arguments are not observed by the emulator gate (read off the disassembly).
// FUNCTION: GP4 0x004ffc90
void __cdecl GP2001Menu_InitAndEnterScreen(gp4::Regs* out)
{
    char path[0x104];
    *(uint16_t*)path = GP4_GLOBAL(uint16_t, 0x00a4a214);
    memset(path + 2, 0, sizeof(path) - 2);
    GP4_IAT(GetCurrentDirectoryA_t, 0x005f0298)(0x104, path);
    g_dwMenuInit_CdDriveLetterStrPtr = 0;
    strcat(path, GP4_ARRAY(const char, 0x0063e88c));
    strcat(path, GP4_ARRAY(const char, 0x0066a100));
    if (GP4_GLOBAL(uint8_t, 0x008339ae) < 3) {
        gp4::cdecl_<0x00537178, uint32_t>();
        if (g_dwBridgeVar_878 == 1) {
            g_dwMenuInit_CdDriveLetterStrPtr = 0x00abbf50;
            GP4_GLOBAL(uint8_t, 0x00abbf50) = GP4_GLOBAL(uint8_t, 0x00a6987c);
            GP4_GLOBAL(uint8_t, 0x00abbf51) = 0;
        }
    }
    gp4::cdecl_<0x005b4f00, void>((int)GP4_GLOBAL(uint8_t, 0x007ab184), (int)GP4_GLOBAL(uint8_t, 0x007ab183));
    const uint32_t menuArgs[15] = {
        GP4_GLOBAL(uint32_t, 0x00a6c0fc), GP4_GLOBAL(uint32_t, 0x00ae6898), GP4_GLOBAL(uint32_t, 0x00a4dc28),
        (uint32_t)path, (uint32_t)(GP4_GLOBAL(uint32_t, 0x00ae663c) == 0),
        GP4_GLOBAL(uint32_t, 0x00ae6620), GP4_GLOBAL(uint32_t, 0x00ae6624),
        GP4_GLOBAL(uint32_t, 0x00ae6620), GP4_GLOBAL(uint32_t, 0x00ae6624),
        (uint32_t)(DAT_00a5b458 ? DAT_00abbf58 : 0), 1, 0, 0x00b1c7f0,
        0x008339b4, g_dwMenuInit_CdDriveLetterStrPtr};
    gp4::Regs m = {};
    m.eax = menuArgs[0];
    m.edx = menuArgs[1];
    m.ecx = menuArgs[2];
    gp4::call_regs_cdecl(0x005b4780, m, menuArgs);
    GP4_GLOBAL(uint32_t, 0x00abc07c) = 1;
    gp4::call_regs(0x00503ba0, m);
    out->ecx = m.ecx;
    out->edx = m.edx;

    if (g_dwMenuInit_FirstInitDone != 0) {
        uint32_t pending = GP4_GLOBAL(uint32_t, 0x00abc0b0);
        GP4_GLOBAL(uint32_t, 0x00aa2d40) = 0;
        if (pending != 0) {
            int id;
            if (DAT_00a5b458 != 0) {
                id = DAT_00abbf58;
                g_nMenuEventCurrentScreenID = id;
            } else {
                id = g_nMenuEventCurrentScreenID;
            }
            if (id == 0x5f) {
                id = DAT_00abbf58;
                g_nMenuEventCurrentScreenID = id;
            }
            SetScreen(out, id, id);
            g_dwMenuInit_FirstInitDone = 1;
        } else {
            uint8_t bits = g_bSession_ExitReasonBits;
            if (bits & 0x10) {
                DAT_00abc09c = 1;
                g_dwMenuInit_FirstInitDone = 1;
            } else if ((bits & 0x20) || (bits & 0x40)) {
                DAT_00abc09c = 1;
                SetScreen(out, bits, 0xcd);
                g_dwMenuInit_FirstInitDone = 1;
            } else if (bits & 0x80) {
                DAT_00abc09c = 1;
                SetScreen(out, bits, 0x108);
                g_dwMenuInit_FirstInitDone = 1;
            } else {
                SetScreen(out, bits, g_nMenuEventCurrentScreenID);
                g_dwMenuInit_FirstInitDone = 1;
            }
        }
    } else {
        for (uint32_t i = 0; i < DAT_00ae673c; i++)
            gp4::stdcall_<0x004fd0b0, uint8_t>((int)i, (int)(0x0066bac0 + i * 0x200));
        const char* name = GP4_ARRAY(const char, 0x00829162);
        for (uint32_t j = 0; j < g_dwDPlay_AddressNameCount; j++) {
            gp4::stdcall_<0x004fd050, int>((int)j, (int)name);
            char c;
            do {
                c = *name++;
            } while (c != 0 && (uint32_t)name < 0x00829262);
        }
        gp4::cdecl_<0x004fd070, void>();
        uint32_t saved = g_dwMenu_CurrentMenuDefPtr;
        uint32_t node = GP4_GLOBAL(uint32_t, 0x0083e782);
        g_dwMenu_CurrentMenuDefPtr = 0x0083e782;
        int n = 7;
        while (node != 0) {
            node = *(uint32_t*)node;
            if (--n == 0)
                break;
        }
        GP4_GLOBAL(uint32_t, 0x00abc094) = node;
        g_dwMenu_CurrentMenuDefPtr = saved;
        gp4::Regs r = {};
        r.eax = node;
        r.ecx = n;
        r.edx = saved;
        gp4::call_regs(0x004fd0f0, r);
        gp4::call_regs(0x005036b0, r);
        out->ecx = r.ecx;
        out->edx = r.edx;
        g_dwMenuInit_FirstInitDone = 1;
    }
}
GP4_IMPL(0x004ffc90, GP2001Menu_InitAndEnterScreen, "regs() -> (ecx, edx);globals=fuzz:i32; gfields={0x00b2dd0c:ptr[0x2800]:{0x648:u8{=0}}, 0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, 0x00b35e30:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, 0x00b35f1c:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, 0x00b35c78:nptr[0x60]:{0x10:i32{=0,1},0x50:u32{=0},0x4c:u32{=0}}, 0x00b471c4:ptr[0x400]:{0x2a0:u32{=0}},0x00abbf58:u32{=0x5f,1,2},0x009ed5b4:u32{=0,2,4}, 0x0066a6b0:u32{=0}, 0x0066b338:u32{=0}, 0x0066b188:u32{=0}, 0x0066b2f0:u32{=0}, 0x0066b810:u32{=0},0x0083157c:u32[0..8],0x008339ae:u8[0..5],0x00a69878:u32{=0,1}, 0x00a5b458:u32{=0,1}, 0x00abc078:u32{=0,1}, 0x00abc0b0:u32{=0,1}, 0x007c2ead:u8{=0,0x10,0x20,0x40,0x80}, 0x0066a200:u32{=0x5f,1,2}, 0x00ae673c:u32[0..3], 0x0082915a:u32[0..3], 0x0083e782:u32{=0,0x0083e782}, 0x0081ea08*26/1:u8{=0,1,2,3,4,5}, 0x00829162*63/4:u32{=0x41414141}, 0x00829162*4/1:u8{=0,0x41}, 0x0082925e:u32{=0x41414141,0x41414100,0x00414141}, 0x00828168:u8{=0,1,2}, 0x00abc0fc:u8}")
