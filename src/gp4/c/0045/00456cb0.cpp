#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
// One 0x1cc-byte element of the array the object owns (vtable 0x005f06ec).
struct Element_00456cb0 {
    virtual void Delete(int32_t flags);    // +0x00: deleting destructor (3 = whole array)
    uint8_t Unknown04[0x1c8];
};
struct Unknown_00456cb0 {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Select(int32_t pass);    // +0x18
    uint8_t Unknown04[0x1e8];
    uint32_t Count1ec;
    Element_00456cb0* Elements1f0;
};
#pragma pack(pop)

// Replaces the object's element array with `count` new elements and binds each one to the object and to
// the shader index passed for it (one variadic argument per element).
static __declspec(noinline) void Body_00456cb0(Unknown_00456cb0* self, uint32_t n,
                                               const int32_t* shaders, uint32_t* raw_block) {
    self->Count1ec = n;
    *raw_block = 0;
    if (self->Elements1f0 != nullptr) {
        self->Elements1f0->Delete(3);
        self->Elements1f0 = nullptr;
    }
    self->Elements1f0 = nullptr;
    if (n != 0) {
        uint32_t* block = static_cast<uint32_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, n * sizeof(Element_00456cb0) + 4));
        *raw_block = reinterpret_cast<uint32_t>(block);
        Element_00456cb0* elements;
        if (block != nullptr) {
            elements = reinterpret_cast<Element_00456cb0*>(block + 1);
            *block = n;
            gp4::stdcall_<0x005dbb2e, void>(elements, static_cast<int>(sizeof(Element_00456cb0)), n,
                                            0x00464e40, 0x00464e60);
        } else {
            elements = nullptr;
        }
        self->Elements1f0 = elements;
    }
    self->Select(0);
    gp4::thiscall_<0x00464e20, void>(self->Elements1f0, self, 0);
    gp4::thiscall_<0x00465c70, int>(self->Elements1f0, shaders[0]);
    if (n > 1) {
        uint32_t i = 1;
        do {
            self->Select(1);
            gp4::thiscall_<0x00464e20, void>(&self->Elements1f0[i], self, i);
            gp4::thiscall_<0x00465c70, int>(&self->Elements1f0[i], shaders[i]);
        } while (++i < n);
    }
}

// FUNCTION: GP4 0x00456cb0
void __cdecl FUN_00456cb0(gp4::Regs* r) {
    (void)r;
    Unknown_00456cb0* self = GP4_REGS_ARG(0, Unknown_00456cb0*);
    const uint32_t count = GP4_REGS_ARG(1, uint32_t);
    const int32_t shader0 = GP4_REGS_ARG(2, int32_t);
    const int32_t shader1 = GP4_REGS_ARG(3, int32_t);
    const int32_t shader2 = GP4_REGS_ARG(4, int32_t);
    const int32_t shaders[3] = {shader0, shader1, shader2};
    uint32_t raw_block = 0;
    Body_00456cb0(self, count, shaders, &raw_block);

    // The compiled original uses the incoming argument slots as its own locals: arg0 stays
    // untouched, while count first receives the vector block and then the variadic cursor.
    uint32_t count_slot = count;
    if (count != 0) {
        count_slot = raw_block;
        if (count > 1) {
            count_slot = reinterpret_cast<uint32_t>(GP4_REGS_ARG_SLOT(2)) + 4 * (count - 1);
        }
    }
    GP4_WRITE_REGS_ARG(0, Unknown_00456cb0*, self);
    GP4_WRITE_REGS_ARG(1, uint32_t, count_slot);
    GP4_WRITE_REGS_ARG(2, int32_t, shader0);
    GP4_WRITE_REGS_ARG(3, int32_t, shader1);
    GP4_WRITE_REGS_ARG(4, int32_t, shader2);
}
GP4_IMPL(0x00456cb0, FUN_00456cb0, "regs(arg0:ptr[0x260]:{0:ptr[0x20]:{0x18:u32{=0x0046b3c0}}, 0x1f0:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, 0x23c:u8{=0,1}, 0x244:f32, 0x248:f32, 0x24c:f32}, arg1:u32{=1,2,3}, arg2:i32[14..14], arg3:i32[14..14], arg4:i32[14..14]) -> (); globals=layout=obj_004a4660")
