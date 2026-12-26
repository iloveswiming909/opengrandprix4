#include <gp4/gp4.h>
#include <gp4/types/GPAudio.h>


typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);


// FUNCTION: GP4 0x004d6460
uint32_t __fastcall GPAudio_Constructor(GPAudio* self) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x5f0f4c;
    gp4::cdecl_<0x005ae990, void>();
    self->flag_266 = 1;
    int mode = GP4_GLOBAL(int, 0x007ad898);
    self->flag_26a = 1;
    self->flag_268 = 1;
    if (mode == 4) {
        self->flag_269 = 0;
        self->flag_26b = 0;
        self->flag_267 = 1;
    } else {
        self->flag_26b = 1;
        self->flag_269 = 1;
        self->flag_267 = 0;
    }
    self->count_26c = self->flag_267 ? 2 : 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->child_208)))) = 0;
    for (int i = 0; i < 6 - self->count_26c; i++) {
        self->children_20c[i] = 0;
    }
    self->field_224 = 0;
    self->field_228 = 0;
    self->field_22c = 0;
    self->field_230 = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->sound_234)))) = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->object_238)))) = 0;
    self->field_23c = 0;
    self->field_240 = 0;
    self->field_248 = 0;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->object_24c)))) = 0;
    self->field_250 = 0;
    self->field_254 = 0;
    self->field_258 = 0;
    self->arg_260 = 0;
    void* mem = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x10);
    uint32_t table = 0;
    if (mem) table = gp4::thiscall_<0x005a7ab0, uint32_t>(mem, 0x1e);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->table_204)))) = table;
    self->field_00c = 0;
    self->flag_008 = 0;
    self->flag_1fe = 1;
    self->flag_1ff = 1;
    self->flag_200 = 1;
    self->value_1fc = 0;
    self->value_264 = 0xffff;
    self->value_006 = 0;
    self->flag_004 = 0;
    GP4_GLOBAL(uint8_t, 0x00a71878) = 0;
    return (uint32_t)self;
}
GP4_IMPL(0x004d6460, GPAudio_Constructor, "thiscall(ptr[0x280]:bytes) -> i32; allocfail=1; gfields={0x007ad898:u32{=0,4}}")
