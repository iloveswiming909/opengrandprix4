#include <gp4/gp4.h>

// If *self is set, draws that graph (0x005c4260) with the view rectangle at +0x84..+0x90 of `view`, the data
// ranges held in self+4..+0x10 and the scales at +0x2ac..+0x2bc of `view`. Callers read edx (the high half).
// FUNCTION: GP4 0x005c4760
uint64_t __fastcall FUN_005c4760(int32_t* self, void* /*edx*/, const int32_t* view) {
    const int32_t graph = self[0];
    if (graph == 0) return 0;
    typedef uint64_t(__fastcall * Draw_t)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t,
                                          int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    return reinterpret_cast<Draw_t>(0x005c4260)(graph, graph, view[0x84 / 4], view[0x88 / 4], view[0x8c / 4],
                                                view[0x90 / 4], self[2], self[1], self[4], self[3],
                                                view[0x2b0 / 4], view[0x2ac / 4], view[0x2bc / 4],
                                                view[0x2b8 / 4]);
}
GP4_IMPL(0x005c4760, FUN_005c4760, "thiscall(ptr[0x40]:{0:nptr[0x48]:{*bytes, 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100], 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100], 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100]}}}, 0xc:u32{=0}, 0x30:nptr[16]:com=IDirect3DVertexBuffer8, 0x3c:i32[-1..2]}, 4:i32, 8:i32, 0xc:f32{=1.0,2.5,-3.0}, 0x10:f32{=1.0,0.5,7.0}}, ptr[0x2c0]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x2ac:f32[1..100], 0x2b0:f32[-100..0], 0x2b8:f32[1..100], 0x2bc:f32[-100..0]}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off")
