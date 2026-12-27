#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* mem);

// FUNCTION: GP4 0x0047dba0
Class_005f0850* __fastcall GP4ScreenObject_Constructor(Class_005f0850* self, void* entryEdx,
                                                       int32_t number14, CountedString src,
                                                       uint32_t value18, uint32_t value1c) {
    self->field_004.field_00 = src.field_00;
    self->field_004.data = nullptr;
    self->field_004.field_08 = 0;
    self->field_004.field_0c = 0;
    {
        gp4::Regs regs = {};
        regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&self->field_004));
        regs.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entryEdx));
        regs.eax = (gp4::seh_head() & 0xffffff00u) | src.field_00;
        const uint32_t args[3] = {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&src)),
                                  0, 0xffffffffu};
        gp4::call_regs_stdcall(0x00475850, regs, args);
    }
    self->field_014 = static_cast<uint32_t>(number14);
    self->field_01c = value1c;
    self->field_018 = value18;
    self->field_0a0.field_00 = static_cast<uint8_t>(number14);
    {
        gp4::Regs regs = {};
        regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&self->field_0a0));
        regs.eax = value18;
        regs.edx = static_cast<uint32_t>(number14);
        const uint32_t args[1] = {0};
        gp4::call_regs_stdcall(0x00471df0, regs, args);
    }
    self->vtable = reinterpret_cast<const void*>(static_cast<uintptr_t>(0x005f0850));
    char numberText[12];
    gp4::cdecl_<0x005db088, int>(numberText, GP4_ARRAY(const char, 0x00642998),
                                 static_cast<int>(self->field_014));
    CountedString combined;
    const uint32_t combinedAddr = gp4::cdecl_<0x0047eb10, uint32_t>(&combined, numberText,
                                                                    &self->field_004);
    {
        gp4::Regs regs = {};
        regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&self->field_0a0));
        regs.edx = combinedAddr;
        regs.eax = combinedAddr;
        const uint32_t args[3] = {combinedAddr, 0, 0xffffffffu};
        gp4::call_regs_stdcall(0x00475850, regs, args);
    }
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    if (combined.data != nullptr) {
        uint8_t count = combined.data[-1];
        uint8_t* block = combined.data - 1;
        if (count == 0 || count == 0xff) {
            heapFree(getProcessHeap(), 0, block);
        } else {
            *block = static_cast<uint8_t>(count - 1);
        }
    }
    self->field_0b1 = 0;
    if (src.data != nullptr) {
        uint8_t count = src.data[-1];
        uint8_t* block = src.data - 1;
        if (count == 0 || count == 0xff) {
            heapFree(getProcessHeap(), 0, block);
        } else {
            *block = static_cast<uint8_t>(count - 1);
        }
    }
    return self;
}
GP4_IMPL(0x0047dba0, GP4ScreenObject_Constructor,
         "thiscall(ptr[0x100]:bytes, i32, u32, nptr[0x80]+1:u8{=0,1,0xff}, u32[0..0x40], "
         "u32[0..0x40], i32, i32) -> i32")
