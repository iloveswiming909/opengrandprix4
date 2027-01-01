#include <gp4/gp4.h>
#include <gp4/types/GPAudio.h>

typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void*(__stdcall* GetProcessHeap_t)();

static __forceinline void* AllocateObject(uint32_t size) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
}

// The original wraps each constructor in an exception frame that frees the block if it throws.
static __forceinline void* NewSoundBuffer(GPAudio* self, int slot, int isMain) {
    void* object = AllocateObject(0x98);
    return object ? gp4::thiscall_<0x004cc8b0, void*>(object, slot, 0, self, isMain, -1) : nullptr;
}

// Virtual slot 2: builds the main sound buffer object, one object per free slot (6 less the
// reserved ones) and the three helper objects.
// FUNCTION: GP4 0x004d6cb0
int __fastcall FUN_004d6cb0(GPAudio* self, void* /*edx*/) {
    self->flag_008 = 1;
    self->child_208 = NewSoundBuffer(self, 0, 1);
    for (int i = 0; (i & 0xffff) < 6 - (int)self->count_26c; i++) {
        self->children_20c[i & 0xffff] = (uint32_t)NewSoundBuffer(self, i, 0);
    }

    void* object = AllocateObject(0x78);
    self->field_224 = object ? gp4::thiscall_<0x004d3af0, uint32_t>(object, 0, 0, self) : 0;
    object = AllocateObject(0x84);
    self->field_228 = object ? gp4::thiscall_<0x004d1310, uint32_t>(object, 0, 0, self) : 0;
    object = AllocateObject(0x70);
    self->field_22c = object ? gp4::thiscall_<0x004ca200, uint32_t>(object, 0, 0, self) : 0;
    return 0;
}
GP4_IMPL(0x004d6cb0, FUN_004d6cb0, "thiscall(ptr[0x270]:{*bytes, 0x26c:u8{=0,1,2,5,6,7}}) -> i32; allocfail=6; model=0x4cc8b0+0x4d3af0+0x4d1310+0x4ca200; derive=4")
