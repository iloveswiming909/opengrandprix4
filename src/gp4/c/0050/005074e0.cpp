#include <gp4/gp4.h>

#define DAT_00b1bb75 GP4_GLOBAL(uint8_t, 0x00b1bb75)
#define DAT_00b1b86c GP4_GLOBAL(uint32_t, 0x00b1b86c)
#define DAT_0082915a GP4_GLOBAL(uint32_t, 0x0082915a)

struct ComObj {
    void** vtbl;
};
typedef int(__stdcall* CoCreateInstanceFn)(const void* clsid, void* outer, uint32_t ctx, const void* iid, void** out);
typedef int(__stdcall* Slot3Fn)(ComObj*, uint32_t, uint32_t);
typedef int(__stdcall* GetFn)(ComObj*, uint32_t, void*, uint32_t*);
typedef int(__stdcall* PlayFn)(ComObj*, void*, void*, uint32_t, uint32_t);
typedef uint32_t(__stdcall* ReleaseFn)(ComObj*);
typedef void*(__stdcall* GlobalAllocFn)(uint32_t, uint32_t);
typedef void*(__stdcall* GlobalFreeFn)(void*);

// FUNCTION: GP4 0x005074e0
void __stdcall FUN_005074e0() {
    if (DAT_00b1bb75 == 0) return;
    ComObj* loader;
    ComObj* perf;
    uint32_t size;
    if (GP4_IAT(CoCreateInstanceFn, 0x5f03f8)(reinterpret_cast<const void*>(0x5f6390), nullptr, 1,
                                              reinterpret_cast<const void*>(0x5f63a0),
                                              reinterpret_cast<void**>(&loader)) < 0)
        return;
    if (GP4_IAT(CoCreateInstanceFn, 0x5f03f8)(reinterpret_cast<const void*>(0x5f6330), nullptr, 1,
                                              reinterpret_cast<const void*>(0x5f6340),
                                              reinterpret_cast<void**>(&perf)) >= 0) {
        if (reinterpret_cast<Slot3Fn>(loader->vtbl[0x98 / 4])(loader, DAT_00b1b86c, 0) == 0) {
            size = 0;
            if (reinterpret_cast<GetFn>(loader->vtbl[0x48 / 4])(loader, 0, nullptr, &size) == static_cast<int>(0x8877001e)) {
                void* mem = GP4_IAT(GlobalAllocFn, 0x5f0248)(0, size);
                if (mem != nullptr) {
                    if (reinterpret_cast<GetFn>(loader->vtbl[0x48 / 4])(loader, 0, mem, &size) == 0) {
                        DAT_0082915a = 0;
                        reinterpret_cast<PlayFn>(perf->vtbl[0x14 / 4])(perf, reinterpret_cast<void*>(0x5075f0), mem, size, 0);
                    }
                    GP4_IAT(GlobalFreeFn, 0x5f0244)(mem);
                    gp4::cdecl_<0x0054cfec, void>();
                }
            }
        }
        if (perf != nullptr) {
            reinterpret_cast<ReleaseFn>(perf->vtbl[8 / 4])(perf);
            perf = nullptr;
        }
    }
    if (loader != nullptr) {
        reinterpret_cast<ReleaseFn>(loader->vtbl[8 / 4])(loader);
    }
}
GP4_IMPL(0x005074e0, FUN_005074e0, "stdcall() -> void; gfields={0x00b1bb75:u8{=0,1,1,1}, 0x00b1b86c:u32{=0,1,2}}")
