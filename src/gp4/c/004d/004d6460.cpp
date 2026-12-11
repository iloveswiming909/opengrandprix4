#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d6460 {
    uint32_t Vtbl00;
    uint8_t Flag04;
    uint8_t Pad05;
    uint16_t Value06;
    uint8_t Flag08;
    uint8_t Pad09[3];
    uint32_t Value0c;
    uint8_t Unknown10[0x1ec];
    uint16_t Value1fc;
    uint8_t Flag1fe;
    uint8_t Flag1ff;
    uint8_t Flag200;
    uint8_t Pad201[3];
    uint32_t Table204;
    uint32_t Value208;
    uint32_t Values20c[6];
    uint32_t Value224;
    uint32_t Value228;
    uint32_t Value22c;
    uint32_t Value230;
    uint32_t Value234;
    uint32_t Value238;
    uint32_t Value23c;
    uint32_t Value240;
    uint32_t Pad244;
    uint32_t Value248;
    uint32_t Value24c;
    uint32_t Value250;
    uint32_t Value254;
    uint32_t Value258;
    uint32_t Pad25c;
    uint32_t Value260;
    uint16_t Value264;
    uint8_t Flag266;
    uint8_t Flag267;
    uint8_t Flag268;
    uint8_t Flag269;
    uint8_t Flag26a;
    uint8_t Flag26b;
    uint8_t Count26c;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);


// FUNCTION: GP4 0x004d6460
uint32_t __fastcall FUN_004d6460(Unknown_004d6460* self) {
    self->Vtbl00 = 0x5f0f4c;
    gp4::cdecl_<0x005ae990, void>();
    self->Flag266 = 1;
    int mode = GP4_GLOBAL(int, 0x007ad898);
    self->Flag26a = 1;
    self->Flag268 = 1;
    if (mode == 4) {
        self->Flag269 = 0;
        self->Flag26b = 0;
        self->Flag267 = 1;
    } else {
        self->Flag26b = 1;
        self->Flag269 = 1;
        self->Flag267 = 0;
    }
    self->Count26c = self->Flag267 ? 2 : 0;
    self->Value208 = 0;
    for (int i = 0; i < 6 - self->Count26c; i++) {
        self->Values20c[i] = 0;
    }
    self->Value224 = 0;
    self->Value228 = 0;
    self->Value22c = 0;
    self->Value230 = 0;
    self->Value234 = 0;
    self->Value238 = 0;
    self->Value23c = 0;
    self->Value240 = 0;
    self->Value248 = 0;
    self->Value24c = 0;
    self->Value250 = 0;
    self->Value254 = 0;
    self->Value258 = 0;
    self->Value260 = 0;
    void* mem = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x10);
    uint32_t table = 0;
    if (mem) table = gp4::thiscall_<0x005a7ab0, uint32_t>(mem, 0x1e);
    self->Table204 = table;
    self->Value0c = 0;
    self->Flag08 = 0;
    self->Flag1fe = 1;
    self->Flag1ff = 1;
    self->Flag200 = 1;
    self->Value1fc = 0;
    self->Value264 = 0xffff;
    self->Value06 = 0;
    self->Flag04 = 0;
    GP4_GLOBAL(uint8_t, 0x00a71878) = 0;
    return (uint32_t)self;
}
GP4_IMPL(0x004d6460, FUN_004d6460, "thiscall(ptr[0x280]:bytes) -> i32; allocfail=1; gfields={0x007ad898:u32{=0,4}}")
