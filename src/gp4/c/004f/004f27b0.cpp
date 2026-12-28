#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Vec3_004f27b0 {
    int32_t x;
    int32_t y;
    int32_t z;
};
struct Source_004f27b0 {
    int32_t values[20];
};
struct SourceTable_004f27b0 {
    uint8_t Unknown00[4];
    Source_004f27b0* records;
};
struct Channel_004f27b0 {
    uint8_t Unknown00[0x1c];
    SourceTable_004f27b0* table;
};
struct Range_004f27b0 {
    uint8_t Unknown00[0x10];
    int32_t end;
    uint8_t Unknown14[0x14];
};
struct Entry_004f27b0 {
    uint8_t Unknown00[0x68];
    Vec3_004f27b0 pos68;
    Vec3_004f27b0 pos74;
    uint8_t Unknown80[0x20];
};
struct Unknown_004f27b0 {
    uint8_t Unknown00[0xcc];
    void* queue;            // +0xcc
    int32_t* ids;           // +0xd0
    int32_t* slots;         // +0xd4
    int32_t* amounts;       // +0xd8
    uint8_t* started;       // +0xdc
    uint8_t* flags;         // +0xe0
    uint8_t Unknowne4[0x18c - 0xe4];
    Range_004f27b0* ranges;     // +0x18c
    uint8_t* extraRanges;       // +0x190
    uint8_t Unknown194[0x214 - 0x194];
    uint8_t* kinds;             // +0x214
    Entry_004f27b0* entries;    // +0x218
    int32_t variant;            // +0x21c
    uint8_t Unknown220[0x650 - 0x220];
    Channel_004f27b0* channels; // +0x650
};
#pragma pack(pop)

#define DAT_00a96a8f GP4_GLOBAL(uint8_t, 0x00a96a8f)

// FUNCTION: GP4 0x004f27b0
int __fastcall FUN_004f27b0(Unknown_004f27b0* self, void* /*edx*/, int end, int index, int /*unused*/) {
    const int channel = index;
    // One block, in the original's stack order. Kinds 5, 7 and 8 leave id and slot unwritten.
    int first;
    int second;
    int& id = second;
    int& slot = first;
    int limit;
    gp4::thiscall_<0x004f2ad0, int>(self, self->channels[channel].table->records[self->variant], end,
                                    &slot, &index, &id, (uint8_t*)&end);
    int prevAmount;
    int prevSlot;
    int prevId;
    if (self->started[channel] == 0) {
        self->amounts[channel] = index;
        self->slots[channel] = slot;
        self->ids[channel] = id;
        self->started[channel] = 1;
        prevAmount = index;
        prevSlot = slot;
        prevId = id;
    } else {
        prevId = self->ids[channel];
        prevSlot = self->slots[channel];
        prevAmount = self->amounts[channel];
    }
    if (prevSlot == slot && prevId == id) {
        if (self->flags[channel] == 0 && (uint8_t)end == 0 && DAT_00a96a8f == 0) {
            gp4::thiscall_<0x004e4aa0, int>(self->queue, prevAmount, index, prevId, channel,
                                            self->kinds[channel], self->entries[channel].pos74);
        }
    } else {
        if (self->flags[channel] == 0) {
            if ((uint8_t)end == 0 && DAT_00a96a8f == 0) {
                gp4::thiscall_<0x004e4be0, int>(self->queue, prevAmount, prevId, index, id, channel,
                                                self->kinds[channel], self->entries[channel].pos74);
                goto done;
            }
            if ((uint8_t)end != 0) {
                if (prevId < 0xfa && DAT_00a96a8f == 0) {
                    limit = self->ranges[prevId].end;
                    if (prevAmount <= limit) {
                        gp4::thiscall_<0x004e4aa0, int>(self->queue, prevAmount, limit, prevId, channel,
                                                        self->kinds[channel],
                                                        self->entries[channel].pos68);
                    }
                } else {
                    limit = *(int32_t*)(self->extraRanges - 0x2700 + prevId * 0x28);
                    if (prevAmount <= limit && DAT_00a96a8f == 0) {
                        gp4::thiscall_<0x004e4aa0, int>(self->queue, prevAmount, limit, prevId, channel,
                                                        self->kinds[channel],
                                                        self->entries[channel].pos68);
                    }
                }
            }
        }
        if ((uint8_t)end == 0 && self->flags[channel] != 0 && DAT_00a96a8f == 0) {
            gp4::thiscall_<0x004e4aa0, int>(self->queue, 0, index, id, channel, self->kinds[channel],
                                            self->entries[channel].pos68);
        }
    }
done:
    self->amounts[channel] = index;
    self->slots[channel] = slot;
    self->ids[channel] = id;
    self->flags[channel] = (uint8_t)end;
    return 0;
}
GP4_IMPL(0x004f27b0, FUN_004f27b0,
         "thiscall(ptr[0x660]:{"
         "0xcc:ptr[0x20]:{4:ptr[0x400]:{0:i32[0..3], 4:i32[0..3], 8:i32[0..3], 0xc:i32[0..3], 0x3e8:i32[0..3], 0x3ec:i32[0..3], 0x3f0:i32[0..3], 0x3f4:i32[0..3]}, "
         "8:ptr[0x400]:{0:nptr[0x40]:i32[0..6], 4:nptr[0x40]:i32[0..6], 8:nptr[0x40]:i32[0..6], 0xc:nptr[0x40]:i32[0..6], "
         "0x3e8:nptr[0x40]:i32[0..6], 0x3ec:nptr[0x40]:i32[0..6], 0x3f0:nptr[0x40]:i32[0..6], 0x3f4:nptr[0x40]:i32[0..6]}, "
         "0xc:ptr[0x20]:{4:ptr[0x100]:bytes, 8:i32[0..40], 0xc:i32[0..40]}}, "
         "0xd0:ptr[0x10]:{0*4/4:u32{=0,1,2,3,0xfa,0xfb}}, "
         "0xd4:ptr[0x10]:{0*4/4:u32{=0,0,0,1}}, "
         "0xd8:ptr[0x10]:{0*4/4:i32[-50..400]}, "
         "0xdc:ptr[8]:{0*4/1:u8{=0,1}}, "
         "0xe0:ptr[8]:{0*4/1:u8{=0,1}}, "
         "0x18c:ptr[0x100]:{0x10*4/40:u32[0..400]}, "
         "0x190:ptr[0x2800]+0x2700:{0*4/40:u32[100..500], 0x2710*4/40:u32[0..400]}, "
         "0x214:ptr[8]:bytes, "
         "0x218:ptr[0x300]:bytes, "
         "0x21c:u32{=0,1}, "
         "0x650:ptr[0x100]:{0x1c*4/32:ptr[0x10]:{4:ptr[0xa0]:{0*2/80:u32{=0,1,2,3,4,5,7,8,13}, 4*2/80:i32[-50..50], "
         "8*2/80:i32[-100..400], 0x18*2/80:u32{=0,1,2,3}, 0x1c*2/80:ptr[0x44]+4:{0*16/4:u32[0..3]}}}}"
         "}, i32[-50..600], i32[0..3], i32) -> i32; "
         "gfields={0x00a96a8f:u8{=0,0,1}, 0x00aa1b30:u32{=1,2,3}, 0x00aa1b20:u32[0..4], 0x00a539c0:ptr[0x48]:{0x44:ptr[0x700]:bytes}}")
