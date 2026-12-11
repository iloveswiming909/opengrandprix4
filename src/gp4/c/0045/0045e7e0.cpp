#include <gp4/gp4.h>
#include <gp4/types/CGP4Shader.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

static void* AllocShader(uint32_t size) {
    return GP4_IAT(HeapAlloc_t, 0x5f02a8)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, size);
}

// Allocates a shader and runs its constructor (thiscall, returns this); null when HeapAlloc fails.
// The original keeps each new object in its own argument slot (the EH-guarded `new` temporary):
// *slot receives the allocation.
template <uint32_t Ctor>
static __declspec(noinline) void* NewShader(uint32_t size, uint32_t* slot) {
    void* p = AllocShader(size);
    *slot = (uint32_t)p;
    return p ? (void*)gp4::thiscall_<Ctor, int>(p) : 0;
}

// Shader factory: clears the 20-slot shader table at 0x009fb3f8, stores the argument at 0x009fb44c,
// then allocates and constructs every CGP4 shader class (the plain CGP4Shader base constructor is
// inlined here) and stores each pointer (null when the allocation fails) in its slot.
// FUNCTION: GP4 0x0045e7e0
void* __cdecl CGP4Shader_CreateAll(uint32_t device) {
    void** table = &GP4_GLOBAL(void*, 0x009fb3f8);
    for (int i = 0; i < 20; i++) table[i] = 0;
    GP4_GLOBAL(uint32_t, 0x009fb44c) = device;

    GP4_GLOBAL(void*, 0x009fb3f8) = NewShader<0x0045ac90>(0x60, &device);  // CGP4NullShader

    CGP4Shader* s = (CGP4Shader*)AllocShader(0x60);
    if (s) {
        s->unk_58 = 0;
        s->vtable = GP4_ARRAY(const uint32_t, 0x005f05f4);
        s->unk_04 = 0;
        s->unk_05 = 0;
        s->unk_08 = 0x220;
        s->unk_0c = 0x52;
        s->name = GP4_ARRAY(const char, 0x0063f328);
        s->unk_10 = 0x1c;
        s->unk_5c = 1;
        for (int i = 0; i < 16; i++) s->unk_18[i] = 0xffffffff;
    } else {
        s = 0;
    }
    GP4_GLOBAL(void*, 0x009fb3fc) = s;

    GP4_GLOBAL(void*, 0x009fb400) = NewShader<0x00460100>(0x64, &device);  // SingleTexture
    GP4_GLOBAL(void*, 0x009fb404) = NewShader<0x0045a6e0>(0x60, &device);  // MultiTexture
    GP4_GLOBAL(void*, 0x009fb408) = NewShader<0x0045d930>(0x68, &device);  // Reflection
    GP4_GLOBAL(void*, 0x009fb40c) = NewShader<0x0045fa70>(0x68, &device);  // Shadow
    GP4_GLOBAL(void*, 0x009fb414) = NewShader<0x00463ae0>(0x70, &device);  // Track
    GP4_GLOBAL(void*, 0x009fb410) = NewShader<0x00448fd0>(0x64, &device);  // CarShadow
    GP4_GLOBAL(void*, 0x009fb418) = NewShader<0x0044e750>(0x64, &device);  // LightMap
    GP4_GLOBAL(void*, 0x009fb41c) = NewShader<0x00449380>(0x64, &device);  // Cockpit
    GP4_GLOBAL(void*, 0x009fb424) = NewShader<0x0046a610>(0x6c, &device);  // World
    GP4_GLOBAL(void*, 0x009fb428) = NewShader<0x004688a0>(0x64, &device);  // VertexBlend
    GP4_GLOBAL(void*, 0x009fb42c) = NewShader<0x00448090>(0x68, &device);  // Car
    GP4_GLOBAL(void*, 0x009fb430) = NewShader<0x004694d0>(0xc4, &device);  // Wheel
    GP4_GLOBAL(void*, 0x009fb434) = NewShader<0x0044e0a0>(0x64, &device);  // Heat
    GP4_GLOBAL(void*, 0x009fb438) = NewShader<0x00460e80>(0x64, &device);  // TexGen
    GP4_GLOBAL(void*, 0x009fb43c) = NewShader<0x00468e60>(0x60, &device);  // Visor
    GP4_GLOBAL(void*, 0x009fb440) = NewShader<0x00446a80>(0x6c, &device);  // AdvancedCar
    void* p = NewShader<0x00460860>(0x64, &device);                        // SteeringWheel
    GP4_GLOBAL(void*, 0x009fb444) = p;
    return p;
}
GP4_IMPL(0x0045e7e0, CGP4Shader_CreateAll, "cdecl(u32) -> u32; allocfail=18")
