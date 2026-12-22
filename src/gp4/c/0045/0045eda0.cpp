#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* s);

#define DAT_009fb3f8 GP4_ARRAY(uint8_t*, 0x009fb3f8)

#pragma pack(push, 1)
struct Unknown_0045eda0 {
    uint8_t Unknown00[5];
    uint8_t Type05;
    uint8_t Unknown06[6];
    int32_t Key0c;
};
#pragma pack(pop)

// Looks up a shader slot (of 20) by key and type; otherwise returns a default per type and sets *isDefault.
// FUNCTION: GP4 0x0045eda0
int __cdecl CGP4Shader_AllocateDefaultShader(int key, uint32_t type, uint8_t* isDefault) {
    uint32_t i = 0;
    do {
        Unknown_0045eda0* s = GP4_ARRAY(Unknown_0045eda0*, 0x009fb3f8)[i];
        if (s != nullptr && s->Key0c == key && s->Type05 == type) {
            return reinterpret_cast<int>(GP4_ARRAY(Unknown_0045eda0*, 0x009fb3f8)[i]);
        }
        i++;
    } while (i < 0x14);
    if (type == 0) {
        *isDefault = 1;
        return GP4_GLOBAL(int, 0x009fb3fc);
    }
    if (type == 2) {
        *isDefault = 1;
        return GP4_GLOBAL(int, 0x009fb404);
    }
    if (type > 2) {
        *isDefault = 1;
        return GP4_GLOBAL(int, 0x009fb42c);
    }
    if (type >= 1) {
        *isDefault = 1;
        return GP4_GLOBAL(int, 0x009fb400);
    }
    const OutputDebugStringA_t dbg = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    *isDefault = 1;
    dbg(GP4_ARRAY(const char, 0x0063e31c));
    dbg(GP4_ARRAY(const char, 0x0063f3a8));
    dbg(GP4_ARRAY(const char, 0x0063f348));
    dbg(GP4_ARRAY(const char, 0x0063f3a8));
    dbg(GP4_ARRAY(const char, 0x0063e31c));
    return GP4_GLOBAL(int, 0x009fb3f8);
}
GP4_IMPL(0x0045eda0, CGP4Shader_AllocateDefaultShader, "cdecl(i32{=0,1,2,3}, u32{=0,1,2,3,4}, ptr[8]:bytes) -> i32; gfields={0x009fb3f8*20/4:nptr[0x20]:{0xc:i32{=0,1,2,3}, 5:u8{=0,1,2,3,4}}}")
