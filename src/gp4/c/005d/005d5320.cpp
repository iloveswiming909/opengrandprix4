#include <gp4/gp4.h>

#pragma pack(push, 1)
struct GuiControl_005d5320 {
    uint8_t Unknown00[0x8c];
    uint32_t Value8c;
    uint32_t Value90;
    uint8_t Unknown94[0x68];
    int32_t ScreenId;   // +0xfc
};
struct GuiScreen_005d5320 {
    uint8_t Unknown00[0x24];
    uint32_t Value24;
    uint32_t Value28;
};
struct Unknown_005d5320 {
    uint8_t Unknown000[0x168];
    int32_t ControlId168;
    uint8_t Unknown16c[4];
    int32_t Mode170;
    int32_t Value174;
    uint8_t Unknown178[0x20];
    int32_t Value198;
    int32_t Value19c;
    float Value1a0;
    float Value1a4;
    uint8_t Unknown1a8[0xc];
    uint32_t Value1b4;
    uint32_t Value1b8;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005d5320
void __fastcall FUN_005d5320(Unknown_005d5320* self, void* /*edx*/) {
    GuiControl_005d5320** controls = GP4_ARRAY(GuiControl_005d5320*, 0x00b3d52c);
    GuiScreen_005d5320** screens = GP4_ARRAY(GuiScreen_005d5320*, 0x00b35afc);
    int32_t id = self->ControlId168;
    if (self->Mode170 == 1) {
        self->Value1b4 = controls[id]->Value8c;
        self->Value1b8 = screens[controls[id]->ScreenId]->Value24;
    } else {
        self->Value1b4 = controls[id]->Value90;
        self->Value1b8 = screens[controls[id]->ScreenId]->Value28;
    }
    self->Value174 = 0;
    gp4::thiscall_<0x005d5140, void>(self);
    gp4::thiscall_<0x005d50e0, void>(self);
    uint8_t* line = reinterpret_cast<uint8_t*>(self) + 0x120;
    gp4::thiscall_<0x005cd400, int>(line, self->Value198, self->Value19c);
    gp4::thiscall_<0x005cd420, void>(line, self->Value1a0, self->Value1a4, 1, 1);
}
GP4_IMPL(0x005d5320, FUN_005d5320,
         "thiscall(ptr[0x1c0]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x120:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32[-100..100], 0x12c:f32[-100..100], 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x148:u32{=0,1}, 0x168:i32{=0,1}, 0x170:i32{=0,1}, 0x1a0:f32[-100..100], 0x1a4:f32[-100..100], 0x1a8:f32[-100..100], 0x1ac:f32[-100..100]}) -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}, 0x00b3d52c*2/4:ptr[0x100]:{0x8c:f32[-100..100], 0x90:f32[-100..100], 0xfc:i32{=0,1}}, 0x00b35afc*2/4:ptr[0x30]:{0x24:f32[-100..100], 0x28:f32[-100..100]}}; comfail=off")
