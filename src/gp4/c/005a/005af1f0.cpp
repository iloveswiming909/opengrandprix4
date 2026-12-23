#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
// Virtual slot 17 (+0x44): reads `digits` characters following `name` in the open file into *out.
typedef bool(__fastcall* ReadSetting_t)(Class_005f9e28*, void*, int, const char*, int, void*);

static __forceinline bool ReadSetting(Class_005f9e28* self, const char* name, int digits, void* out) {
    ReadSetting_t read = (*reinterpret_cast<ReadSetting_t* const*>(self))[17];
    return read(self, 0, 0, name, digits, out);
}

// Fills the 4-byte line entry `line` of row `row` from a mix file's slider settings.
// FUNCTION: GP4 0x005af1f0
void __fastcall FUN_005af1f0(Class_005f9e28* self, void* /*edx*/, int32_t row, int32_t line) {
    uint8_t* entry = self->rows_020[row].lines_04 + line * 4;
    int16_t volume;
    int16_t group;
    int16_t mute;
    int16_t solo;
    if (!ReadSetting(self, "Volume,", 3, &volume)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** MIXFILE *** Volume not found in slider\n");
        return;
    }
    entry[0] = static_cast<uint8_t>(volume * 2 / 10);
    if (!ReadSetting(self, "SubGroupNo,", 2, &group)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** MIXFILE *** GroupNo not found in slider\n");
        return;
    }
    entry[1] = static_cast<uint8_t>(group);
    if (!ReadSetting(self, "Mute,", 2, &mute)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** MIXFILE *** Mute not found in slider\n");
        return;
    }
    entry[2] = mute == 1;
    if (!ReadSetting(self, "Solo,", 2, &solo)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** MIXFILE *** Solo not found in slider\n");
        return;
    }
    entry[3] = solo == 1;
}
GP4_IMPL(0x005af1f0, FUN_005af1f0, "thiscall(ptr[0x40]:{0:u32{=0x005f9e28}, 0x20:ptr[0x40]:{4*4/0x10:ptr[0x80]:bytes}, 0x30:u32{=0x9edc80}}, i32[0..3], i32[0..0x10]) -> void; gfields={0x009edc80:ptr[0x210]:{0*0x84/4:u32{=0x31313131,0x32323235,0x39393939,0x20352d31}, 0x10:u32{=0x756c6f56,0x756c6f56,0x756c6f56,0x756c6f57}, 0x14:u8{=0x6d}, 0x15:u8{=0x65}, 0x16:u8{=0x2c}, 0x90:u32{=0x47627553,0x47627553,0x47627553,0x47627554}, 0x94:u8{=0x72}, 0x95:u8{=0x6f}, 0x96:u8{=0x75}, 0x97:u8{=0x70}, 0x98:u8{=0x4e}, 0x99:u8{=0x6f}, 0x9a:u8{=0x2c}, 0x110:u32{=0x6574754d,0x6574754d,0x6574754d,0x6574754e}, 0x114:u8{=0x2c}, 0x190:u32{=0x6f6c6f53,0x6f6c6f53,0x6f6c6f53,0x6f6c6f54}, 0x194:u8{=0x2c}, 0x80:u8{=0x30,0x31,0x35,0x39,0x2d,0x20}, 0x81:u8{=0x30,0x31,0x35,0x39,0x2d,0x20}, 0x82:u8{=0x30,0x31,0x35,0x39,0x2d,0x20}, 0x103:u8{=0x30,0x31,0x32,0x39,0x2d}, 0x104:u8{=0x30,0x31,0x32,0x39,0x2d}, 0x185:u8{=0x30,0x30,0x20,0x31}, 0x207:u8{=0x30,0x30,0x20,0x31}, 0x186:u8{=0x31,0x31,0x32,0x30}, 0x208:u8{=0x31,0x31,0x32,0x30}}, 0x009edc84:u32{=0x209}, 0x009edc8c:u32{=0x108}, 0x009edc98:u32{=0x1000}}")
