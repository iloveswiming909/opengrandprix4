#include <gp4/gp4.h>

#pragma pack(push, 1)
struct StreamInfo_0046b3d0 {
    uint8_t Unknown00[0x80];
    int32_t Start80;
    int32_t Length84;
};
struct StreamSlot_0046b3d0 {
    StreamInfo_0046b3d0* Info;
    uint8_t Unknown04[8];
};
#pragma pack(pop)

#define DAT_00a05c28 GP4_GLOBAL(int, 0x00a05c28)
#define DAT_00a05c2c GP4_GLOBAL(int, 0x00a05c2c)

// Seek on a stream: when the global stream table is active the offset is relative to the current
// slot's start (origin 0), the current position (1) or its end (2); otherwise a plain forward.
// FUNCTION: GP4 0x0046b3d0
int __stdcall FUN_0046b3d0(int stream, int offset, int origin) {
    if (DAT_00a05c28 == 0) {
        return gp4::cdecl_<0x005dcb47, int>(stream, offset, origin);
    }
    StreamInfo_0046b3d0* info = GP4_ARRAY(StreamSlot_0046b3d0, 0x00a0370c)[DAT_00a05c2c].Info;
    if (origin == 0) {
        gp4::cdecl_<0x005dcb47, int>(stream, info->Start80 + offset, 0);
        return 0;
    }
    if (origin == 1) {
        gp4::cdecl_<0x005dcb47, int>(stream, offset, 1);
        return 0;
    }
    if (origin == 2) {
        gp4::cdecl_<0x005dcb47, int>(stream, (info->Length84 + info->Start80) - offset, 0);
        return 0;
    }
    return 1;
}
GP4_IMPL(0x0046b3d0, FUN_0046b3d0, "stdcall(ptr[0x40]:bytes, i32[-8..8], i32[0..3]) -> i32; gfields={0x00a05c28:u32{=0,1}, 0x00a05c2c:u32{=0,1,2,3}, 0x00a0370c*4/0xc:ptr[0x90]:bytes}")
