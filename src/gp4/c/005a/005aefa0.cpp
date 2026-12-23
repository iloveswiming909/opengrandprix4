#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005aefa0;
typedef void(__fastcall* Load_005aefa0)(Unknown_005aefa0* self, void* edx, int32_t preset, int32_t index);
typedef int32_t(__fastcall* Find_005aefa0)(Unknown_005aefa0* self, void* edx, int32_t rewind, const char* name);
struct Unknown_005aefa0_Vtbl {
    uint8_t Unknown00[0xc];
    Load_005aefa0 LoadGroup0c;
    Load_005aefa0 LoadSlider10;
    uint8_t Unknown14[0x34];
    Find_005aefa0 Find48;
};
struct Unknown_005aefa0 {
    Unknown_005aefa0_Vtbl* Vtbl00;
    uint8_t Unknown04[4];
    int32_t NumSliders08;
    int32_t NumGroups0c;
    uint8_t Unknown10[0x20];
    uint32_t File30;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

// Loads preset `preset` from the text mixer file: finds its "***PRESET***,nn" section, then
// calls the virtual slider loader for each slider after "Slider,000" and the group loader for
// each group after "Group,00" (both searched from the section start).
// FUNCTION: GP4 0x005aefa0
void __fastcall FUN_005aefa0(Unknown_005aefa0* self, void* /*edx*/, int32_t preset) {
    char title[20];
    gp4::cdecl_<0x005db088, int>(title, GP4_ARRAY(const char, 0x009ed00c), preset);
    int32_t section = self->Vtbl00->Find48(self, 0, 1, title);
    if (section == -1) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ecfe0));
        return;
    }
    gp4::cdecl_<0x004d4720, int>(self->File30, section, 0);
    int32_t position = self->Vtbl00->Find48(self, 0, 0, GP4_ARRAY(const char, 0x009ecfd4));
    gp4::cdecl_<0x004d4720, int>(self->File30, position, 0);
    for (int32_t i = 0; i < self->NumSliders08; ++i) {
        self->Vtbl00->LoadSlider10(self, 0, preset, i);
    }
    gp4::cdecl_<0x004d4720, int>(self->File30, section, 0);
    position = self->Vtbl00->Find48(self, 0, 0, GP4_ARRAY(const char, 0x009ecfc8));
    gp4::cdecl_<0x004d4720, int>(self->File30, position, 0);
    for (int32_t i = 0; i < self->NumGroups0c; ++i) {
        self->Vtbl00->LoadGroup0c(self, 0, preset, i);
    }
}
GP4_IMPL(0x005aefa0, FUN_005aefa0, "thiscall(ptr[0x40]:{0:ptr[0x60]:{0xc:u32{=0x005a82a0}, 0x10:u32{=0x005a82a0}, 0x48:u32{=0x005af300}}, 8:i32[-1..3], 0xc:i32[-1..3], 0x30:u32{=0x9edc80}}, i32{=0,1}) -> void; gfields={0x009edc80:ptr[0x800]:{0:u32{=0x502a2a2a,0x502a2a2a,0x41414141}, 4:u32{=0x45534552}, 8:u32{=0x2a2a2a54}, 12:u32{=0x0030302c,0x0031302c}, 0x80:u32{=0x64696c53,0x64696c53,0x41414141}, 0x84:u32{=0x302c7265}, 0x88:u32{=0x00003030}, 0x100:u32{=0x756f7247,0x756f7247,0x41414141}, 0x104:u32{=0x30302c70}}, 0x009edc84:u32{=0x80,0x100,0x400}, 0x009edc8c:u32{=0x108,0x108,0x109}, 0x009edc90:u32{=0,1,2}, 0x009edc98:u32{=0x1000}}")
