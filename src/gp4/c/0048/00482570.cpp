#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void (__fastcall* LapTimeSetFn)(void* self, void* edx, uint32_t ms);

#pragma pack(push, 1)
struct MonitorLapRow {
    int Number00;
    int Value04;
    char Name08[0x40];
    uint32_t Time48;
};
// The monitor object; the headers are strings of the language table.
struct PitMonitorText {
    void* Mesh00;               // holds the object "Monitor_Screen"
    LapTimeSetFn* LapTime04;    // vtable of the lap time formatter at +0x04
    uint8_t Unknown08[0x2c];
    struct RenderDevice* Device34;
    void* Fonts38;
    const uint16_t** Headers3C[8];
};
struct RenderDevice {
    uint8_t Unknown00[8];
    IDirect3DDevice8* D3D08;
};
#pragma pack(pop)

static __forceinline void DrawMonitorText(void* font, float x, float y, const char* text, int matrix) {
    gp4::thiscall_<0x004778c0, int>(font, x, y, 0.1f, 1, text, matrix, 1);
}

// Draws the pit-wall monitor screen text: header strings, two totals and one row per entry at 0x00a4b9c4.
// FUNCTION: GP4 0x00482570
void __fastcall FUN_00482570(PitMonitorText* self) {
    if (GP4_GLOBAL(uint8_t, 0x00a6e21c) != 0) {
        return;
    }
    uint32_t saved;
    char buf[0x80];
    gp4::thiscall_<0x00477b60, int>(self->Fonts38);
    gp4::thiscall_<0x0044d3b0, int>(self->Device34, 0x8b, &saved);
    self->Device34->D3D08->LightEnable(0, 1);
    gp4::thiscall_<0x0044d290, int>(self->Device34, 0x8b, -1);
    gp4::thiscall_<0x00477980, int>(self->Fonts38, 1, 3.0f, 0);
    gp4::thiscall_<0x004779a0, int>(self->Fonts38, 1, 0);
    gp4::thiscall_<0x004778a0, int>(self->Fonts38, 1, 0xffffff);
    int mesh = gp4::thiscall_<0x00457200, int>(self->Mesh00, GP4_ARRAY(const char, 0x00643988));
    gp4::thiscall_<0x00457e70, int>(self->Mesh00, mesh, 0);
    const int matrix = gp4::thiscall_<0x00457f10, int>(self->Mesh00, mesh);

    float x50;
    float xTotal;
    float x54;
    if (gp4::thiscall_<0x00476310, int>(self->Fonts38) == 1) {
        x50 = -0.11f;
        xTotal = -0.16f;
        x54 = 0.02f;
    } else {
        x50 = -0.16f;
        xTotal = -0.11f;
        x54 = 0.04f;
    }

    gp4::thiscall_<0x004779e0, int>(self->Fonts38, 1, 0x303030);
    gp4::thiscall_<0x00477a20, int>(self->Fonts38, 1, 0x80);
    gp4::thiscall_<0x00477a40, int>(self->Fonts38, 1, 1);

    if (GP4_GLOBAL(uint8_t, 0x00a4b92c) != 0) {
        gp4::thiscall_<0x004778a0, int>(self->Fonts38, 1, 0xffff00);
        gp4::thiscall_<0x00477980, int>(self->Fonts38, 1, 2.0f, 0);
        gp4::thiscall_<0x004778f0, int>(self->Fonts38, -0.05f, 0.13f, 0.1f, 1, *self->Headers3C[7], matrix, 1);
        gp4::thiscall_<0x00477980, int>(self->Fonts38, 1, 3.0f, 0);
        gp4::thiscall_<0x004778a0, int>(self->Fonts38, 1, 0xffffff);
    }

    gp4::thiscall_<0x004778f0, int>(self->Fonts38, -0.23f, 0.06f, 0.1f, 1, *self->Headers3C[0], matrix, 1);
    gp4::thiscall_<0x004778f0, int>(self->Fonts38, -0.16f, 0.06f, 0.1f, 1, *self->Headers3C[1], matrix, 1);
    gp4::thiscall_<0x004778f0, int>(self->Fonts38, -0.11f, 0.06f, 0.1f, 1, *self->Headers3C[2], matrix, 1);
    gp4::thiscall_<0x004778f0, int>(self->Fonts38, 0.12f, 0.06f, 0.1f, 1, *self->Headers3C[3], matrix, 1);
    gp4::thiscall_<0x004778f0, int>(self->Fonts38, -0.23f, -0.12f, 0.1f, 1, *self->Headers3C[4], matrix, 1);
    gp4::thiscall_<0x004778f0, int>(self->Fonts38, x50, -0.12f, 0.1f, 1, *self->Headers3C[5], matrix, 1);
    gp4::thiscall_<0x004778f0, int>(self->Fonts38, x54, -0.12f, 0.1f, 1, *self->Headers3C[6], matrix, 1);

    DrawMonitorText(self->Fonts38, -0.23f, 0.1f, GP4_ARRAY(const char, 0x00a4b938), matrix);
    DrawMonitorText(self->Fonts38, -0.11f, 0.1f, GP4_ARRAY(const char, 0x00a4b978), matrix);
    gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x00643984), GP4_GLOBAL(int, 0x00a4b9bc));
    DrawMonitorText(self->Fonts38, 0.12f, -0.12f, buf, matrix);
    gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x00643984), GP4_GLOBAL(uint32_t, 0x00a4b9c0) & 0xffff);
    DrawMonitorText(self->Fonts38, xTotal, -0.12f, buf, matrix);

    float y = 0.03f;
    MonitorLapRow* row = reinterpret_cast<MonitorLapRow*>(GP4_ARRAY(uint8_t, 0x00a4b9c4));
    for (int i = 0; i < GP4_GLOBAL(int, 0x00a4b9b8); i++, row++) {
        gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x00643984), row->Number00);
        DrawMonitorText(self->Fonts38, -0.23f, y, buf, matrix);
        gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x00643984), row->Value04);
        DrawMonitorText(self->Fonts38, -0.16f, y, buf, matrix);
        gp4::thiscall_<0x004778c0, int>(self->Fonts38, -0.11f, y, 0.1f, 1, row->Name08, matrix, 0);
        (*self->LapTime04)(&self->LapTime04, 0, row->Time48);
        if (row->Time48 <= 600000 && row->Time48 != 0) {
            gp4::thiscall_<0x0046c0e0, int>(&self->LapTime04, buf);
        } else {
            gp4::cdecl_<0x005db088, int>(buf, GP4_ARRAY(const char, 0x006408b4));
        }
        DrawMonitorText(self->Fonts38, 0.12f, y, buf, matrix);
        y = y - GP4_GLOBAL(float, 0x005f08fc);
    }

    gp4::thiscall_<0x00477a40, int>(self->Fonts38, 1, 0);
    gp4::thiscall_<0x0044d290, int>(self->Device34, 0x8b, saved);
    gp4::thiscall_<0x00477b80, int>(self->Fonts38, matrix);
}
GP4_IMPL(0x00482570, FUN_00482570,
         "thiscall(ptr[0x100]:{0:ptr[0x2a0]:{0x1b0:u32{=2}, 0x1b4:u32{=0}, 0x1c0:ptr[0x140]:f32, 0x1c4:ptr[0x40]:{0*2/0xc:i32{=-1}}, 0x1d0:ptr[0x440]:{0:u32{=0x41414141,0x696e6f4d}, 4:u32{=0x5f726f74}, 8:u32{=0x65726353}, 0xc:u32{=0x00006e65}, 0x88:u32{=0x696e6f4d}, 0x8c:u32{=0x5f726f74}, 0x90:u32{=0x65726353}, 0x94:u32{=0x00006e65}}, 0x1f8:u8{=0}, 0x294:u8{=0}}, 4:u32{=0x005f0758}, 0x30:u32[0..200000], 0x34:u32{=0x00a50000},0x38:ptr[0x20]:{*bytes, 0x10:i32{=0,1}, 0:ptr[0x1000]:{*bytes, 0x24:f32{=0.25,0.5,1.0,2.0}, 0x28:f32{=0.25,0.5,1.0,2.0}, 0x468:i32{=-1}, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:u32{=0x00a50000}}, 4:ptr[0x1000]:{*bytes, 0x24:f32{=0.25,0.5,1.0,2.0}, 0x28:f32{=0.25,0.5,1.0,2.0}, 0x68*0x101/4:u32{=0x00a53000,0x00a53014},0x468:i32{=-1,0}, 0x5d8:ptr[0x8000]:bytes, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:u32{=0x00a50000}, 0x47c:u8{=0,1}, 0x47d:u8{=0,1}, 0x489:u8{=0,1}, 0x498:u8{=0}, 0x49a:u8{=0,1}, 0x5cc:i32[0..0x14], 0x5d4:ptr[0x8000]:bytes, 0x5dc:u32{=0,0xffffffff}, 0x5ec*20/0x10:u8{=0}, 0x5ed*20/0x10:u8{=0}, 0x5ee*20/0x10:u8{=0,1}, 0x740*20/0x10:u8{=0}, 0x741*20/0x10:u8{=0}, 0x742*20/0x10:u8{=0,1}, 0x894*20/0x10:u8{=0}, 0x895*20/0x10:u8{=0}, 0x896*20/0x10:u8{=0,1}, 0x9e8*20/0x10:u8{=0}, 0x9e9*20/0x10:u8{=0}, 0x9ea*20/0x10:u8{=0,1}, 0x720*4/0x154:i32[0..0x14], 0x728*4/0x154:ptr[0x8000]:bytes, 0x730*4/0x154:u32{=0,0xffffffff}}, 8:ptr[0x1000]:{*bytes, 0x468:i32{=-1}, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:u32{=0x00a50000}}}, 0x3c:u32{=0x00a53100}, 0x40:u32{=0x00a53100}, 0x44:u32{=0x00a53100}, 0x48:u32{=0x00a53100}, 0x4c:u32{=0x00a53100}, 0x50:u32{=0x00a53100}, 0x54:u32{=0x00a53100}, 0x58:u32{=0x00a53100}}) -> void; gfields={0x00a53100:u32{=0x00a53200,0x00a53210}, 0x00a53200*3/2:u16{=0x20,0x41,0x61,0x62}, 0x00a53206:u16{=0}, 0x00a53210:u16{=0,0x41}, 0x00a53212:u16{=0},0x00a6e21c:u8{=0,0,0,1}, 0x00a4b92c:u8{=0,1}, 0x00a4b9b8:i32{=0,1,2,3}, 0x00a4b9bc:i32[0..99], 0x00a4b9c0:u32, 0x00a4b938:u8{=0,0x41,0x62}, 0x00a4b939:u8{=0}, 0x00a4b978:u8{=0,0x41,0x62}, 0x00a4b979:u8{=0}, 0x00a4b9c4:i32[0..99], 0x00a4b9c8:i32[0..99], 0x00a4b9cc:u8{=0,0x41}, 0x00a4b9cd:u8{=0}, 0x00a4ba0c:u32{=0,1,61234,600000,600001,123456}, 0x00a4ba10:i32[0..99], 0x00a4ba14:i32[0..99], 0x00a4ba18:u8{=0,0x41}, 0x00a4ba19:u8{=0}, 0x00a4ba58:u32{=0,1,61234,600000,600001}, 0x00a4ba5c:i32[0..99], 0x00a4ba60:i32[0..99], 0x00a4ba64:u8{=0,0x41}, 0x00a4ba65:u8{=0}, 0x00a4baa4:u32{=0,1,61234,600000,600001}, 0x009fa9e0:u32{=0,1}, 0x00a50008:ptr[16]:com=IDirect3DDevice8, 0x00a50034*256/4:u32{=0,1}, 0x00a5008c:i32{=0,1,2,3}, 0x00a50434*256/1:u8{0,1,2,0xff}, 0x00a50574*8/1:u8{0xff,0,1,2}, 0x00a50e74:u8[0..3], 0x00a51f78:u8[0..3], 0x00a51f9c:u8{0x80,0x80,1}, 0x00a51f9d:u8{=0,1,0x80}, 0x00a51fa8:u32{0xa4a218,0x1234,0}, 0x00a51fac:u8{=1,0x81}, 0x00a51fb0:u32{=0}, 0x00a51fc0:u32{=0x24,0}, 0x00a53000:u8[0..3], 0x00a53004:f32{=0.0,0.01}, 0x00a53008:f32{=0.0,0.01}, 0x00a5300c:f32{=0.0,0.02}, 0x00a53010:f32{=0.0,0.02}, 0x00a53014:u8[0..3], 0x00a53018:f32{=0.0,0.01}, 0x00a5301c:f32{=0.0,0.01}, 0x00a53020:f32{=0.0,0.02}, 0x00a53024:f32{=0.0,0.02}}; comfail=off; maxinsn=40000000; wall=1500")
