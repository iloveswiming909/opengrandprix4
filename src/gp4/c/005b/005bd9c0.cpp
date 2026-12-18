#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

#pragma pack(push, 1)
struct Node {
    int32_t Field0;
    uint8_t Unknown04[4];
    int32_t Field8;
    uint8_t Unknown0c[4];
    void* Obj10;
    void* Obj14;
    Node* Next;
};
#pragma pack(pop)

// Serialises the object through 0x005c2910 field by field; extent includes epilogue 0x5bdb1c.
// FUNCTION: GP4 0x005bd9c0
int32_t __fastcall FUN_005bd9c0(Class_005fa138* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005ce320, int32_t>(self, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_17c, 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_180, 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_188, 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_178, 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_190, 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_194, 4, 1, handle);
    int32_t count = 0;
    for (Node* n = (Node*)self->field_174; n != 0; n = n->Next) {
        count++;
    }
    gp4::cdecl_<0x005c2910, int32_t>(&count, 4, 1, handle);
    for (Node* n = (Node*)self->field_174; n != 0; n = n->Next) {
        gp4::cdecl_<0x005c2910, int32_t>(n, 4, 1, handle);
        gp4::cdecl_<0x005c2910, int32_t>(&n->Field8, 4, 1, handle);
        gp4::thiscall_<0x005d2020, int32_t>(n->Obj10, handle);
        gp4::thiscall_<0x005d2020, int32_t>(n->Obj14, handle);
    }
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_5d1, 1, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_5d0, 1, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_5d4, 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_5d8, 4, 1, handle);
    gp4::cdecl_<0x005c2910, int32_t>(&self->field_160, 4, 1, handle);
    return gp4::cdecl_<0x005c2910, int32_t>(&self->field_5dc, 1, 1, handle);
}
GP4_IMPL(0x005bd9c0, FUN_005bd9c0, "thiscall(ptr[0x600]:{0x174:nptr[0x20]:{0x10:ptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}, 0x14:ptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}, 0x18:nptr[0x20]:{0x10:ptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}, 0x14:ptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}, 0x18:u32{=0}}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_00b476f8")
