#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int32_t(__fastcall* VirtFn)(void* obj, void* edx);
typedef int32_t(__fastcall* DeleteFn)(void* obj, void* edx, int flags);

// Creates the 0x10-byte object stored at +0x234 (constructor 0x005b18c0 with 0x20, 10, the value at
// +0x270 and 0xff), runs its virtual slot +4 and, on failure (nonzero), deletes it and returns 1;
// otherwise copies three of its fields to +0x238..+0x240, a field of the first to +0x244 and
// finishes with 0x004d6cb0. Returns 0.
// FUNCTION: GP4 0x004d8840
int32_t __fastcall FUN_004d8840(uint8_t* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    void* mem = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x10);
    uint8_t* obj = nullptr;
    if (mem != nullptr) {
        obj = reinterpret_cast<uint8_t*>(gp4::thiscall_<0x005b18c0, int32_t>(
            mem, 0x20, 10, *reinterpret_cast<int32_t*>(self + 0x270), 0xff));
    }
    *reinterpret_cast<uint8_t**>(self + 0x234) = obj;
    if (obj != nullptr) {
        uint32_t vtbl = *reinterpret_cast<uint32_t*>(obj);
        if (reinterpret_cast<VirtFn>(*reinterpret_cast<uint32_t*>(vtbl + 4))(obj, nullptr) != 0) {
            uint8_t* cur = *reinterpret_cast<uint8_t**>(self + 0x234);
            if (cur != nullptr) {
                uint32_t cvtbl = *reinterpret_cast<uint32_t*>(cur);
                reinterpret_cast<DeleteFn>(*reinterpret_cast<uint32_t*>(cvtbl))(cur, nullptr, 1);
            }
            *reinterpret_cast<uint32_t*>(self + 0x234) = 0;
            return 1;
        }
        uint8_t* cur = *reinterpret_cast<uint8_t**>(self + 0x234);
        uint8_t* sub = *reinterpret_cast<uint8_t**>(cur + 4);
        *reinterpret_cast<uint8_t**>(self + 0x238) = sub;
        *reinterpret_cast<uint32_t*>(self + 0x23c) = *reinterpret_cast<uint32_t*>(cur + 8);
        *reinterpret_cast<uint32_t*>(self + 0x240) = *reinterpret_cast<uint32_t*>(cur + 0xc);
        *reinterpret_cast<uint32_t*>(self + 0x244) = *reinterpret_cast<uint32_t*>(sub + 0x10);
    }
    gp4::thiscall_<0x004d6cb0, int32_t>(self);
    return 0;
}
GP4_IMPL(0x004d8840, FUN_004d8840, "thiscall(ptr[0x280]:{*bytes, 0x270:u32[0..20]}) -> i32; gfields={0x00a10010:u32}; model=0x5ae990+0x5b18c0+0x5b42b0+0x5b1970+0x4d6cb0; allocfail=1")
