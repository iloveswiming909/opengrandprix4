#include <gp4/gp4.h>

#pragma pack(push, 1)
struct FontLabel {
    uint8_t Unknown00[0x18];
    int32_t Object18;
    void* Mesh1C;
    uint16_t Text20[0x48];
    uint8_t Blend0B0;
    uint8_t HasNumber0B1;
    uint8_t Pad0B2[2];
    int32_t Number0B4;
    float X0B8;
    float Y0BC;
    void* Fonts0C0;
};
#pragma pack(pop)

typedef void* (__stdcall *GetHeapFn)();
typedef void* (__stdcall *AllocFn)(void*, uint32_t, uint32_t);
typedef int (__stdcall *FreeFn)(void*, uint32_t, void*);

// Draws a text label in font 0 at the label's mesh object. In a numbered label the first two
// spaces are replaced with a number below 100, and a text without them is not drawn.
// FUNCTION: GP4 0x0047ded0
void __fastcall FontLabel_Draw(FontLabel* self, void* /*edx*/) {
    uint32_t matrix = gp4::thiscall_<0x00457f10, uint32_t>(self->Mesh1C, self->Object18);
    const uint16_t* text = self->Text20;
    if (self->HasNumber0B1 != 1) {
        if (self->Blend0B0 == 0) {
            gp4::thiscall_<0x004778f0, int32_t>(self->Fonts0C0, self->X0B8, self->Y0BC, 0.01f, 0, text, matrix, 1);
        } else {
            gp4::thiscall_<0x004779c0, int32_t>(self->Fonts0C0, 0, 1);
            gp4::thiscall_<0x004778f0, int32_t>(self->Fonts0C0, self->X0B8, self->Y0BC, 0.01f, 0, text, matrix, 1);
            gp4::thiscall_<0x004779c0, int32_t>(self->Fonts0C0, 0, 0);
        }
        return;
    }
    uint32_t length = gp4::cdecl_<0x005dd3d4, uint32_t>(self->Text20) & 0xffff;
    void* heap = GP4_IAT(GetHeapFn, 0x005f02a4)();
    uint16_t* copy = (uint16_t*)GP4_IAT(AllocFn, 0x005f02a8)(heap, 0, length * 2 + 2);
    gp4::cdecl_<0x005dd43b, void*>(copy, self->Text20, length);
    copy[length] = 0;
    uint16_t* mark = gp4::cdecl_<0x005dd3fa, uint16_t*>(copy, GP4_ARRAY(uint16_t, 0x006434ac));
    if (mark != nullptr) {
        int32_t tens = 0;
        if (self->Number0B4 != 0) tens = (int8_t)(self->Number0B4 / 10);
        if (tens != 0) {
            mark += 1;
            *mark = (uint16_t)(tens + 0x30);
        }
        mark[1] = (uint16_t)((int8_t)(self->Number0B4 % 10) + 0x30);
        if (self->Blend0B0 == 0) {
            gp4::thiscall_<0x004778f0, int32_t>(self->Fonts0C0, self->X0B8, self->Y0BC, 0.01f, 0, copy, matrix, 1);
        } else {
            gp4::thiscall_<0x004779c0, int32_t>(self->Fonts0C0, 0, 1);
            gp4::thiscall_<0x004778f0, int32_t>(self->Fonts0C0, self->X0B8, self->Y0BC, 0.01f, 0, copy, matrix, 1);
            gp4::thiscall_<0x004779c0, int32_t>(self->Fonts0C0, 0, 0);
        }
    }
    void* heap2 = GP4_IAT(GetHeapFn, 0x005f02a4)();
    GP4_IAT(FreeFn, 0x005f02a0)(heap2, 0, copy);
}
GP4_IMPL(0x0047ded0, FontLabel_Draw,
    "thiscall(ptr[0x100]:{*bytes, 0x18:i32[0..1], 0x1c:ptr[0x2a0]:{0x1b0:u32{=2}, 0x1b4:u32{=0},"
    " 0x1c0:ptr[0x140]:f32, 0x1c4:ptr[0x40]:{0*2/0xc:i32{=-1}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..1],"
    " 0x294:u8{=0}}, 0x20*3/2:u16{=0x20,0x41,0x61}, 0x26*3/2:u16{=0x20,0x20,0x20,0x62,0}, 0x2c:u16{=0,"
    "0x41}, 0x2e:u16{=0}, 0xb0:u8{=0,1}, 0xb1:u8{=0,1}, 0xb4:i32{=0,3,10,47,99}, 0xb8:f32[-2..2],"
    " 0xbc:f32[-2..2], 0xc0:ptr[0x20]:{*bytes, 0:ptr[0x1000]:{*bytes, 0x24:f32{=0.25,0.5,1.0,2.0},"
    " 0x28:f32{=0.25,0.5,1.0,2.0}, 0x68*0x101/4:u32{=0x00a53000,0x00a53014},0x468:i32{=-1,0},"
    " 0x5d8:ptr[0x8000]:bytes, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:u32{=0x00a50000},"
    " 0x47c:u8{=0,1}, 0x47d:u8{=0,1}, 0x489:u8{=0,1}, 0x498:u8{=0}, 0x49a:u8{=0,1}, 0x5cc:i32[0..0x14],"
    " 0x5d4:ptr[0x8000]:bytes, 0x5dc:u32{=0,0xffffffff}, 0x5ec*20/0x10:u8{=0}, 0x5ed*20/0x10:u8{=0},"
    " 0x5ee*20/0x10:u8{=0,1}, 0x740*20/0x10:u8{=0}, 0x741*20/0x10:u8{=0}, 0x742*20/0x10:u8{=0,1},"
    " 0x894*20/0x10:u8{=0}, 0x895*20/0x10:u8{=0}, 0x896*20/0x10:u8{=0,1}, 0x9e8*20/0x10:u8{=0},"
    " 0x9e9*20/0x10:u8{=0}, 0x9ea*20/0x10:u8{=0,1}, 0x720*4/0x154:i32[0..0x14],"
    " 0x728*4/0x154:ptr[0x8000]:bytes, 0x730*4/0x154:u32{=0,"
    "0xffffffff}}}}) -> void; gfields={0x009fa9e0:u32{=0,1}, 0x00a50008:ptr[16]:com=IDirect3DDevice8,"
    " 0x00a50034*256/4:u32{=0,1}, 0x00a5008c:i32{=0,1,2,3}, 0x00a50434*256/1:u8{0,1,2,0xff},"
    " 0x00a50574*8/1:u8{0xff,0,1,2}, 0x00a50e74:u8[0..3], 0x00a51f78:u8[0..3], 0x00a51f9c:u8{0x80,0x80,"
    "1}, 0x00a51f9d:u8{=0,1,0x80}, 0x00a51fa8:u32{0xa4a218,0x1234,0}, 0x00a51fac:u8{=1,0x81},"
    " 0x00a51fb0:u32{=0}, 0x00a51fc0:u32{=0x24,0}, 0x00a53000:u8[0..3], 0x00a53004:f32{=0.0,0.01},"
    " 0x00a53008:f32{=0.0,0.01}, 0x00a5300c:f32{=0.0,0.02}, 0x00a53010:f32{=0.0,0.02},"
    " 0x00a53014:u8[0..3], 0x00a53018:f32{=0.0,0.01}, 0x00a5301c:f32{=0.0,0.01}, 0x00a53020:f32{=0.0,"
    "0.02}, 0x00a53024:f32{=0.0,0.02}}; comfail=off; maxinsn=40000000; wall=1500")
