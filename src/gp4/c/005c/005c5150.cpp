#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>
#include <gp4/x87.h>

#define g_apGuiControlById GP4_ARRAY(uint8_t*, 0x00b3d52c)
#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)

static float as_f32(const uint32_t& bits) {
    return *reinterpret_cast<const float*>(&bits);
}

// Rebuilds the object's quads and line buffers from its rectangle (field_54[4..7] = x, y, width,
// height), flags the linked GUI controls (+0x1d9) and marks the object built (+0x378).
// FUNCTION: GP4 0x005c5150
void __cdecl FUN_005c5150(gp4::Regs* r) {
    Class_005fa228* self = reinterpret_cast<Class_005fa228*>(r->ecx);
    typedef void(__fastcall* Slot30)(Class_005fa228*, void*);
    reinterpret_cast<Slot30>((*reinterpret_cast<void* const* const*>(self))[0x30 / 4])(self, nullptr);

    GP4_FIELD(int32_t, self, 0x258) = gp4::stdcall_<0x005ce2b0, int>(self->field_54[3], 0.4f);
    GP4_FIELD(int32_t, self, 0x25c) = gp4::stdcall_<0x005ce2b0, int>(self->field_54[1], 0.5f);

    gp4::thiscall_<0x005cd2c0, int>(&self->member_128, 0, self->field_54[4], self->field_54[5],
                                    self->field_54[6], self->field_54[7], self->field_54[0],
                                    self->field_398, self->field_3a0, GP4_FIELD(uint32_t, self, 0xf0),
                                    GP4_FIELD(uint32_t, self, 0xf4));
    gp4::thiscall_<0x005cd2c0, int>(&self->member_168, 0, self->field_54[4], self->field_54[5],
                                    self->field_54[6], self->field_54[7],
                                    GP4_FIELD(int32_t, self, 0x258), 0, 0, 1, 1);

    // LineBuffer_Recreate (0x005bc300) then append segments (0x005bc560).
    gp4::thiscall_<0x005bc300, int>(&self->member_260, 4, self->field_54[4], self->field_54[5],
                                    self->field_54[1], 1);
    gp4::thiscall_<0x005bc560, int>(&self->member_260, self->field_54[6], 0, self->field_54[1]);
    gp4::thiscall_<0x005bc560, int>(&self->member_260, self->field_54[6], self->field_54[7],
                                    self->field_54[1]);
    gp4::thiscall_<0x005bc560, int>(&self->member_260, 0, self->field_54[7], self->field_54[1]);
    gp4::thiscall_<0x005bc560, int>(&self->member_260, 0, 0, self->field_54[1]);

    gp4::thiscall_<0x005bc300, int>(&self->member_1a8, 1, self->field_54[4], self->field_54[5],
                                    0xff00ff00, 1);
    gp4::thiscall_<0x005bc560, int>(&self->member_1a8, 0, self->field_54[7], 0xff00ff00);

    gp4::thiscall_<0x005bc300, int>(&self->member_1d4, 1,
                                    as_f32(self->field_54[4]) + as_f32(self->field_54[6]),
                                    self->field_54[5], 0xffff0000, 1);
    gp4::thiscall_<0x005bc560, int>(&self->member_1d4, 0, self->field_54[7], 0xffff0000);

    gp4::thiscall_<0x005bc300, int>(&self->member_200, 1, self->field_54[4], self->field_54[5],
                                    0xff00ff00, 1);
    gp4::thiscall_<0x005bc560, int>(&self->member_200, self->field_54[6], 0, 0xff00ff00);

    gp4::thiscall_<0x005bc300, int>(&self->member_22c, 1, self->field_54[4],
                                    as_f32(self->field_54[7]) + as_f32(self->field_54[5]),
                                    0xffff0000, 1);
    gp4::thiscall_<0x005bc560, int>(&self->member_22c, self->field_54[6], 0, 0xffff0000);

    gp4::thiscall_<0x005c53d0, int>(self);
    gp4::thiscall_<0x005c6580, int>(self);
    gp4::thiscall_<0x005c69b0, int>(self, 0);
    gp4::thiscall_<0x005c69b0, int>(self, 1);

    int32_t id = GP4_FIELD(int32_t, self, 0x3ac);
    if (id != 0) {
        g_apGuiControlById[id][0x1d9] = 1;
    }
    id = GP4_FIELD(int32_t, self, 0x3b0);
    if (id != 0) {
        g_apGuiControlById[id][0x1d9] = 1;
    }
    uint8_t* control = g_apGuiControlById[GP4_FIELD(int32_t, self, 0x3c8)];
    if (control != nullptr) {
        // 0x005bcd00 looks the object up; its virtual slot +0x3c receives the text at +0x383.
        void* object = reinterpret_cast<void*>(
            gp4::thiscall_<0x005bcd00, int>(DAT_00b471c4, GP4_FIELD(int32_t, control, 0x738)));
        typedef void(__fastcall* Slot3c)(void*, void*, void*);
        reinterpret_cast<Slot3c>((*reinterpret_cast<void***>(object))[0x3c / 4])(
            object, nullptr, reinterpret_cast<uint8_t*>(self) + 0x383);
    }
    GP4_FIELD(uint8_t, self, 0x378) = 1;
    // Tail: 0x005ced80 leaves a value in st0, plus its eax/ecx/edx/flags.
    gp4::Regs c = *r;
    c.ecx = reinterpret_cast<uint32_t>(self);
    c.st_in = 0;
    c.st_out = 1;
    gp4::call_regs(0x005ced80, c);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
    gp4::x87::set_out_st(r, 0, gp4::x87::out_st(c, 0));
}
#define P_ "nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x1c:u32{=0x005cb680}}}"
GP4_IMPL(0x005c5150, FUN_005c5150, "regs(ecx:ptr[0x3e0]:{*bytes, 0:u32{=0x005fa228}, 0x54*8/4:u32{0,1,0x3f800000,0x42c80000,0x43480000}, 0xf0:u32{=0,1}, 0xf4:u32{=0,1}, 0x128:u32{=0}, 0x144:u32{=0}, 0x150:u32{=0}, 0x168:u32{=0}, 0x184:u32{=0}, 0x190:u32{=0}, 0x1c8:nptr[16]:com=IDirect3DVertexBuffer8, 0x1f4:nptr[16]:com=IDirect3DVertexBuffer8, 0x220:nptr[16]:com=IDirect3DVertexBuffer8, 0x24c:nptr[16]:com=IDirect3DVertexBuffer8, 0x280:nptr[16]:com=IDirect3DVertexBuffer8, 0x2e4*27/4:u32{=0}, 0x398:u32{=0}, 0x104:u32{=0}, 0x3a0:u32{=0,1}, 0x3ac:u32{=0,1,2}, 0x3b0:u32{=0,1,2}, 0x3c4:u32{=0}, 0x84*4/4:f32{=10.0,20.0}, 0x28c:u32{=0}, 0x290:u32{=0}, 0x294*13/4:f32{=1.0,2.0,4.0}, 0x388:u32{=0,1,2}, 0x38c:u32{=1,2}, 0x3d8:f32{=1.0,2.0}, 0x3c8:u32{=0,1,2,3}}) -> (eax, ecx, edx, st0, cf, pf, af, zf, sf, of); pop=0; globals=layout=d3ddev_00b2e808; gfields={0x00b2e7c0:ptr[0x300]+0x80:bytes, 0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}, 0x00b3d530:ptr[0x800]:{*bytes, 0x738:u32{=1,2}}, 0x00b3d534:ptr[0x800]:{*bytes, 0x738:u32{=1,2}}, 0x00b3d52c:nptr[0x800]:{*bytes, 0x738:u32{=1,2}}, 0x00b3d538:nptr[0x800]:{*bytes, 0x738:u32{=1,2}}, 0x00b471c4:ptr[0x40]:{0x14:ptr[0x10]:{0:ptr[0x40]:{0x3c:u32{=0x0046b3c0}}}, 0x18:ptr[0x10]:{0:ptr[0x40]:{0x3c:u32{=0x0046b3c0}}}}}; comfail=off")
