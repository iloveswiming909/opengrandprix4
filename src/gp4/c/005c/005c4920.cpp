#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Args_005c4920 {
    uint8_t Unknown00[0x84];
    float Float84;
    float Float88;
    uint8_t Unknown8c[4];
    float Float90;
    uint8_t Unknown94[0xf8 - 0x94];
    uint32_t StyleF8;
    uint8_t Unknownfc[0x2b8 - 0xfc];
    float Float2b8;
    uint8_t Unknown2bc[4];
    float Float2c0;
    uint8_t Unknown2c4[0x384 - 0x2c4];
    uint32_t Field384;
};
struct Self_005c4920 {
    void* First00;
    void* Second04;
    uint32_t Flags08;
};
#pragma pack(pop)

typedef void(__fastcall* Slot_1c_005c4920)(void* self, void* /*edx*/);

// Creates the text gadget in *slot (0x5e0 bytes) on first use, otherwise calls its virtual slot 0x1c.
static __inline void Prepare_005c4920(void** slot) {
    if (*slot == nullptr) {
        void* memory = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int>(0x5e0));
        if (memory != nullptr) {
            *slot = reinterpret_cast<void*>(gp4::thiscall_<0x005bd350, uint32_t>(memory));
        } else {
            *slot = nullptr;
        }
    } else {
        ((Slot_1c_005c4920)(*reinterpret_cast<void***>(*slot))[0x1c / 4])(*slot, nullptr);
    }
}

static __inline uint32_t Bits_005c4920(float value) { return *reinterpret_cast<const uint32_t*>(&value); }

static __inline uint32_t Address_005c4920(const void* pointer) { return reinterpret_cast<uint32_t>(pointer); }

// Draws one item (mask 3, 6 or 0xc) once per flag bit set: the value formatted with the given text
// format, or the fixed string when the name is "gear". Callers read edx, which is the last name byte
// compared unless the draw routine 0x005bd760 ran.
// FUNCTION: GP4 0x005c4920
void __cdecl FUN_005c4920(gp4::Regs* r, const Args_005c4920* layout, float value, uint32_t arg2,
                          const uint8_t* name, uint32_t mask, float offset, uint32_t colour) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    Self_005c4920* self = reinterpret_cast<Self_005c4920*>(c.ecx);

    const uint8_t* a = name;
    const uint8_t* b = GP4_ARRAY(const uint8_t, 0x009ed790);
    bool isGear = false;
    uint8_t last;
    for (;;) {
        last = a[0];
        if (last != b[0]) break;
        if (last == 0) { isGear = true; break; }
        last = a[1];
        if (last != b[1]) break;
        if (last == 0) { isGear = true; break; }
        a += 2;
        b += 2;
    }
    c.edx = (c.edx & 0xffffff00u) | last;

    if ((mask & self->Flags08) == 0) {
        self->Flags08 |= mask;

        using gp4::x87::Ext;
        Ext ratio = gp4::x87::ext_f32(layout->Float90) / gp4::x87::ext_f32(layout->Float2c0);
        const float scaled = gp4::x87::narrow_f32(ratio * gp4::x87::ext_f32(offset));
        const float position = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(scaled) -
            (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) - gp4::x87::ext_f32(layout->Float2b8)) * ratio);
        uint32_t shade;
        if ((gp4::x87::fcom(gp4::x87::ext_f32(position), gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa224))) & 0x100) != 0 ||
            (gp4::x87::fcom(gp4::x87::ext_f32(layout->Float90) + gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa220)),
                            gp4::x87::ext_f32(position)) & 0x100) != 0) {
            shade = 0;
        } else {
            shade = colour;
        }

#define DRAW_005c4920(obj, x, y, id, fmtValue, text)                                                           \
    {                                                                                                          \
        const uint32_t args[17] = {0, 0, Bits_005c4920(x), Bits_005c4920(y), 0x3e800000, 0x3e800000,           \
                                   layout->StyleF8, layout->Field384, 1, shade, shade, shade, (id),            \
                                   Address_005c4920(fmtValue), Address_005c4920(text),                         \
                                   arg2, Address_005c4920(name)};                                              \
        c.ecx = reinterpret_cast<uint32_t>(obj);                                                               \
        gp4::call_regs_stdcall(0x005bd760, c, args);                                                           \
    }
#define X_005c4920 gp4::x87::narrow_f32(gp4::x87::ext_f32(layout->Float84) - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa21c)))

        if (mask == 3) {
            Prepare_005c4920(&self->First00);
            const float y = gp4::x87::narrow_f32(gp4::x87::ext_f32(position) + gp4::x87::ext_f32(layout->Float88));
            const float x = X_005c4920;
            if (isGear) {
                DRAW_005c4920(self->First00, x, y, 0xc, 0, GP4_ARRAY(const char, 0x009ed788));
            } else {
                DRAW_005c4920(self->First00, x, y, 0xc, &value, 0);
            }
        } else if (mask == 6) {
            Prepare_005c4920(&self->First00);
            const float y = gp4::x87::narrow_f32(gp4::x87::ext_f32(position) + gp4::x87::ext_f32(layout->Float88) -
                                                 gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa208)));
            const float x = X_005c4920;
            if (isGear) {
                DRAW_005c4920(self->First00, x, y, 0x24, 0, GP4_ARRAY(const char, 0x009ed780));
            } else {
                DRAW_005c4920(self->First00, x, y, 0x24, &value, 0);
            }
        } else if (mask == 0xc) {
            Prepare_005c4920(&self->Second04);
            const float y = gp4::x87::narrow_f32(gp4::x87::ext_f32(position) + gp4::x87::ext_f32(layout->Float88) -
                                                 gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa218)));
            const float x = X_005c4920;
            if (isGear) {
                DRAW_005c4920(self->Second04, x, y, 0x14, 0, GP4_ARRAY(const char, 0x009ed778));
            } else {
                DRAW_005c4920(self->Second04, x, y, 0x14, &value, 0);
            }
        }
    }
    r->edx = c.edx;
}
GP4_IMPL(0x005c4920, FUN_005c4920, "regs(ecx:ptr[0x20]:{0:nptr[0x5e0]:{0:u32{=0x005fa138}}, 4:nptr[0x5e0]:{0:u32{=0x005fa138}}, 8:u32{=0,0,0,1,4}}, edx:u32, arg0:ptr[0x390]:{0x84:f32[-1000..1000], 0x88:f32[-1000..1000], 0x90:f32[100..1000], 0xf8:u32{=1,2}, 0x2b8:f32[-100..100], 0x2c0:f32[100..1000], 0x384:u32{=0,1}}, arg1:f32[-1000..1000], arg2:i32[0..2], arg3:ptr[0x14]:{0:u32{=0x72616567,0x72616567,0x72617867,0x61,0}, 4:u8{=0}}, arg4:u32{=3,6,0xc,3,6,0xc,1,0}, arg5:f32[-1000..1000], arg6:u32) -> (edx); pop=28; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off")
