#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005b7260_Cam { uint8_t Unknown00[0x24]; float X24; float Y28; };
struct Unknown_005b7260 {
    uint8_t Unknown00[0x64c]; int32_t Raw64c; int32_t Raw650; float Out654; float Out658;
    uint8_t Unknown65c[0x206c]; Unknown_005b7260_Cam* Cam26c8;
};
#pragma pack(pop)

#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5bc GP4_GLOBAL(int32_t, 0x009ed5bc)

static int32_t Ftol(gp4::x87::Ext v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// FUNCTION: GP4 0x005b7260
void __fastcall FUN_005b7260(Unknown_005b7260* self, void* /*edx*/) {
    Unknown_005b7260_Cam* cam = self->Cam26c8;
    int32_t dx, dy;
    if (cam != 0) {
        dx = Ftol(gp4::x87::ext_i32(self->Raw64c) - gp4::x87::ext_i32(DAT_009ed5b8) * gp4::x87::ext_f32(cam->X24));
        dy = Ftol(gp4::x87::ext_i32(self->Raw650) - gp4::x87::ext_i32(DAT_009ed5bc) * gp4::x87::ext_f32(cam->Y28));
    } else {
        dx = self->Raw64c - DAT_009ed5b8;
        dy = self->Raw650 - DAT_009ed5bc;
    }
    const double scale = GP4_GLOBAL(double, 0x005fa0d8);
    self->Out654 = gp4::x87::narrow_f32(gp4::x87::ext_i32(dx) / gp4::x87::ext_i32(DAT_009ed5b8) * gp4::x87::ext(scale));
    float y = gp4::x87::narrow_f32(gp4::x87::ext_i32(dy) / gp4::x87::ext_i32(DAT_009ed5bc) * gp4::x87::ext(scale));
    self->Out658 = y;
    gp4::thiscall_<0x005ba060, int>((void*)0x00b475c8, self->Out654, y, cam->X24, cam->Y28);
}
GP4_IMPL(0x005b7260, FUN_005b7260, "thiscall(ptr[0x26d0]:{0x64c:i32[-2000..2000], 0x650:i32[-2000..2000], 0x26c8:ptr[0x40]:{0x24:f32[-2..2], 0x28:f32[-2..2]}}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8; gfields={0x009ed5b8:i32{=640,800,1024,7}, 0x009ed5bc:i32{=480,600,768,3}}")
