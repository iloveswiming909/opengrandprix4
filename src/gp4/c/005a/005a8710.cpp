#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a8710_Table { uint8_t Unknown00[4]; uint16_t Count04; };
struct Unknown_005a8710_Link { uint8_t Unknown00[4]; Unknown_005a8710_Table* Table04; };
struct Unknown_005a8710_Entry { uint8_t Unknown00[0x54]; int16_t Handle54; };
struct Unknown_005a8710 {
    uint8_t Unknown00[8];
    Unknown_005a8710_Link* Link08;
    uint8_t Unknown0c[0x44];
    uint16_t KnownCount50;
    uint8_t Unknown52[2];
    const uint16_t* KnownHandles54;
};
#pragma pack(pop)

// Walks every entry of the table reached through +8 then +4. An entry whose handle (+0x54) is not in this
// object's list of known handles (+0x54, count at +0x50) and for which 0x005aaf70 returns 0 is passed
// to 0x005aa600 unless its handle is -1. Returns 1 when either link is null, else 0.
// FUNCTION: GP4 0x005a8710
int32_t __fastcall FUN_005a8710(Unknown_005a8710* self) {
    if (self->Link08 == 0) {
        return 1;
    }
    Unknown_005a8710_Table* table = self->Link08->Table04;
    if (table == 0) {
        return 1;
    }
    int32_t index = 0;
    if (table->Count04 != 0) {
        do {
            Unknown_005a8710_Entry* entry = (Unknown_005a8710_Entry*)gp4::thiscall_<0x005b1b70, int32_t>(table, index);
            if (entry != 0) {
                int32_t handle = entry->Handle54;
                bool known = false;
                if (self->KnownCount50 != 0) {
                    uint16_t k = 0;
                    do {
                        if (handle == (int32_t)self->KnownHandles54[k]) {
                            known = true;
                            break;
                        }
                        k++;
                    } while (k < self->KnownCount50);
                }
                if (!known) {
                    uint8_t r = (uint8_t)gp4::thiscall_<0x005aaf70, uint32_t>(entry);
                    if (r == 0 && handle != -1) {
                        gp4::thiscall_<0x005aa600, int32_t>(entry);
                    }
                }
            }
            index++;
        } while ((uint16_t)index < table->Count04);
    }
    return 0;
}
GP4_IMPL(0x005a8710, FUN_005a8710, "thiscall(ptr[0x60]:{8:nptr[0x10]:{4:nptr[0x20]:{4:u16[0..3], 8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0xffff,0,1,2}, 0x56:u8{=0,1,2}, 0x7d:u8{=0,1}, 0xa8:nptr[0x40]:bytes}}, 0xc:ptr[0x20]:bytes}}}, 0x50:u16[0..3], 0x54:ptr[0x10]:u16[0..2]}) -> i32")
