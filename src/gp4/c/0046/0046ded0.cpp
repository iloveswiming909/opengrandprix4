#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);
typedef uint32_t(__stdcall* timeGetTime_t)();

#pragma pack(push, 1)
struct AnimFrame_0046ded0 {
    uint32_t Id;       // first argument of 0x00459290
    uint32_t Object;   // index of the animation object in the pointer table at +0
    uint32_t Frame;    // animation frame number (less than 15)
};
struct AnimList_0046ded0 {
    uint8_t* Objects00[20];
    uint8_t Unknown50;
    uint8_t Enabled51;
    uint8_t Unknown52[2];
    uint32_t Count54;
    uint32_t LastTime58;
    uint32_t Count5c;
    AnimFrame_0046ded0 Frames60[1];
};
#pragma pack(pop)

// Advances every animation object of the list by the milliseconds since the last call (0x0046c370, minus one
// when the clock did not move forward), then, for each frame entry whose object is enabled, looks up the
// current frame's texture handle (an out-of-range frame logs "CAnim::GetTextureHandle Maximum frames per
// animation exceeded" and falls back to frame 0) and passes it to the material routine 0x00459290.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046ded0
void __fastcall CFlagManager_UpdateAnimation(AnimList_0046ded0* self, void* /*edx*/) {
    if (self->Enabled51 == 0 || self->Count5c == 0) {
        return;
    }
    const uint32_t now = GP4_IAT(timeGetTime_t, 0x005f036c)();
    const uint32_t last = self->LastTime58;
    int32_t elapsed = static_cast<int32_t>(now - last);
    if (now <= last) {
        elapsed--;
    }
    self->LastTime58 = now;
    for (uint32_t i = 0; i < self->Count54; i++) {
        gp4::thiscall_<0x0046c370, void>(self->Objects00[i], elapsed);
    }
    for (uint32_t i = 0; i < self->Count5c; i++) {
        AnimFrame_0046ded0* entry = &self->Frames60[i];
        uint8_t* object = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + entry->Object * 4);
        uint32_t frame = entry->Frame;
        if (object[0x354] != 0) {
            if (frame >= 0xf) {
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00640964));
                frame = 0;
            }
            const uint32_t sequence = *reinterpret_cast<uint32_t*>(object + 0x234 + frame * 0x14);
            const uint32_t record = *reinterpret_cast<uint32_t*>(object + 0x358 + sequence * 4);
            const int32_t texture = *reinterpret_cast<int32_t*>(object + 8 + record * 0x24);
            if (texture != -1) {
                gp4::Regs c = {};
                c.ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x510);
                const uint32_t args[3] = {entry->Id, static_cast<uint32_t>(texture), 0};
                gp4::call_regs_stdcall(0x00459290, c, args);
            }
        }
    }
}
GP4_IMPL(0x0046ded0, CFlagManager_UpdateAnimation, "thiscall(ptr[0x520]:{0x51:u8{=0,1}, 0x54:u32{=0,1,2}, 0x5c:u32{=0,1,2}, 0*2/4:ptr[0x370]:{0:u32{=0,1,2,3,4}, 4:u32{=1,2,3}, 0x228*15/0x14:f32, 0x234*15/0x14:u32[0..3], 0x238*15/0x14:u32[0..3000], 0x354:u8{=0,1,1,1}, 0x358*4/4:u32[0..3], 8*4/0x24:i32{=-1,0,1}}, 0x60*2/0xc:i32[0..3], 0x64*2/0xc:u32[0..1], 0x68*2/0xc:u32[0..16], 0x510:ptr[0x210]:{0x1ac:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}, 0x20c:ptr[0x20]:{0*4/4:i32{=-1,0,1}}}}) -> void")
