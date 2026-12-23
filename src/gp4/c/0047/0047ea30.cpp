#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/GP4ScreenPosObject.h>

#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)

// FUNCTION: GP4 0x0047ea30
int32_t __fastcall FUN_0047ea30(GP4ScreenPosObject* self) {
    uint32_t value = gp4::thiscall_<0x00457f10, uint32_t>((void*)self->field_01c, self->field_018);
    if (self->field_0b0 == 0) {
        gp4::thiscall_<0x004778c0, int>(self->field_0c0, self->field_0b8, self->field_0bc, 0, 0,
                                        self->field_0c4, value, 1);
    } else {
        gp4::thiscall_<0x004779c0, int>(self->field_0c0, 0, 1);
        gp4::thiscall_<0x004778c0, int>(self->field_0c0, self->field_0b8, self->field_0bc, 0, 0,
                                        self->field_0c4, value, 1);
        gp4::thiscall_<0x004779c0, int>(self->field_0c0, 0, 0);
    }
    gp4::thiscall_<0x004779c0, int>(self->field_0c0, 0, 1);
    const uint8_t* text = self->field_004.data;
    if (text == nullptr) {
        text = GP4_ARRAY(const uint8_t, 0x005f07d4);
    }
    gp4::thiscall_<0x004778c0, int>(self->field_0c0, (float)(self->field_0b8 + DAT_005f04dc),
                                    self->field_0bc, 0, 0, text, value, 0);
    return gp4::thiscall_<0x004779c0, int>(self->field_0c0, 0, 0);
}
GP4_IMPL(0x0047ea30, FUN_0047ea30, "thiscall(ptr[0x100]:{8:nptr[0x40]:u8{=0,0,0x41,0x62,0x63,0x20}, 0x18:u32[0..7], 0x1c:ptr[0x2a0]:{0x1c0:ptr[0x40]:bytes, 0x1f8:u8{=0,1}, 0x1fc:i32[0..4], 0x294:u8{=0}}, 0xb0:u8{=0,1}, 0xb8:f32{=0.0,1.5,100.0,-20.0}, 0xbc:f32{=0.0,2.0,50.0}, 0xc0:ptr[0xc]:{0:ptr[0x1000]:{*bytes, 0x24:f32{=0.25,0.5,1.0,2.0}, 0x28:f32{=0.25,0.5,1.0,2.0}, 0x68*0x101/4:ptr[0x14]:{0:u8[0..3],4:f32[-100..100],8:f32[-100..100],0xc:f32[-100..100],0x10:f32[-100..100]}, 0x47c:u8{=0,1}, 0x47d:u8{=0,1}, 0x489:u8{=0,1}, 0x498:u8{=0}, 0x49a:u8{=0,1}, 0x5cc:i32[0..0x14], 0x5d4:ptr[0x8000]:bytes, 0x5dc:u32{=0,0xffffffff}, 0x5ec*20/0x10:u8{=0}, 0x5ed*20/0x10:u8{=0}, 0x5ee*20/0x10:u8{=0,1}, 0x740*20/0x10:u8{=0}, 0x741*20/0x10:u8{=0}, 0x742*20/0x10:u8{=0,1}, 0x894*20/0x10:u8{=0}, 0x895*20/0x10:u8{=0}, 0x896*20/0x10:u8{=0,1}, 0x9e8*20/0x10:u8{=0}, 0x9e9*20/0x10:u8{=0}, 0x9ea*20/0x10:u8{=0,1}, 0x720*4/0x154:i32[0..0x14], 0x728*4/0x154:ptr[0x8000]:bytes, 0x730*4/0x154:u32{=0,0xffffffff}}}, 0xc4:ptr[0x40]:u8{=0,0,0x41,0x62,0x63,0x20}}) -> i32")
