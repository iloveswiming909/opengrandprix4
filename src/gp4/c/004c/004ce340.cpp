#include <gp4/gp4.h>
#include <gp4/types/Class_005f0e6c.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

// FUNCTION: GP4 0x004ce340
uint32_t __fastcall FUN_004ce340(Class_005f0e6c* self, void* /*edx*/, int32_t a, int32_t b,
                                 uint8_t* parent, int32_t mode) {
    gp4::thiscall_<0x004d4800, uint32_t>(self, a, b, 0, 0, 0x2d);
    self->vtable = reinterpret_cast<const void*>(0x005f0e6c);
    self->vtable_00c = reinterpret_cast<const void*>(0x005f0e64);
    self->arg_0e8 = parent;
    for (int i = 0; i < 27; ++i) {
        self->words_07c[i] = 0;
    }
    self->field_0bc = 0;
    self->field_0c0 = 0;
    self->field_0c2 = 1;
    self->field_0c4 = 0xffffffff;
    self->field_0c8 = 0xffffffff;
    self->field_0cc = 0;
    self->field_0cd = 0;
    self->field_0ce = 2;
    self->field_0d0 = 0;
    self->field_0d2 = 0;
    self->field_0d3 = 0;
    self->field_0d4 = 1;
    self->field_0d6 = 0;
    self->field_0d8 = 0;
    self->field_0dc = 0;
    *reinterpret_cast<uint32_t*>(&self->limit_0e0) = 0x49742400;
    self->field_0e4 = 0;
    self->mode_0b8 = static_cast<uint8_t>(mode);
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    if (self->mode_0b8 == 1) {
        for (int i = 0; i < 6; ++i) {
            void* mem = heapAlloc(getProcessHeap(), 0, 0xa4);
            self->children_280[i] = (mem != nullptr)
                ? reinterpret_cast<void*>(gp4::thiscall_<0x004d2980, uint32_t>(
                      mem, 0, 0, *reinterpret_cast<int32_t*>(parent + 0x238)))
                : nullptr;
        }
        gp4::thiscall_<0x004d3890, int32_t>(self->children_280[0], 0x0066025c);
        gp4::thiscall_<0x004d3890, int32_t>(self->children_280[1], 0x00660230);
        gp4::thiscall_<0x004d3890, int32_t>(self->children_280[2], 0x00660230);
        gp4::thiscall_<0x004d3890, int32_t>(self->children_280[3], 0x00660204);
        gp4::thiscall_<0x004d3890, int32_t>(self->children_280[4], 0x006601d8);
        gp4::thiscall_<0x004d3890, int32_t>(self->children_280[5], 0x006601ac);
        gp4::thiscall_<0x004d4c30, int32_t>(self->children_280[0], 0);
        gp4::thiscall_<0x004d4c30, int32_t>(self->children_280[1], 1);
        gp4::thiscall_<0x004d4c30, int32_t>(self->children_280[2], 1);
        gp4::thiscall_<0x004d4c30, int32_t>(self->children_280[3], 1);
        gp4::thiscall_<0x004d4c30, int32_t>(self->children_280[4], 1);
        gp4::thiscall_<0x004d4c30, int32_t>(self->children_280[5], 1);
        self->child_29c = nullptr;
        self->first_298 = reinterpret_cast<uint32_t>(self->children_280[0]);
    } else {
        void* mem = heapAlloc(getProcessHeap(), 0, 0x90);
        self->child_29c = (mem != nullptr)
            ? reinterpret_cast<void*>(gp4::thiscall_<0x004d2330, uint32_t>(
                  mem, 0, 0, *reinterpret_cast<int32_t*>(parent + 0x238)))
            : nullptr;
        for (int i = 0; i < 6; ++i) {
            self->children_280[i] = nullptr;
        }
        self->first_298 = 0;
    }
    self->flag_27c = 0;
    self->field_0b4 = 0xffffffff;
    gp4::Regs rg = {};
    rg.eax = reinterpret_cast<uint32_t>(self->mode_0b8 == 1 ? self->children_280[0] : self->child_29c);
    gp4::call_regs(0x005ae990, rg);
    return reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x004ce340, FUN_004ce340, "thiscall(ptr[0x2a8]:bytes, i32, i32, ptr[0x240]:{0x238:ptr[0x10]:bytes}, u32{=0,1,2}) -> u32; allocfail=@8")
