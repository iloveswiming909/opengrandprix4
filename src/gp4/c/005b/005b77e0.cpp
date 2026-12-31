#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Control_005b77e0 {
    uint8_t Unknown00[0x30];
    int32_t Type30;
};
#pragma pack(pop)

#define g_apGuiControlById GP4_ARRAY(Control_005b77e0*, 0x00b3d52c)

// Adds a graph to the graph window (control type 0xb) with this id through 0x005c6d90 and returns 1; returns 0
// when the control does not exist or has another type.
// FUNCTION: GP4 0x005b77e0
uint8_t __stdcall FUN_005b77e0(int32_t id, uint32_t colour, const float* xValues, const float* yValues, int32_t count,
                               uint32_t span, const int32_t* labels, uint32_t highPosition, uint32_t lowPosition) {
    Control_005b77e0* control = g_apGuiControlById[id];
    if (control != nullptr && control->Type30 == 0xb) {
        gp4::thiscall_<0x005c6d90, void>(control, colour, xValues, yValues, count, span, labels, highPosition,
                                         lowPosition);
        return 1;
    }
    return 0;
}
GP4_IMPL(0x005b77e0, FUN_005b77e0, "stdcall(i32{=8,8,8,8,0,9}, u32, nptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, ptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, i32[0..6], f32{=1.0,2.5,7.0}, nptr[0x10]:{0:u32[0..5],4:u32[0..5],8:u32[0..5],12:u32{=0}}, f32{=0.0,0.1,0.5,0.9,1.0}, f32{=0.0,0.25,0.6,1.0}) -> u8; cases=120; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off; gfields={0x00b3d550:u32{=0}}")
