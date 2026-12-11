#include <gp4/gp4.h>

// Resizes three parallel arrays (two of dwords at +0x3c8/+0x3cc, one of bytes at +0x3d0) to `count`
// elements: each new array is zeroed, then the first min(old,count) elements are copied back.
// FUNCTION: GP4 0x005ca040
void __fastcall FUN_005ca040(uint8_t* self, void* /*edx*/, int count) {
    int keep = *(int*)(self + 0x3c4);
    int32_t* oldA = 0;
    int32_t* oldB = 0;
    uint8_t* oldC = 0;
    int i;
    if (keep > count) keep = count;

    if (*(int32_t**)(self + 0x3c8) != 0) {
        oldA = (int32_t*)gp4::cdecl_<0x00446a40, int>(keep * 4);
        for (i = 0; i < keep; i++) oldA[i] = (*(int32_t**)(self + 0x3c8))[i];
        gp4::cdecl_<0x00446a60, int>(*(int32_t**)(self + 0x3c8));
        *(int32_t**)(self + 0x3c8) = 0;
    }
    *(int32_t**)(self + 0x3c8) = (int32_t*)gp4::cdecl_<0x00446a40, int>(count * 4);
    for (i = 0; i < count; i++) (*(int32_t**)(self + 0x3c8))[i] = 0;
    if (oldA != 0) {
        for (i = 0; i < keep; i++) (*(int32_t**)(self + 0x3c8))[i] = oldA[i];
        gp4::cdecl_<0x00446a60, int>(oldA);
    }

    if (*(int32_t**)(self + 0x3cc) != 0) {
        oldB = (int32_t*)gp4::cdecl_<0x00446a40, int>(keep * 4);
        for (i = 0; i < keep; i++) oldB[i] = (*(int32_t**)(self + 0x3cc))[i];
        gp4::cdecl_<0x00446a60, int>(*(int32_t**)(self + 0x3cc));
        *(int32_t**)(self + 0x3cc) = 0;
    }
    *(int32_t**)(self + 0x3cc) = (int32_t*)gp4::cdecl_<0x00446a40, int>(count * 4);
    for (i = 0; i < count; i++) (*(int32_t**)(self + 0x3cc))[i] = 0;
    if (oldB != 0) {
        for (i = 0; i < keep; i++) (*(int32_t**)(self + 0x3cc))[i] = oldB[i];
        gp4::cdecl_<0x00446a60, int>(oldB);
    }

    if (*(uint8_t**)(self + 0x3d0) != 0) {
        oldC = (uint8_t*)gp4::cdecl_<0x00446a40, int>(keep);
        for (i = 0; i < keep; i++) oldC[i] = (*(uint8_t**)(self + 0x3d0))[i];
        gp4::cdecl_<0x00446a60, int>(*(uint8_t**)(self + 0x3d0));
        *(uint8_t**)(self + 0x3d0) = 0;
    }
    *(uint8_t**)(self + 0x3d0) = (uint8_t*)gp4::cdecl_<0x00446a40, int>(count);
    for (i = 0; i < count; i++) (*(uint8_t**)(self + 0x3d0))[i] = 0;
    if (oldC != 0) {
        for (i = 0; i < keep; i++) (*(uint8_t**)(self + 0x3d0))[i] = oldC[i];
        gp4::cdecl_<0x00446a60, int>(oldC);
    }

    *(int*)(self + 0x3c4) = count;
}
GP4_IMPL(0x005ca040, FUN_005ca040, "thiscall(ptr[0x3e0]:{*bytes, 0x3c4:i32[0..16], 0x3c8:nptr[0x48]:bytes, 0x3cc:nptr[0x48]:bytes, 0x3d0:nptr[0x48]:bytes}, i32[0..16]) -> void")
