#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ddc00 {
    uint8_t Unknown00[0xc];
    int Value0c;
    uint8_t Unknown10[0x50];
    uint32_t* Stream60;
    int Length64;
};
#pragma pack(pop)

// Walks a stream of variable-length dword records up to the given time. Returns the time of the
// last record (type other than 0x17) with the given id, and through `next` the index after it.
// `missing` is set when the returned time differs from the requested one.
// FUNCTION: GP4 0x004ddc00
uint32_t __fastcall FUN_004ddc00(Unknown_004ddc00* self, void* /*edx*/, uint32_t time, uint32_t id,
                                 uint8_t* missing, int* next) {
    uint8_t found = 0;
    int index = 0;
    *next = 0;
    *missing = 0;
    uint32_t result = 0;
    if (self->Length64 > 0) {
        do {
            uint32_t* stream = self->Stream60;
            uint32_t stamp = stream[index + 1];
            if (stamp > time)
                break;
            int type = stream[index];
            if (id == *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(&stream[index]) + 0xa) &&
                type != 0x17) {
                result = stamp;
                found = 1;
            }
            switch (type) {
            case 0x15:
                index += (self->Value0c + 1) * 3;
                break;
            case 0x17:
                index += stream[index + 4] * 2 + 5;
                break;
            default:
                index += GP4_ARRAY(int, 0x00661e78)[type];
                if (GP4_GLOBAL(signed char, 0x00aa1b56) > 0 && (type == 3 || type == 1))
                    index++;
                break;
            }
            if (found) {
                *next = index;
                found = 0;
            }
        } while (index < self->Length64);
    }
    if (result != time)
        *missing = 1;
    return result;
}
GP4_IMPL(0x004ddc00, FUN_004ddc00, "thiscall(ptr[0x80]:{0xc:u32[0..3], 0x60:ptr[0x800]:{0*512/4:u32{=1,2,3,0x15,0x17}}, 0x64:i32[0..40]}, u32[0..0x18], u32[0..1], ptr[8]:bytes, ptr[8]:bytes) -> i32; gfields={0x00aa1b56:u8{=0,1,0xff}}")
