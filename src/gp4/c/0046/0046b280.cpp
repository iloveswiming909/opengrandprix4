#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046b280_Arg {
    uint8_t Unknown00[0x10];
    int32_t Field10;
};
struct Unknown_0046b280_Slot {
    int32_t Value00;
    int32_t Value04;
    int32_t Unknown08;
};
#pragma pack(pop)

// Read-stream step: with the flag at 0x00a05c28 clear, consumes one unit of the counter at 0x00a05c30
// (setting the flag) and forwards to 0x005dc52c. Otherwise steps the index at 0x00a05c2c down and, while it
// stays positive, calls 0x005dcb47 on the file in 0x00a03a18 and 0x005dca8d with arg->Field10, using the
// slot's values.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046b280
int32_t __stdcall File_CloseWadOrDisk(Unknown_0046b280_Arg* arg) {
    if (GP4_GLOBAL(int32_t, 0x00a05c28) == 0) {
        if (GP4_GLOBAL(int32_t, 0x00a05c30) != 0) {
            GP4_GLOBAL(int32_t, 0x00a05c30) = GP4_GLOBAL(int32_t, 0x00a05c30) - 1;
            GP4_GLOBAL(int32_t, 0x00a05c28) = 1;
        }
        return gp4::cdecl_<0x005dc52c, int>(arg);
    }
    if (GP4_GLOBAL(int32_t, 0x00a05c2c) > 0) {
        int32_t index = GP4_GLOBAL(int32_t, 0x00a05c2c) - 1;
        GP4_GLOBAL(int32_t, 0x00a05c2c) = index;
        if (index > 0) {
            gp4::cdecl_<0x005dcb47, int>(GP4_GLOBAL(int32_t, 0x00a03a18),
                                         GP4_ARRAY(Unknown_0046b280_Slot, 0x00a03710)[index].Value00, 0);
            gp4::cdecl_<0x005dca8d, int>(arg->Field10,
                                         GP4_ARRAY(Unknown_0046b280_Slot, 0x00a03710)[index].Value04);
        }
    }
    return 0;
}
GP4_IMPL(0x0046b280, File_CloseWadOrDisk, "stdcall(ptr[0x20]:{0x10:u32[0..0x1f]}) -> i32; gfields={0x00a05c28:u32{=0,1}, 0x00a05c2c:u32{=0,1,2,3}, 0x00a05c30:u32{=0,1,2}, 0x00a03a18:ptr[0x40]:bytes}")
