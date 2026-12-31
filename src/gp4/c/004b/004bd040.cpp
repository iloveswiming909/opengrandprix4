#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TVOverlaySlot {  // 0x18 bytes
    int32_t Car;
    int32_t Priority;
    int32_t Element;  // 0x10: empty
    uint8_t Unknown0C[0xc];
};
struct TVOverlay {
    uint8_t Unknown0000[0x1b40];
    TVOverlaySlot Slots1B40[16];
    int32_t ActiveSlot1CC0;  // 16: none
    uint8_t Unknown1CC4[0xc];
    int32_t StatsOwner1CD0;  // owner the statistics were collected for
    uint8_t Unknown1CD4[0x214];
    int32_t Owner1EE8;
};
#pragma pack(pop)

#define g_bTwoPlayer_SecondHumanEnabled GP4_GLOBAL(uint8_t, 0x007c2e6c)

// Picks the TV overlay's active slot and draws its element, after collecting the names and statistics
// again when the owner changed. Elements 1, 3 and 9 are first drawn in their old state; element 1 stops
// there when its record is empty. Not used with two players.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004bd040
void __fastcall CGP4TVOverlay_SelectSlotUpdateAndRender(TVOverlay* self, void* /*edx*/) {
    if (g_bTwoPlayer_SecondHumanEnabled != 0) return;
    const int32_t owner = self->Owner1EE8;
    if (self->StatsOwner1CD0 != owner) {
        self->StatsOwner1CD0 = owner;
        gp4::thiscall_<0x004c2a30, void>(self);
        gp4::thiscall_<0x004c2c70, void>(self);
    }
    gp4::thiscall_<0x004bd650, void>(self);
    if (self->ActiveSlot1CC0 == 0x10) return;
    const int32_t element = self->Slots1B40[self->ActiveSlot1CC0].Element;
    if (element == 3 || element == 9) gp4::thiscall_<0x004c2500, int>(self);
    if (self->Slots1B40[self->ActiveSlot1CC0].Element == 1) {
        gp4::thiscall_<0x004c2500, int>(self);
        if (gp4::thiscall_<0x004bfa20, uint8_t>(self, self->Owner1EE8) == 0) return;
    }
    if (self->Slots1B40[self->ActiveSlot1CC0].Element == 3) gp4::thiscall_<0x004c2500, int>(self);
    const TVOverlaySlot* slot = &self->Slots1B40[self->ActiveSlot1CC0];
    gp4::thiscall_<0x004beae0, void>(self, slot->Car, slot->Element);
    gp4::thiscall_<0x004c0590, void>(self);
}
GP4_IMPL(0x004bd040, CGP4TVOverlay_SelectSlotUpdateAndRender,
         "thiscall(ptr[0x1f00]:{0:ptr[0x2ba0]:layout=renderqueue_005f04b8,"
         " 4:ptr[0x190]:{0*2/4:ptr[0x490]:bytes, 8:ptr[0x4a0]:{*bytes, 0*4/4:ptr[16]:com=IDirect3DTexture8,"
         " 0x24:f32{=0.25,0.5,1.0,2.0}, 0x28:f32{=0.25,0.5,1.0,2.0}, 0x30:i32[0..0x960],"
         " 0x68*0x100/4:ptr[0x14]:{0:u8[0..3], 4:f32[-100..100], 8:f32[-100..100], 0xc:f32[-100..100],"
         " 0x10:f32[-100..100]}, 0x468:u32{=0,1,2}, 0x470:ptr[16]:com=IDirect3DVertexBuffer8,"
         " 0x474:ptr[0x2ba0]:layout=renderqueue_005f04b8, 0x47c:u8{=0,1}, 0x47d:u8{=0,1}, 0x47e:u8{=0,1},"
         " 0x489:u8{=0,1}}}, 8:i32{=0,1,2,3,4,5,6,7,8,9,10,11,12,14}, 0xc:i32[0..21], 0x14:i32[0..21],"
         " 0x18:u32{=0x20000000,30000,61234}, 0x1c:u32{=0x20000000,30000,61234},"
         " 0x24*2/4:ptr[16]:com=IDirect3DTexture8, 0x3c*2/4:ptr[16]:com=IDirect3DVertexBuffer8, 0x70*22/0x98:u32{0,"
         "999,60000,83456}, 0x74*22/0x98:u32{0x20000000,0x20000000,999,60000}, 0x7c*22/0x98:u32{=0x20000000,0},"
         " 0x80*22/0x98:u32{0,999,60000,83456}, 0x84*22/0x98:i32[0..21], 0x88*22/0x98:i32[0..25],"
         " 0x8c*22/0x98:i32{=0,1,2}, 0x90*22/0x98:i32{=0,1,7,0xffffffff}, 0x94*22/0x98:u16[0x41..0x5a],"
         " 0x96*22/0x98:u16[0x41..0x5a], 0x98*22/0x98:u16[0x20..0x5a], 0xb0*22/0x98:u16[0x41..0x5a],"
         " 0xb2*22/0x98:u16[0x41..0x5a], 0xcc*22/0x98:u32{0,999,60000,83456}, 0xd8*22/0x98:f64[0..400],"
         " 0xe8*22/0x98:u32{0,999,60000,83456}, 0xec*22/0x98:u32{0,999,60000,83456}, 0xf4*22/0x98:u32{0,999,60000,"
         "83456}, 0xfc*22/0x98:u32{0,999,60000,83456}, 0xd80*22/4:u32{=0,1,2,3,7,15,21,99999}, 0xdd8*22/4:u32{=0,1,"
         "2,3,7,15,21,99999}, 0xe40:u32, 0xe44:u32[0..255], 0xe4c:u8{=0,1}, 0xe50*0x2f8/4:f32{=0.0,1.0,0.5,0.25,"
         "0.1}, 0x1b1c:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b20:ptr[0x20]:{0*7/2:u16[0x41..0x5a]},"
         " 0x1b24:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b28:ptr[0x20]:{0*7/2:u16[0x41..0x5a]},"
         " 0x1b2c:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b30:ptr[0x20]:{0*7/2:u16[0x41..0x5a]},"
         " 0x1b34:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b38:ptr[0x20]:{0*7/2:u16[0x41..0x5a]},"
         " 0x100*22/0x98:u32{=2,0}, 0xe30:i32[0..21], 0x10:i32[0..21], 0x1b40*16/0x18:i32{=0,1},"
         " 0x1b44*16/0x18:i32{=0,1,2,3,4,5,6,7}, 0x1b48*16/0x18:i32{=0x10,1,1,3,9,9,0,2,8,0xe}, 0x1cd0:i32{=0,1},"
         " 0x1ee8:i32{=0,"
         "1}}) -> void; globals=fuzz:i32+layout=carbg_0066fef0+state_0044334d+clock_0066d814+sel_0051634b+order_00675958+keys_006759c8+ptr_00679d30+time_0040ed93+carno_0066ff6c+order_00418f8f; gfields={0x007c2e6c:u8{=0,"
         "0,0,0,1}, 0x007c2ea9:u8{=0,0x80}, 0x00675958*22/1:u8[1..26], 0x00675970*22/4:u32{=0x20000000,0},"
         " 0x007c31dc*22/1:u8[1..26], 0x0066ff6c:u8{=1}, 0x00670388:u8{=2}, 0x006707a4:u8{=3}, 0x00670bc0:u8{=4}, 0x00670fdc:u8{=5}, 0x006713f8:u8{=6}, 0x00671814:u8{=7}, 0x00671c30:u8{=8}, 0x0067204c:u8{=9}, 0x00672468:u8{=10}, 0x00672884:u8{=11}, 0x00672ca0:u8{=12}, 0x006730bc:u8{=13}, 0x006734d8:u8{=14}, 0x006738f4:u8{=15}, 0x00673d10:u8{=16}, 0x0067412c:u8{=17}, 0x00674548:u8{=18}, 0x00674964:u8{=19}, 0x00674d80:u8{=20}, 0x0067519c:u8{=21}, 0x006755b8:u8{=22}, 0x0066ff63*22/0x41c:u8[1..11], 0x0066ff6a*22/0x41c:u8{=0,0x40,0x80,1},"
         " 0x00a532b4:u32{=0,16}, 0x00a532b8:u32{=0,8}, 0x00a532bc:u32{=640,800,1024,1600}, 0x00a532c0:u32{=480,"
         "600,768,1200}, 0x00ae6620:u32{=1,2,6,100,1000}, 0x00ae6624:u32{=1,2,3,7}, 0x00675958:u8[0..22],"
         " 0x007ad8ac:u16{=0,1}, 0x009fa994:u32{=0,1}, 0x009fa9e0:u32{=0,1},"
         " 0x00a51fd8*22/4:ptr[0x30]:{0x28:ptr[0x18]:{0*0x17/1:u8{=0x20,0x41,0x61,0x62,0}}}, 0x007c2b6c:u8{=0x61},"
         " 0x007c2b6d:u8{=0x62}, 0x007c2b6e:u8{=0}, 0x007c2b84:u8{=0x61}, 0x007c2b85:u8{=0x62},"
         " 0x007c2b86:u8{=0x63}, 0x007c2b87:u8{=0x64}, 0x007c2b88:u8{=0x65}, 0x007c2b89:u8{=0x66},"
         " 0x007c2b8a:u8{=0x67}, 0x007c2b8b:u8{=0x68}, 0x007c2b8c:u8{=0x69}, 0x007c2b8d:u8{=0},"
         " 0x007c2b9c:u8{=0x61}, 0x007c2b9d:u8{=0x62}, 0x007c2b9e:u8{=0x63}, 0x007c2b9f:u8{=0x64},"
         " 0x007c2ba0:u8{=0x65}, 0x007c2ba1:u8{=0x66}, 0x007c2ba2:u8{=0x67}, 0x007c2ba3:u8{=0x68},"
         " 0x007c2ba4:u8{=0x69}, 0x007c2ba5:u8{=0x6a}, 0x007c2ba6:u8{=0x6b}, 0x007c2ba7:u8{=0x6c},"
         " 0x007c2ba8:u8{=0x6d}, 0x007c2ba9:u8{=0x6e}, 0x007c2baa:u8{=0x6f}, 0x007c2bab:u8{=0x70},"
         " 0x007c2bac:u8{=0}, 0x007c2bb4:u8{=0x61}, 0x007c2bb5:u8{=0x20}, 0x007c2bb6:u8{=0x62},"
         " 0x007c2bb7:u8{=0x62}, 0x007c2bb8:u8{=0x62}, 0x007c2bb9:u8{=0x62}, 0x007c2bba:u8{=0x62},"
         " 0x007c2bbb:u8{=0x62}, 0x007c2bbc:u8{=0x62}, 0x007c2bbd:u8{=0x62}, 0x007c2bbe:u8{=0x62},"
         " 0x007c2bbf:u8{=0x62}, 0x007c2bc0:u8{=0x62}, 0x007c2bc1:u8{=0x62}, 0x007c2bc2:u8{=0},"
         " 0x007c2bcc:u8{=0x61}, 0x007c2bcd:u8{=0x20}, 0x007c2bce:u8{=0x62}, 0x007c2bcf:u8{=0x62},"
         " 0x007c2bd0:u8{=0x62}, 0x007c2bd1:u8{=0x62}, 0x007c2bd2:u8{=0x62}, 0x007c2bd3:u8{=0x62},"
         " 0x007c2bd4:u8{=0x62}, 0x007c2bd5:u8{=0x62}, 0x007c2bd6:u8{=0x62}, 0x007c2bd7:u8{=0x62},"
         " 0x007c2bd8:u8{=0x62}, 0x007c2bd9:u8{=0}, 0x007c2be4:u8{=0x61}, 0x007c2be5:u8{=0x20},"
         " 0x007c2be6:u8{=0x62}, 0x007c2be7:u8{=0x20}, 0x007c2be8:u8{=0x63}, 0x007c2be9:u8{=0x63},"
         " 0x007c2bea:u8{=0x63}, 0x007c2beb:u8{=0x63}, 0x007c2bec:u8{=0x63}, 0x007c2bed:u8{=0x63},"
         " 0x007c2bee:u8{=0x63}, 0x007c2bef:u8{=0x63}, 0x007c2bf0:u8{=0x63}, 0x007c2bf1:u8{=0x63},"
         " 0x007c2bf2:u8{=0}, 0x007c2bfc:u8{=0x61}, 0x007c2bfd:u8{=0x20}, 0x007c2bfe:u8{=0x62},"
         " 0x007c2bff:u8{=0x20}, 0x007c2c00:u8{=0x63}, 0x007c2c01:u8{=0x63}, 0x007c2c02:u8{=0x63},"
         " 0x007c2c03:u8{=0x63}, 0x007c2c04:u8{=0x63}, 0x007c2c05:u8{=0x63}, 0x007c2c06:u8{=0x63},"
         " 0x007c2c07:u8{=0x63}, 0x007c2c08:u8{=0x63}, 0x007c2c09:u8{=0}}; comfail=off; maxinsn=40000000; wall=1800")
