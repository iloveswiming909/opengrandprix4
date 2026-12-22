#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004703a0 {
    uint8_t Unknown00[0xa24];
    uint8_t Flag0a24;
    uint8_t Pad0a25;
    uint8_t Flag0a26;
    uint8_t Flag0a27;
    uint8_t Digits0a28[10];
    uint8_t Flag0a32;
    uint8_t Digits0a33[10];
    uint8_t Flag0a3d;
    uint8_t Digits0a3e[10];
    uint8_t Flag0a48;
    uint8_t Unknown0a49[0xc24 - 0xa49];
    int32_t Field0c24;
    int32_t Field0c28;
    int32_t Field0c2c;
    int32_t Field0c30;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004703a0
int32_t __fastcall FUN_004703a0(Unknown_004703a0* self, void* /*edx*/, int32_t param2, int32_t param3, int32_t param4, int32_t param5) {
    self->Field0c24 = param2;
    self->Field0c28 = param3;
    self->Field0c2c = param4;
    self->Field0c30 = param5;
    uint8_t* flags = reinterpret_cast<uint8_t*>(self) + 0xa26;
    for (int i = 0; i < 0x23; ++i) {
        flags[i] = 0;
    }
    uint32_t result = static_cast<uint32_t>(param2);
    if (param2 != -1) {
        uint8_t c2 = static_cast<uint8_t>(param2);
        uint8_t c3 = static_cast<uint8_t>(param3);
        uint8_t c4 = static_cast<uint8_t>(param4);
        uint8_t c5 = static_cast<uint8_t>(param5);
        if (c2 == 0x2d) {
            self->Flag0a27 = 1;
        }
        if (c3 == 0x2d) {
            self->Flag0a32 = 1;
        }
        if (c4 == 0x2d) {
            self->Flag0a3d = 1;
        }
        if (c5 == 0x2d) {
            self->Flag0a48 = 1;
        }
        if (c2 != 0x20 && c2 != 0x2d) {
            self->Flag0a24 = 1;
        }
        if (c3 != 0x20 && c3 != 0x2d) {
            int32_t dividend = static_cast<int32_t>(static_cast<uint32_t>(self->Field0c28) - 0x30u);
            result = static_cast<uint32_t>(dividend / 10);
            self->Digits0a28[dividend % 10] = 1;
        }
        result = (result & 0xffffff00u) | c4;
        if (c4 != 0x20 && c4 != 0x2d) {
            int32_t dividend = static_cast<int32_t>(static_cast<uint32_t>(self->Field0c2c) - 0x30u);
            result = static_cast<uint32_t>(dividend / 10);
            self->Digits0a33[dividend % 10] = 1;
        }
        result = (result & 0xffffff00u) | c5;
        if (c5 != 0x20 && c5 != 0x2d) {
            int32_t dividend = static_cast<int32_t>(static_cast<uint32_t>(self->Field0c30) - 0x30u);
            result = static_cast<uint32_t>(dividend / 10);
            self->Digits0a3e[dividend % 10] = 1;
        }
        self->Flag0a26 = 1;
    }
    return static_cast<int32_t>(result);
}
GP4_IMPL(0x004703a0, FUN_004703a0, "thiscall(ptr[0xc40]:bytes, i32{=0xffffffff,0x20,0x2d,0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x41}, i32{=0x20,0x2d,0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x41}, i32{=0x20,0x2d,0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x41}, i32{=0x20,0x2d,0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x41}) -> i32")
