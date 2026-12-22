#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>

// Initialises the object: owner and mode from the arguments, the four values_22c to 3, the vtable
// 0x005f0548 and every other field to zero (scales to 1.0f, flag_294 to 1). Returns this.
// FUNCTION: GP4 0x00454370
Class_005f0548* __fastcall CGP4Mesh_Constructor(Class_005f0548* self, void* /*edx*/, void* owner, int32_t mode) {
    self->owner = owner;
    self->mode = mode;
    self->values_22c[0] = 3;
    self->values_22c[1] = 3;
    self->values_22c[2] = 3;
    self->values_22c[3] = 3;
    self->vtable = reinterpret_cast<const void*>(0x005f0548);
    self->field_0a0 = 0;
    self->field_1a4 = 0;
    self->field_01c = 0;
    self->field_1a8 = 0;
    self->chain_210 = nullptr;
    self->chain_214 = nullptr;
    self->field_1ec = 0;
    self->records = nullptr;
    self->count_200 = 0;
    self->list_204 = nullptr;
    self->count_208 = 0;
    self->list_20c = nullptr;
    self->object_1b4 = nullptr;
    self->group_1b0 = 0;
    self->flag_294 = 1;
    self->field_1f8 = 0;
    self->field_1fc = 0;
    self->flag_1d4 = 0;
    self->object_1d8 = nullptr;
    self->flag_1dc = 0;
    self->object_1e0 = nullptr;
    self->scale_224 = 1.0f;
    self->field_220 = 0;
    self->field_228 = 0;
    self->flag_23c = 0;
    self->field_254 = 0;
    self->field_258 = 0;
    self->block_1e4 = nullptr;
    self->scale_280 = 1.0f;
    self->field_284 = 0;
    self->field_28c = 0;
    self->field_290 = 0;
    self->field_1f4 = 0;
    return self;
}
GP4_IMPL(0x00454370, CGP4Mesh_Constructor, "thiscall(ptr[0x2a0]:bytes, u32, i32) -> u32")
