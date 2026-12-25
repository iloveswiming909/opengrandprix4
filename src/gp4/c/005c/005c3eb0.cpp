#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c3eb0 {
    int32_t Unknown00;
    int32_t Unknown04;
    int32_t Unknown08;
    int32_t Head0c;
    uint8_t Unknown10[0x2c];
    int32_t Count3c;
    const float* Values40;
    float Span44;
    float Step48;
};
#pragma pack(pop)

// Constructor: adds one point per entry (FUN_005c41f0) and builds a linked list of gadget records
// (next pointer at +0x630) for the listed indices and, if the span differs from 'last', one more.
// FUNCTION: GP4 0x005c3eb0
int32_t __fastcall FUN_005c3eb0(Unknown_005c3eb0* self, void* /*edx*/, int32_t a0, int32_t a1,
    const float* xs, const float* ys, int32_t count, float span, const int32_t* list,
    float a7, float a8, float a9, float a10, float last) {
    using namespace gp4::x87;
    gp4::thiscall_<0x005bc2e0, int32_t>(self->Unknown10);
    float y = span;
    int32_t node = *reinterpret_cast<const int32_t*>(&a9);
    self->Unknown00 = a0;
    self->Count3c = count;
    self->Unknown04 = a1;
    self->Values40 = ys;
    self->Unknown08 = 0;
    self->Span44 = span;
    self->Head0c = 0;
    self->Step48 = narrow_f32(ext_f32(span) / ext_i32(count - 1));
    if (xs != 0) {
        const Ext s = ext_f32(a9) + ext_f32(a10);
        y = narrow_f32((s / ext_f32(a9)) * (ext_f32(ys[0]) - ext_f32(a10)) * ext_f32(a8)
            + (ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) - ext_f32(a7)) * s);
        gp4::thiscall_<0x005c41f0, void>(self, 0, y);
    }
    if (self->Count3c > 0) {
        float ratio, base;
        {
            const Ext s = ext_f32(a9) + ext_f32(a10);
            ratio = narrow_f32(s / ext_f32(a9));
            base = narrow_f32((ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) - ext_f32(a7)) * s);
        }
        for (int32_t i = 0; i < self->Count3c; ++i) {
            y = narrow_f32((ext_f32(ys[i]) - ext_f32(a10)) * ext_f32(ratio) * ext_f32(a8) + ext_f32(base));
            if (xs != 0) {
                gp4::thiscall_<0x005c41f0, void>(self, xs[i], y);
            } else {
                const float x = narrow_f32(ext_i32(i) * ext_f32(self->Step48));
                gp4::thiscall_<0x005c41f0, void>(self, x, y);
            }
        }
    }
    if (list != 0 && *list != 0) {
        float ratio, base;
        {
            const Ext s = ext_f32(a9) + ext_f32(a10);
            ratio = narrow_f32(s / ext_f32(a9));
            base = narrow_f32((ext_f32(GP4_GLOBAL(float, 0x005fa0d0)) - ext_f32(a7)) * s);
        }
        do {
            y = narrow_f32((ext_f32(ys[*list]) - ext_f32(a10)) * ext_f32(ratio) * ext_f32(a8) + ext_f32(base));
            if (xs != 0) {
                void* mem = gp4::cdecl_<0x00446a40, void*>(0x634);
                node = 0;
                if (mem != 0) {
                    node = gp4::thiscall_<0x005c3d20, int32_t>(mem, xs[*list], y, a0, 0);
                }
            } else {
                void* mem = gp4::cdecl_<0x00446a40, void*>(0x634);
                node = 0;
                if (mem != 0) {
                    const float x = narrow_f32(ext_i32(*list) * ext_f32(self->Step48));
                    node = gp4::thiscall_<0x005c3d20, int32_t>(mem, x, y, a0, 0);
                }
            }
            *reinterpret_cast<int32_t*>(node + 0x630) = self->Head0c;
            self->Head0c = node;
            ++list;
        } while (*list != 0);
    }
    if ((fcom(ext_f32(self->Span44), ext_f32(last)) & 0x4000) == 0) {
        if (xs == 0) {
            void* mem = gp4::cdecl_<0x00446a40, void*>(0x634);
            node = 0;
            if (mem != 0) {
                node = gp4::thiscall_<0x005c3d20, int32_t>(mem, self->Span44, y, a0, 1);
            }
        }
        *reinterpret_cast<int32_t*>(node + 0x630) = self->Head0c;
        self->Head0c = node;
    }
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x005c3eb0, FUN_005c3eb0, "thiscall(ptr[0x100]:bytes, i32, i32, nptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, ptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, i32[0..6], f32{=1.0,2.5,7.0}, nptr[0x10]:{0:u32[0..5],4:u32[0..5],8:u32[0..5],12:u32{=0}}, f32{=0.25,1.0,3.0,-2.0}, f32{=0.5,1.5,4.0,-3.0}, ptr[0x640]:bytes, f32{=0.5,1.0,8.0,-2.0}, f32{=1.0,2.5,7.0}) -> i32")
