#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_4dd7f0 {
    uint8_t Unknown00[0x48];
    uint8_t* Records48;     // 22 records of 0xa0
    uint8_t Unknown4c[0x58 - 0x4c];
    uint8_t* Block58;       // 0xcc bytes
    uint8_t Unknown5c[4];
    uint8_t* Block60;       // Count64 dwords
    uint32_t Count64;
    uint32_t Value68;
};
struct Entry_4dd7f0 {
    uint8_t Flags;
    uint32_t Value04;
    uint32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
    uint32_t Value14;
};
#pragma pack(pop)

struct Out_4dd7f0 {
    uint8_t Flags;
    uint32_t Value04;
    uint32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
    uint32_t Value14;
};

// The entry is copied whole, including its three never-written padding bytes.
struct Frame_4dd7f0 {
    const Unknown_4dd7f0* Self;
    Out_4dd7f0 Entry;
};

static __declspec(noinline) void __fastcall CopyEntry(uint8_t* dst, const Frame_4dd7f0* frame) {
    memcpy(dst, &frame->Entry, sizeof(Out_4dd7f0));
}

// The original leaves the zero-extended count in ecx, which its caller reads.
static __declspec(noinline) void __fastcall StoreCount(uint32_t count, uint8_t* out) {
    out[0x9c3f] = static_cast<uint8_t>(count);
}

// Serialises the pit/marshal crew state into the caller's buffer.
// FUNCTION: GP4 0x004dd7f0
void __fastcall FUN_004dd7f0(Unknown_4dd7f0* self, void* /*edx*/, uint8_t* out, int /*unused*/) {
    *reinterpret_cast<uint32_t*>(out) = self->Value68;
    *reinterpret_cast<uint32_t*>(out + 4) = self->Count64;
    memcpy(out + 8, self->Block58, 0xcc);
    memcpy(out + 0xd4, self->Block60, self->Count64 * 4);
    int at = self->Count64 * 4 + 0xd4;
    memcpy(out + at, GP4_ARRAY(uint8_t, 0x00a95590), 0x470);
    at += 0x470;
    uint8_t* dst = out + at;
    at += 0x4d0;
    for (uint8_t* src = GP4_ARRAY(uint8_t, 0x00a95db8); reinterpret_cast<int>(src) < 0x00a96288;
         src += 0x38, dst += 0x38) {
        memcpy(dst, src, 0x38);
    }
    memcpy(out + at, GP4_ARRAY(uint8_t, 0x00a95a10), 0xc0);
    at += 0xc0;
    memcpy(out + at, GP4_ARRAY(uint8_t, 0x00a95ba0), 0x210);
    at += 0x210;
    memcpy(out + at, GP4_ARRAY(uint8_t, 0x00a96288), 0x7f8);
    at += 0x7f8;
    memcpy(out + at, GP4_ARRAY(uint8_t, 0x00a94f70), 0x4ec);
    at += 0x4ec;
    memcpy(out + at, GP4_ARRAY(uint8_t, 0x00a95ad0), 0xcc);
    at += 0xcc;
    signed char count = GP4_GLOBAL(signed char, 0x00aa1b56);
    if (count > 0) {
        uint8_t* slot = out + at;
        for (int i = 0; i < 22; ++i) {
            Frame_4dd7f0 frame;
            frame.Self = self;
            Out_4dd7f0& entry = frame.Entry;
            entry.Flags = 0;
            const uint8_t* rec = frame.Self->Records48 + i * 0xa0;
            if (rec[0x84]) entry.Flags = 1;
            if (rec[0x85]) entry.Flags |= 2;
            if (rec[0x86]) entry.Flags |= 4;
            if (rec[0x90]) entry.Flags |= 8;
            if (rec[0x91]) entry.Flags |= 0x10;
            entry.Value04 = *reinterpret_cast<const uint32_t*>(rec + 0x94);
            entry.Value08 = *reinterpret_cast<const uint32_t*>(rec + 0x88);
            entry.Value0c = *reinterpret_cast<const uint32_t*>(rec + 0x8c);
            entry.Value10 = *reinterpret_cast<const uint32_t*>(rec + 0x98);
            entry.Value14 = *reinterpret_cast<const uint32_t*>(rec + 0x9c);
            CopyEntry(slot, &frame);
            slot += 0x18;
        }
        count = GP4_GLOBAL(signed char, 0x00aa1b56);
    }
    StoreCount(static_cast<uint8_t>(count), out);
}
GP4_IMPL(0x004dd7f0, FUN_004dd7f0, "thiscall(ptr[0x70]:{0x48:ptr[0xdc0]:bytes, 0x58:ptr[0xd0]:bytes, 0x60:ptr[0x108]:bytes, 0x64:u32[0..64], 0x68:u32}, ptr[0x9c40]:bytes, i32) -> void; gfields={0x00aa1b56:u8{0,1,22,0x80,0xff}, 0x00a95590*284/4:u32, 0x00a95db8*308/4:u32, 0x00a95a10*48/4:u32, 0x00a95ba0*132/4:u32, 0x00a96288*510/4:u32, 0x00a94f70*315/4:u32, 0x00a95ad0*51/4:u32}")
