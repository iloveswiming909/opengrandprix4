#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef int (__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct Vec3_005a9dd0 { float X; float Y; float Z; };
struct Unknown_005a9dd0 {
    uint8_t Unknown00[0x36];
    uint16_t Capacity36;
    uint8_t Unknown38[0x18];
    uint16_t Count50;
    uint8_t Unknown52[2];
    uint16_t* Order54;
    uint8_t* Used58;
    uint8_t* Flag5c;
    Vec3_005a9dd0* VecA60;
    Vec3_005a9dd0* VecB64;
    float* ValueC68;
    float* ValueD6c;
};
#pragma pack(pop)

// Appends one entry to a deferred queue: stores the slot number in the order list, then fills the slot's flag byte,
// two vectors and two floats and marks it used. Prints a debug message and returns 1 when the queue is full.
// FUNCTION: GP4 0x005a9dd0
int __fastcall DeferredQueue_Append(Unknown_005a9dd0* self, void* /*edx*/, uint16_t slot, uint8_t flag, float ax, float ay,
                            float az, float bx, float by, float bz, float c, float d) {
    if (self->Count50 >= self->Capacity36) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ece3c));
        return 1;
    }
    self->Order54[self->Count50] = slot;
    self->Flag5c[slot] = flag;
    self->VecA60[slot].X = ax;
    self->VecA60[slot].Y = ay;
    self->VecA60[slot].Z = az;
    self->VecB64[slot].X = bx;
    self->VecB64[slot].Y = by;
    self->VecB64[slot].Z = bz;
    self->ValueC68[slot] = c;
    self->ValueD6c[slot] = d;
    self->Used58[slot] = 1;
    self->Count50 = (uint16_t)(self->Count50 + 1);
    return 0;
}
GP4_IMPL(0x005a9dd0, DeferredQueue_Append, "thiscall(ptr[0x80]:{0x36:u16[0..8], 0x50:u16[0..8], 0x54:ptr[0x40]:bytes, 0x58:ptr[0x40]:bytes, 0x5c:ptr[0x40]:bytes, 0x60:ptr[0x100]:f32, 0x64:ptr[0x100]:f32, 0x68:ptr[0x40]:f32, 0x6c:ptr[0x40]:f32}, u16[0..7], u8, f32, f32, f32, f32, f32, f32, f32, f32) -> i32")
