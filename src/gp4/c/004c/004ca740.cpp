#include <gp4/gp4.h>

#pragma pack(push, 1)
struct SoundEvent {
    uint8_t type;
    uint8_t unknown01;
    uint8_t kind;  // bit 7 is no part of it
    uint8_t unknown03;
    uint32_t position[3];
};
struct Unknown_004ca740 {
    uint8_t unknown00[0x6c];
    void* sounds;
};
#pragma pack(pop)

// Stores the frequency of the sound through value.
static __declspec(noinline) void GetFrequency(void* sounds, uint32_t sound, uint32_t* value)
{
    gp4::Regs regs = {};
    regs.ecx = reinterpret_cast<uint32_t>(sounds);
    regs.eax = reinterpret_cast<uint32_t>(value);
    const uint32_t args[2] = {sound, regs.eax};
    gp4::call_regs_stdcall(0x005a7700, regs, args);
}

// Sets a sound up at the place of the event, and starts it unless the event is of kind 2 or 3.
// FUNCTION: GP4 0x004ca740
void __fastcall FUN_004ca740(Unknown_004ca740* self, void* /*edx*/, uint32_t sound, const SoundEvent* event)
{
    enum { kFullVolume = 0x3f800000, kFarAway = 0x4d3ebc20 };  // 1.0f, 2e8f
    gp4::cdecl_<0x005ae990, void>();
    const uint8_t kind = event->kind & 0x7f;
    gp4::thiscall_<0x005a7680, void>(self->sounds, sound, 1);
    gp4::thiscall_<0x005a7420, void>(self->sounds, sound, event->position[0], event->position[1], event->position[2]);
    gp4::thiscall_<0x005a75c0, void>(self->sounds, sound, kFullVolume, kFarAway);
    uint32_t frequency;
    GetFrequency(self->sounds, sound, &frequency);
    gp4::thiscall_<0x005a7540, void>(self->sounds, sound, frequency);
    gp4::thiscall_<0x005a7820, void>(self->sounds, sound, 4);
    gp4::thiscall_<0x005a7460, void>(self->sounds, sound, 0);
    if (kind != 3 && kind != 2) {
        gp4::thiscall_<0x005a77a0, void>(self->sounds, sound);
        gp4::thiscall_<0x005a7770, void>(self->sounds, sound);
    }
    gp4::cdecl_<0x005ae990, void>();
}
GP4_IMPL(0x004ca740, FUN_004ca740, "thiscall(ptr[0x70]:bytes, u32, ptr[0x10]:{*bytes, 2:u8{=0,1,2,3,4,0x82,0x83,0x80}}) -> void; model=0x5ae990+0x5a7680+0x5a7420+0x5a75c0+0x5a7700+0x5a7540+0x5a7820+0x5a7460+0x5a77a0+0x5a7770")
