#include <gp4/gp4.h>

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)
#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)

#pragma pack(push, 1)
struct Unknown_005c6580 {
    uint8_t Unknown00[0x28];
    uint32_t Value28;
    uint8_t Unknown2c[0x58];
    uint32_t X84;
    uint32_t Y88;
    float Width8c;
    float Height90;
    uint8_t Unknown94[0xd4];
    uint8_t Box168[0x40];
    uint8_t Line1a8[0x2c];
    uint8_t Line1d4[0x2c];
    uint8_t Line200[0x2c];
    uint8_t Line22c[0x2c];
    uint8_t Unknown258[0x54];
    float F2ac;
    float F2b0;
    float F2b4;
    float F2b8;
    float F2bc;
    float F2c0;
    float F2c4;
    float F2c8;
    float F2cc;
    float F2d0;
    float F2d4;
    float F2d8;
    float F2dc;
    float F2e0;
    uint8_t Unknown2e4[0xe0];
    int Control3c4;
};
#pragma pack(pop)

static inline uint32_t& Bits(float& f) { return *(uint32_t*)&f; }

// FUNCTION: GP4 0x005c6580
void __fastcall FUN_005c6580(Unknown_005c6580* self, void* /*edx*/) {
    if (!(self->F2e0 > self->F2bc)) Bits(self->F2d0) = Bits(self->F2bc);
    if (self->F2dc >= self->F2b8) Bits(self->F2cc) = Bits(self->F2b8);
    if (!(self->F2d8 > self->F2b0)) Bits(self->F2c8) = Bits(self->F2b0);
    if (self->F2d4 >= self->F2ac) Bits(self->F2c4) = Bits(self->F2ac);
    if (!(self->F2c4 >= DAT_005fa0c4)) {
        Bits(self->F2c8) = 0;
        Bits(self->F2c4) = 0;
    }
    if (self->F2c8 > DAT_005fa0d0) {
        Bits(self->F2c4) = 0x3f800000;
        Bits(self->F2c8) = 0x3f800000;
    }
    if (!(self->F2cc >= DAT_005fa0c4)) {
        Bits(self->F2d0) = 0;
        Bits(self->F2cc) = 0;
    }
    if (self->F2d0 > DAT_005fa0d0) {
        Bits(self->F2d0) = 0x3f800000;
        Bits(self->F2cc) = 0x3f800000;
    }

    float w = (self->F2c4 - self->F2c8) * self->Width8c / self->F2b4;
    float x = (self->F2c8 - self->F2b0) * self->Width8c / self->F2b4 + *(float*)&self->X84;
    float h = (self->F2cc - self->F2d0) * self->Height90 / self->F2c0;
    float y = (self->F2b8 - self->F2cc) * self->Height90 / self->F2c0 + *(float*)&self->Y88;

    gp4::thiscall_<0x005cd400, int>(self->Box168, Bits(x), Bits(y));
    gp4::thiscall_<0x005cd420, void>(self->Box168, Bits(w), Bits(h), 1, 1);
    gp4::thiscall_<0x005bc6e0, void>(self->Line1a8, Bits(x), self->Y88);
    gp4::thiscall_<0x005bc6e0, void>(self->Line1d4, (float)(x + w), self->Y88);
    gp4::thiscall_<0x005bc720, void>(self->Line1a8, 0, *(uint32_t*)&self->Height90);
    gp4::thiscall_<0x005bc720, void>(self->Line1d4, 0, *(uint32_t*)&self->Height90);
    gp4::thiscall_<0x005bc6e0, void>(self->Line200, self->X84, Bits(y));
    gp4::thiscall_<0x005bc6e0, void>(self->Line22c, self->X84, (float)(y + h));
    gp4::thiscall_<0x005bc720, void>(self->Line200, *(uint32_t*)&self->Width8c, 0);
    gp4::thiscall_<0x005bc720, void>(self->Line22c, *(uint32_t*)&self->Width8c, 0);

    if (self->Control3c4 != 0) {
        void** controls = GP4_ARRAY(void*, 0x00b3d52c);
        gp4::thiscall_<0x005d2730, int>(controls[self->Control3c4], 0, Bits(self->F2b0), 0x99ffffff);
        gp4::thiscall_<0x005d2730, int>(controls[self->Control3c4], Bits(self->F2ac), 0x3f800000, 0x99ffffff);
        gp4::thiscall_<0x005d2730, int>(controls[self->Control3c4], Bits(self->F2b0), Bits(self->F2ac), 0xff009900);
        gp4::thiscall_<0x005d2730, int>(controls[self->Control3c4], Bits(self->F2c8), Bits(self->F2c4), 0xff00ff00);
    }
    gp4::thiscall_<0x005b7bf0, int>((void*)0x00b2ea18, 0x12, self->Value28, 0, 0, 0);
}

#define F_ "f32{=0.0,0.25,0.5,1.0,-1.0,2.0,3.0}"
#define L_ "i32[-1..3]"
GP4_IMPL(0x005c6580, FUN_005c6580, "thiscall(ptr[0x3c8]:{*bytes,0x84:f32[-1000..1000], 0x88:f32[-1000..1000], 0x8c:f32[-1000..1000], 0x90:f32[-1000..1000], 0x168:nptr[16]:com=IDirect3DVertexBuffer8, 0x170:f32[-100..100], 0x174:f32[-100..100], 0x178:i32{=0,1,2}, 0x17c:i32{=0,1,2}, 0x180:u32{0,0xff000000,0xffffffff}, 0x184:nptr[0x10]:f32, 0x188:f32{=0.25,0.5,1.0}, 0x18c:f32{=0.25,0.5,1.0}, 0x190:u32{=0,64,128,512},0x1a8:" L_ ", 0x1bc:f32{=0.0,1.0,3.0,-7.0}, 0x1c0:f32{=0.0,1.0,3.0,-7.0}, 0x1c8:ptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:" L_ ", 0x1e8:f32{=0.0,1.0,3.0,-7.0}, 0x1ec:f32{=0.0,1.0,3.0,-7.0}, 0x1f4:ptr[16]:com=IDirect3DVertexBuffer8, 0x200:" L_ ", 0x214:f32{=0.0,1.0,3.0,-7.0}, 0x218:f32{=0.0,1.0,3.0,-7.0}, 0x220:ptr[16]:com=IDirect3DVertexBuffer8, 0x22c:" L_ ", 0x240:f32{=0.0,1.0,3.0,-7.0}, 0x244:f32{=0.0,1.0,3.0,-7.0}, 0x24c:ptr[16]:com=IDirect3DVertexBuffer8, 0x2ac:" F_ ", 0x2b0:" F_ ", 0x2b4:" F_ ", 0x2b8:" F_ ", 0x2bc:" F_ ", 0x2c0:" F_ ", 0x2c4:" F_ ", 0x2c8:" F_ ", 0x2cc:" F_ ", 0x2d0:" F_ ", 0x2d4:" F_ ", 0x2d8:" F_ ", 0x2dc:" F_ ", 0x2e0:" F_ ", 0x3c4:i32{=0,1,2}}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}, 0x00b3d530:ptr[0x200]:{0x110:u8{=0}}, 0x00b3d534:ptr[0x200]:{0x110:u8{=0}}}; comfail=off")
