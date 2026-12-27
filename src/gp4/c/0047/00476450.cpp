#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>

#pragma pack(push, 1)
struct Unknown_00476450 {
    uint8_t Unknown00[0x10];
    uint32_t Index10;
    uint8_t Unknown14[0x10];
    CountedString Strings24[2];
};
#pragma pack(pop)

// Copies the counted string selected by Index10 into out. The destination is cleared before the
// source length is read, so self-assignment takes the original's in-place erase path.
// FUNCTION: GP4 0x00476450
CountedString* __fastcall FUN_00476450(Unknown_00476450* self, void* /*edx*/, CountedString* out) {
    CountedString* src = &self->Strings24[self->Index10];
    const uint8_t flags = src->field_00;
    out->data = nullptr;
    out->field_00 = flags;
    out->field_08 = 0;
    out->field_0c = 0;
    const uint32_t len = src->field_08;

    if (out == src) {
        uint32_t cut = 0xffffffffu;
        if (len > 0) {
            gp4::cdecl_<0x005ec3ec, void>();
        }
        gp4::thiscall_<0x00475c10, int>(out);
        uint32_t tail = out->field_08 - len;
        if (tail < cut) {
            cut = tail;
        }
        if (cut != 0) {
            uint8_t* at = out->data + len;
            gp4::cdecl_<0x005db480, void>(at, at + cut, tail - cut);
            const uint32_t newLen = out->field_08 - cut;
            if (gp4::thiscall_<0x00471f00, uint8_t>(out, newLen, 0)) {
                gp4::thiscall_<0x00471ee0, int>(out, newLen);
            }
        }
        gp4::thiscall_<0x00475c10, int>(out);
        return out;
    }

    if (len != 0) {
        uint8_t* shared = src->data;
        if (shared == nullptr) {
            shared = &GP4_GLOBAL(uint8_t, 0x005f07d4);
        }
        if (shared[-1] < 0xfe) {
            gp4::thiscall_<0x00471df0, int>(out, 1);
            shared = src->data;
            if (shared == nullptr) {
                shared = &GP4_GLOBAL(uint8_t, 0x005f07d4);
            }
            out->data = shared;
            out->field_08 = src->field_08;
            out->field_0c = src->field_0c;
            shared[-1] = static_cast<uint8_t>(shared[-1] + 1);
            return out;
        }
    }

    if (gp4::thiscall_<0x00471f00, uint8_t>(out, len, 1)) {
        const uint8_t* from = src->data;
        if (from == nullptr) {
            from = &GP4_GLOBAL(uint8_t, 0x005f07d4);
        }
        uint8_t* to = out->data;
        for (uint32_t n = len >> 2; n != 0; --n) {
            *reinterpret_cast<uint32_t*>(to) = *reinterpret_cast<const uint32_t*>(from);
            to += 4;
            from += 4;
        }
        for (uint32_t n = len & 3; n != 0; --n) {
            *to++ = *from++;
        }
        out->field_08 = len;
        out->data[len] = 0;
    }
    return out;
}
GP4_IMPL(0x00476450, FUN_00476450, "thiscall(u32{=0x00a52000}, u32{=0x00a52024,0x00a52034,0x00a52080}) -> i32; gfields={0x00a52010:u32{=0,1}, 0x00a52024:u8{=0,1}, 0x00a52028:nptr[0x100]+1:u8{=0,1,2,0xff,0x10}, 0x00a5202c:u32{=0,1,2,3,4,5,0x10,0x20}, 0x00a52030:u32{=0,1,2,4,5,0x10,0x20,0x30}, 0x00a52034:u8{=0,1}, 0x00a52038:nptr[0x100]+1:u8{=0,1,2,0xff,0x10}, 0x00a5203c:u32{=0,1,2,3,4,5,0x10,0x20}, 0x00a52040:u32{=0,1,2,4,5,0x10,0x20,0x30}, 0x00a52084:nptr[0x100]+1:u8{=0,1,2,0xff,0x10}, 0x00a52088:u32{=0,1,2,3,4,5,0x10,0x20}, 0x00a5208c:u32{=0,1,2,4,5,0x10,0x20,0x30}}")
