#include <gp4/gp4.h>
#include <gp4/x87.h>

#define g_screenWidth GP4_GLOBAL(int32_t, 0x009ed5b8)
#define g_screenHeight GP4_GLOBAL(int32_t, 0x009ed5bc)
#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)
#define DAT_005fa0cc GP4_GLOBAL(float, 0x005fa0cc)
#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define DAT_005fa114 GP4_GLOBAL(float, 0x005fa114)
#define DAT_005fa118 GP4_GLOBAL(float, 0x005fa118)
#define DAT_005fa11c GP4_GLOBAL(float, 0x005fa11c)
#define DAT_005fa120 GP4_GLOBAL(float, 0x005fa120)
#define DAT_005fa124 GP4_GLOBAL(float, 0x005fa124)

#pragma pack(push, 1)
// The pooled object at 0x00b2ee40: a quad sprite (first 0x40 bytes) around a text widget (vptr at +0x40).
struct Unknown_005bb540 {
    uint8_t Unknown00[0x40];
    uint8_t Text40[0x1a4];
    float Pad1e4;
    uint8_t Unknown1e8[0x438];
    int32_t StringId620;
    float X624;
    float Y628;
    float Width62c;
    float BoxWidth630;
    float BoxHeight634;
    uint8_t Unknown638[4];
    uint32_t Colour63c;
    uint8_t Unknown640[0xc];
    int32_t Margin64c;
    uint32_t Style650;
    uint8_t Unknown654[0xc];
};
#pragma pack(pop)

typedef void(__fastcall* TextVoid_t)(void*, void*);
typedef void(__fastcall* TextPlace_t)(void*, void*, float, float, int32_t);

static __forceinline int32_t DrawText_005bd760(Unknown_005bb540* self, uint32_t scale, float width, int32_t id) {
    return gp4::thiscall_<0x005bd760, int32_t>(self->Text40, 0, 0, *(uint32_t*)&self->X624,
                                               *(uint32_t*)&self->Y628, scale, width, self->Style650, 0x3f800000u,
                                               id, self->Colour63c, self->Colour63c, self->Colour63c, 9, 0, 0, 2, 0);
}

// Lays out the text for string `id` (widening or rescaling until the string table's line count is
// reached), caches the box size, then places and draws it at (x, y).
// Spec: the letters are 0x141, which the font layout always maps to a glyph with a width; a text without any glyph has no
// width and the redraw loop never ends.
// FUNCTION: GP4 0x005bb540
void __fastcall FUN_005bb540(Unknown_005bb540* self, void* /*edx*/, float x, float y, int32_t id) {
    namespace x87 = gp4::x87;
    if (id != self->StringId620) {
        x87::Ext margin = x87::ext_i32(self->Margin64c);
        self->X624 = x87::narrow_f32(margin / x87::ext_i32(g_screenWidth));
        self->StringId620 = id;
        self->Y628 = x87::narrow_f32(margin / x87::ext_i32(g_screenHeight));
        void* text = self->Text40;
        ((TextVoid_t*)*(void**)text)[7](text, nullptr);
        DrawText_005bd760(self, 0x3f000000u, self->Width62c, id);

        int32_t count;
        float scale;
        {
            float height = gp4::thiscall_<0x005be2e0, float>(text);
            x87::Ext v = x87::ext_f32(height) + x87::ext_f32(DAT_005fa124);
            scale = x87::narrow_f32(v);
            if ((x87::fcom(v, x87::ext_f32(DAT_005fa120)) & 0x4100) != 0) {
                count = 1;
            } else if ((x87::fcom(x87::ext_f32(scale), x87::ext_f32(DAT_005fa11c)) & 0x4100) != 0) {
                count = 2;
                scale = x87::narrow_f32(x87::ext_f32(scale) * x87::ext_f32(DAT_005fa0cc));
            } else if ((x87::fcom(x87::ext_f32(scale), x87::ext_f32(DAT_005fa0d0)) & 0x4100) != 0) {
                count = 3;
                scale = x87::narrow_f32(x87::ext_f32(scale) / x87::ext_i32(count - 1));
            } else {
                gp4::Regs c = {};
                c.st_in = 1;
                x87::set_in_st(c, 0, x87::ext_f32(scale));
                gp4::call_regs(0x005daabc, c);
                count = (int32_t)c.eax + 3;
                if (count > 2) {
                    scale = x87::narrow_f32(x87::ext_f32(scale) / x87::ext_i32(count - 1));
                } else if (count == 2) {
                    scale = x87::narrow_f32(x87::ext_f32(scale) * x87::ext_f32(DAT_005fa0cc));
                }
            }
        }

        int32_t lines = DrawText_005bd760(self, *(uint32_t*)&scale,
                                          x87::narrow_f32(x87::ext_i32(count) * x87::ext_f32(self->Width62c)), id);
        while (lines < gp4::thiscall_<0x005b90c0, int32_t>((void*)0x00b36ac0, id)) {
            ++count;
            lines = DrawText_005bd760(self, *(uint32_t*)&scale,
                                      x87::narrow_f32(x87::ext_i32(count) * x87::ext_f32(self->Width62c)), id);
            if (count > 10) {
                scale = x87::narrow_f32(x87::ext_f32(scale) + x87::ext_f32(scale));
                count = 1;
            }
        }

        self->BoxWidth630 = x87::narrow_f32(x87::ext_f32(self->X624) + x87::ext_f32(self->X624) +
                                            x87::ext_f32(self->Pad1e4));
        gp4::Regs m = {};
        m.ecx = (uint32_t)(uintptr_t)text;
        m.st_out = 1;
        gp4::call_regs(0x005be2c0, m);
        x87::Ext box = x87::out_st(m, 0) * x87::ext_i32(count);
        box = x87::ext_f32(self->Y628) + x87::ext_f32(self->Y628) + box;
        float boxHeight = x87::narrow_f32(box);
        self->BoxHeight634 = boxHeight;
        gp4::thiscall_<0x005cd420, void>(self, *(uint32_t*)&self->BoxWidth630, *(uint32_t*)&boxHeight, 1, 1);
    }

    if (self->StringId620 != 0) {
        if ((x87::fcom(x87::ext_f32(x) + x87::ext_f32(self->BoxWidth630), x87::ext_f32(DAT_005fa0d0)) & 0x4100) == 0) {
            x87::Ext left = x87::ext_f32(x) - x87::ext_f32(self->BoxWidth630) - x87::ext_f32(DAT_005fa118);
            x = x87::narrow_f32(left);
            if ((x87::fcom(left, x87::ext_f32(DAT_005fa0c4)) & 0x100) != 0) {
                x = 0.0f;
            }
        }
        if ((x87::fcom(x87::ext_f32(y) + x87::ext_f32(self->BoxHeight634), x87::ext_f32(DAT_005fa0d0)) & 0x4100) == 0) {
            y = x87::narrow_f32(x87::ext_f32(y) - x87::ext_f32(self->BoxHeight634) - x87::ext_f32(DAT_005fa114));
        }
        void* text = self->Text40;
        float placeY = x87::narrow_f32(x87::ext_f32(y) + x87::ext_f32(self->Y628));
        float placeX = x87::narrow_f32(x87::ext_f32(x) + x87::ext_f32(self->X624));
        ((TextPlace_t*)*(void**)text)[1](text, nullptr, placeX, placeY, 0);
        gp4::thiscall_<0x005cd400, int32_t>(self, *(int32_t*)&x, *(int32_t*)&y);
        gp4::thiscall_<0x005cd4d0, int32_t>(self);
        ((TextVoid_t*)*(void**)text)[2](text, nullptr);
    }
}
GP4_IMPL(0x005bb540, FUN_005bb540, "thiscall(ptr[0x660]:{*bytes, 0:nptr[16]:com=IDirect3DVertexBuffer8, 0x10:i32{=0,1,2}, 0x14:u32{=0}, 0x18:u32{0,0xff000000,0xffffffff}, 0x1c:nptr[0x10]:f32, 0x20:f32{=0.5,2.0}, 0x24:f32{=0.5,2.0}, 0x28:i32{=0}, 0x2c:u8{=0,1}, 0x30:i32{=0,0,1}, 0x40:u32{=0x005fa138}, 0x68:u32{=0}, 0x88:u32{=0,2,10}, 0x8c:u32{=0,2,10}, 0xda:u8{=0,1}, 0xe0:u32{=0}, 0xe4:u32{=0}, 0x108:u32{=0}, 0x124:f32{=0.5,1.0}, 0x130:u8{=0,1}, 0x134:nptr[16]:com=IDirect3DVertexBuffer8, 0x13c:u32{=0}, 0x148:u32{=0}, 0x178:ptr[0x2151c]:layout=fontnode_hit_00b2ec28, 0x180:u32{=0}, 0x190:u32{=0}, 0x194:u32{=0}, 0x198:u32{=0}, 0x19c:u8{=0}, 0x1b0:nptr[0x40]:{0x20:nptr[0x40]:{0x20:u32{=0}}}, 0x1c4:f32{=1.0,0.5}, 0x1cc:i32{=1}, 0x1d0:i32[0..3], 0x1d4:i32[0..3], 0x1d8:u8{=0,1}, 0x1e4:f32{=0,0.25,3.5}, 0x1f4:f32{=0,0.05,0.1,0.15,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.25,1.4,1.6,1.8,2.0,2.5,3.0,4.0,6.0,9.0,20.0}, 0x1fc:f32{=0.25,1.0,2.0}, 0x608:u32{=0}, 0x60c:nptr[0x5d0]:bytes, 0x614:u32{=0}, 0x620:i32{=0,1,2,3}, 0x624:f32{=0,0.25,0.75}, 0x628:f32{=0,0.25,0.75}, 0x62c:f32{=1000,4000,10000}, 0x1f0:i32{=0}, 0x630:f32{=0.1,0.9,1.5}, 0x634:f32{=0.1,0.9,1.5}, 0x63c:u32, 0x64c:i32{=2,10,100}, 0x650:i32{=1,2}}, f32{=0,0.25,0.75,1.2}, f32{=0,0.25,0.75,1.2}, i32{=0,1,2,3}) -> void; cases=120; wall=1800; maxinsn=40000000; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b308e0*4/4:u32{=0}, 0x00b36b0c*4/4:nptr[0x20]:{0:ptr[32]:{0:u16{=0x141}, 2:u16{=0x0a,0x20}, 4:u16{=0x141}, 6:u16{=0x0a,0x20,0}, 8:u16{=0x141}}, 8:i32{=0,1}}, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x00b4764a:u8{=1}, 0x009ed5cd:u8{=0}, 0x00b47650:u32{=0}}")
