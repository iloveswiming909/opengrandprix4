#include <gp4/gp4.h>

#pragma pack(push, 1)
// One queued scene object (0x20 bytes, 320 slots at 0x00a53ad8).
struct Unknown_a53ad8 {
    uint32_t CarTag;                 // low byte indexes DAT_00a51980
    uint32_t Model;                  // 0 ends the list; bit 0 is a flag
    int32_t PosX, PosY, PosZ;
    int32_t AngleA, AngleB, AngleC;  // 16-bit angles
};
#pragma pack(pop)

#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0a34 GP4_GLOBAL(float, 0x005f0a34)
#define DAT_005f0a84 GP4_GLOBAL(float, 0x005f0a84)

static __forceinline int signedAngle(int angle) {
    if (angle > 0x8000) angle -= 0x10000;
    return angle;
}

// The original converts each angle through arg2's stack slot (arg2 itself lives in ebx), which
// the caller can see afterwards; the helper keeps that store.
static __declspec(noinline) float angleThroughSlot(int32_t* slot, int32_t angle, float scale) {
    *slot = signedAngle(angle);
    return (float)*slot * scale;
}

// FUNCTION: GP4 0x0049c6b0
void __cdecl FUN_0049c6b0(int32_t arg1, int32_t arg2, uint8_t reflected, int32_t arg4, int32_t arg5) {
    const Unknown_a53ad8* objects = GP4_ARRAY(Unknown_a53ad8, 0x00a53ad8);
    const int32_t owner = arg2;  // arg2's stack slot is reused for the angle conversions
    for (uint32_t i = 0; i < 320; ++i) {
        uint32_t model = objects[i].Model;
        if (model == 0) return;
        model &= 0xfffffffe;
        if (model == 0) continue;
        const uint32_t entry = GP4_ARRAY(uint32_t, 0x00a51980)[objects[i].CarTag & 0xff];
        if (entry == 0xffffffff) continue;
        const uint32_t car = (entry & 0x1f) - 1;
        if (car >= 0x16) continue;

        const float roll = angleThroughSlot(&arg2, objects[i].AngleB, DAT_005f0a84);
        const float yaw = angleThroughSlot(&arg2, objects[i].AngleA, DAT_005f0a34);
        const float pitch = angleThroughSlot(&arg2, objects[i].AngleC, DAT_005f0a84);
        const float x = (float)objects[i].PosX * DAT_005f082c * DAT_005f0828;
        const float y = (float)objects[i].PosY * DAT_005f082c * DAT_005f0828;
        const float z = (float)objects[i].PosZ * DAT_005f082c * DAT_005f0828;

        float matrix[16];
        gp4::stdcall_<0x0055d1c9, int>(matrix, yaw, roll, pitch);
        matrix[12] = x;
        matrix[13] = y;
        matrix[14] = z;

        if (reflected) {
            gp4::thiscall_<0x0048a880, int>(GP4_ARRAY(void*, 0x00a51fd8)[car],
                                            GP4_GLOBAL(uint32_t, 0x00a519e8),
                                            GP4_GLOBAL(uint32_t, 0x00a512b4),
                                            arg4, arg1, model, matrix, arg5, owner);
        } else {
            gp4::thiscall_<0x00489a10, int>(GP4_ARRAY(void*, 0x00a51fd8)[car],
                                            arg1, model, matrix, owner);
        }
    }
}
GP4_IMPL(0x0049c6b0, FUN_0049c6b0, "cdecl(ptr[0x200]:{0xc*8/16:f32{=1000000.0}}, i32, u32{=0,1,0x100}, i32, i32) -> void; gfields={0x00a53ad8:u32[0..2], 0x00a53adc:nptr[0x200]:bytes, 0x00a53ae0*6/4:i32[-100000..100000], 0x00a53af8:u32[0..2], 0x00a53afc:u32{=1,0}, 0x00a53b00*6/4:i32{=0,0x8000,0x8001,0xffff,100}, 0x00a53b18:u32[0..2], 0x00a53b1c:nptr[0x200]:bytes, 0x00a53b20*6/4:i32[-70000..70000], 0x00a53b3c:u32{=0}, 0x00a51980:u32{=1,0xffffffff}, 0x00a51984:u32{=0x16,1}, 0x00a51988:u32{=0x17,0,2}, 0x00a51fd8:ptr[0x4a10]:bytes, 0x00a51fdc:ptr[0x4a10]:bytes, 0x00a5202c:ptr[0x4a10]:bytes, 0x009fb408:ptr[0x100]:bytes, 0x00a519e8:ptr[0x100]:bytes, 0x00a512b4:ptr[0x100]:bytes}")
