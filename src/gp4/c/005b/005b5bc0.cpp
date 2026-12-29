#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <string.h>

#pragma pack(push, 1)
struct MenuScreen_005b5bc0 {
    uint8_t Unknown00[0x20];
    int32_t Id20;
    uint8_t Unknown24[0x14];
    MenuScreen_005b5bc0* Next38;
    MenuScreen_005b5bc0* Prev3c;
    uint8_t Unknown40[0x30];
};
struct MenuManager_005b5bc0 {
    uint8_t Unknown00[4];
    MenuScreen_005b5bc0* FirstScreen04;
    uint8_t Unknown08[4];
    MenuScreen_005b5bc0* LastScreen0c;
    MenuScreen_005b5bc0* Screens10;
    uint8_t Clock14[0x620];
    float StartTime634;
    uint8_t Unknown638[4];
    int32_t ScreenCount63c;
    uint8_t Unknown640[0x1c];
    int32_t CurrentScreenId65c;
    const char* LanguageName660;
    uint8_t Unknown664[0x2c];
    uint8_t Loaded690;
    uint8_t Unknown691[0x200f];
    void* Overlay26a0;
    uint8_t Unknown26a4[0x24];
    MenuScreen_005b5bc0* CurrentScreen26c8;
    uint8_t Unknown26cc[4];
    uint8_t InputDevice26d0[0x20];
};
#pragma pack(pop)

static_assert(sizeof(MenuScreen_005b5bc0) == 0x70, "screen record stride");

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)
#define g_apGuiScreenById GP4_ARRAY(MenuScreen_005b5bc0*, 0x00b35afc)
#define g_apGuiControlById GP4_ARRAY(void*, 0x00b3d52c)
#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5c8 GP4_GLOBAL(float, 0x009ed5c8)
#define DAT_009ed5cc GP4_GLOBAL(uint8_t, 0x009ed5cc)
#define DAT_009ed5d4 GP4_GLOBAL(const char*, 0x009ed5d4)
#define DAT_00b30498 GP4_ARRAY(uint8_t, 0x00b30498)      // the menu's volume object
#define DAT_00b36ab0 GP4_ARRAY(uint8_t, 0x00b36ab0)      // reader of MenuData.sav
#define DAT_00b471c0 GP4_GLOBAL(const char*, 0x00b471c0)
#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)       // the typed-value table in use
#define DAT_00b4763c GP4_GLOBAL(void*, 0x00b4763c)

static __forceinline void Read4(void* dest, int32_t stream) {
    gp4::cdecl_<0x005c2890, uint32_t>(dest, 4, 1, stream);  // Stream_ReadBuffer
}

static __forceinline void ReadGlobal(uint32_t address, int32_t stream) {
    Read4(reinterpret_cast<void*>(address), stream);
}

// new T[count]: the element count is stored in front of the elements (0 when the allocation fails).
static __forceinline void* NewArray(int32_t size, int32_t count, uint32_t constructor, uint32_t destructor) {
    int32_t* block = gp4::cdecl_<0x00446a40, int32_t*>(count * size + 4);
    if (block == nullptr) {
        return nullptr;
    }
    *block = count;
    gp4::stdcall_<0x005dbb2e, void>(block + 1, size, count, constructor, destructor);
    return block + 1;
}

// Loads "Menu.gpm" and starts the menu. The file holds the font name list, its version, the typed values,
// the screens, the node lists and the default settings (more of them in newer versions); then the start
// screen, the language texts, the cursor and the sound volumes are set up. With a value table given by the
// caller (`values`) the file's own table is read and dropped; without one the file's table is used and
// "MenuData.sav" restores the saved values. The first argument is not used.
// Callers can read edx after the call, so it is passed through the last callees and returned.
// FUNCTION: GP4 0x005b5bc0
uint64_t __fastcall Menu_Load(MenuManager_005b5bc0* self, void* /*edx*/, int32_t /*unused*/, void* values,
                              int32_t volume, int32_t secondVolume) {
    char path[0x100];
    strcpy(path, DAT_009ed5d4);
    strcat(path, GP4_ARRAY(const char, 0x009ed618));  // "Menu.gpm"
    const int32_t stream = gp4::cdecl_<0x005c27a0, int32_t>(path, GP4_ARRAY(const char, 0x0063ea60));
    if (stream != 0) {
        gp4::thiscall_<0x005b9560, void>(GP4_ARRAY(uint8_t, 0x00b36ab8), stream);  // Menu_ReadNameList
        Read4(&g_nMenuGpm_FileVersion, stream);
        if (g_nMenuGpm_FileVersion >= 0x443) {
            ReadGlobal(0x00b4760c, stream);
            GP4_GLOBAL(void*, 0x00b47614) = NewArray(0xf0, GP4_GLOBAL(int32_t, 0x00b4760c), 0x005c2a20, 0x005c2ad0);
            GP4_GLOBAL(int32_t, 0x00b4761c) = 0;
        }
        if (g_nMenuGpm_FileVersion >= 0x444) {
            ReadGlobal(0x00b47618, stream);
            GP4_GLOBAL(void*, 0x00b47620) = NewArray(0x24, GP4_GLOBAL(int32_t, 0x00b47618), 0x005c3a60, 0x005c3a80);
            GP4_GLOBAL(int32_t, 0x00b47610) = 0;
        }
        if (g_nMenuGpm_FileVersion >= 0x40e) {
            ReadGlobal(0x009ed5c0, stream);
        }

        void* table = gp4::cdecl_<0x00446a40, void*>(0x1010);
        if (values != nullptr) {
            if (table != nullptr) {
                table = gp4::thiscall_<0x005bcc20, void*>(table);
            }
            gp4::thiscall_<0x005bcd20, void>(table, stream);  // Class_005fa374_CreateByType
            gp4::thiscall_<0x005bcc50, void>(table);          // Class_005fa374_DestroyByType
            if (table != nullptr) {
                gp4::thiscall_<0x005bcc40, void>(table);
                gp4::cdecl_<0x00446a60, int32_t>(table);
            }
            DAT_00b471c4 = values;
        } else {
            if (table != nullptr) {
                table = gp4::thiscall_<0x005bcc20, void*>(table);
            }
            DAT_00b471c4 = table;
            gp4::thiscall_<0x005bcd20, void>(table, stream);
        }

        int32_t unused;
        Read4(&self->ScreenCount63c, stream);
        Read4(&unused, stream);
        self->Screens10 = nullptr;
        self->Screens10 = static_cast<MenuScreen_005b5bc0*>(
            NewArray(sizeof(MenuScreen_005b5bc0), self->ScreenCount63c, 0x005c0440, 0x005c0490));
        for (int32_t i = 0; i < self->ScreenCount63c; i++) {
            MenuScreen_005b5bc0* screen = &self->Screens10[i];
            gp4::thiscall_<0x005c0540, void>(screen, stream);  // MenuElement_Create
            if (self->FirstScreen04 == nullptr) {
                self->FirstScreen04 = screen;
            } else {
                self->LastScreen0c->Next38 = screen;
                screen->Prev3c = self->LastScreen0c;
            }
            self->LastScreen0c = screen;
            g_apGuiScreenById[screen->Id20] = screen;
        }

        gp4::thiscall_<0x005badf0, void>(GP4_ARRAY(uint8_t, 0x00b308d8), stream);  // Menu_LoadNodeList
        if (g_nMenuGpm_FileVersion >= 0x448) {
            ReadGlobal(0x00b4765c, stream);
        }
        if (g_nMenuGpm_FileVersion >= 0x410) {
            ReadGlobal(0x00b47170, stream);
            ReadGlobal(0x00b47174, stream);
            ReadGlobal(0x00b3d318, stream);
            ReadGlobal(0x00b3d31c, stream);
            if (g_nMenuGpm_FileVersion >= 0x42a) {
                ReadGlobal(0x00b47178, stream);
                ReadGlobal(0x00b4717c, stream);
                ReadGlobal(0x00b3d320, stream);
                ReadGlobal(0x00b3d324, stream);
                ReadGlobal(0x00b47180, stream);
                ReadGlobal(0x00b3d328, stream);
            }
        }
        if (g_nMenuGpm_FileVersion >= 0x417) {
            Read4(&self->CurrentScreenId65c, stream);
        }
        if (g_nMenuGpm_FileVersion >= 0x419) {
            Read4(&unused, stream);
        }
        if (g_nMenuGpm_FileVersion >= 0x44c) {
            ReadGlobal(0x00b47630, stream);
        }
        if (g_nMenuGpm_FileVersion >= 0x41b) {
            gp4::thiscall_<0x005bb930, void>(GP4_ARRAY(uint8_t, 0x00b2ee40), stream);
        }
        if (g_nMenuGpm_FileVersion >= 0x427) {
            ReadGlobal(0x00b47638, stream);
        }
        if (g_nMenuGpm_FileVersion >= 0x42d) {
            ReadGlobal(0x00b47664, stream);
            ReadGlobal(0x00b47668, stream);
            if (g_nMenuGpm_FileVersion >= 0x42e) {
                ReadGlobal(0x00b4766c, stream);
            }
        }
        if (g_nMenuGpm_FileVersion >= 0x431) {
            gp4::thiscall_<0x005bc230, void>(DAT_00b30498, stream);
        }
        if (g_nMenuGpm_FileVersion >= 0x434 && DAT_009ed5cc == 0) {
            void* overlay = gp4::cdecl_<0x00446a40, void*>(0x5c);
            if (overlay != nullptr) {
                overlay = gp4::thiscall_<0x005c23b0, void*>(overlay);
            }
            self->Overlay26a0 = overlay;
            gp4::thiscall_<0x005c2470, void>(overlay, stream);
        }
        gp4::cdecl_<0x005c2940, int32_t>(stream);
    }

    gp4::cdecl_<0x005b4500, uint32_t>(0x11, 0, 0, 0, 0);
    gp4::thiscall_<0x005bd180, int32_t>(self->InputDevice26d0);
    gp4::thiscall_<0x005bb260, void>(GP4_ARRAY(uint8_t, 0x00b36aa0), self->CurrentScreenId65c);  // MenuList_AppendBounded
    self->CurrentScreen26c8 = g_apGuiScreenById[self->CurrentScreenId65c];
    gp4::thiscall_<0x005b7fc0, void>(GP4_ARRAY(uint8_t, 0x00b2e5b0), DAT_00b471c0);  // the ".gph" images
    gp4::thiscall_<0x005b90e0, void>(GP4_ARRAY(uint8_t, 0x00b36ac0), self->LanguageName660);
    gp4::thiscall_<0x005bb870, void>(GP4_ARRAY(uint8_t, 0x00b2ee40));
    gp4::thiscall_<0x005bba60, uint32_t>(GP4_ARRAY(uint8_t, 0x00b348e8));

    void* cursor;
    if (DAT_009ed5cc != 0) {
        cursor = gp4::cdecl_<0x00446a40, void*>(0x54);
        if (cursor != nullptr) {
            cursor = gp4::thiscall_<0x005c24e0, void*>(cursor);
        }
        DAT_00b4763c = cursor;
    } else {
        cursor = DAT_00b4763c;
    }
    DAT_009ed5c8 = gp4::x87::narrow_f32(gp4::x87::ext_i32(DAT_009ed5b8) *
                                        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0c8)));
    if (cursor != nullptr) {
        gp4::thiscall_<0x005c2560, int32_t>(cursor);
    }
    if (g_nMenuGpm_FileVersion >= 0x434 && DAT_009ed5cc == 0) {
        gp4::thiscall_<0x005c2420, int32_t>(self->Overlay26a0);
    }
    GP4_GLOBAL(uint8_t, 0x00b47658) = 1;
    gp4::thiscall_<0x005c12c0, void>(self->CurrentScreen26c8);
    GP4_GLOBAL(uint8_t, 0x00b47658) = 0;
    gp4::thiscall_<0x005ba060, void>(GP4_ARRAY(uint8_t, 0x00b475c8), 0, 0, 1.0f, 1.0f);
    g_apGuiControlById[0] = nullptr;
    g_apGuiScreenById[0] = nullptr;
    GP4_GLOBAL(uint8_t, 0x009ed5c4) = 0;

    // The sound bank's path without the drive or top folder. Nothing uses the result.
    char root[0x110];
    char audioFolder[0x200];
    char bankPath[0x200];
    char audioFolderCopy[0x200];
    const char* in = DAT_009ed5d4;
    char* out = root;
    while (*in != '\\') {
        *out++ = *in++;
    }
    out[0] = *in++;
    out[1] = '\0';
    strcpy(audioFolder, in);
    strcat(audioFolder, GP4_ARRAY(const char, 0x009ed610));  // "Audio\"
    strcpy(bankPath, audioFolder);
    strcat(bankPath, GP4_ARRAY(const char, 0x009ed600));     // "Menu_Snd.bnk"
    strcpy(audioFolderCopy, audioFolder);

    gp4::Regs clock = {};
    clock.ecx = reinterpret_cast<uint32_t>(self->Clock14);
    clock.st_out = 1;
    gp4::call_regs(0x005c0260, clock);
    self->StartTime634 = gp4::x87::narrow_f32(gp4::x87::out_st(clock, 0));
    gp4::thiscall_<0x005bc080, void>(DAT_00b30498, volume, 0, 1);  // MenuVolume_SetLevel
    gp4::thiscall_<0x005bc180, void>(DAT_00b30498, secondVolume, 0, 1);
    gp4::thiscall_<0x005bc1f0, void>(DAT_00b30498, volume, 0, 1);
    gp4::thiscall_<0x005bc280, void>(DAT_00b30498);
    gp4::cdecl_<0x005b8a20, void>();
    if (values == nullptr && gp4::thiscall_<0x005bbaf0, char>(DAT_00b36ab0, 0) != 0) {
        gp4::thiscall_<0x005ae990, void>(DAT_00b36ab0);
        gp4::thiscall_<0x005bcfc0, void>(DAT_00b471c4);
        gp4::thiscall_<0x005bbb90, void>(DAT_00b36ab0);
    }

    gp4::Regs regs = {};
    const uint32_t size[1] = {0x50};
    gp4::call_regs_cdecl(0x00446a40, regs, size);
    if (regs.eax != 0) {
        regs.ecx = regs.eax;
        gp4::call_regs(0x005c0280, regs);
    }
    GP4_GLOBAL(uint32_t, 0x00b348e0) = regs.eax;
    self->Loaded690 = 1;
    if (GP4_GLOBAL(uint8_t, 0x00b47608) != 0) {
        regs.ecx = reinterpret_cast<uint32_t>(self);
        gp4::call_regs(0x005b7010, regs);
    }
    return static_cast<uint64_t>(regs.edx) << 32;
}

// The first letter of the file name (byte 2 of the path at 0x009ed5d4) picks one file image per version
// range, because every range lays the file out differently; ZMenu.gpm is empty, so its open fails.
#define ZERO "u32{=0}"
#define FREE "i32[1..0x7ffffff]"
#define UNIT "f32{=0.0,0.25,0.5,1.0}"
#define SMALL "u32[0..3]"
// 44c and later: two typed values (a type 5 of 10 bytes, a type 1 of 22 bytes), two screens, one node list.
#define FILE_A "AMenu.gpm!:buf[0x160]:{0:u32{=1}, 4:u32{=0x44c,0x44d}, 8:" SMALL ", 0xc:" SMALL ", 0x10:" FREE \
    ", 0x14:u32{=2}, 0x18:" FREE ", 0x1c:u32{=5}, 0x20:u32{=1}, 0x24:u8{=0,1}, 0x25:u8{=0,1}, 0x26:u32{=1}, " \
    "0x2a:u32{=2}, 0x2e:u8{=0,1}, 0x2f:i32[-4..0], 0x33:i32[1..100], 0x37:i32[0..9], 0x3b:u8{=0,1}, " \
    "0x3c:u32{=2}, 0x40:" FREE ", 0x44:u32{=0,1,2}, 0x48:" SMALL ", 0x4c:" FREE ", 0x50:" UNIT ", 0x58:" SMALL \
    ", 0x5c*8/4:" FREE ", 0x80:u32{=0,1,2}, 0x84:" SMALL ", 0x88:" FREE ", 0x8c:" UNIT ", 0x94:" SMALL \
    ", 0x98*8/4:" FREE ", 0xbc:u32{=1}, 0xc0:" SMALL ", 0xc4:u32{=1}, 0xc8*3/4:" FREE ", 0xd4:u32{=0,1}, " \
    "0xdc*9/4:" FREE ", 0x100:u32{=0,1,2}, 0x104:" FREE ", 0x108:u32{=1,2}, 0x10c:" SMALL ", 0x110:" FREE \
    ", 0x118:u32{=0,1}, 0x11c*3/4:" FREE ", 0x12c:u32{=0,7}, 0x130:f32{=0,2.5}, 0x134:" FREE \
    ", 0x138:u32{=0,2}, 0x13c:u32{=0,2}, 0x140:" FREE ", 0x144*4/4:" UNIT ", 0x158:u32{=0,1}}"
// 448..44b: no 0xb47630; no typed values, two screens.
#define FILE_B "BMenu.gpm!:buf[0x130]:{0:u32{=1}, 4:u32{=0x448,0x449,0x44b}, 8:" SMALL ", 0xc:" SMALL ", 0x10:" FREE \
    ", 0x18:" FREE ", 0x1c:u32{=2}, 0x20:" FREE ", 0x24:u32{=0,1,2}, 0x28:" SMALL ", 0x2c:" FREE ", 0x30:" UNIT \
    ", 0x38:" SMALL ", 0x3c*8/4:" FREE ", 0x60:u32{=0,1,2}, 0x64:" SMALL ", 0x68:" FREE ", 0x6c:" UNIT ", 0x74:" SMALL \
    ", 0x78*8/4:" FREE ", 0x9c:u32{=1}, 0xa0:" SMALL ", 0xa8:" SMALL ", 0xb0*9/4:" FREE ", 0xd4:u32{=0,1,2}, 0xd8:" FREE \
    ", 0xdc:" SMALL ", 0xe0:" FREE ", 0xe8:u32{=0,1}, 0xec*3/4:" FREE ", 0xfc:u32{=0,7}, 0x100:f32{=0,2.5}, 0x104:" FREE \
    ", 0x110:" FREE ", 0x114*4/4:" UNIT ", 0x128:u32{=0,1}}"
// 445..447: no 0xb4765c.
#define FILE_C "CMenu.gpm!:buf[0x130]:{0:u32{=1}, 4:u32{=0x445,0x447}, 8:" SMALL ", 0xc:" SMALL ", 0x10:" FREE \
    ", 0x18:" FREE ", 0x1c:u32{=2}, 0x20:" FREE ", 0x24:u32{=0,1,2}, 0x28:" SMALL ", 0x2c:" FREE ", 0x30:" UNIT \
    ", 0x38:" SMALL ", 0x3c*8/4:" FREE ", 0x60:u32{=0,1,2}, 0x64:" SMALL ", 0x68:" FREE ", 0x6c:" UNIT ", 0x74:" SMALL \
    ", 0x78*8/4:" FREE ", 0x9c:u32{=1}, 0xa0:" SMALL ", 0xac*9/4:" FREE ", 0xd0:u32{=0,1,2}, 0xd4:" FREE \
    ", 0xd8:" SMALL ", 0xdc:" FREE ", 0xe4:u32{=0,1}, 0xe8*3/4:" FREE ", 0xf8:u32{=0,7}, 0xfc:f32{=0,2.5}, 0x100:" FREE \
    ", 0x10c:" FREE ", 0x110*4/4:" UNIT ", 0x124:u32{=0,1}}"
// 444: two dwords less per screen.
#define FILE_D "DMenu.gpm!:buf[0x120]:{0:u32{=1}, 4:u32{=0x444}, 8:" SMALL ", 0xc:" SMALL ", 0x10:" FREE \
    ", 0x18:" FREE ", 0x1c:u32{=2}, 0x20:" FREE ", 0x24:u32{=0,1,2}, 0x28:" SMALL ", 0x2c:" FREE ", 0x30:" UNIT \
    ", 0x38:" SMALL ", 0x3c*6/4:" FREE ", 0x58:u32{=0,1,2}, 0x5c:" SMALL ", 0x60:" FREE ", 0x64:" UNIT ", 0x6c:" SMALL \
    ", 0x70*6/4:" FREE ", 0x8c:u32{=1}, 0x90:" SMALL ", 0x9c*9/4:" FREE ", 0xc0:u32{=0,1,2}, 0xc4:" FREE \
    ", 0xc8:" SMALL ", 0xcc:" FREE ", 0xd4:u32{=0,1}, 0xd8*3/4:" FREE ", 0xe8:u32{=0,7}, 0xec:f32{=0,2.5}, 0xf0:" FREE \
    ", 0xfc:" FREE ", 0x100*4/4:" UNIT ", 0x114:u32{=0,1}}"
// 443: one count, one screen.
#define FILE_E "EMenu.gpm!:buf[0xe0]:{0:u32{=1}, 4:u32{=0x443}, 8:" SMALL ", 0xc:" FREE ", 0x14:" FREE \
    ", 0x18:u32{=1}, 0x1c:" FREE ", 0x20:u32{=0,1,2}, 0x24:" SMALL ", 0x28:" FREE ", 0x2c:" UNIT ", 0x34:" SMALL \
    ", 0x38*6/4:" FREE ", 0x5c*9/4:" FREE ", 0x80:u32{=0,1,2}, 0x84:" FREE ", 0x88:" SMALL ", 0x8c:" FREE \
    ", 0x94:u32{=0,1}, 0x98*3/4:" FREE ", 0xa8:u32{=0,7}, 0xac:f32{=0,2.5}, 0xb0:" FREE ", 0xbc:" FREE \
    ", 0xc0*4/4:" UNIT ", 0xd4:u32{=0,1}}"
// 42a..442: no screens and no node lists.
#define FILE_F "FMenu.gpm!:buf[0xb0]:{0:u32{=1}, 4:u32{=0x42a,0x42c,0x42d,0x42e,0x430,0x431,0x433,0x434,0x442}, 8:" FREE \
    ", 0x10:" FREE ", 0x18:" FREE ", 0x24*9/4:" FREE ", 0x48:u32{=0,1,2}, 0x4c:" FREE ", 0x50:" SMALL ", 0x54:" FREE \
    ", 0x5c:u32{=0,1}, 0x60*3/4:" FREE ", 0x70:u32{=0,7}, 0x74:f32{=0,2.5}, 0x78:" FREE ", 0x84:" FREE \
    ", 0x88*4/4:" UNIT ", 0x9c:u32{=0,1}}"
// 40e..429: six dwords less.
#define FILE_G "GMenu.gpm!:buf[0x60]:{0:u32{=1}, 4:u32{=0x40e,0x40f,0x410,0x416,0x417,0x418,0x419,0x41a,0x41b,0x426," \
    "0x427,0x429}, 8:" FREE ", 0x10:" FREE ", 0x18:" FREE ", 0x24*3/4:" FREE ", 0x30:u32{=0,1,2}, 0x34:" FREE \
    ", 0x38:" SMALL ", 0x3c:" FREE ", 0x44:u32{=0,1}, 0x48*3/4:" FREE "}"
// 3fe: screens only.
#define FILE_H "HMenu.gpm!:buf[0x40]:{0:u32{=1}, 4:u32{=0x3fe}, 8:u32[0..2], 0xc:" FREE "}"
// 40d: nothing but the counts.
#define FILE_J "JMenu.gpm!:buf[0x20]:{0:u32{=1}, 4:u32{=0x40d}, 0xc:" FREE ", 0x14:" FREE "}"
#define VALUES "{0x14:ptr[0x40]:{0:u32{=0x005fa62c}, 4:u32{=5}, 8:u32{=1}, 0x18:u8{=0,1}}, " \
    "0x18:ptr[0x40]:{0:u32{=0x005fa3e8}, 4:u32{=1}, 8:u32{=2}, 0x18:i32[-4..0], 0x1c:i32[1..100], 0x20:i32[0..9]}}"
#define SCREEN "ptr[0x70]:{0x10:u32{=0,1}, 0x28:f32, 0x6c:u8{=0,1}}"
GP4_IMPL(0x005b5bc0, Menu_Load,
    "thiscall(ptr[0x2800]:{*bytes, 4:nptr[0x70]:bytes, 0xc:ptr[0x70]:bytes, 0x65c:u32{=0,1,2}, 0x660:ptr[0x10]:{0:u8{=0x55}}, "
    "0x26a0:ptr[0x60]:{8:u32{=0,1}, 0xc*4/4:" UNIT "}, 0x26d4:ptr[16]:com=IDirectInputDevice8A, 0x26dc:u32{=0,1}}, "
    "i32, nptr[0x1020]:" VALUES ", i32[0..100], i32[0..100]) -> void; "
    "globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; allocfail=0x50#1; maxinsn=20000000; wall=1500; "
    "gfields={0x009ed5d0:ptr[16]:u8{=0}, "
    "0x009ed5d4:ptr[0x10]:{0:u8{=0x41}, 1:u8{=0x5c}, 2:u8{=0x41,0x41,0x42,0x42,0x43,0x44,0x45,0x46,0x46,0x46,0x46,0x47,0x47,0x47,"
    "0x47,0x47,0x48,0x4a,0x5a}, 3:u8{=0}}, "
    "0x009ed5d8:ptr[0x10]:{0:u8{=0x41}, 1:u8{=0x5c}, 2:u8{=0,0,0x5a}}, "
    "0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x009ed5c0:u32, 0x009ed5c4:u8, 0x009ed5cc:u8{=0,1}, 0x009ed5b0:u8{=0,1}, "
    "0x00b471c0:ptr[0x10]:{0:u8{=0x4d}}, 0x00b471c4:ptr[0x1020]:" VALUES ", 0x00b4765c:u32{=0,1}, "
    "0x00b2ec24:u32{=0x433,0x434}, 0x00b35afc*3/4:" SCREEN ", "
    "0x00b4763c:nptr[0x60]:{0x4c:" UNIT ", 0x50:" UNIT "}, "
    "0x00b4761c:u32, 0x00b47610:u32, 0x00b47614:u32, 0x00b47620:u32, 0x00b348e0:u32, 0x00b47658:u8, "
    "0x00b475f0*4/4:u32, "
    "0x00b30498:" UNIT ", 0x00b3049c:" UNIT ", 0x00b304a0:" UNIT ", 0x00b304a8:" UNIT ", 0x00b304ac:" UNIT ", 0x00b304b0:" UNIT ", "
    "0x00b304b8:i32{=0,10000}, 0x00b304c0:u8{=0,1}, "
    "0x00b47608:u8{=0,1}, 0x00b471c8:u32{=0,1}, 0x00b473c8:u32{=0,0xff}, "
    "0x00b3d530:ptr[0x200]:{0:ptr[0x100]:{0x60:u32{=0x005a9f70}}}, "
    "0x00b2ee40:u32{=0}, 0x00b2ee80:u32{=0x005fa138}, 0x00b2ef04:f32{=0,10.5,-3.0,100.0}, 0x00b2ef08:f32{=0,7.25,50.0}, "
    "0x00b2ef0c:f32{=1.0,20.0}, 0x00b2ef10:f32{=1.0,30.0}, 0x00b2ef74:nptr[16]:com=IDirect3DVertexBuffer8, "
    "0x00b2efb8:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x00b2f004:f32{=1.0,0.5}, 0x00b2f00c:i32{=1}, "
    "0x00b2f47c:u32[0..3], 0x00b2f480:u32, "
    "0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b36b0c*4/4:u32{=0}, "
    "0x00b2e5b4:ptr[0x120]:{0:u32{=0x1234}, 4:u32{=0}, 0x10c:i32{=0}, 0x114:i32{=1}}, "
    "0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048]}; "
    "files={" FILE_A ", " FILE_B ", " FILE_C ", " FILE_D ", " FILE_E ", " FILE_F ", " FILE_G ", " FILE_H ", " FILE_J
    ", MenuData.sav!:buf[0xc]:{0:u32{=6,7}, 4:u32[1..5]}, *!:empty}")
