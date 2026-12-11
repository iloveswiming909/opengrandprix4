#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d4b50Child { uint8_t Unknown00[4]; uint16_t Word04; uint8_t Unknown06[0x52]; void* Owner58; };
struct Unknown_004d4b50Sink { uint32_t* Vtable00; };
struct Unknown_004d4b50 { uint8_t Unknown00[0x54]; Unknown_004d4b50Sink* Sink54; };
#pragma pack(pop)

typedef int(__fastcall* Slot14_t)(Unknown_004d4b50Sink* self, uint32_t edx, Unknown_004d4b50Child* child, uint32_t word, int arg);

// Calls 0x005ae990, stores this into child+0x58 when child is nonnull, then calls vtable slot 0x14
// of the object at this+0x54 with (child, child word +4 merged into edx's upper half, arg).
// FUNCTION: GP4 0x004d4b50
void __fastcall FUN_004d4b50(Unknown_004d4b50* self, uint32_t edx, Unknown_004d4b50Child* child, int arg) {
    gp4::cdecl_<0x005ae990, void>();
    if (child != nullptr) {
        child->Owner58 = self;
    }
    Unknown_004d4b50Sink* sink = self->Sink54;
    uint32_t word = (edx & 0xffff0000u) | child->Word04;
    reinterpret_cast<Slot14_t>(sink->Vtable00[5])(sink, word, child, word, arg);
}
GP4_IMPL(0x004d4b50, FUN_004d4b50, "fastcall(ptr[0x60]:{0x54:ptr[0x20]:{0*4/4:ptr[0x40]:{0x14:u32{=0x005a8350}}}}, u32, ptr[0x60]:bytes, i32) -> void")
// lead re-run after direction waiver 0x4d4b5f:taken
// lead: accepted at checkpoint 4 (waiver/allocfail rules)
