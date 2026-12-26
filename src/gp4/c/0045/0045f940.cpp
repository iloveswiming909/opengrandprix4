#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct LightLink_0045f940 {
    uint8_t Unknown00[8];
    void** Base;
    uint32_t Index;
    uint8_t Unknown10[0x24];
};

struct Unknown_0045f940 {
    uint8_t Unknown00[0x1ac];
    void* Root;
    uint32_t LightCount;
    LightLink_0045f940* Lights;
    uint8_t Unknown1b8[0x50];
    uint32_t SlotCount;
    int32_t* Slots;
};
#pragma pack(pop)

typedef uint32_t (__stdcall *WeatherGetter_0045f940)(void* self);
typedef void (__stdcall *WeatherSetter_0045f940)(void* self, int32_t value);

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0630 GP4_GLOBAL(double, 0x005f0630)
#define DAT_005f0638 GP4_GLOBAL(float, 0x005f0638)
#define DAT_005f063c GP4_GLOBAL(float, 0x005f063c)
#define DAT_005f0640 GP4_GLOBAL(float, 0x005f0640)

// FUNCTION: GP4 0x0045f940
void __fastcall FUN_0045f940(Unknown_0045f940* self, void* /*edx*/, float param) {
    gp4::x87::Ext intensity = gp4::x87::ext_f32(DAT_005f0428) - gp4::x87::ext_f32(param);
    const uint16_t first = gp4::x87::fcom(intensity, gp4::x87::ext_f32(DAT_005f0640));
    if ((first & 0x100) != 0) {
        intensity = intensity * gp4::x87::ext_f32(DAT_005f063c);
        const uint16_t capped = gp4::x87::fcom(gp4::x87::ext_f32(DAT_005f0638), intensity);
        const bool c0 = (capped & 0x100) != 0;
        const bool c2 = (capped & 0x400) != 0;
        if (c0 != c2) {
            intensity = gp4::x87::ext_f32(DAT_005f0638);
        }
    } else {
        intensity = gp4::x87::ext_f32(DAT_005f0638);
    }

    for (uint32_t i = 0; i < self->LightCount; ++i) {
        LightLink_0045f940* link = self->Lights + i;
        uint8_t* entry = static_cast<uint8_t*>(*link->Base) + link->Index * 0x14;
        *reinterpret_cast<float*>(entry + 0x10) = gp4::x87::narrow_f32(intensity);
        const float stored = *reinterpret_cast<float*>(entry + 0x10);
        uint32_t flags = *reinterpret_cast<uint32_t*>(entry);
        const uint16_t cmp = gp4::x87::fcom(gp4::x87::ext_f32(stored), gp4::x87::ext_f32(DAT_005f0428));
        const bool c0 = (cmp & 0x100) != 0;
        const bool c2 = (cmp & 0x400) != 0;
        if (c0 == c2) {
            flags &= ~0x40u;
        } else {
            flags |= 0x40u;
        }
        *reinterpret_cast<uint32_t*>(entry) = flags;
    }

    for (uint32_t i = 0; i < self->SlotCount; ++i) {
        const int32_t slot = self->Slots[i];
        if (slot == -1) {
            continue;
        }
        uint8_t* root = static_cast<uint8_t*>(self->Root);
        uint8_t* rootChild = *reinterpret_cast<uint8_t**>(root + 4);
        uint8_t* table = *reinterpret_cast<uint8_t**>(rootChild + 0x24);
        uint8_t* object = *reinterpret_cast<uint8_t**>(table + 0x38 + static_cast<uint32_t>(slot) * 0x4c);
        if (object == nullptr) {
            continue;
        }
        void** vtable = *reinterpret_cast<void***>(object);
        WeatherGetter_0045f940 getter = reinterpret_cast<WeatherGetter_0045f940>(vtable[0x34 / 4]);
        const uint32_t count = getter(object);
        if (count <= 1) {
            continue;
        }

        gp4::Regs powerArgs = {};
        powerArgs.st_in = 2;
        powerArgs.st_out = 1;
        gp4::x87::set_in_st(powerArgs, 0, gp4::x87::ext(DAT_005f0630));
        gp4::x87::set_in_st(powerArgs, 1, gp4::x87::ext_f32(param));
        gp4::call_regs(0x005dbcd0, powerArgs);
        param = gp4::x87::narrow_f32(gp4::x87::out_st(powerArgs, 0));

        const gp4::x87::Ext scaled = gp4::x87::ext_i64(static_cast<int64_t>(count)) * gp4::x87::ext_f32(param);
        gp4::Regs ftolArgs = {};
        ftolArgs.st_in = 1;
        gp4::x87::set_in_st(ftolArgs, 0, scaled);
        gp4::call_regs(0x005daabc, ftolArgs);

        WeatherSetter_0045f940 setter = reinterpret_cast<WeatherSetter_0045f940>(vtable[0x2c / 4]);
        setter(object, static_cast<int32_t>(ftolArgs.eax));
    }
}

GP4_IMPL(0x0045f940, FUN_0045f940, "thiscall(ptr[0x210]:{0x1ac:ptr[8]:{4:ptr[0x28]:{0x24:ptr[0x100]:{0x38:nptr[4]:{0:ptr[0x38]:{0x2c:u32{=0x005a82a0},0x34:u32{=0x005a8270}}}, 0x84:nptr[4]:{0:ptr[0x38]:{0x2c:u32{=0x005a82a0},0x34:u32{=0x0046b3c0}}}, 0xd0:nptr[4]:{0:ptr[0x38]:{0x2c:u32{=0x005a82a0},0x34:u32{=0x0046b3c0}}}}}}, 0x1b0:u32{=0,1,2}, 0x1b4:ptr[0x68]:{0x8*2/0x34:ptr[4]:{0:ptr[0x40]:{0x10*3/0x14:f32{=0.0,0.5,1.0,2.0,10.0}}}, 0xc*2/0x34:u32[0..2]}, 0x208:u32{=0,1,2,3}, 0x20c:ptr[0xc]:{0*3/4:i32{=-1,0,1,2}}}, f32{=0.0,0.05,0.1,0.25,0.5,0.75,1.0,1.5,2.0}) -> void")
