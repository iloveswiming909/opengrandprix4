#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d5030 {
    uint8_t Unknown00[0xd];
    uint8_t Saved0d;                // +0x00d
    uint8_t Unknown0e;              // +0x00e
    char Device0f[0x80];            // +0x00f
    char Driver8f[0x81];            // +0x08f
    uint32_t Guid110[4];            // +0x110
    uint8_t Unknown120[4];          // +0x120
    uint8_t Configured124;          // +0x124
    uint8_t Unknown125[0x17];       // +0x125
    uint8_t* Str13c;                // +0x13c
    uint8_t* Str140;                // +0x140
    uint32_t* Guid144;              // +0x144
    uint8_t Unknown148[4];          // +0x148
    uint32_t Active14c;             // +0x14c
};
#pragma pack(pop)

static int StrDiffers(const uint8_t* a, const uint8_t* b) {
    while (*a == *b) {
        if (*a == 0) return 0;
        a++;
        b++;
    }
    return 1;
}

// FUNCTION: GP4 0x004d5030
int __fastcall Sound_CommitAutoConfig(Unknown_004d5030* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    if (self->Active14c == 0) {
        return 2;
    }
    bool changed = false;
    bool skipped = false;
    if (self->Configured124 == 1) {
        const uint32_t* guid = self->Guid144;
        int i = 0;
        while (i < 4 && guid[i] == self->Guid110[i]) {
            i++;
        }
        if (i != 4) {
            changed = true;
        }
        if (StrDiffers(self->Str140, (const uint8_t*)self->Driver8f)) {
            changed = true;
        }
        if (StrDiffers(self->Str13c, (const uint8_t*)self->Device0f)) {
            changed = true;
        }
    }
    else {
        skipped = true;
    }
    int result = gp4::thiscall_<0x004d5740, int>(self, self->Guid144, self->Str140, self->Str13c);
    if (result == 0) {
        self->Saved0d = 1;
        if (skipped) {
            return 0xb;
        }
        result = changed ? 9 : 10;
    }
    return result;
}
GP4_IMPL(0x004d5030, Sound_CommitAutoConfig, "thiscall(ptr[0x150]:{*bytes, 0xf:u8{0,0x41,0x42}, 0x10:u8{0,0x43}, 0x11:u8{=0}, 0x8f:u8{0,0x41,0x42}, 0x90:u8{0,0x43}, 0x91:u8{=0}, 0x110*4/4:u32{=0x41414141}, 0x124:u8{=0,1,2}, 0x13c:ptr[0x20]:{0:u8{0,0x41,0x42}, 1:u8{0,0x43}, 2:u8{=0}}, 0x140:ptr[0x20]:{0:u8{0,0x41,0x42}, 1:u8{0,0x43}, 2:u8{=0}}, 0x144:ptr[0x10]:{0*4/4:u32{=0x41414141,0x99999999}}, 0x148:u8{=0,1,2}, 0x14c:u32{0,1,0xdeadbeef}}) -> i32")
