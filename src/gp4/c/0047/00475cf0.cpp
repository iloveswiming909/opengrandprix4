#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
// A reference-counted counted string: the data is preceded by a count byte
// (0 or 0xff: last owner), as in CountedString_Resize and AnsiStr_AssignSubstr.
struct RefString {
    uint8_t Unknown00[4];
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

// Concatenates the counted string param_2 and the C string param_3 into param_1:
// assigns param_2 into a temporary counted string, appends param_3 to it, assigns
// the result to param_1, then releases the temporary's reference (count byte at
// Data04[-1]: decrement it, or free the buffer when it is 0/0xff). Returns param_1.
// FUNCTION: GP4 0x00475cf0
int __cdecl FUN_00475cf0(RefString* param_1, RefString* param_2, const char* param_3) {
    RefString tmp;
    gp4::Regs c = {};
    tmp.Unknown00[0] = param_2->Unknown00[0];
    tmp.Data04 = nullptr;
    tmp.Length08 = 0;
    tmp.Capacity0c = 0;
    c.ecx = reinterpret_cast<uint32_t>(&tmp);
    const uint32_t assign_src[3] = {reinterpret_cast<uint32_t>(param_2), 0, 0xffffffffu};
    gp4::call_regs_stdcall(0x00475850, c, assign_src);
    uint32_t len = 0;
    while (param_3[len] != 0) {
        ++len;
    }
    if (0xffffffffu - tmp.Length08 <= len) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    if (len != 0) {
        const uint32_t newlen = tmp.Length08 + len;
        c.ecx = reinterpret_cast<uint32_t>(&tmp);
        const uint32_t resize_args[2] = {newlen, 0};
        gp4::call_regs_stdcall(0x00471f00, c, resize_args);
        if (static_cast<uint8_t>(c.eax) != 0) {
            uint8_t* dest = tmp.Data04 + tmp.Length08;
            for (uint32_t i = 0; i < len; i++) {
                dest[i] = param_3[i];
            }
            tmp.Length08 = newlen;
            tmp.Data04[newlen] = 0;
        }
    }
    param_1->Unknown00[0] = tmp.Unknown00[0];
    param_1->Data04 = nullptr;
    param_1->Length08 = 0;
    param_1->Capacity0c = 0;
    c.ecx = reinterpret_cast<uint32_t>(param_1);
    const uint32_t assign_dst[3] = {reinterpret_cast<uint32_t>(&tmp), 0, 0xffffffffu};
    gp4::call_regs_stdcall(0x00475850, c, assign_dst);
    if (tmp.Data04 != nullptr) {
        const uint8_t count = tmp.Data04[-1];
        if (count != 0 && count != 0xff) {
            tmp.Data04[-1] = static_cast<uint8_t>(count - 1);
        } else {
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, tmp.Data04 - 1);
        }
    }
    return static_cast<int>(reinterpret_cast<uintptr_t>(param_1));
}
GP4_IMPL(0x00475cf0, FUN_00475cf0, "cdecl(ptr[0x20]:bytes, ptr[0x40]:{0:u8{=0,1,2,0xff,0x10}, 4:nptr[0x80]+1:u8{=0,1,2,0xff,0x10,0xfd,0xfe}, 8:u32{=0,1,2,3,0x10,0x20,0x40}, 0xc:u32[0..0x40]}, ptr[0x80]:u8{=0,1,2,0xff,0x10}) -> i32")
