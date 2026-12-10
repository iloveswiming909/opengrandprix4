#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Float members copied as raw dwords (the original moves them with integer loads and stores).
static inline int32_t& Bits(float& f) { return *reinterpret_cast<int32_t*>(&f); }

// Moves the element to (x, y): stores the pair at +0x8c/+0x90 (and +0x6c/+0x70 when `commit` is set in its low
// byte), runs 0x005cf590 on the member at +0xf4, repositions the object at +0x154 when present, then calls
// 0x005be970 with the element's geometry and hands its result to the object at +0x5c8 (0x005be2f0).
// FUNCTION: GP4 0x005bdef0
void __fastcall FUN_005bdef0(Class_005fa138* self, void* /*edx*/, int32_t x, int32_t y, int32_t commit) {
    if (static_cast<uint8_t>(commit) != 0) {
        self->field_54[6] = x;
        self->field_54[7] = y;
    }
    Bits(self->field_8c) = x;
    Bits(self->field_90) = y;
    gp4::thiscall_<0x005cf590, int32_t>(&self->member_0f4);
    if (self->field_154 != nullptr) {
        gp4::thiscall_<0x005cd420, int32_t>(self->field_154, x, y, 1, 1);
    }
    int32_t a = gp4::thiscall_<0x005b8f60, int32_t>((void*)0x00b36ac0, self->field_178);
    int32_t b = gp4::thiscall_<0x005b9520, int32_t>((void*)0x00b36ab8, static_cast<int32_t>(self->field_18c));
    int32_t c = gp4::thiscall_<0x005b9520, int32_t>((void*)0x00b36ab8, GP4_GLOBAL(int32_t, 0x00b47630));
    int32_t r = gp4::thiscall_<0x005be970, int32_t>(self, self->field_28, Bits(self->field_84),
                                                    Bits(self->field_88), Bits(self->field_8c),
                                                    Bits(self->field_90), b, Bits(self->field_184), a,
                                                    self->field_74[0], self->field_74[1],
                                                    GP4_FIELD(int32_t, self, 0x17c), GP4_FIELD(int32_t, self, 0x140), c);
    void* obj = GP4_FIELD(void*, self, 0x5c8);
    if (obj != nullptr) {
        gp4::thiscall_<0x005be2f0, int32_t>(obj, r, GP4_FIELD(int32_t, self, 0x5c4));
    }

}
GP4_IMPL(0x005bdef0, FUN_005bdef0, "thiscall(ptr[0x600]:{*bytes, 0xf4:nptr[16]:com=IDirect3DVertexBuffer8, 0xfc:nptr[0x58]:{0x50:nptr[0x58]:{0x50:nptr[0x58]:{0x50:u32{=0}}}}, 0x154:nptr[0x40]:{0x14:u32{=0}}, 0x178:i32{=0,1,2}, 0x18c:u32{=1,2,3,4,9}, 0x5c8:nptr[0x600]:bytes}, i32, i32, u32{=0,1,2}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b36b0c*3/4:u32{=0}, 0x00b47630:u32{=1,2,3,4,9}, 0x00b36ab8*1/4:nptr[0x10c]:{0:u32{=1,2,3,4}, 4:u32, 0x108:nptr[0x10c]:{0:u32{=1,2,3,4}, 4:u32, 0x108:nptr[0x10c]:{0:u32{=1,2,3,4}, 4:u32, 0x108:nptr[0x10c]:{0:u32{=1,2,3,4}, 4:u32, 0x108:u32{=0}}}}}}")
