#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044cb50 {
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

// Queues command 0x16 with the value derived from Mode554 (1 when the mode's flag is clear), or updates the queued value if
// slot 0x58a already holds an entry.
// FUNCTION: GP4 0x0044cb50
int32_t __fastcall FUN_0044cb50(Unknown_0044cb50* self, void* /*edx*/) {
    int32_t value = self->Mode554;
    uint8_t flag;
    if (value == 2) {
        flag = self->Flag56c;
    } else if (value == 3) {
        flag = self->Flag56d;
    } else {
        goto have_value;
    }
    if (flag == 0) {
        value = 1;
    }
have_value:
    if (self->Slot58a == 0xff) {
        if (self->Flags44a < 0 || self->Value8c != value) {
            self->Slot58a = self->QueueCount;
            self->Queue674[self->QueueCount].Cmd = 0x16;
            self->Queue674[self->QueueCount].Value = value;
            self->QueueCount = (uint8_t)(self->QueueCount + 1);
        }
    } else {
        self->Queue674[self->Slot58a].Value = value;
    }
    return 0;
}
GP4_IMPL(0x0044cb50, FUN_0044cb50, "thiscall(ptr[0xe80]:{0x8c:i32{=0,1,2,3}, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x58a:u8{=0xff,0xff,3}, 0xe74:u8[0..200]}) -> i32")
