#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Counted-string record: +0x00 flags byte (the rest of the first dword is unused), +0x04 data
// pointer (its owner-count byte lives at Data04[-1]), +0x08 length, +0x0c capacity.
#pragma pack(push, 1)
struct CountedStrRec {
    uint8_t Flags00;
    uint8_t Pad01[3];
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

// Empty-string constant the original falls back to when the appended record's data is null.
#define DAT_005f07d4 GP4_ARRAY(const char, 0x005f07d4)

// The regs-routine callees, called through their original addresses with the exact register and
// stack setup the original uses: ecx/edx plus the stack arguments, the callee popping its own
// arguments (CountedString_Resize ret 8, FUN_00471ee0 ret 4, AnsiStr_AssignSubstr ret 12).
typedef uint8_t (__fastcall *ResizeFn)(void* ecx, void* edx, uint32_t arg0, uint32_t arg1);
typedef int (__fastcall *FinalizeFn)(void* ecx, void* edx, uint32_t arg0);
typedef uint8_t (__fastcall *AssignFn)(void* ecx, void* edx, void* arg0, uint32_t arg1, uint32_t arg2);

// FUNCTION: GP4 0x0047eb10
// Concatenates the NUL-terminated `src` and the `append` record into a fresh counted-string
// buffer and assigns the result into `out`: resize a local record to strlen(src), copy src in,
// then append Length08 bytes of the append record's data (the empty-string global when that
// pointer is null). ecx on entry is dead; the result pointer is returned in eax.
uint32_t __cdecl AnsiStr_ConcatCharPtrPlusAnsiStr(CountedStrRec* out, const char* src, const CountedStrRec* append) {
    CountedStrRec local = {};
    local.Flags00 = (uint8_t)(uintptr_t)append;

    uint32_t len = 0;
    uint32_t left = 0xffffffffu;
    while (left != 0 && src[len] != 0) {
        --left;
        ++len;
    }

    if (((ResizeFn)0x00471f00)(&local, nullptr, len, 1) != 0) {
        // copy len bytes: dwords then tail bytes, as the original's rep movsd / rep movsb
        uint32_t q = len >> 2;
        uint32_t* dd = (uint32_t*)local.Data04;
        const uint32_t* ss = (const uint32_t*)(const void*)src;
        while (q != 0) {
            *dd++ = *ss++;
            --q;
        }
        uint32_t t = len & 3;
        uint8_t* db = (uint8_t*)dd;
        const uint8_t* sb = (const uint8_t*)ss;
        while (t != 0) {
            *db++ = *sb++;
            --t;
        }
        ((FinalizeFn)0x00471ee0)(&local, nullptr, len);
    }

    uint32_t addlen = append->Length08;
    if (0xffffffffu - local.Length08 <= addlen) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    if (addlen != 0) {
        uint32_t newlen = local.Length08 + addlen;
        if (((ResizeFn)0x00471f00)(&local, nullptr, newlen, 0) != 0) {
            const uint8_t* s = (const uint8_t*)append->Data04;
            if (s == nullptr) {
                s = (const uint8_t*)DAT_005f07d4;
            }
            uint32_t q2 = addlen >> 2;
            uint32_t* dd2 = (uint32_t*)(local.Data04 + local.Length08);
            const uint32_t* ss2 = (const uint32_t*)(const void*)s;
            while (q2 != 0) {
                *dd2++ = *ss2++;
                --q2;
            }
            uint32_t t2 = addlen & 3;
            uint8_t* db2 = (uint8_t*)dd2;
            const uint8_t* sb2 = (const uint8_t*)ss2;
            while (t2 != 0) {
                *db2++ = *sb2++;
                --t2;
            }
            db2[0] = 0;
            local.Length08 = newlen;
        }
    }

    out->Flags00 = local.Flags00;
    out->Data04 = nullptr;
    out->Length08 = 0;
    out->Capacity0c = 0;

    ((AssignFn)0x00475850)(out, &local, &local, 0, 0xffffffffu);

    if (local.Data04 != nullptr) {
        uint8_t* p = local.Data04 - 1;
        uint8_t ref = *p;
        if (ref == 0 || ref == 0xff) {
            void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
            GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0, p);
        } else {
            *p = (uint8_t)(ref - 1);
        }
    }
    // Keep the argument slots live until the end of the function.
    if (out == (CountedStrRec*)(uintptr_t)1 || src == (const char*)(uintptr_t)1 || append == (const CountedStrRec*)(uintptr_t)1) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    return (uint32_t)(uintptr_t)out;
}
GP4_IMPL(0x0047eb10, AnsiStr_ConcatCharPtrPlusAnsiStr, "cdecl(ptr[0x14]:bytes, ptr[0x100]:u8{=0,0x41}, ptr[0x10]:{4:nptr[0x40]:bytes, 8:u32{=0,1,2,3,4,5,6,7,0xffffffff}}) -> u32; env=throw")
