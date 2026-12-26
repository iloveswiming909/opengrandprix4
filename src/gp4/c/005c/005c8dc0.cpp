#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c8dc0 {
    uint8_t* Items00;
    uint8_t Unknown04[0xc];
    int32_t Count10;
    float Float14;
    float Float18;
    uint32_t* Table1c;
    uint8_t Unknown20[4];
    uint32_t Field24;
};
#pragma pack(pop)

#define DAT_005fa12c GP4_GLOBAL(float, 0x005fa12c)
#define DAT_00b471c4 GP4_GLOBAL(uint32_t, 0x00b471c4)

// Rebuilds the 0x5e4-byte record array at +0: clears any old records, sizes the new array from
// the source object selected through the table object at 0x00b471c4, then initialises each record.
// The spec keeps that selected source range empty; the per-record font-renderer path is not exercised.
// FUNCTION: GP4 0x005c8dc0
int32_t __fastcall FUN_005c8dc0(Unknown_005c8dc0* self, void* /*edx*/, int32_t index, float scale,
                                int32_t arg2, int32_t arg3, int32_t arg4) {
    if (self->Items00 != 0) {
        int32_t i = 0;
        if (self->Count10 > 0) {
            uint32_t offset = 0;
            do {
                gp4::thiscall_<0x005d27b0, void>(self->Items00 + offset);
                i++;
                offset += 0x5e4;
            } while (i < self->Count10);
        }
        uint8_t* items = self->Items00;
        if (items != 0) {
            gp4::stdcall_<0x005dbbb0, void>((int32_t)(uintptr_t)items, 0x5e4,
                                            *(int32_t*)(items - 4), 0x005c8c80);
            gp4::cdecl_<0x00446a60, int32_t>((int32_t)(uintptr_t)(items - 4));
        }
        self->Items00 = 0;
    }
    self->Count10 = 0;

    int32_t source = gp4::thiscall_<0x005bcd00, int32_t>((void*)(uintptr_t)DAT_00b471c4, index);
    if (source != 0 && *(int32_t*)(source + 0x18) != 0) {
        self->Count10 = (*(int32_t*)(source + 0x20) - *(int32_t*)(source + 0x1c)) + 1;
    }

    int32_t count = self->Count10;
    uint32_t allocation = gp4::cdecl_<0x00446a40, uint32_t>((uint32_t)count * 0x5e4u + 4u);
    uint8_t* records = 0;
    if (allocation != 0) {
        records = (uint8_t*)(uintptr_t)(allocation + 4);
        *(int32_t*)(uintptr_t)allocation = count;
        gp4::stdcall_<0x005dbb2e, void>((int32_t)(uintptr_t)records, 0x5e4, count,
                                        0x005c8c60, 0x005c8c80);
    }
    self->Items00 = records;

    float accumulated = 0.0f;
    if (self->Count10 > 0) {
        scale = scale * DAT_005fa12c;
        float increment = self->Float18;
        int32_t i = 0;
        uint32_t offset = 0;
        do {
            gp4::thiscall_<0x005c8c90, void>(self->Items00 + offset,
                *(int32_t*)(source + 0x1c) + i,
                *(uint32_t*)(*(int32_t*)(source + 0x28) + i * 4),
                arg3,
                accumulated,
                scale * self->Float14,
                increment,
                self->Table1c[i],
                self->Field24,
                arg2,
                arg4);
            increment = self->Float18;
            i++;
            accumulated = increment + accumulated;
            offset += 0x5e4;
        } while (i < self->Count10);
    }
    return self->Count10;
}

#define VTAB_005c8dc0 "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
#define ITEMS_005c8dc0 "nptr[0x1000]+4:{0:u32{=0}, 4:" VTAB_005c8dc0 ", 0x5e8:" VTAB_005c8dc0 ", 0xbcc:" VTAB_005c8dc0 "}"
#define SRC_005c8dc0 "nptr[0x40]:{0x18:u32{=0,1}, 0x1c:u32{=0}, 0x20:u32{=0}, 0x28:ptr[0x40]:{0:u32{=0,1}}}"

GP4_IMPL(0x005c8dc0, FUN_005c8dc0, "thiscall(ptr[0x28]:{0:" ITEMS_005c8dc0 ", 0x10:i32[-1..2], 0x14:f32[-1000..1000], 0x18:f32[-1000..1000], 0x1c:ptr[0x40]:{0:u32{=0}}, 0x24:u32{=1,2}}, i32[0..2], f32[-1000..1000], u32{=0,1}, i32[0..3], u32{=0x3f800000}) -> i32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; gfields={0x00b471c4:ptr[0x40]:{0x14:" SRC_005c8dc0 ", 0x18:u32{=0}}}; comfail=off")
