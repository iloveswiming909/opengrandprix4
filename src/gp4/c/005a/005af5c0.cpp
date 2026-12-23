#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005af5c0_Slider {
    uint8_t Volume;
    uint8_t EaxVolume;
    int8_t Group;
    uint8_t Mute;
    uint8_t Solo;
};
struct Unknown_005af5c0_Bank {
    Unknown_005af5c0_Slider* Sliders;
    uint8_t Unknown04[0xc];
};
struct Unknown_005af5c0 {
    uint8_t Unknown00[0x20];
    Unknown_005af5c0_Bank* Banks20;
    uint8_t Unknown24[0xc];
    uint32_t Stream30;
};
#pragma pack(pop)

static __forceinline void WriteLine(Unknown_005af5c0* self, const char* line) {
    gp4::cdecl_<0x004d47b0, uint32_t>(self->Stream30, line, static_cast<uint32_t>(strlen(line)));
}

// Writes the settings of one mixer slider as text lines (slider number, volume, EAX volume, group number,
// mute and solo flags) to the stream at +0x30.
// FUNCTION: GP4 0x005af5c0
void __fastcall FUN_005af5c0(Unknown_005af5c0* self, void* /*edx*/, int32_t bank, int32_t slider) {
    char line[100];
    Unknown_005af5c0_Slider* entry = &self->Banks20[bank].Sliders[slider];
    gp4::cdecl_<0x005db088, int>(line, GP4_ARRAY(const char, 0x009ed1ac), slider);
    WriteLine(self, line);
    gp4::cdecl_<0x005db088, int>(line, GP4_ARRAY(const char, 0x009ed19c), entry->Volume * 10 / 2);
    WriteLine(self, line);
    gp4::cdecl_<0x005db088, int>(line, GP4_ARRAY(const char, 0x009ed18c), entry->EaxVolume * 10 / 2);
    WriteLine(self, line);
    gp4::cdecl_<0x005db088, int>(line, GP4_ARRAY(const char, 0x009ed17c), static_cast<int>(entry->Group));
    WriteLine(self, line);
    gp4::cdecl_<0x005db088, int>(line, GP4_ARRAY(const char, 0x009ed160), static_cast<int>(entry->Mute),
                                 static_cast<int>(entry->Solo));
    WriteLine(self, line);
}
GP4_IMPL(0x005af5c0, FUN_005af5c0, "thiscall(ptr[0x40]:{0x20:ptr[0x40]:{0*4/0x10:ptr[0x100]:bytes}, 0x30:u32{=0x009edc80}}, i32[0..3], i32[0..0x20]) -> void")
