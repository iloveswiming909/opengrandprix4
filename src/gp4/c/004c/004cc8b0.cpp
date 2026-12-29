#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Unknown_004cc8b0 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0C;
    uint8_t Unknown10[0x58];
    uint32_t Field68;
    uint32_t Field6C;
    uint32_t Sub70;
    uint32_t Sub74;
    uint32_t Sub78;
    uint32_t Sub7C;
    uint32_t Sub80;
    uint32_t Sub84;
    uint32_t Sub88;
    uint8_t Flag8C;
    uint8_t Flag8D;
    uint8_t Unknown8E[2];
    uint32_t Field90;
    uint8_t Flag94;
};
#pragma pack(pop)

// Constructor for the 0x005f0e00 class: runs Class_005f0f38_Constructor(a2, a3, 0, 7, 0), stamps
// the two vtables, stores a4 at +0x6c, then builds a 0x2a0 object (0x4ce340) and a 0x98 object
// (0x4cb8f0) and registers both with the slot-table helper 0x4d4b50. When the low byte of a5 is 1
// it also builds four 0x8c objects (0x4d3cf0 index 0..3) and a 0x114 object (0x4cd220) and
// registers all five; otherwise those five fields are zeroed. Sets +0x8c/+0x8d/+0x94 bytes and
// +0x68/+0x90, returns this.
// The original feeds 0x4d4b50 a live edx whose upper half reaches the +0x54 sink's vtable slot
// 0x14 call; the values are: (a4 & ~0xff)|(a6 & 0xff), &a3, the previous callee's leftover edx
// (captured through call_regs_stdcall), the child pointer this[0x7c] itself, then &a3 again.
// FUNCTION: GP4 0x004cc8b0
uint32_t __fastcall FUN_004cc8b0(Unknown_004cc8b0* self, void* /*edx*/, int32_t a2, int32_t a3,
                                 int32_t a4, int32_t a5, int32_t a6) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    gp4::Regs r = {};
    gp4::thiscall_<0x004d4800, uint32_t>(self, a2, a3, 0u, 7u, 0u);
    self->Vptr00 = 0x005f0e00;
    self->Vptr0C = 0x005f0df8;
    self->Field6C = (uint32_t)a4;
    void* mem = heapAlloc(getHeap(), 0, 0x2a0);
    uint32_t obj = 0;
    if (mem != nullptr) {
        obj = gp4::thiscall_<0x004ce340, uint32_t>(mem, a2, 0, a4, a5);
    }
    self->Sub70 = obj;
    self->Flag8D = (uint8_t)a6;
    r.ecx = (uint32_t)(uintptr_t)self;
    r.edx = ((uint32_t)a4 & 0xffffff00u) | ((uint32_t)a6 & 0xffu);
    gp4::call_regs_stdcall<2>(0x004d4b50, r, {obj, (uint32_t)(uintptr_t)&a3});
    mem = heapAlloc(getHeap(), 0, 0x98);
    obj = 0;
    if (mem != nullptr) {
        obj = gp4::thiscall_<0x004cb8f0, uint32_t>(mem, 0, 0);
    }
    self->Sub84 = obj;
    r.ecx = (uint32_t)(uintptr_t)self;
    r.edx = (uint32_t)(uintptr_t)&a3;
    gp4::call_regs_stdcall<2>(0x004d4b50, r, {obj, (uint32_t)(uintptr_t)&a3});
    if ((uint8_t)a5 == 1) {
        for (uint32_t i = 0; i < 4; i++) {
            mem = heapAlloc(getHeap(), 0, 0x8c);
            obj = 0;
            if (mem != nullptr) {
                obj = gp4::thiscall_<0x004d3cf0, uint32_t>(mem, 0, 0, i);
            }
            (&self->Sub74)[i] = obj;
        }
        mem = heapAlloc(getHeap(), 0, 0x114);
        uint32_t sub88 = 0;
        if (mem != nullptr) {
            r.ecx = (uint32_t)(uintptr_t)mem;
            r.edx = 0;
            gp4::call_regs_stdcall<2>(0x004cd220, r, {0, 0});
            sub88 = r.eax;
            // null path (never valid): original would carry HeapAlloc's edx leftover instead
        }
        self->Sub88 = sub88;
        r.ecx = (uint32_t)(uintptr_t)self;
        gp4::call_regs_stdcall<2>(0x004d4b50, r, {self->Sub74, (uint32_t)(uintptr_t)&a3});
        r.ecx = (uint32_t)(uintptr_t)self;
        r.edx = (uint32_t)(uintptr_t)&a3;
        gp4::call_regs_stdcall<2>(0x004d4b50, r, {self->Sub78, (uint32_t)(uintptr_t)&a3});
        r.ecx = (uint32_t)(uintptr_t)self;
        r.edx = self->Sub7C;
        gp4::call_regs_stdcall<2>(0x004d4b50, r, {self->Sub7C, (uint32_t)(uintptr_t)&a3});
        r.ecx = (uint32_t)(uintptr_t)self;
        gp4::call_regs_stdcall<2>(0x004d4b50, r, {self->Sub80, (uint32_t)(uintptr_t)&a3});
        r.ecx = (uint32_t)(uintptr_t)self;
        r.edx = (uint32_t)(uintptr_t)&a3;
        gp4::call_regs_stdcall<2>(0x004d4b50, r, {self->Sub88, (uint32_t)(uintptr_t)&a3});
    } else {
        self->Sub74 = 0;
        self->Sub78 = 0;
        self->Sub7C = 0;
        self->Sub80 = 0;
        self->Sub88 = 0;
    }
    self->Flag94 = 0xff;
    self->Field90 = 0;
    self->Field68 = 0;
    self->Flag8C = (uint8_t)a5;
    return (uint32_t)(uintptr_t)self;
}
GP4_IMPL(0x004cc8b0, FUN_004cc8b0, "thiscall(ptr[0x100]:bytes, i32, i32{0}, ptr[0x240]:{0x238:nptr[0x10]:bytes}, i32{=0,1}, i32{=0xffffffff}) -> i32; wall=1800")
