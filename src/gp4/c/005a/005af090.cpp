#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005af090_Record {
    uint8_t* Cells00;
    uint8_t Unknown04[8];
    uint8_t Unknown0c[4];
};
struct Unknown_005af090;
typedef char(__fastcall* ReadValue_005af090)(Unknown_005af090* self, void* edx, int32_t section, const char* name,
                                             int32_t type, void* out);
struct Unknown_005af090_Vtbl {
    uint8_t Unknown00[0x44];
    ReadValue_005af090 Read44;
};
struct Unknown_005af090 {
    Unknown_005af090_Vtbl* Vtbl00;
    uint8_t Unknown04[0x1c];
    Unknown_005af090_Record* Records20;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// FUNCTION: GP4 0x005af090
void __fastcall FUN_005af090(Unknown_005af090* self, void* /*edx*/, int32_t record, int32_t index) {
    uint8_t* entry = self->Records20[record].Cells00 + index * 5;
    int16_t volume;
    int16_t eaxVolume;
    int16_t groupNo;
    int16_t mute;
    int16_t solo;
    if (!self->Vtbl00->Read44(self, 0, 0, GP4_ARRAY(const char, 0x009ed124), 3, &volume)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ed0f8));
        return;
    }
    entry[0] = static_cast<uint8_t>(volume * 2 / 10);
    if (!self->Vtbl00->Read44(self, 0, 0, GP4_ARRAY(const char, 0x009ed0f0), 3, &eaxVolume)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ed0c4));
        return;
    }
    entry[1] = static_cast<uint8_t>(eaxVolume * 2 / 10);
    if (!self->Vtbl00->Read44(self, 0, 0, GP4_ARRAY(const char, 0x009ed0b8), 2, &groupNo)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ed088));
        return;
    }
    entry[2] = static_cast<uint8_t>(groupNo);
    if (!self->Vtbl00->Read44(self, 0, 0, GP4_ARRAY(const char, 0x009ed080), 2, &mute)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ed054));
        return;
    }
    entry[3] = mute == 1;
    if (!self->Vtbl00->Read44(self, 0, 0, GP4_ARRAY(const char, 0x009ed04c), 2, &solo)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ed020));
        return;
    }
    entry[4] = solo == 1;
}
GP4_IMPL(0x005af090, FUN_005af090, "thiscall(ptr[0x40]:{0:ptr[0x80]:{0x44:u32{=0x005af3b0},0x48:u32{=0x005a82a0}},0x20:ptr[0x100]:{0*4/0x10:ptr[0x100]:bytes},0x30:u32{=0x9edc80}}, i32[0..3], i32[0..0x20]) -> void; allocfail=9; gfields={0x009edc80:ptr[0x200]:u8{=0x30,0x31,0x31,0x34,0x39,0x20,0x2d,0x00}, 0x009edc84:u32{=0x1000}, 0x009edc8c:u32{=8}, 0x009edc90:u32{=0}, 0x009edc98:u32{=0x1000}}")
