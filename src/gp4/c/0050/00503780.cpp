#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00503780_Item {
    uint8_t Unknown00[0xc];
    uint8_t Control;
    uint8_t Unknown0d[0x15];
    int32_t ValueA;
    int32_t ValueB;
};
struct Unknown_00503780_Binding {
    int32_t Id;
    uint8_t* Value;
    uint32_t Kind;
};
#pragma pack(pop)

#define DAT_00abc100 GP4_GLOBAL(Unknown_00503780_Binding*, 0x00abc100)
#define DAT_00abc104 GP4_GLOBAL(Unknown_00503780_Binding*, 0x00abc104)

static __forceinline Unknown_00503780_Binding* FindBinding(int32_t id) {
    Unknown_00503780_Binding* entry = &GP4_GLOBAL(Unknown_00503780_Binding, 0x0066a6b0);
    while (entry->Id != 0) {
        if (entry->Id == id) {
            if (entry->Id != 0) return entry;
            break;
        }
        ++entry;
    }
    return reinterpret_cast<Unknown_00503780_Binding*>(0xffffffffu);
}

// On screens 0x10c and 0x111, pushes the two values of a menu item into the settings object under the id of the
// option-table entry that sits (control index) places after the screen's first entry (cached on first use).
// FUNCTION: GP4 0x00503780
void __stdcall FUN_00503780(Unknown_00503780_Item* item) {
    int32_t a;
    int32_t b;
    int32_t index;
    Unknown_00503780_Binding* base;
    if (GP4_GLOBAL(uint32_t, 0x0066a200) == 0x10c) {
        a = item->ValueA;
        b = item->ValueB;
        index = item->Control - 4;
        if (DAT_00abc100 == nullptr) {
            DAT_00abc100 = FindBinding(0x1b2);
            gp4::cdecl_<0x005b4df0, void>(1, 1);
        }
        base = DAT_00abc100;
    } else if (GP4_GLOBAL(uint32_t, 0x0066a200) == 0x111) {
        a = item->ValueA;
        b = item->ValueB;
        index = item->Control - 0x19;
        if (DAT_00abc104 == nullptr) {
            DAT_00abc104 = FindBinding(0x1d1);
            gp4::cdecl_<0x005b4df0, void>(1, 1);
        }
        base = DAT_00abc104;
    } else {
        return;
    }
    const int32_t id = base[index].Id;
    gp4::cdecl_<0x005b4b70, void>(id, a);
    gp4::cdecl_<0x005b4b90, void>(id, b);
}
GP4_IMPL(0x00503780, FUN_00503780, "stdcall(ptr[0x30]:{*bytes, 0xc:u8{=4,5,6,7,0x19,0x1a,0x1b,0x1c}}) -> void; gfields={0x0066a200:u32{=0x10c,0x111,0x10c,0x111,0x100}, 0x00abc100:u32{=0,0x0066a6b0}, 0x00abc104:u32{=0,0x0066a6b0}, 0x0066a5b4*21/12:u32{=1,2,3,5,7}, 0x0066a6b0*32/12:u32{=0x1b2,0x1d1,5,7}, 0x00b2dd0c:nptr[0x2800]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,2,3,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
