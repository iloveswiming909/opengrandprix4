#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);

#pragma pack(push, 1)
struct Unknown_4d3af0 {
    uint32_t Vtable00;
    uint8_t Unknown04[8];
    uint32_t Vtable0C;
    uint8_t Unknown10[0x58];
    uint32_t Obj68;
    uint32_t Obj6C;
    uint32_t Obj70;
    uint32_t Arg74;
    uint8_t Unknown78[0x88];
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d3af0
int __fastcall Class_005f0f08_Constructor(Unknown_4d3af0* self, void* /*edx*/, int a, int b, int c) {
    gp4::thiscall_<0x004d4800, int>(self, a, b, 0, 3, 0);
    self->Vtable00 = 0x005f0f08;
    self->Vtable0C = 0x005f0f00;
    self->Arg74 = c;
    void* mem = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0xb8);
    int obj = 0;
    if (mem) obj = (int)gp4::thiscall_<0x004c9460, uint32_t>(mem, 0, 0);
    self->Obj68 = obj;
    if (obj) gp4::thiscall_<0x004d4b50, int>(self, obj, &b);
    mem = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x3d0);
    obj = 0;
    if (mem) obj = gp4::thiscall_<0x004cd5f0, int>(mem, 0, 0);
    self->Obj6C = obj;
    if (obj) gp4::thiscall_<0x004d4b50, int>(self, obj, &b);
    mem = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x88);
    obj = 0;
    if (mem) obj = gp4::thiscall_<0x004ccd60, int>(mem, 0, 0);
    self->Obj70 = obj;
    if (obj) gp4::thiscall_<0x004d4b50, int>(self, obj, &b);
    return (int)self;
}
GP4_IMPL(0x004d3af0, Class_005f0f08_Constructor, "thiscall(ptr[0x100]:bytes, i32{=0}, i32{=0}, i32) -> i32; allocfail=@8,@16,@24")
// lead: accepted at checkpoint 4 (waiver/allocfail rules)
