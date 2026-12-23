#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct HudSpriteFrame {
    int32_t sheetX;
    int32_t sheetY;
    int32_t framePitch;
    int32_t reserved0c;
    int32_t width;
    int32_t height;
    uint32_t flags;
};
struct HudSpriteDrawState {
    int32_t x;
    int32_t y;
    int32_t layer;
};
#pragma pack(pop)

static int32_t HudSprite_ScaleToInt(int32_t value) {
    const gp4::x87::Ext scaled = gp4::x87::ext_i32(value) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x0064ad00));
    gp4::Regs regs{};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0, scaled);
    gp4::call_regs(0x005daabc, regs);
    return static_cast<int32_t>(regs.eax);
}

// FUNCTION: GP4 0x004a96a0
int __cdecl D3D_HudSprite_BlitFrameFromSheet() {
    HudSpriteFrame* frame = GP4_GLOBAL(HudSpriteFrame*, 0x00a6987c);
    HudSpriteDrawState* draw = GP4_GLOBAL(HudSpriteDrawState*, 0x00a69878);
    const int32_t frameIndex = GP4_GLOBAL(int32_t, 0x00a69880);
    int32_t sourceLeft = frame->sheetX + frame->framePitch * frameIndex;
    int32_t width = frame->width;
    int32_t height = frame->height;
    int32_t sourceTop;
    int32_t sourceRight;
    int32_t sourceBottom;
    int32_t destLeft;
    int32_t destTop;
    if ((frame->flags & 1) == 0) {
        sourceTop = frame->sheetY;
        sourceRight = sourceLeft + width;
        sourceBottom = sourceTop + height;
        destLeft = draw->x;
        destTop = draw->y;
    } else {
        if ((frame->flags & 2) == 0) {
            sourceTop = frame->sheetY;
            sourceRight = sourceLeft + width;
            sourceBottom = sourceTop + height;
        } else {
            sourceLeft += sourceLeft;
            sourceTop = 0x161;
            sourceBottom = height * 2 + 0x161;
            sourceRight = sourceLeft + width * 2;
        }
        width = HudSprite_ScaleToInt(width);
        height = HudSprite_ScaleToInt(height);
        destLeft = HudSprite_ScaleToInt(draw->x);
        destTop = HudSprite_ScaleToInt(draw->y);
    }
    const int32_t destRight = destLeft + width;
    const int32_t destBottom = destTop + height;
    if (draw->layer > 6 || GP4_ARRAY(int32_t, 0x0064ae34)[draw->layer] == -1) {
        gp4::cdecl_<0x004a7f40, uint8_t>(sourceLeft, sourceTop, sourceRight, sourceBottom,
            destLeft, destTop, destRight, destBottom);
    }
    return 0;
}
GP4_IMPL(0x004a96a0, D3D_HudSprite_BlitFrameFromSheet, "cdecl() -> i32; gfields={0x00a6987c:ptr[0x20]:{0x00:i32[-64..64],0x04:i32[-64..64],0x08:i32[1..128],0x10:i32[1..128],0x14:i32[1..128],0x18:u32{=0,1,3}},0x00a69880:i32[0..3],0x00a69878:ptr[0x10]:{0x00:i32[-256..256],0x04:i32[-256..256],0x08:i32[0..8]},0x0064ad00:f32{=0.5,1.0,2.0},0x0064ae34:u32{=0xffffffff,0},0x0064ae38:u32{=0xffffffff,0},0x0064ae3c:u32{=0xffffffff,0},0x0064ae40:u32{=0xffffffff,0},0x0064ae44:u32{=0xffffffff,0},0x0064ae48:u32{=0xffffffff,0},0x0064ae4c:u32{=0xffffffff,0}}")
