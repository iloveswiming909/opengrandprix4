#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005bbf70 {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    uint8_t pad14[0x0c];
    int32_t i20;
    int32_t i24;
    uint8_t flag28;
    uint8_t pad29[3];
    int32_t idx2c;
};
#pragma pack(pop)

#define DAT_005fa12c GP4_GLOBAL(float, 0x005fa12c)
#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)

static __declspec(noinline) uint64_t Notify(int32_t a0, int32_t a1, void* p, int32_t a3, int32_t a4) {
    gp4::Regs r = {};
    const uint32_t args[5] = {
        (uint32_t)a0, (uint32_t)a1, (uint32_t)p, (uint32_t)a3, (uint32_t)a4
    };
    gp4::call_regs_cdecl(0x005b4500, r, args);
    return ((uint64_t)r.edx << 32) | (uint64_t)r.eax;
}

// FUNCTION: GP4 0x005bbf70
int32_t __fastcall FUN_005bbf70(Unknown_005bbf70* self, void* /*edx*/, int32_t param, int32_t flag10, int32_t flag14) {
    using namespace gp4::x87;
    Ext scaled = ext_i32(param) * ext_f32(DAT_005fa12c);
    if ((uint8_t)flag10 == 0) {
        self->f00 = narrow_f32(scaled);
        if ((uint8_t)flag14 != 0 && self->idx2c != 0) {
            void* obj = (void*)(uintptr_t)gp4::thiscall_<0x005bcd00, int32_t>(DAT_00b471c4, self->idx2c);
            void** vtbl = *(void***)obj;
            reinterpret_cast<int32_t(__fastcall*)(void*, void*, int32_t, int32_t, int32_t)>(
                (void*)vtbl[6])(obj, nullptr, param, 1, 0);
        }
    } else {
        self->f10 = narrow_f32(scaled);
    }
    Ext v1 = ext_f32(self->f04) * ext_f32(self->f00) * ext_f32(self->f10);
    self->i20 = gp4::stdcall_<0x005bbea0, int32_t>(narrow_f32(v1));
    Ext v2 = ext_f32(self->f08) * ext_f32(self->f00) * ext_f32(self->f10);
    self->i24 = gp4::stdcall_<0x005bbea0, int32_t>(narrow_f32(v2));
    if (param <= 0) {
        self->i20 = 0x2710;
    }
    char buf[256];
    gp4::cdecl_<0x005db088, int32_t>(buf, GP4_ARRAY(const char, 0x009ed72c), param);
    Notify(0xd, 0, &self->i20, 0, 0);
    if (self->i20 == 0x2710) {
        if (self->flag28 != 0) {
            Notify(0xc, 0, nullptr, 0, 0);
            self->flag28 = 0;
        }
    } else if (self->flag28 == 0) {
        Notify(0xb, 0, nullptr, 0, 0);
        self->flag28 = 1;
    }
    uint64_t out = Notify(0xd, 0, &self->i20, 0, 0);
    return (int32_t)(uint32_t)out;
}
GP4_IMPL(0x005bbf70, FUN_005bbf70, "thiscall(ptr[0x100]:{0:f32, 4:f32, 8:f32, 0x10:f32, 0x20:i32, 0x24:i32, 0x28:u8{=0,1}, 0x2c:i32[0..0x38]}, i32, i32{=0,1}, i32{=0,1}) -> i32; gfields={0x00b471c4:ptr[0x200]:{0x14*56/4:ptr[0x40]:{0:ptr[0x40]:{0x18:u32{=0x005a8350}}}}}")
