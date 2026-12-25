#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005cff00_Item {
    void** Vtbl;                // +0x00
    uint8_t Unknown004[0x5dc];
};
struct Unknown_005cff00 {
    int32_t Count;              // +0x00
    int32_t Index0;             // +0x04
    int32_t IndexLast;          // +0x08
    int32_t Index1;             // +0x0c
    int32_t IndexPrev;          // +0x10
    int32_t Index2;             // +0x14
    uint16_t* Chars;            // +0x18
    float Offset;               // +0x1c
    float Shift;                // +0x20
    Unknown_005cff00_Item Item0;    // +0x24
    Unknown_005cff00_Item Item1;    // +0x604
    Unknown_005cff00_Item Item2;    // +0xbe4
    Unknown_005cff00_Item Item3;    // +0x11c4
    Unknown_005cff00_Item Item4;    // +0x17a4
    float X;                    // +0x1d84
    float Y;                    // +0x1d88
    float Width;                // +0x1d8c
    float Height;               // +0x1d90
    int32_t Unknown1d94;        // +0x1d94
    void* Font;                 // +0x1d98
    int32_t Colour0;            // +0x1d9c
    int32_t Colour1;            // +0x1da0
    int32_t Colour2;            // +0x1da4
};
#pragma pack(pop)

typedef void(__fastcall* ItemFn_005cff00)(void* self);

static __forceinline void Draw_005cff00(Unknown_005cff00_Item* item, float x, float y, float width,
                                        int32_t p7, float height, int32_t colour, uint16_t* text) {
    gp4::thiscall_<0x005bd760, int32_t>(item, 0, 0, x, y, 0x3dcccccd, width, p7, height, 0, colour, colour,
                                        colour, 2, 0, text, 2, 0);
}

// FUNCTION: GP4 0x005cff00
void __fastcall FUN_005cff00(Unknown_005cff00* self) {
    uint16_t text[2];
    text[1] = 0;
    ((ItemFn_005cff00)self->Item0.Vtbl[7])(&self->Item0);
    ((ItemFn_005cff00)self->Item2.Vtbl[7])(&self->Item2);
    ((ItemFn_005cff00)self->Item1.Vtbl[7])(&self->Item1);
    ((ItemFn_005cff00)self->Item4.Vtbl[7])(&self->Item4);
    ((ItemFn_005cff00)self->Item3.Vtbl[7])(&self->Item3);

    int32_t count = self->Count;
    self->Index0 = 0;
    self->Index1 = 1;
    self->Index2 = 2;
    self->IndexLast = count - 1;
    self->IndexPrev = count - 2;
    uint32_t ch = ((uint32_t)(count - 2) & 0xffff0000u) | self->Chars[0];
    float advance = gp4::thiscall_<0x005cc3c0, float>(self->Font, ch);
    gp4::x87::Ext offset = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa74c)) -
                           gp4::x87::ext_f32(advance) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
    self->Offset = gp4::x87::narrow_f32(offset);

    text[0] = self->Chars[self->Index0];
    Draw_005cff00(&self->Item0, gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X) - offset), self->Y,
                  self->Width, self->Unknown1d94, self->Height, self->Colour0, text);

    text[0] = self->Chars[self->IndexLast];
    Draw_005cff00(&self->Item2,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X) - gp4::x87::ext_f32(self->Shift)),
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Y) -
                                       gp4::x87::ext_f32(self->Width) *
                                           gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa748))),
                  self->Width, self->Unknown1d94,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Height) *
                                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa748))),
                  self->Colour1, text);

    text[0] = self->Chars[self->Index1];
    Draw_005cff00(&self->Item1,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X) - gp4::x87::ext_f32(self->Shift)),
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Width) + gp4::x87::ext_f32(self->Y)),
                  self->Width, self->Unknown1d94,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Height) *
                                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa748))),
                  self->Colour1, text);

    text[0] = self->Chars[self->IndexPrev];
    Draw_005cff00(&self->Item4,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X) - gp4::x87::ext_f32(self->Shift)),
                  gp4::x87::narrow_f32((gp4::x87::ext_f32(self->Y) -
                                        gp4::x87::ext_f32(self->Width) *
                                            gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa748))) -
                                       gp4::x87::ext_f32(self->Width) *
                                           gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa740))),
                  self->Width, self->Unknown1d94,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Height) *
                                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa744))),
                  self->Colour2, text);

    text[0] = self->Chars[self->Index2];
    Draw_005cff00(&self->Item3,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->X) - gp4::x87::ext_f32(self->Shift)),
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Width) *
                                           gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa748)) +
                                       gp4::x87::ext_f32(self->Width) + gp4::x87::ext_f32(self->Y)),
                  self->Width, self->Unknown1d94,
                  gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Height) *
                                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa744))),
                  self->Colour2, text);
}
GP4_IMPL(0x005cff00, FUN_005cff00, "thiscall(ptr[0x1dac]:{0:i32{=3,4,6,8}, 0x18:ptr[0x20]:{0*16/2:u16{=0,1,2,3,65,0x100}}, 0x20:f32{=0,1.5,-7.25}, 0x1d84:f32{=0,10.5,100.0}, 0x1d88:f32{=0,7.25,50.0}, 0x1d8c:f32{=1.0,20.0,30.0}, 0x1d90:f32{=0.25,1.0,4.0}, 0x1d94:i32{=1,2}, 0x1d98:ptr[0x21490]:{0*256/2:u16{=0,1,2,3,0xffff}, 0x20000*256/0x14:f32, 0x20010*256/0x14:f32{=0,3.5,11.25,16.0}}, 0x1d9c:i32{=0,1}, 0x1da0:i32{=0,1}, 0x1da4:i32{=0,1}, 0x24:u32{=0x005fa138}, 0xbe:u8{=0,1}, 0x6c:u32{=0,2,10}, 0x70:u32{=0,2,10}, 0xc4:u32{=0}, 0xc8:u32{=0}, 0xec:u32{=0}, 0xa8:f32{=0,10.5,-3.0,100.0}, 0xac:f32{=0,7.25,50.0}, 0xb0:f32{=1.0,20.0}, 0xb4:f32{=1.0,30.0}, 0x118:nptr[16]:com=IDirect3DVertexBuffer8, 0x120:u32{=0}, 0x15c:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x164:u32{=0,1,2,0x10000,0x10001}, 0x180:u8{=0,1}, 0x188:f32, 0x1a8:f32{=1.0,0.5}, 0x1b0:i32{=1}, 0x1b4:i32[0..3], 0x1b8:i32[0..3], 0x1bc:u8{=0,1}, 0x1e0:f32, 0x5ec:nptr[0x100]:bytes, 0x5f0:u32{=0},0x5f8:u32{=0,1}, 0x604:u32{=0x005fa138}, 0x69e:u8{=0,1}, 0x64c:u32{=0,2,10}, 0x650:u32{=0,2,10}, 0x6a4:u32{=0}, 0x6a8:u32{=0}, 0x6cc:u32{=0}, 0x688:f32{=0,10.5,-3.0,100.0}, 0x68c:f32{=0,7.25,50.0}, 0x690:f32{=1.0,20.0}, 0x694:f32{=1.0,30.0}, 0x6f8:nptr[16]:com=IDirect3DVertexBuffer8, 0x700:u32{=0}, 0x73c:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x744:u32{=0,1,2,0x10000,0x10001}, 0x760:u8{=0,1}, 0x768:f32, 0x788:f32{=1.0,0.5}, 0x790:i32{=1}, 0x794:i32[0..3], 0x798:i32[0..3], 0x79c:u8{=0,1}, 0x7c0:f32, 0xbcc:nptr[0x100]:bytes, 0xbd0:u32{=0},0xbd8:u32{=0,1}, 0xbe4:u32{=0x005fa138}, 0xc7e:u8{=0,1}, 0xc2c:u32{=0,2,10}, 0xc30:u32{=0,2,10}, 0xc84:u32{=0}, 0xc88:u32{=0}, 0xcac:u32{=0}, 0xc68:f32{=0,10.5,-3.0,100.0}, 0xc6c:f32{=0,7.25,50.0}, 0xc70:f32{=1.0,20.0}, 0xc74:f32{=1.0,30.0}, 0xcd8:nptr[16]:com=IDirect3DVertexBuffer8, 0xce0:u32{=0}, 0xd1c:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0xd24:u32{=0,1,2,0x10000,0x10001}, 0xd40:u8{=0,1}, 0xd48:f32, 0xd68:f32{=1.0,0.5}, 0xd70:i32{=1}, 0xd74:i32[0..3], 0xd78:i32[0..3], 0xd7c:u8{=0,1}, 0xda0:f32, 0x11ac:nptr[0x100]:bytes, 0x11b0:u32{=0},0x11b8:u32{=0,1}, 0x11c4:u32{=0x005fa138}, 0x125e:u8{=0,1}, 0x120c:u32{=0,2,10}, 0x1210:u32{=0,2,10}, 0x1264:u32{=0}, 0x1268:u32{=0}, 0x128c:u32{=0}, 0x1248:f32{=0,10.5,-3.0,100.0}, 0x124c:f32{=0,7.25,50.0}, 0x1250:f32{=1.0,20.0}, 0x1254:f32{=1.0,30.0}, 0x12b8:nptr[16]:com=IDirect3DVertexBuffer8, 0x12c0:u32{=0}, 0x12fc:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x1304:u32{=0,1,2,0x10000,0x10001}, 0x1320:u8{=0,1}, 0x1328:f32, 0x1348:f32{=1.0,0.5}, 0x1350:i32{=1}, 0x1354:i32[0..3], 0x1358:i32[0..3], 0x135c:u8{=0,1}, 0x1380:f32, 0x178c:nptr[0x100]:bytes, 0x1790:u32{=0},0x1798:u32{=0,1}, 0x17a4:u32{=0x005fa138}, 0x183e:u8{=0,1}, 0x17ec:u32{=0,2,10}, 0x17f0:u32{=0,2,10}, 0x1844:u32{=0}, 0x1848:u32{=0}, 0x186c:u32{=0}, 0x1828:f32{=0,10.5,-3.0,100.0}, 0x182c:f32{=0,7.25,50.0}, 0x1830:f32{=1.0,20.0}, 0x1834:f32{=1.0,30.0}, 0x1898:nptr[16]:com=IDirect3DVertexBuffer8, 0x18a0:u32{=0}, 0x18dc:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x18e4:u32{=0,1,2,0x10000,0x10001}, 0x1900:u8{=0,1}, 0x1908:f32, 0x1928:f32{=1.0,0.5}, 0x1930:i32{=1}, 0x1934:i32[0..3], 0x1938:i32[0..3], 0x193c:u8{=0,1}, 0x1960:f32, 0x1d6c:nptr[0x100]:bytes, 0x1d70:u32{=0},0x1d78:u32{=0,1}}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}}")
