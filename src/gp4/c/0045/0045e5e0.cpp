#include <gp4/gp4.h>

#pragma pack(push, 1)
struct RenderViewport_0045e5e0 {
    uint32_t x;
    uint32_t y;
    uint32_t width;
    uint32_t height;
    float minZ;
    float maxZ;
};
struct RenderTargetRecord_0045e5e0 {
    uint32_t width;
    uint32_t height;
    uint32_t Unknown08;
    int32_t type;
    int32_t viewX;
    uint32_t viewY;
    uint32_t surface;
};
struct RenderStack_0045e5e0 {
    uint8_t Unknown00[4];
    void* engine;
    uint8_t Unknown08[4];
    RenderTargetRecord_0045e5e0* targets;
    uint8_t Unknown10[4];
    int32_t* stack;
    int32_t depth;
    int32_t viewportIndex;
    uint8_t Unknown20[0x20];
    int32_t current;
    RenderViewport_0045e5e0 saved[1];
};
#pragma pack(pop)

// Makes render target `target` current: saves the viewport, then either begins rendering to the
// target's own surface, or pushes it on the target stack, sets its viewport, clears it and begins
// the scene. A failed begin leaves no current target.
// FUNCTION: GP4 0x0045e5e0
int __fastcall PushAndBeginViewportRender(RenderStack_0045e5e0* self, void* /*edx*/, int32_t target,
                                          int32_t arg2, uint32_t clearFlags, uint32_t color,
                                          uint32_t depthValue, uint32_t stencil) {
    int result;
    self->current = target;
    gp4::thiscall_<0x0044cb00, int>(self->engine, &self->saved[self->viewportIndex]);
    RenderTargetRecord_0045e5e0* record = &self->targets[self->current];
    if (record->viewX == -1) {
        result = gp4::thiscall_<0x0044b400, int>(self->engine, record->surface, arg2, clearFlags,
                                                 color, depthValue, stencil, 0);
    } else {
        self->stack[self->depth] = self->current;
        self->depth = self->depth + 1;
        RenderViewport_0045e5e0 viewport;
        viewport.x = self->targets[self->current].viewX;
        viewport.y = self->targets[self->current].viewY;
        viewport.width = self->targets[self->current].width;
        viewport.height = self->targets[self->current].height;
        viewport.minZ = 0.0f;
        viewport.maxZ = 1.0f;
        gp4::thiscall_<0x0044cad0, int>(self->engine, &viewport);
        if (clearFlags != 0) {
            int32_t rect[4];
            rect[0] = viewport.x;
            rect[1] = viewport.y;
            rect[2] = viewport.x + viewport.width;
            rect[3] = viewport.y + viewport.height;
            if ((clearFlags & 2) != 0 && self->targets[self->current].type == 0x4b) {
                clearFlags |= 4;
            }
            gp4::thiscall_<0x0044cb20, int>(self->engine, 1, rect, clearFlags, color, depthValue,
                                            stencil);
        }
        result = gp4::thiscall_<0x0044ad60, int>(self->engine, 1);
    }
    if ((uint8_t)result == 0) {
        self->current = -1;
    }
    return result;
}
GP4_IMPL(0x0045e5e0, PushAndBeginViewportRender, "thiscall(ptr[0x100]:{4:ptr[0x2500]:{4:ptr[0x40]:{0x24:ptr[0x140]:{0x40*4/76:ptr[0x10]:com=IDirect3DSurface8, 0x44*4/76:nptr[0x10]:com=IDirectSound8, 0x48*4/76:u32{=0xffffffff}}}, 8:ptr[0x10]:com=IDirect3DDevice8},0xc:ptr[0x80]:{0x0c*4/28:u32{=0x4b,0x4d}, 0x10*4/28:u32{=0xffffffff,0,5}, 0*4/28:u32[0..640], 4*4/28:u32[0..480], 0x18*4/28:u32[0..3]}, 0x14:ptr[0x40]:bytes, 0x18:u32[0..3], 0x1c:u32[0..3]}, i32[0..3], ptr[0x20]:bytes, i32{=0,1,2,3}, i32,i32{=0x3f800000}, i32{=0}) -> i32")
