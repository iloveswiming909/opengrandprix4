#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ea0b0 {
    int32_t Size0;
    int32_t Count4;
    uint8_t Unknown8[4];
    int32_t* Lens0c;
    uint8_t Unknown10[0x2c];
    float** Rows3c;  // per index: array of 8-byte pairs, float at +4
};
#pragma pack(pop)

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

typedef void*(__stdcall* GetHeapFn)();
typedef void*(__stdcall* AllocFn)(void*, uint32_t, uint32_t);
typedef int(__stdcall* FreeFn)(void*, uint32_t, void*);

// FUNCTION: GP4 0x004ea0b0
int32_t* __fastcall FUN_004ea0b0(Unknown_004ea0b0* self) {
    int32_t* counts = (int32_t*)GP4_IAT(AllocFn, 0x5f02a8)(GP4_IAT(GetHeapFn, 0x5f02a4)(), 0, (uint32_t)self->Count4 << 2);
    uint8_t* temp = (uint8_t*)GP4_IAT(AllocFn, 0x5f02a8)(GP4_IAT(GetHeapFn, 0x5f02a4)(), 0, (uint32_t)self->Size0);
    for (int32_t i = 0; i < self->Count4; i++) counts[i] = 0;
    for (int32_t i = 0; i < self->Size0; i++) temp[i] = 0;
    for (int32_t i = 0; i < self->Count4; i++) {
        for (int32_t j = 0; j < self->Lens0c[i]; j++) {
            if (*(float*)((uint8_t*)self->Rows3c[i] + 4 + j * 8) != DAT_005f0428) {
                counts[i]++;
            }
        }
    }
    GP4_IAT(FreeFn, 0x5f02a0)(GP4_IAT(GetHeapFn, 0x5f02a4)(), 0, temp);
    return counts;
}
GP4_IMPL(0x004ea0b0, FUN_004ea0b0, "thiscall(ptr[0x100]:{0:i32[0..8], 4:i32[0..4], 0xc:ptr[0x40]:i32[0..3], 0x3c:ptr[0x40]:{0*4/4:ptr[0x40]:f32{=0.0,1.0}}}) -> i32")
