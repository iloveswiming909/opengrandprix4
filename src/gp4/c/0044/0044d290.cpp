#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044d290_Pending {  // 8 bytes
    int32_t Value;
    uint8_t Index;
    uint8_t Unknown05[3];
};

struct Unknown_0044d290 {
    uint8_t Unknown00[0x34];
    int32_t Current34[0x100];
    int8_t Flags434[0x140];
    uint8_t Slot574[0x100];
    Unknown_0044d290_Pending Pending674[0x100];
    uint8_t Count0e74;
};
#pragma pack(pop)

// Queues an update for slot `index`: when the slot already has a pending entry (Slot574[index] != 0xff) its
// value is overwritten; otherwise, if the slot's flag byte at +0x434 is negative or the current value at
// +0x34 differs from `value`, a new pending entry (index, value) is appended and the slot points to it.
// Returns 0 in eax. A regs routine: callers read edx (the value on the overwrite path, otherwise the index
// or old queue count by path) and the flags left by the final `xor eax, eax`.
// FUNCTION: GP4 0x0044d290
void __cdecl DeviceQueueRenderState(gp4::Regs* r, int32_t index, int32_t value) {
    Unknown_0044d290* self = reinterpret_cast<Unknown_0044d290*>(r->ecx);
    uint32_t edx = static_cast<uint32_t>(index);
    const uint8_t slot = self->Slot574[index];
    if (slot == 0xff) {
        if (self->Flags434[index] < 0 || self->Current34[index] != value) {
            const uint8_t count = self->Count0e74;
            self->Slot574[index] = count;
            self->Pending674[count].Index = static_cast<uint8_t>(index);
            self->Pending674[count].Value = value;
            self->Count0e74 = static_cast<uint8_t>(count + 1);
            edx = count;
        }
    } else {
        self->Pending674[slot].Value = value;
        edx = static_cast<uint32_t>(value);
    }
    r->eax = 0;
    r->edx = edx;
    r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
}
GP4_IMPL(0x0044d290, DeviceQueueRenderState,
         "regs(ecx:ptr[0x2ba0]:layout=renderqueue_005f04b8, eax:u32, edx:u32, arg0:i32{=0,1,2,7,0xe,0xf,0x1a,0x2f,0x34,0x80,0x89,0x8e,0x97,0xa7,0xff}, arg1:i32{=0,1,2,3,4,0xffffffff}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=8")
