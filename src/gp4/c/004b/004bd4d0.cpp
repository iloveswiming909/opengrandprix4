#include <gp4/gp4.h>

#define DAT_00a53370 GP4_GLOBAL(int64_t, 0x00a53370)

#pragma pack(push, 1)
struct DriverMessage_004bd4d0 {
    int32_t Driver;
    int32_t Unknown04;
    int32_t Type;
    int32_t Unknown0c;
    int64_t Expiry;
};
struct Overlay_004bd4d0 {
    uint8_t Unknown0000[0x1b40];
    DriverMessage_004bd4d0 Slots[16];
    uint8_t Unknown1cc0[4];
    int32_t NextSlot1cc4;
    uint8_t Unknown1cc8[0x10];
    int64_t NextType0e[22];
    int64_t NextType09[22];
};
#pragma pack(pop)

// Queues a message in one of 16 slots unless the same driver and type is already queued; types 9 and 0xe
// are rate limited per driver to one per 60000000 ticks. The expiry is now plus duration * 1000000.
// FUNCTION: GP4 0x004bd4d0
int32_t __fastcall QueueDriverMessage(Overlay_004bd4d0* self, void* /*edx*/, DriverMessage_004bd4d0* message,
                                      int64_t duration) {
    if (message->Type == 9) {
        int32_t driver = message->Driver;
        int64_t next = self->NextType09[driver];
        if (next != 0 && next >= DAT_00a53370) {
            return driver;
        }
        self->NextType09[driver] = DAT_00a53370 + 60000000;
    }
    if (message->Type == 0xe) {
        int32_t driver = message->Driver;
        int64_t next = self->NextType0e[driver];
        if (next != 0 && next >= DAT_00a53370) {
            return driver;
        }
        self->NextType0e[driver] = DAT_00a53370 + 60000000;
    }

    uint32_t slot = self->NextSlot1cc4;
    if (slot == 0x11) {
        for (slot = 0; slot < 16; ++slot) {
            if (self->Slots[slot].Type == 0x10) {
                break;
            }
        }
        if (slot == 16) {
            return reinterpret_cast<int32_t>(&self->Slots[16].Type);
        }
    }
    else {
        self->NextSlot1cc4 = 0x11;
    }

    for (uint32_t i = 0; i < 16; ++i) {
        if (message->Driver == self->Slots[i].Driver && message->Type == self->Slots[i].Type) {
            return reinterpret_cast<int32_t>(&self->Slots[i].Type);
        }
    }

    DriverMessage_004bd4d0* entry = &self->Slots[slot];
    *entry = *message;
    // 0x005ddb80 is the original's 64-bit multiply.
    int64_t ticks = gp4::stdcall_<0x005ddb80, int64_t>(static_cast<uint32_t>(duration),
                                                       static_cast<int32_t>(duration >> 32), 1000000, 0);
    entry->Expiry = ticks + DAT_00a53370;
    gp4::thiscall_<0x004beae0, void>(self, entry->Driver, self->Slots[slot].Type);
    return gp4::thiscall_<0x004c2500, int32_t>(self);
}
GP4_IMPL(0x004bd4d0, QueueDriverMessage,
         "thiscall(ptr[0x1e90]:{*bytes, 0x8:u32{=0,1}, 0xc:i32[0..21], 0x10:i32[0..21], 0x7c*22/0x98:u32{=0x20000000,0}, 0x100*22/0x98:u32{=2,0}, 0xd80:u32{=99999,0,5}, 0xd84*7/4:u32{0x1869f,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21}, 0xe30:i32[0..21], 0x1b40*16/0x18:u32[0..3], 0x1b48*16/0x18:u32{=0x10,9,0xe,8,0xa}, 0x1cc4:u32{=0x11,0,3,15}, 0x1cd8*44/8:u32{=0,100,0xfc6c7900}, 0x1cdc*44/8:u32{=0,1,0xffffffff}}, ptr[0x18]:{*bytes, 0:u32[0..3], 8:u32{=8,9,0xa,0xe,0x10,0x20}}, i32, i32) -> i32; globals=fuzz:i32+layout=carbg_0066fef0+state_0044334d+clock_0066d814+sel_0051634b+order_00675958+keys_006759c8+ptr_00679d30+time_0040ed93+carno_0066ff6c+order_00418f8f; gfields={0x007c2ea9:u8{=0,0x80}, 0x00675958*22/1:u8[1..26], 0x00675970*22/4:u32{=0x20000000,0}, 0x007c31dc*22/1:u8[1..26], 0x0066ff6c*22/0x41c:u8[1..22], 0x0066ff6a*22/0x41c:u8{=0,0x40,0x80,1}, 0x00a53370:u32{=0,100,0xfc6c7900,0xfc6c78ff}, 0x00a53374:u32{=0,1}}")
