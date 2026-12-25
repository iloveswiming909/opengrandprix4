#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_4a5c70 { float x, y, z; };
struct Vec4_4a5c70 { float x, y, z, w; };
struct Matrix_4a5c70 { float m[16]; };
struct Object_4a5c70 {
    uint8_t Unknown00[4];
    int32_t Index;
    uint8_t Unknown08[8];
    Vec3_4a5c70 Position;
    uint8_t Unknown1c[0x14];
    uint8_t Hidden;
    uint8_t Unknown31[0x4b];
    Matrix_4a5c70 World;
};
struct Slot_4a5c70 {
    uint8_t Active;
    uint8_t Unknown01[3];
    Object_4a5c70* Object;
};
struct View_4a5c70 {
    uint8_t Unknown00[0x1fd8];
    Matrix_4a5c70 Unknown1fd8;
    uint8_t Unknown2018[0x40];
    Matrix_4a5c70 Unknown2058;
};
struct Model_4a5c70 {
    uint8_t Unknown00[0x4b74];
    Matrix_4a5c70 Unknown4b74;
};
struct Self_4a5c70 {
    uint8_t Unknown00[4];
    View_4a5c70* View;
    Model_4a5c70** Models;
    uint8_t Unknown0c[0x10];
    Slot_4a5c70 Slots[22];
};
#pragma pack(pop)

static __forceinline void SetIdentity_4a5c70(Matrix_4a5c70* m) {
    m->m[14] = 0.0f; m->m[13] = 0.0f; m->m[12] = 0.0f; m->m[11] = 0.0f;
    m->m[9] = 0.0f; m->m[8] = 0.0f; m->m[7] = 0.0f; m->m[6] = 0.0f;
    m->m[4] = 0.0f; m->m[3] = 0.0f; m->m[2] = 0.0f; m->m[1] = 0.0f;
    m->m[15] = 1.0f; m->m[10] = 1.0f; m->m[5] = 1.0f; m->m[0] = 1.0f;
}

// FUNCTION: GP4 0x004a5c70
int __fastcall FUN_004a5c70(Self_4a5c70* self, void* /*edx*/, Vec3_4a5c70 direction) {
    Slot_4a5c70* slot = self->Slots;
    int count = 22;
    do {
        if (slot->Active && !slot->Object->Hidden) {
            Matrix_4a5c70 viewB = self->View->Unknown2058;
            Matrix_4a5c70 identity;
            SetIdentity_4a5c70(&identity);
            SetIdentity_4a5c70(&slot->Object->World);
            Matrix_4a5c70 source = self->Models[slot->Object->Index]->Unknown4b74;
            Matrix_4a5c70 rotation = source;
            rotation.m[14] = 0.0f;
            rotation.m[13] = 0.0f;
            rotation.m[12] = 0.0f;
            Matrix_4a5c70 inverse;
            gp4::stdcall_<0x0055c8fa, int>(&inverse, 0, &rotation);
            gp4::stdcall_<0x0055bdef, int>(&direction, &direction, &inverse);
            gp4::stdcall_<0x0055bad9, int>(&direction, &direction);
            Matrix_4a5c70 viewA = self->View->Unknown1fd8;
            gp4::stdcall_<0x0055c3ee, int>(&slot->Object->World, &identity, &viewA);
            float ground;
            if (gp4::cdecl_<0x00453330, int>(slot->Object->Position, &ground) != -1) {
                Object_4a5c70* object = slot->Object;
                if (!(object->Position.y > ground))
                    ground = object->Position.y;
                gp4::x87::Ext depth = gp4::x87::ext_f32(object->Position.y) - gp4::x87::ext_f32(ground);
                float mirrored = gp4::x87::narrow_f32(gp4::x87::ext_f32(object->Position.y) - (depth + depth));
                Matrix_4a5c70 translation;
                gp4::stdcall_<0x0055cd4b, int>(&translation, object->Position.x, mirrored, object->Position.z);
                gp4::stdcall_<0x0055c3ee, int>(&slot->Object->World, &slot->Object->World, &translation);
                Vec4_4a5c70 projected;
                gp4::stdcall_<0x0055bd51, int>(&projected, &slot->Object->Position, &viewB);
                gp4::thiscall_<0x0044bf00, int>(self->View, 0x004a58f0, projected.z, slot->Object);
            }
        }
        slot++;
    } while (--count);
    return 0;
}
GP4_IMPL(0x004a5c70, FUN_004a5c70, "thiscall(ptr[0xd0]:{4:ptr[0x2100]:{*bytes, 0x1fd8*16/4:f32[-4..4], 0x2058*16/4:f32[-4..4]}, 8:ptr[0x10]:{0*4/4:ptr[0x4bc0]:{0x4b74*16/4:f32[-4..4]}}, 0x1c*22/8:u8{=0,1}, 0x20*22/8:ptr[0xc0]:{4:u32[0..3], 0x10:f32[-1000..1000], 0x14:f32{=0,100,500},0x18:f32[-1000..1000], 0x30:u8{=0,0,1}}}, f32[-10..10], f32[-10..10], f32[-10..10]) -> void; globals=layout=mesh_00453330; gfields={0x009fb0bc:ptr[48]:{0*2/24:u16[0..2], 2*2/24:u16[0..2], 4*2/24:u16[0..2], 6*2/24:u16{2,4,8,0x10,0x20,7,0xffff}, 8*2/24:f32[-1..1], 0xc*2/24:u32{0x3f000000,0x3f400000,0x3f800000}, 0x10*2/24:f32[-1..1], 0x14*2/24:f32[-1000..1000]}, 0x009fb0c0:ptr[36]:{0:f32{=-1000000.0}, 4:f32{=0,100,500}, 8:f32{=-1000000.0}, 12:f32{=1000000.0}, 16:f32{=0,100,500}, 20:f32{=-1000000.0}, 24:f32{=0.0}, 28:f32{=0,100,500}, 32:f32{=1000000.0}}, 0x009fb2d0:u32{=0x3f000000,0x3f800000,0}}")
