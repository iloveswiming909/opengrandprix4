#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MenuItem_005c0540;
typedef void(__fastcall* MenuItemLoad_005c0540)(MenuItem_005c0540* self, void* edx, int32_t stream);
struct MenuItem_005c0540 {
    const uint32_t* Vptr00;
    uint8_t Unknown04[8];
    MenuItem_005c0540* Next0c;
    MenuItem_005c0540* Prev10;
    uint8_t Unknown14[0x14];
    int32_t Id28;
    uint8_t Unknown2c[4];
    int32_t Type30;
};
struct Menu_005c0540 {
    MenuItem_005c0540* Last00;
    uint8_t Unknown04[8];
    void* DrawList0c;
    int32_t Value10;
    uint8_t Unknown14[4];
    MenuItem_005c0540* First18;
    uint8_t Unknown1c[4];
    int32_t Type20;
    int32_t Value24;
    int32_t Value28;
    uint8_t Unknown2c[0x14];
    int32_t ItemCount40;
    uint8_t Unknown44[4];
    int32_t Value48;
    int32_t Value4c;
    int32_t Value50;
    int32_t Value54;
    int32_t Value58;
    int32_t Value5c;
    int32_t Value60;
    int32_t Value64;
    int32_t Value68;
    uint8_t Flag6c;
};
#pragma pack(pop)

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

static __forceinline void Read4(void* dest, int32_t stream) {
    gp4::cdecl_<0x005c2890, uint32_t>(dest, 4, 1, stream);
}

#define NEW_ITEM(size, ctor)                                                      \
    {                                                                             \
        void* mem = gp4::cdecl_<0x00446a40, void*>(size);                         \
        item = mem ? gp4::thiscall_<ctor, MenuItem_005c0540*>(mem) : 0;           \
    }

// Loads a menu element from the Menu.gpm stream: the header fields (more in newer file versions), an optional
// draw list, then the child controls, each created by its type code, loaded through vtable slot +0x18, linked
// into the list and registered in g_apGuiControlById.
// FUNCTION: GP4 0x005c0540
void __fastcall MenuElement_Create(Menu_005c0540* self, void* /*edx*/, int32_t stream) {
    MenuItem_005c0540* item = 0;
    int32_t drawCount = 0;
    Read4(&self->Type20, stream);
    if (self->Type20 == 2) {
        self->Type20 = 2;
    }
    Read4(&self->Value10, stream);
    Read4(&self->Value24, stream);
    Read4(&self->Value28, stream);
    Read4(&self->ItemCount40, stream);
    if (g_nMenuGpm_FileVersion >= 0x409) {
        Read4(&self->Value48, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x42f) {
        Read4(&self->Value4c, stream);
        Read4(&self->Value50, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x441) {
        Read4(&self->Value54, stream);
        Read4(&self->Value58, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x442) {
        Read4(&self->Value5c, stream);
        Read4(&self->Value60, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x445) {
        Read4(&self->Value64, stream);
        Read4(&self->Value68, stream);
    }
    if (g_nMenuGpm_FileVersion >= 0x414) {
        Read4(&drawCount, stream);
        if (drawCount != 0) {
            void* mem = gp4::cdecl_<0x00446a40, void*>(0x14);
            void* list = mem ? gp4::thiscall_<0x005d1da0, void*>(mem, self->Type20 | 0x10000000) : 0;
            self->DrawList0c = list;
            gp4::thiscall_<0x005d2050, uint8_t>(list, stream, drawCount);
        } else {
            self->DrawList0c = 0;
        }
    }
    for (int32_t i = 0; i < self->ItemCount40; ++i) {
        int32_t type;
        Read4(&type, stream);
        switch (type) {
        case 1:
        case 2:
            NEW_ITEM(0x13c, 0x005d8da0);
            break;
        case 4:
            NEW_ITEM(0x134, 0x005d83b0);
            break;
        case 5:
        case 6:
        case 7:
            NEW_ITEM(0x744, 0x005d7210);
            break;
        case 3:
            NEW_ITEM(0x5e0, 0x005bd350);
            break;
        case 10:
            NEW_ITEM(0x1f54, 0x005d5800);
            break;
        case 8:
        case 9:
            NEW_ITEM(0x1dc, 0x005d44f0);
            break;
        case 11:
            NEW_ITEM(0x3e0, 0x005c4d50);
            break;
        case 12:
            NEW_ITEM(0x2c4, 0x005d40b0);
            break;
        case 14:
            NEW_ITEM(0x81c, 0x005d27f0);
            break;
        case 15:
            NEW_ITEM(0x3dc, 0x005c9060);
            break;
        case 16:
            NEW_ITEM(0x3c4, 0x005d2130);
            break;
        }
        reinterpret_cast<MenuItemLoad_005c0540>(item->Vptr00[6])(item, const_cast<uint32_t*>(item->Vptr00), stream);
        item->Type30 = type;
        if (self->First18 == 0) {
            self->First18 = item;
            self->Last00 = item;
        } else if (item->Type30 == 2) {
            item->Next0c = self->First18;
            self->First18->Prev10 = item;
            self->First18 = item;
        } else {
            self->Last00->Next0c = item;
            item->Prev10 = self->Last00;
            self->Last00 = item;
        }
        if (item->Id28 == 0x15ee) {
            item->Id28 = 0x15ee;
        }
        GP4_ARRAY(MenuItem_005c0540*, 0x00b3d52c)[item->Id28] = item;
    }
    self->Flag6c = self->Value10 == 1 ? 1 : 0;
}
GP4_IMPL(0x005c0540, MenuElement_Create, "thiscall(ptr[0x100]:{*bytes, 0:ptr[0x40]:bytes, 0x18:nptr[0x40]:bytes}, i32[0..3]) -> void; gfields={0x00b2ec24:u32{=0x400,0x414,0x430,0x441,0x446}, 0x00b4771b*4/1:u8{=0}, 0x00b476b0*4/4:i32{=0x2000}, 0x00b476d0*4/4:i32{=0}, 0x00b47670*4/4:ptr[0x2000]:{0x0:u32{=1,2}, 0x4:u32{=0,1}, 0x8:u32[0..3], 0x10:u32{=1,2,3}, 0x14:u32{=1,2,3,4,5,6,7,8,9,10,11,12,14,15,16}, 0x1c:u32{=1,2,3,4,5,6,7,8,9,10,11,12,14,15,16}, 0x24:u32{=1,2,3,4,5,6,7,8,9,10,11,12,14,15,16}, 0x2c:u32{=1,2,3,4,5,6,7,8,9,10,11,12,14,15,16}, 0x3c:u32{=1,2,3,4,5,6,7,8,9,10,11,12,14,15,16}}}")
