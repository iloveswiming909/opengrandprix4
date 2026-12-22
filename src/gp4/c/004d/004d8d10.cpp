#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d8d10 {
    uint8_t Unknown00[0xc];
    int32_t Count0c;
    uint8_t Unknown10[0x38];
    uint8_t* Entries48;
};
struct Unknown_004d8d10Entry {
    uint8_t Unknown00[0xa0];
};
#pragma pack(pop)

// Resets every 0xa0-byte entry of the table at +0x48 (Count0c entries).
// FUNCTION: GP4 0x004d8d10
int32_t __fastcall FUN_004d8d10(Unknown_004d8d10* self, void* /*edx*/) {
    int32_t count = self->Count0c;
    int32_t offset = 0;
    if (count > 0) {
        int32_t i = 0;
        do {
            i++;
            uint8_t* entry = self->Entries48 + offset;
            entry[0x00] = 0;
            entry[0x01] = 0;
            entry[0x02] = 0x3f;
            entry[0x03] = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x08) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x0c) = 0;
            entry[0x10] = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x14) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x18) = 2;
            entry[0x1c] = 0;
            entry[0x1d] = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x68) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x6c) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x70) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x74) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x78) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x7c) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x80) = 0;
            entry[0x84] = 0;
            entry[0x85] = 0;
            entry[0x86] = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x88) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x8c) = 0;
            entry[0x90] = 0;
            entry[0x91] = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x94) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x98) = 0;
            *reinterpret_cast<uint32_t*>(entry + 0x9c) = 0;
            offset += 0xa0;
        } while (i < count);
        return offset;
    }
    return count;
}
GP4_IMPL(0x004d8d10, FUN_004d8d10, "thiscall(ptr[0x100]:{0xc:u32[0..4], 0x48:ptr[0x280]:bytes}) -> i32")
