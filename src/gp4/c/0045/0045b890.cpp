#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Manager_0045b890 {
    uint8_t Pad00[0xba0];
};
struct Root_0045b890 {
    uint8_t Pad00[4];
    Manager_0045b890* Manager04;
};
struct Sprite_0045b890 {
    Root_0045b890* Root00;
    int32_t Index04;
    int32_t Pad08;
    uint32_t Buffer0c;
    int32_t Left10, Top14, Right18, Bottom1c;
    uint32_t Color20;
    uint8_t Field24, Pad25;
    uint8_t Flag26;
    uint8_t Flag27;
    uint8_t Pad28[0x2c];
};
#pragma pack(pop)

// Allocates a 0x68-byte sprite/quad object, copies the rect at param_2 and the
// other arguments into it, creates its tracked vertex buffer via the manager
// at *param_1 + 4, writes the sprite vertices, and returns the object (0 on
// allocation failure).
// FUNCTION: GP4 0x0045b890
uint32_t __cdecl FUN_0045b890(Root_0045b890* root, const int32_t* corners, int32_t index, uint32_t color) {
    Sprite_0045b890* obj = gp4::cdecl_<0x005dbeed, Sprite_0045b890*>(0x68);
    if (obj == 0) {
        return 0;
    }
    uint32_t* words = reinterpret_cast<uint32_t*>(obj);
    for (uint32_t i = 0; i < 0x1a; i++) {
        words[i] = 0;
    }
    obj->Index04 = index;
    obj->Root00 = root;
    obj->Buffer0c = 0;
    obj->Left10 = corners[0];
    obj->Top14 = corners[1];
    obj->Right18 = corners[2];
    obj->Bottom1c = corners[3];
    obj->Color20 = color;
    obj->Field24 = 1;
    obj->Flag27 = 1;
    gp4::thiscall_<0x0044f0a0, int>(root->Manager04, 0xa8, 0x208, 0x144, 0, &obj->Buffer0c,
                                    &GP4_ARRAY(const char, 0x0063f2e8)[0]);
    gp4::cdecl_<0x0045b920, void>(obj);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
}
GP4_IMPL(0x0045b890, FUN_0045b890,
         "cdecl(ptr[8]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8},0x24:ptr[0x130]:{0x18*4/0x4c:u32{16,64,256,1024},0x1c*4/0x4c:u32{16,64,256,1024}},0xb80:u32{=2},0xb90:ptr[0x40]:u32{=0},0xb98:u32{=0xffffffff}}},ptr[0x10]:i32[-200..800],i32{=0,1,2,3},u32) -> u32; allocfail=1; comfail=off")
