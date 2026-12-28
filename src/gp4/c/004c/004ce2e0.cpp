#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Channel_004ce2e0 {
    uint32_t* Vtable00;
    uint8_t Unknown04[0xfc];
};
struct Owner_004ce2e0 {
    uint8_t Unknown00[0x74];
    uint8_t* Mid74;
};
struct Unknown_004ce2e0 {
    uint8_t Unknown00[0x58];
    Owner_004ce2e0* Owner58;
    uint8_t Unknown5c[0x36c];
    uint32_t Saved3c8;
    uint8_t Flag3cc;
    uint8_t Unknown3cd[0x33];
};
#pragma pack(pop)

typedef void(__fastcall* ChannelSlotD8)(Channel_004ce2e0* self, void* /*edx*/);

// Ends the override started by FUN_004ce290: when the flag at +0x3cc is 1 and the owner (+0x58) and its
// object (+0x74) exist, restores channel property 0 to the saved value at +0x3c8 through FUN_005a9060,
// calls the channel's (object +0x238) virtual slot 0xd8 and clears the flag.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x004ce2e0
uint64_t __fastcall FUN_004ce2e0(Unknown_004ce2e0* self, uint32_t edx)  {
    if (self->Flag3cc != 1) {
        return static_cast<uint64_t>(edx) << 32;
    }
    Owner_004ce2e0* owner = self->Owner58;
    if (owner == nullptr) {
        return static_cast<uint64_t>(edx) << 32;
    }
    uint8_t* mid = owner->Mid74;
    if (mid == nullptr) {
        return static_cast<uint64_t>(edx) << 32;
    }
    Channel_004ce2e0* channel = *(Channel_004ce2e0**)(mid + 0x238);
    gp4::thiscall_<0x005a9060, int32_t>(channel, 0u, self->Saved3c8);
    const uint64_t result = reinterpret_cast<uint64_t(__fastcall*)(Channel_004ce2e0*, uint32_t)>(channel->Vtable00[0xd8 / 4])(channel, reinterpret_cast<uint32_t>(channel->Vtable00));
    self->Flag3cc = 0;
    return result;
}
GP4_IMPL(0x004ce2e0, FUN_004ce2e0, "thiscall(ptr[0x3e0]:{0x58:nptr[0x80]:{0x74:nptr[0x240]:{0x238:ptr[0x100]:{0:ptr[0x100]:{0xd8:u32{=0x005a85e0}}}}}, 0x3c8:u32, 0x3cc:u8{0,1,2}}) -> void")
