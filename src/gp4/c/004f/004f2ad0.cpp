#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004f2ad0_Entry {
    uint8_t Unknown00[0x10];
    int32_t Value10;
    uint8_t Unknown14[0x14];
};
struct Unknown_004f2ad0 {
    uint8_t Unknown00[0x190];
    Unknown_004f2ad0_Entry* Entries190;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004f2ad0
int __fastcall FUN_004f2ad0(Unknown_004f2ad0* self, void* /*edx*/, int kind, int base, int limit,
                            int a4, int a5, int a6, int count, const int32_t* indices,
                            int a9, int a10, int a11, int a12, int a13, int a14, int a15,
                            int a16, int a17, int a18, int a19, int a20, int end,
                            int32_t* outSlot, int32_t* outAmount, int32_t* outId, uint8_t* outFlag) {
    *outAmount = end - base;
    *outFlag = 0;
    switch (kind) {
    case 3:
    case 4: {
        if (*outAmount > limit) {
            *outAmount = limit;
        }
        int total = self->Entries190[indices[0]].Value10;
        int i;
        for (i = 1; i < count; i++) {
            if (*outAmount <= total) {
                break;
            }
            total += self->Entries190[indices[i]].Value10;
        }
        if (i > count) {
            i = count;
        }
        i--;
        *outSlot = i;
        *outId = indices[i] + 0xfa;
        *outAmount += self->Entries190[indices[i]].Value10 - total;
        return 0;
    }
    case 5:
    case 7:
    case 8:
        *outFlag = 1;
        return 0;
    case 13:
        *outSlot = 0;
        *outId = indices[1];
        return 0;
    default:
        *outSlot = 0;
        *outId = indices[0];
        return 0;
    }
}
GP4_IMPL(0x004f2ad0, FUN_004f2ad0,
         "thiscall(ptr[0x194]:{0x190:ptr[0x280]:{0x10*16/40:u32[0..100]}}, i32[0..16], i32[-50..50], i32[-100..400], i32, i32, i32, i32{=0,1,2,3,5,8}, ptr[0x44]+4:{0*16/4:u32[0..15]}, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32[-50..600], ptr[8]:bytes, ptr[8]:bytes, ptr[8]:bytes, ptr[8]:bytes) -> i32")
