#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044cbe0 {
    uint8_t Unknown00[0x8c];
    int32_t Value8c;
    uint8_t Unknown90[0x3ba];
    int8_t Flags44a;
    uint8_t Unknown44b[0x109];
    int32_t Mode554;
    uint8_t Unknown558[0x14];
    uint8_t Flag56c;
    uint8_t Flag56d;
    uint8_t Unknown56e[0x1c];
    uint8_t Slot58a;
    uint8_t Unknown58b[0xe9];
    struct {
        int32_t Value;
        uint8_t Cmd;
        uint8_t Pad[3];
    } Queue674[256];
    uint8_t QueueCount;
};
#pragma pack(pop)

// Queues command 0x16 with a value derived from Mode554 (3: 2, else 1 if its flag is clear;
// 2: 3, else 1), or updates the queued value if slot 0x58a already holds an entry.
// FUNCTION: GP4 0x0044cbe0
int32_t __fastcall FUN_0044cbe0(Unknown_0044cbe0* self, void* /*edx*/) {
    int32_t value;
    uint8_t flag;
    if (self->Mode554 == 3) {
        flag = self->Flag56c;
        value = 2;
    } else if (self->Mode554 == 2) {
        flag = self->Flag56d;
        value = 3;
    } else {
        return 0;
    }
    if (flag == 0) {
        value = 1;
    }
    if (self->Slot58a == 0xff) {
        if (self->Flags44a < 0 || self->Value8c != value) {
            self->Slot58a = self->QueueCount;
            self->Queue674[self->QueueCount].Cmd = 0x16;
            self->Queue674[self->QueueCount].Value = value;
            self->QueueCount = self->QueueCount + 1;
        }
    } else {
        self->Queue674[self->Slot58a].Value = value;
    }
    return 0;
}
GP4_IMPL(0x0044cbe0, FUN_0044cbe0, "thiscall(ptr[0xe80]:{0*0xe80/1:u8, 0x8c:u32[0..4], 0x554:u32[1..4], 0x56c:u8{0,1}, 0x56d:u8{0,1}, 0x58a:u8{0,1,0x80,0xff,0xff}}) -> i32")
