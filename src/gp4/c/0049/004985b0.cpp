#include <gp4/gp4.h>

typedef uint32_t (__stdcall *GetProcessHeapFn)(void);
typedef int32_t (__stdcall *HeapFreeFn)(uint32_t heap, uint32_t flags, uint32_t block);
typedef void (__fastcall *EngineSlot0Fn)(void* self, void* edx, int flags);

// HeapFree(GetProcessHeap(), 0, p), keeping the register outputs callers can read.
static void FreeBlock(gp4::Regs& c, uint32_t block) {
    gp4::call_regs(reinterpret_cast<uintptr_t>(GP4_IAT(GetProcessHeapFn, 0x005f02a4)), c);
    const uint32_t args[3] = {c.eax, 0u, block};
    gp4::call_regs_stdcall(reinterpret_cast<uintptr_t>(GP4_IAT(HeapFreeFn, 0x005f02a0)), c, args);
}

// FUNCTION: GP4 0x004985b0
void __cdecl D3D_Uninit(gp4::Regs* r) {
    gp4::Regs c = *r;
    char local_40[64];

    GP4_GLOBAL(uint8_t, 0x00a562e8) = 0;
    if (GP4_GLOBAL(uint32_t, 0x00abc0b0) == 0) {
        const uint32_t p = GP4_GLOBAL(uint32_t, 0x00a51fd0);
        if (p != 0) {
            c.ecx = p;
            gp4::call_regs(0x00482cb0, c);
            FreeBlock(c, p);
        }
        GP4_GLOBAL(uint32_t, 0x00a51fd0) = 0;
    }

    uint32_t p = GP4_GLOBAL(uint32_t, 0x00a4d5e0);
    if (p != 0) {
        FreeBlock(c, p);
        GP4_GLOBAL(uint32_t, 0x00a4d5e0) = 0;
    }

    p = GP4_GLOBAL(uint32_t, 0x00a4d5e4);
    if (p != 0) {
        FreeBlock(c, p);
        GP4_GLOBAL(uint32_t, 0x00a4d5e4) = 0;
    }

    if (GP4_GLOBAL(uint32_t, 0x00abc0b0) == 0) {
        uint32_t object = GP4_GLOBAL(uint32_t, 0x00a539c0);
        if (object != 0) {
            c.ecx = object;
            gp4::call_regs(0x004db820, c);
            c.ecx = GP4_GLOBAL(uint32_t, 0x00a539c0);
            gp4::call_regs(0x004db960, c);
            FreeBlock(c, GP4_GLOBAL(uint32_t, 0x00a539c0));
            GP4_GLOBAL(uint32_t, 0x00a539c0) = 0;
        }

        object = GP4_GLOBAL(uint32_t, 0x00a539bc);
        if (object != 0) {
            c.ecx = object;
            gp4::call_regs(0x004fab60, c);
            c.ecx = GP4_GLOBAL(uint32_t, 0x00a539bc);
            gp4::call_regs(0x004faac0, c);
            c.ecx = GP4_GLOBAL(uint32_t, 0x00a539bc);
            gp4::call_regs(0x004f9790, c);
            FreeBlock(c, GP4_GLOBAL(uint32_t, 0x00a539bc));
            GP4_GLOBAL(uint32_t, 0x00a539bc) = 0;
        }
    }

    uint32_t allocCount = GP4_GLOBAL(uint32_t, 0x00a64c60);
    if (allocCount != 0) {
        const uint32_t args[3] = {reinterpret_cast<uint32_t>(local_40), 0x0064a704, allocCount};
        gp4::call_regs_cdecl(0x005db088, c, args);
        allocCount = GP4_GLOBAL(uint32_t, 0x00a64c60);
    }

    if (GP4_GLOBAL(uint8_t, 0x00a562e9) != 0) {
        c.eax = allocCount;
        gp4::call_regs(0x004ffc30, c);
        allocCount = GP4_GLOBAL(uint32_t, 0x00a64c60);
        GP4_GLOBAL(uint8_t, 0x00a562e9) = 0;
    }

    if (allocCount != 0) {
        const uint32_t args[3] = {reinterpret_cast<uint32_t>(local_40), 0x0064a704, allocCount};
        gp4::call_regs_cdecl(0x005db088, c, args);
    }

    gp4::call_regs(0x004acb10, c);

    const uint32_t fontManager = GP4_GLOBAL(uint32_t, 0x00a502e4);
    if (fontManager != 0) {
        c.ecx = fontManager;
        gp4::call_regs(0x00476210, c);
        FreeBlock(c, fontManager);
    }
    GP4_GLOBAL(uint32_t, 0x00a502e4) = 0;

    uint32_t engine = GP4_GLOBAL(uint32_t, 0x00a4dc28);
    if (engine != 0) {
        c.ecx = *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(engine + 4));
        gp4::call_regs(0x00451b20, c);
        engine = GP4_GLOBAL(uint32_t, 0x00a4dc28);
        c.ecx = *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(engine + 4));
        gp4::call_regs(0x00451bb0, c);
        engine = GP4_GLOBAL(uint32_t, 0x00a4dc28);
        c.ecx = *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(engine + 4));
        gp4::call_regs(0x00451c90, c);

        engine = GP4_GLOBAL(uint32_t, 0x00a4dc28);
        const int diagnostics = gp4::thiscall_<0x0044d190, int>(
            reinterpret_cast<void*>(static_cast<uintptr_t>(engine)),
            reinterpret_cast<const char*>(static_cast<uintptr_t>(0x0064a6f0)), 1);
        const uint32_t* src = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(static_cast<uint32_t>(diagnostics)));
        uint32_t* dst = &GP4_GLOBAL(uint32_t, 0x00a53408);
        int count = 0x15a;
        do {
            *dst++ = *src++;
            --count;
        } while (count != 0);

        engine = GP4_GLOBAL(uint32_t, 0x00a4dc28);
        if (engine != 0) {
            const uint32_t vtable = *reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(engine));
            const EngineSlot0Fn slot0 = reinterpret_cast<EngineSlot0Fn>(static_cast<uintptr_t>(*reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(vtable))));
            c.ecx = engine;
            slot0(reinterpret_cast<void*>(static_cast<uintptr_t>(engine)),
                  reinterpret_cast<void*>(static_cast<uintptr_t>(c.edx)), 1);
        }
        GP4_GLOBAL(uint32_t, 0x00a4dc28) = 0;
    }

    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x004985b0, D3D_Uninit, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (); gfields={0x00abc0b0:u32{=0,0,1}, 0x00a51fd0:nptr[0x10]:bytes, 0x00a4d5e0:nptr[0x10]:bytes, 0x00a4d5e4:nptr[0x10]:bytes, 0x00a539c0:nptr[0x10]:bytes, 0x00a539bc:nptr[0x10]:bytes, 0x00a64c60:u32{=0,2}, 0x00a562e9:u8{=0,1}, 0x00a502e4:nptr[0x10]:bytes, 0x00a4dc28:u32{=0,0x00a10000,0x00a10000}, 0x00a10000:u32{=0x005f04b8}, 0x00a10004:u32{=0x00a10040}}; model=0x482cb0+0x4db820+0x4db960+0x4fab60+0x4faac0+0x4f9790+0x4ffc30+0x4acb10+0x476210+0x451b20+0x451bb0+0x451c90+0x44d190+0x44a4c0")
