#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>
#include <string.h>

typedef int (__fastcall* FindKeyFn)(Class_005f9e28* self, void* edx, int rewind, const char* key);
typedef void (__fastcall* ReadTextFn)(Class_005f9e28* self, void* edx, uint32_t** out);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// Virtual slot 0x48: finds a key in the open mix file and returns its offset, or -1.
static __forceinline int FindKey(Class_005f9e28* self, int rewind, const char* key) {
    return (*(FindKeyFn* const*)self)[0x48 / 4](self, 0, rewind, key);
}

// Virtual slot 0x3c: reads the ';'-terminated text at the stream position into a new allocation.
static __forceinline void ReadText(Class_005f9e28* self, uint32_t** out) {
    (*(ReadTextFn* const*)self)[0x3c / 4](self, 0, out);
}

// Loads the fader, group and row names from the ***NAMES*** section of the open mix file.
// The row names are counted by `lines`, not `rows`, as in the original.
// FUNCTION: GP4 0x005afa20
void __fastcall FUN_005afa20(Class_005f9e28* self, void* /*edx*/) {
    char key[20];
    int offset = FindKey(self, 1, GP4_ARRAY(const char, 0x009ed364));
    if (offset == -1) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ed33c));
        return;
    }
    gp4::cdecl_<0x004d4720, int>(self->stream_030, offset, 0);

    for (int i = 0; i < self->columns; i++) {
        gp4::cdecl_<0x005db088, int>(key, GP4_ARRAY(const char, 0x009ed330), i);
        offset = FindKey(self, 0, key);
        if (offset == -1) break;
        gp4::cdecl_<0x004d4720, int>(self->stream_030, (int)strlen(key) + offset, 0);
        ReadText(self, &self->lists_024->columns_00[i]);
    }
    for (int j = 0; j < self->lines; j++) {
        gp4::cdecl_<0x005db088, int>(key, GP4_ARRAY(const char, 0x009ed324), j);
        offset = FindKey(self, 0, key);
        if (offset == -1) break;
        gp4::cdecl_<0x004d4720, int>(self->stream_030, (int)strlen(key) + offset, 0);
        ReadText(self, &self->lists_024->lines_04[j]);
    }
    for (int k = 0; k < self->lines; k++) {
        gp4::cdecl_<0x005db088, int>(key, GP4_ARRAY(const char, 0x009ed318), k);
        offset = FindKey(self, 0, key);
        if (offset == -1) return;
        gp4::cdecl_<0x004d4720, int>(self->stream_030, (int)strlen(key) + offset, 0);
        ReadText(self, &self->lists_024->rows_08[k]);
    }
}
GP4_IMPL(0x005afa20, FUN_005afa20,
         "thiscall(ptr[0x34]:{0:u32{=0x005f9e28}, 8:i32{=2,2,2,0}, 0xc:i32{=2,2,2,0}, 0x24:ptr[0x10]:{0:ptr[0x10]:bytes, 4:ptr[0x10]:bytes, 8:ptr[0x10]:bytes}, 0x30:ptr[0x40]:{0:ptr[0x400]:{0:u32{=0x4e2a2a2a,0x4e2a2a2a,0x4e2a2a2a,0x4e2a2a2a,0x4e2a2a2a,0x4e2a2a2a,0x58585858}, 4:u32{=0x53454d41}, 8:u32{=0x202a2a2a}, 128:u32{=0x656d614e,0x656d614e,0x656d614e,0x656d614e,0x656d614e,0x656d614e,0x58585858}, 132:u32{=0x3030302c}, 136:u32{=0x2020202c}, 256:u32{=0x20203b61}, 260:u32{=0x656d614e,0x656d614e,0x656d614e,0x656d614e,0x656d614e,0x656d614e,0x58585858}, 264:u32{=0x3130302c}, 268:u32{=0x2020202c}, 388:u32{=0x20203b61}, 392:u32{=0x6d614e47,0x6d614e47,0x6d614e47,0x6d614e47,0x6d614e47,0x6d614e47,0x58585858}, 396:u32{=0x30302c65}, 400:u32{=0x20202c30}, 520:u32{=0x20203b61}, 524:u32{=0x6d614e47,0x6d614e47,0x6d614e47,0x6d614e47,0x6d614e47,0x6d614e47,0x58585858}, 528:u32{=0x30302c65}, 532:u32{=0x20202c31}, 652:u32{=0x20203b61}, 656:u32{=0x6d614e50,0x6d614e50,0x6d614e50,0x6d614e50,0x6d614e50,0x6d614e50,0x58585858}, 660:u32{=0x30302c65}, 664:u32{=0x20202c30}, 784:u32{=0x20203b61}, 788:u32{=0x6d614e50,0x6d614e50,0x6d614e50,0x6d614e50,0x6d614e50,0x6d614e50,0x58585858}, 792:u32{=0x30302c65}, 796:u32{=0x20202c31}, 916:u32{=0x20203b61}}, 4:i32{=920}, 0xc:u32{=0x100}, 0x10:u32{=0}, 0x18:i32{=0x1000}}}) -> void")
