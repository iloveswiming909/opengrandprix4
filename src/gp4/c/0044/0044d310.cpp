#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044d310_Pending {  // 8 bytes
    int32_t Value;
    uint8_t Group;
    uint8_t Index;
    uint8_t Unknown06[2];
};
struct Unknown_0044d310 {
    uint8_t Unknown00[0xe78];
    int32_t Current0e78[0x100];
    int8_t Flags1278[0x100];
    int32_t Slot1378[0x100];
    Unknown_0044d310_Pending Pending1778[0x100];
    uint8_t Count1f78;
};
#pragma pack(pop)

// Queues an update for entry (group, index) = group * 0x20 + index: when it already has a pending
// entry its value is overwritten; otherwise, if its flag byte is negative or the current value
// differs from `value`, a new pending entry is appended. Returns 0 in eax. A regs routine: callers
// read edx (slot, flag byte or old count, by path) and the flags left by the final `xor eax, eax`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0044d310
void __cdecl D3DEngine_SetTextureStageState(gp4::Regs* r, int32_t group, int32_t index, int32_t value) {
    Unknown_0044d310* self = reinterpret_cast<Unknown_0044d310*>(r->ecx);
    const int32_t entry = group * 0x20 + index;
    uint32_t edx = static_cast<uint32_t>(self->Slot1378[entry]);
    if (self->Slot1378[entry] == -1) {
        edx = (edx & 0xffffff00u) | static_cast<uint8_t>(self->Flags1278[entry]);
        if (self->Flags1278[entry] < 0 || self->Current0e78[entry] != value) {
            uint8_t count = self->Count1f78;
            self->Slot1378[entry] = count;
            self->Pending1778[self->Count1f78].Group = static_cast<uint8_t>(group);
            edx = self->Count1f78;
            self->Pending1778[edx].Index = static_cast<uint8_t>(index);
            self->Pending1778[self->Count1f78].Value = value;
            self->Count1f78 = static_cast<uint8_t>(self->Count1f78 + 1);
        }
    } else {
        self->Pending1778[self->Slot1378[entry]].Value = value;
    }
    r->eax = 0;
    r->edx = edx;
    r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
}
GP4_IMPL(0x0044d310, D3DEngine_SetTextureStageState, "regs(ecx:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}, eax:u32, edx:u32, arg0:i32[0..7], arg1:i32[0..31], arg2:i32{=0,1,2}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=12")
