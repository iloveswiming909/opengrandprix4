#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005d6970 {
    uint8_t Unknown00[0x120];
    uint8_t Quad120[0x1ed4 - 0x120];
    int32_t Flag1ed4;
    uint8_t Unknown1ed8[0x1f24 - 0x1ed8];
    int32_t Arg1f24;
    int32_t Arg1f28;
    float Value1f2c;
    float Value1f30;
    uint8_t Unknown1f34[0x1f3c - 0x1f34];
    float Fraction1f3c;
    uint8_t Unknown1f40[4];
    int32_t Position1f44;
    uint8_t Unknown1f48[4];
    int32_t Range1f4c;
    int32_t Index1f50;
};
struct Unknown_005d6970_Entry {
    void** Vptr00;
    int32_t Kind04;
    int32_t Arg08;
    uint8_t Unknown0c[0x0c];
    int32_t Value18;
    int32_t Value1c;
};
#pragma pack(pop)

typedef void(__fastcall* Slot18_005d6970)(void* self, void* edx, int32_t a, int32_t b, int32_t c);

// Moves the position at +0x1f44 by delta (clamped to [0, +0x1f4c]), marks the entry for the index at +0x1f50,
// calls its virtual +0x18 for kinds 1 and 4, queues it, then updates the fraction at +0x1f3c and the layout.
// FUNCTION: GP4 0x005d6970
void __fastcall FUN_005d6970(Unknown_005d6970* self, void* /*edx*/, int32_t delta, int32_t value) {
    self->Position1f44 += delta;
    if (self->Position1f44 < 0) {
        self->Position1f44 = 0;
    }
    if (self->Position1f44 > self->Range1f4c) {
        self->Position1f44 = self->Range1f4c;
    }
    Unknown_005d6970_Entry* entry = (Unknown_005d6970_Entry*)gp4::thiscall_<0x005bcd00, int32_t>(
        GP4_GLOBAL(void*, 0x00b471c4), self->Index1f50);
    gp4::thiscall_<0x005bb230, int32_t>(GP4_ARRAY(uint8_t, 0x00b36aa0), entry->Arg08);
    GP4_ARRAY(uint8_t, 0x00b304d4)[self->Index1f50] = 1;
    GP4_ARRAY(int32_t, 0x00b2f494)[self->Index1f50] = value;
    int32_t kind = entry->Kind04;
    if (kind == 1) {
        ((Slot18_005d6970)entry->Vptr00[6])(entry, nullptr, entry->Value18 + self->Position1f44, 1, 0);
    } else if (kind == 4) {
        ((Slot18_005d6970)entry->Vptr00[6])(entry, nullptr, entry->Value1c + self->Position1f44, 1, 0);
    }
    gp4::thiscall_<0x005bb130, void>(GP4_ARRAY(uint8_t, 0x00b348f8), self->Index1f50, 0);
    self->Fraction1f3c = gp4::x87::narrow_f32(gp4::x87::ext_i32(self->Position1f44) /
                                              gp4::x87::ext_i32(self->Range1f4c));
    gp4::thiscall_<0x005d6690, void>(self);
    gp4::thiscall_<0x005cd420, void>(self->Quad120, self->Value1f2c, self->Value1f30, 1, 1);
    if (self->Flag1ed4 == 1) {
        gp4::thiscall_<0x005cd400, int32_t>(self->Quad120, self->Arg1f24, self->Arg1f28);
    }
}
GP4_IMPL(0x005d6970, FUN_005d6970, "thiscall(ptr[0x1f60]:{0x84:f32[-100..100], 0x88:f32[-100..100], 0x8c:f32[-100..100], 0x90:f32[-100..100], 0x120:nptr[16]:com=IDirect3DVertexBuffer8, 0x128:f32{=-1.0,0.5,1.0,10.0}, 0x12c:f32{=-1.0,0.5,1.0,10.0}, 0x130:i32{=0,1,2}, 0x134:i32{=0,1,2}, 0x138:u32{0,0xff000000,0xffffffff}, 0x13c:nptr[0x10]:f32, 0x148:u32{=0,1}, 0x1ed4:i32{=0,1}, 0x1f24:i32[-100..100], 0x1f28:i32[-100..100], 0x1f2c:f32[-100..100], 0x1f30:f32[-100..100], 0x1f34:f32[-10..10], 0x1f38:f32[-10..10], 0x1f44:i32[-50..50], 0x1f4c:i32[0..60], 0x1f50:i32{=1,2,3}}, i32[-60..60], i32) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x009ed5b8:i32{=0,1,2,4}, 0x009ed5bc:i32{=0,1,2,4}, 0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes},0x00b471c4:ptr[0x100]:{0x10*8/4:ptr[0x40]:{0:ptr[0x40]:{0x18:u32{=0x005a8350}}, 4:u32{=1,4,5}, 8:i32[1..0x38], 0x18:u32, 0x1c:u32}}, 0x00b36aa4:u32{=0}}")
