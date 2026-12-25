#include <gp4/gp4.h>

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);

#pragma pack(push, 1)
struct Unknown_004dd9c0 {
    uint8_t Unknown00[0x48];
    uint8_t* Records48;
    uint8_t Unknown4c[0x0c];
    void* Buffer58;
    uint8_t Unknown5c[4];
    void* Buffer60;
    uint32_t Count64;
    uint32_t Value68;
};
struct Packed_004dd9c0 {
    uint8_t Flags;
    uint8_t Pad[3];
    int32_t Value04;
    float Value08;
    float Value0c;
    float Value10;
    float Value14;
};
struct Block38_004dd9c0 { uint32_t d[14]; };
#pragma pack(pop)

// Restores a snapshot block: copies the marshal/recovery crew state into the globals and
// unpacks 22 per-car records into this->Records48 (stride 0xa0).
// FUNCTION: GP4 0x004dd9c0
void __fastcall FUN_004dd9c0(Unknown_004dd9c0* self, void* /*edx*/, const uint8_t* src, int32_t /*unused*/) {
    GP4_GLOBAL(int8_t, 0x00aa1b56) = static_cast<int8_t>(src[0x9c3f]);
    self->Value68 = *reinterpret_cast<const uint32_t*>(src);
    self->Count64 = *reinterpret_cast<const uint32_t*>(src + 4);
    memcpy(self->Buffer58, src + 8, 0xcc);
    memcpy(self->Buffer60, src + 0xd4, self->Count64 * 4);
    uint32_t offset = self->Count64 * 4 + 0xd4;
    memcpy(GP4_ARRAY(uint32_t, 0x00a95590), src + offset, 0x470);
    offset += 0x470;
    const Block38_004dd9c0* from = reinterpret_cast<const Block38_004dd9c0*>(src + offset);
    offset += 0x4d0;
    Block38_004dd9c0* to = GP4_ARRAY(Block38_004dd9c0, 0x00a95db8);
    for (int k = 0; k < 22; k++) to[k] = from[k];
    memcpy(GP4_ARRAY(uint32_t, 0x00a95a10), src + offset, 0xc0);
    offset += 0xc0;
    memcpy(GP4_ARRAY(uint32_t, 0x00a95ba0), src + offset, 0x210);
    offset += 0x210;
    memcpy(GP4_ARRAY(uint32_t, 0x00a96288), src + offset, 0x7f8);
    offset += 0x7f8;
    memcpy(GP4_ARRAY(uint32_t, 0x00a94f70), src + offset, 0x4ec);
    offset += 0x4ec;
    memcpy(GP4_ARRAY(uint32_t, 0x00a95ad0), src + offset, 0xcc);
    offset += 0xcc;
    if (GP4_GLOBAL(int8_t, 0x00aa1b56) > 0) {
        const uint8_t* rec = src + offset;
        for (int i = 0; i < 22; i++) {
            Packed_004dd9c0 p = *reinterpret_cast<const Packed_004dd9c0*>(rec);
            rec += sizeof(Packed_004dd9c0);
            self->Records48[i * 0xa0 + 0x84] = 0;
            self->Records48[i * 0xa0 + 0x85] = 0;
            self->Records48[i * 0xa0 + 0x86] = 0;
            self->Records48[i * 0xa0 + 0x90] = 0;
            self->Records48[i * 0xa0 + 0x91] = 0;
            if (p.Flags & 1) self->Records48[i * 0xa0 + 0x84] = 1;
            if (p.Flags & 2) self->Records48[i * 0xa0 + 0x85] = 1;
            if (p.Flags & 4) self->Records48[i * 0xa0 + 0x86] = 1;
            if (p.Flags & 8) self->Records48[i * 0xa0 + 0x90] = 1;
            if (p.Flags & 0x10) self->Records48[i * 0xa0 + 0x91] = 1;
            *reinterpret_cast<int32_t*>(self->Records48 + i * 0xa0 + 0x94) = p.Value04;
            *reinterpret_cast<float*>(self->Records48 + i * 0xa0 + 0x88) = p.Value08;
            *reinterpret_cast<float*>(self->Records48 + i * 0xa0 + 0x8c) = p.Value0c;
            *reinterpret_cast<float*>(self->Records48 + i * 0xa0 + 0x98) = p.Value10;
            *reinterpret_cast<float*>(self->Records48 + i * 0xa0 + 0x9c) = p.Value14;
        }
    }
}
GP4_IMPL(0x004dd9c0, FUN_004dd9c0, "thiscall(ptr[0x70]:{0x48:ptr[0xe00]:bytes, 0x58:ptr[0x100]:bytes, 0x60:ptr[0x100]:bytes}, ptr[0x9c40]:{*bytes, 4:u32[0..64], 0x9c3f:u8{=0,1,22,0x80}}, i32) -> void")
