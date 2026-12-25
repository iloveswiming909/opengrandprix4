#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005c47f0 {
    void* object00;
    int32_t field04;
    uint8_t Unknown08[8];
    int32_t field10;
    uint8_t Unknown14[4];
    int32_t field18;
    float field1c;
    float field20;
    int32_t field24;
    uint8_t Unknown28[8];
    char* name30;
    int32_t field34;
};
#pragma pack(pop)

// Replaces the object at +0: stores two arguments, copies the name, releases the old object and
// builds a new 0x54-byte one.
// FUNCTION: GP4 0x005c47f0
void __fastcall FUN_005c47f0(Unknown_005c47f0* self, void* /*edx*/, int32_t a1, int32_t a2, int32_t a3,
                             int32_t a4, int32_t a5, int32_t a6, int32_t a7, const char* name,
                             float margin) {
    self->field34 = a7;
    self->field24 = a1;
    strcpy(self->name30, name);
    if (self->object00 != nullptr) {
        gp4::thiscall_<0x005c41a0, void>(self->object00);
        void* again = self->object00;
        if (again != nullptr) {
            gp4::thiscall_<0x005c4150, void>(again);
            gp4::cdecl_<0x00446a60, void>(again);
        }
        self->object00 = nullptr;
    }
    float upper = self->field20 - margin;
    float inset = margin + self->field1c;
    void* memory = gp4::cdecl_<0x00446a40, void*>(0x54);
    void* created = nullptr;
    if (memory != nullptr) {
        created = gp4::thiscall_<0x005c3eb0, void*>(memory, a1, 1, a2, a3, a4, a5, a6, upper,
                                                    upper - inset, self->field18, self->field10,
                                                    self->field04);
    }
    self->object00 = created;
}
GP4_IMPL(0x005c47f0, FUN_005c47f0, "thiscall(ptr[0x40]:{0:nptr[0x60]:{8:nptr[0x10]:{8:nptr[0x10]:{8:nptr[0x10]:{8:u32{=0}}}}, 0x30:nptr[16]:com=IDirect3DVertexBuffer8}, 4:f32{=0.5,1.0,8.0,-2.0}, 0x10:f32{=0.25,1.0,3.0,-2.0}, 0x18:ptr[0x640]:bytes, 0x1c:f32{=0.5,1.0,2.0,3.0}, 0x20:f32{=1.0,2.5,7.0,-1.5}, 0x30:ptr[0x100]:bytes}, i32, nptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, ptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, i32[0..6], f32{=1.0,2.5,7.0}, nptr[0x10]:{0:u32[0..5],4:u32[0..5],8:u32[0..5],12:u32{=0}}, i32, ptr[0x40]:{0*16/1:u8{=0,0x41,0x42}}, f32{=0.25,1.0,3.0}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; allocfail=1")
