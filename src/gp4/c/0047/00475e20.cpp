#include <gp4/gp4.h>

#pragma pack(push, 1)
// Reference-counted counted string: the data block is preceded by a count byte
// (0 or 0xff: last owner frees the whole block).
struct RefString {
    uint8_t Unknown00[4];
    uint8_t* Data04;  // reference count byte lives at Data04[-1]
    uint32_t Length08;
    uint32_t Capacity0c;
};
// Append descriptor: source bytes plus a count.
struct AppendSpec {
    uint8_t pad00[4];
    const uint8_t* Src04;
    uint32_t Count08;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

// Copies the counted string *src into a local, appends app->Count08 bytes from
// app->Src04 (DAT_005f07d4 when null) to it, assigns the result to *out, then
// drops the local (count byte decrement, or HeapFree when 0/0xff).
static __declspec(noinline) void AssignAppendBody(gp4::Regs* r, void* out, RefString* src,
                                                  AppendSpec* app) {
    RefString obj;
    obj.Unknown00[0] = *reinterpret_cast<uint8_t*>(src);
    obj.Unknown00[1] = 0;
    obj.Unknown00[2] = 0;
    obj.Unknown00[3] = 0;
    obj.Data04 = nullptr;
    obj.Length08 = 0;
    obj.Capacity0c = 0;

    gp4::Regs c = *r;
    c.eax = reinterpret_cast<uint32_t>(src);
    c.ebx = 0;
    c.ecx = reinterpret_cast<uint32_t>(&obj);
    const uint32_t assignArgs[3] = {reinterpret_cast<uint32_t>(src), 0, 0xffffffff};
    gp4::call_regs_stdcall(0x00475850, c, assignArgs);  // obj = *src (share or copy)

    const uint32_t count = app->Count08;
    const uint32_t len = obj.Length08;
    if (0xffffffffu - len <= count) {
        c.eax = 0xffffffffu - len;
        c.edx = len;
        gp4::call_regs(0x005ec1c0, c);  // "string too long" (excluded CRT)
    }
    if (count != 0) {
        const uint32_t newLen = len + count;
        c.eax = 0xffffffffu - len;
        c.ebx = 0;
        c.ecx = reinterpret_cast<uint32_t>(&obj);
        c.edx = len;
        c.ebp = newLen;
        const uint32_t resizeArgs[2] = {newLen, 0};
        gp4::call_regs_stdcall(0x00471f00, c, resizeArgs);  // CountedString_Resize(&obj, newLen, 0)
        if ((c.eax & 0xff) != 0) {
            const uint8_t* from =
                app->Src04 != nullptr ? app->Src04 : GP4_ARRAY(uint8_t, 0x005f07d4);
            uint8_t* dst = obj.Data04 + obj.Length08;  // re-read after Resize, like the original
            for (uint32_t i = 0; i < count; i++) dst[i] = from[i];
            obj.Length08 = newLen;
            obj.Data04[newLen] = 0;
        }
    }
    RefString* o = reinterpret_cast<RefString*>(out);
    o->Unknown00[0] = obj.Unknown00[0];
    o->Data04 = nullptr;
    o->Length08 = 0;
    o->Capacity0c = 0;
    c.eax = count;
    c.ebx = 0;
    c.ecx = reinterpret_cast<uint32_t>(out);
    c.edx = len;
    const uint32_t assign2Args[3] = {reinterpret_cast<uint32_t>(&obj), 0, 0xffffffff};
    gp4::call_regs_stdcall(0x00475850, c, assign2Args);  // *out = obj
    if (obj.Data04 != nullptr) {
        const uint8_t ref = obj.Data04[-1];
        if (ref != 0 && ref != 0xff) {
            obj.Data04[-1] = static_cast<uint8_t>(ref - 1);
        } else {
            const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
            const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
            heapFree(getHeap(), 0, obj.Data04 - 1);
        }
    }
    r->eax = reinterpret_cast<uint32_t>(out);
}

// FUNCTION: GP4 0x00475e20
void __cdecl FUN_00475e20(gp4::Regs* r) {
    void* out = GP4_REGS_ARG(0, void*);
    RefString* src = GP4_REGS_ARG(1, RefString*);
    AppendSpec* app = GP4_REGS_ARG(2, AppendSpec*);
    AssignAppendBody(r, out, src, app);
}
GP4_IMPL(0x00475e20, FUN_00475e20,
         "regs(edx:u32, arg0:ptr[0x14]:bytes, arg1:ptr[0x40]:{*bytes, 0:u8[0..0xff], 4:nptr[0x80]+1:u8{=0,1,2,0xff,0x10}, 8:u32[0..0x40], 0xc:u32[0..0x40]}, arg2:ptr[0x10]:{*bytes, 4:nptr[0x80]:bytes, 8:u32{=0,1,2,0x10,0x20,0x40,0xffffffff}}) -> (eax); emu=skip:win32 RaiseException")
