#include <gp4/gp4.h>

#pragma pack(push, 1)
struct WheelSlot {  // 0x78 bytes
    int32_t Part;
    uint8_t Unknown04[0x58];
    int32_t View;  // -1: not drawn
    uint8_t Unknown60[0x18];
};
struct WheelTable {
    uint8_t Unknown0000[0x3c4c];
    WheelSlot Slots[1];
};
struct WheelVec3 {
    float X, Y, Z;
};
struct WheelPart {
    uint8_t Unknown0000[0x364];
    WheelVec3 Position364;
    uint8_t Unknown0370[0x47ec];
    int32_t HitCount4B5C;
};
struct WheelProbe {  // 0x34 bytes
    WheelVec3 Position;
    float Radius;
    uint8_t Unknown10[0x24];
};
struct WheelRenderer {
    uint8_t Unknown0000[0xc];
    void* Device0C;
    uint8_t Unknown0010[4];
    WheelTable* Table14;
    void* Viewports18;
    WheelProbe Probes1C[1];
    uint8_t Unknown0050[0x450];
    int32_t ActiveView4A0;
    uint8_t Unknown04A4[0x10bc];
    int32_t Views1560[4];
    uint8_t Unknown1570[0x88];
    WheelPart** Parts15F8;
};
#pragma pack(pop)

#define DAT_009fa984 GP4_GLOBAL(int32_t, 0x009fa984)
#define g_pWeatherManager GP4_GLOBAL(void*, 0x00a53348)

// Draws the marks of one slot on its part: finds the triangles near the part's position, switches
// to the part's viewport if another one is active, and renders. Without a view or a hit the part's
// hit count is cleared.
// FUNCTION: GP4 0x0048f860
void __fastcall FUN_0048f860(WheelRenderer* self, void* /*edx*/, int slotIndex, void* triangles) {
    const int part = self->Table14->Slots[slotIndex].Part;
    if (self->Table14->Slots[slotIndex].View != -1) {
        WheelProbe* probe = &self->Probes1C[part];
        probe->Radius = 2.5f;
        const WheelVec3 position = self->Parts15F8[part]->Position364;
        probe->Position = position;
        if ((int8_t)gp4::cdecl_<0x004b38d0, int>(triangles, probe) != 0) {
            const int hits = gp4::thiscall_<0x00490e40, int>(self, triangles, slotIndex, 0);
            if (hits != 0) {
                self->Parts15F8[part]->HitCount4B5C = hits;
                const int view = self->Views1560[self->Table14->Slots[slotIndex].View];
                if (self->ActiveView4A0 != view) {
                    if (self->ActiveView4A0 != -1) gp4::thiscall_<0x0045e740, void>(self->Viewports18);
                    if ((uint8_t)gp4::thiscall_<0x0045e5e0, int>(self->Viewports18, view, 0, 1, -1, 1.0f, 0) != 0) {
                        self->ActiveView4A0 = view;
                        if (DAT_009fa984 == 0) gp4::thiscall_<0x00493700, void>(self);
                        gp4::thiscall_<0x0044d290, int>(self->Device0C, 7, 0);
                        gp4::thiscall_<0x0044d290, int>(self->Device0C, 0xe, 0);
                        gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 0);
                    } else {
                        self->ActiveView4A0 = -1;
                    }
                }
                gp4::thiscall_<0x00490970, void>(self, slotIndex);
                return;
            }
        }
    }
    self->Parts15F8[self->Table14->Slots[slotIndex].Part]->HitCount4B5C = 0;
    gp4::thiscall_<0x0048a5a0, void>(self->Parts15F8[self->Table14->Slots[slotIndex].Part], -1);
}
GP4_IMPL(0x0048f860, FUN_0048f860,
         "thiscall(ptr[0x99e0]:{0x1560*4/4:i32{=0,1,2,3}, 0x99bc:ptr[0x28]:{0x00:f32{=0.25,0.5,1.0,2.0,100.0},"
         "0x08:f32{=0.0,0.25,0.5,0.9,1.0,1.5},0x18:f32{=0.0,0.5,-0.7,3.0},0x20:f32{=0.0,0.6,-0.2,5.0}},"
         " 0x2218:f32{=0.0,-0.5,0.8,-0.1}, 0x2220:f32{=0.0,-0.6,0.3,0.9}, 0x2c*2/0x34:u32[0..3], 0x30:u32{=0,1},"
         " 0x34:u32{=4}, 0x38:u32[0..3], 0x3c:u32{=3}, 0x40:u32[0..3], 0x44:u32[0..2], 0x48:ptr[0x40]:u16[0..3],"
         " 0x4c:u32[0..3], 0x64:u32{=0,1}, 0x68:u32{=4}, 0x6c:u32[0..3], 0x70:u32{=3}, 0x74:u32[0..3],"
         " 0x78:u32[0..2], 0x7c:ptr[0x40]:u16[0..3], 0x80:u32[0..3], 0xc:ptr[0x2ba0]:{*bytes, 0x34*256/4:u32{=0,1},"
         " 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,"
         "1}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1],"
         " 4:ptr[0x40]:{0x24:ptr[0x200]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0x559:u8[0..4], 0xe74:u8[0..6],"
         " 0x1f78:u8[0..6], 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{0,1,0xff}, 0x1fa4:u8[0..1], 0x1fa8:ptr[0x50]:bytes,"
         " 0x1fac:u8[0..1], 0x1fb0:u32{=0,1}, 0x1fc0:u32{=12,20,24}, 0x24b9:u8{=0}, 0x2058*32/4:f32, 0x20d8:u8{=0,"
         "1}, 0x20e0*0x1a/4:f32, 0x574*256/1:u8{0xff,0xff,0,1,2}}, 0x14:ptr[0x3e00]:{0x3c4c*2/0x78:i32{=0,1},"
         " 0x3c58*3/4:f32, 0x3c64*16/4:f32, 0x3ca8*2/0x78:i32{=-1,0,1,2,3}, 0x3cd0*3/4:f32, 0x3cdc*16/4:f32},"
         " 0x18:ptr[0x100]:{4:ptr[0x2500]:{4:ptr[0x40]:{0x24:ptr[0x140]:{0x40*4/76:ptr[0x10]:com=IDirect3DSurface8,"
         " 0x44*4/76:nptr[0x10]:com=IDirectSound8, 0x48*4/76:u32{=0xffffffff}}}, 8:ptr[0x10]:com=IDirect3DDevice8,"
         " 0x24b9:u8{=0}}, 0xc:ptr[0x80]:{0x0c*4/28:u32{=0x4b,0x4d}, 0x10*4/28:u32{=0xffffffff,0,5},"
         " 0*4/28:u32[0..640], 4*4/28:u32[0..480], 0x18*4/28:u32[0..3]}, 0x14:ptr[0x40]:bytes, 0x18:u32[0..3],"
         " 0x1c:i32[0..3], 0x40:i32{=-1,0,1}}, 0x15f4:ptr[0x10]:{0:ptr[0x240]:{0x0:ptr[0x40]:{0x10:u32{=0x005a8350,"
         "0x00457260}}, 0x1b0:u32{=4}, 0x1b4:ptr[0x100]:{0x4*4/0x34:u32{=0},"
         " 0x8*4/0x34:ptr[0x20]:{0x0:ptr[0x50]:{0x00*2/0x14:u32,0x10*2/0x14:f32{=0.0,0.5,1.0,2.0}},"
         " 0x14:ptr[0x100]:bytes, 0x18:ptr[0x130]:bytes, 4:ptr[0x100]:{*bytes, 0*4/0x3c:f32{=0.5,2.0,10.0},"
         " 0x14*4/0x3c:f32{=0.0,1.0,-1.0}, 0x18*4/0x3c:f32{=0.0,1.0,-1.0,20.0}, 0x1c*4/0x3c:f32{=0.0,1.0,-1.0},"
         " 0x2c*4/0x3c:f32{=0.0,1.0,-2.0,8.0}, 0x30*4/0x3c:f32{=0.0,1.0,-2.0,8.0,-200.0}, 0x34*4/0x3c:f32{=0.0,1.0,"
         "-2.0,8.0}, 0x38*4/0x3c:u8{=1}}}, 0xc*4/0x34:i32{=0,1}, 0x14*4/0x34:u32{=1}}, 0x1b8:ptr[0x100]:bytes,"
         " 0x1ec:u32{=0}}}, 0x15f8:ptr[0x10]:{0*2/4:ptr[0x4b60]:{0*54/4:u32, 0x364*3/4:f32{=-20.0,1.0,8.0,40.0,"
         "80.0}, 0x4b5c:u32}}, 0x4a0:i32{=0xffffffff,0,1,2,3}, 0x99c4:u32{=0,1}}, i32{=0,1}, ptr[0x2018]:{*bytes,"
         " 4:ptr[0x40]:{0*4/2:u16[0..3], 8*28/2:u16[0..3]}, 8*4096/2:u16[0..7], 0x2008:f32{=0.0}, 0x200c:f32{=1.0},"
         " 0x2010:f32{=0.0}, 0x2014:f32{=1.0}}) -> void; gfields={0x00a4dbe4:u32{=0,1,2}, 0x00a4d734*4/4:i32{=0,1},"
         " 0x007ad894:u32{=0x10,1}, 0x009fa984:u32{=0,1}, 0x00a53348:ptr[0x100]:{*bytes, 4:ptr[0x2200]:{*bytes,"
         " 8:ptr[16]:com=IDirect3DDevice8}}}")
