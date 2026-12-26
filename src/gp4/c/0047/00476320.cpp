#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850_members.h>

#pragma pack(push, 1)
struct Unknown_00476320 {
    uint8_t Unknown00[0x14];
    CountedString Str14;
};
#pragma pack(pop)

// A counted string's data pointer is never null: the empty string lives at this global.
static uint8_t* DataOrEmpty(const CountedString* s) {
    if (s->data != nullptr) return s->data;
    return &GP4_GLOBAL(uint8_t, 0x005f07d4);
}

// Copies the counted string at this+0x14 into out: shares the buffer when its count byte allows,
// else reallocates and copies the bytes. When out is the string itself, makes it unique instead.
// FUNCTION: GP4 0x00476320
CountedString* __fastcall FUN_00476320(Unknown_00476320* self, void* /*edx*/, CountedString* out) {
    CountedString* src = &self->Str14;
    out->field_00 = src->field_00;
    out->data = nullptr;
    out->field_08 = 0;
    out->field_0c = 0;
    const uint32_t len = src->field_08;
    if (out == src) {
        gp4::Regs c{};
        c.ecx = reinterpret_cast<uint32_t>(out);
        c.eax = len;
        c.edx = 0;
        if (len != 0) {
            gp4::cdecl_<0x005ec3ec, int>();
        }
        gp4::call_regs(0x00475c10, c);
        const uint32_t tail = out->field_08 - len;
        c.eax = tail;
        if (tail != 0) {
            uint8_t* data = out->data;
            c.eax = reinterpret_cast<uint32_t>(data);
            c.ecx = reinterpret_cast<uint32_t>(data + len);
            c.edx = reinterpret_cast<uint32_t>(data + len + tail);
            const uint32_t moveArgs[3] = {c.eax, c.ecx, c.edx};
            gp4::call_regs_cdecl(0x005db480, c, moveArgs);
            const uint32_t newLen = out->field_08 - tail;
            c.ecx = reinterpret_cast<uint32_t>(out);
            const uint32_t resizeArgs[2] = {newLen, 0};
            gp4::call_regs_stdcall(0x00471f00, c, resizeArgs);
            if (static_cast<uint8_t>(c.eax) != 0) {
                c.ecx = reinterpret_cast<uint32_t>(out);
                const uint32_t setLenArgs[1] = {newLen};
                gp4::call_regs_stdcall(0x00471ee0, c, setLenArgs);
            }
        }
        c.ecx = reinterpret_cast<uint32_t>(out);
        gp4::call_regs(0x00475c10, c);
        return out;
    }
    uint8_t* from = DataOrEmpty(src);
    if (len != 0 && from[-1] < 0xfe) {
        gp4::Regs c{};
        c.ecx = reinterpret_cast<uint32_t>(out);
        c.eax = reinterpret_cast<uint32_t>(from);
        c.edx = 0;
        const uint32_t args[1] = {1};
        gp4::call_regs_stdcall(0x00471df0, c, args);
        out->data = DataOrEmpty(src);
        out->field_08 = src->field_08;
        out->field_0c = src->field_0c;
        out->data[-1] = static_cast<uint8_t>(out->data[-1] + 1);
        return out;
    }
    gp4::Regs c{};
    c.ecx = reinterpret_cast<uint32_t>(out);
    c.eax = (len != 0) ? reinterpret_cast<uint32_t>(from) : 0;
    c.edx = 0;
    const uint32_t args[2] = {len, 1};
    gp4::call_regs_stdcall(0x00471f00, c, args);
    if (static_cast<uint8_t>(c.eax) != 0) {
        const uint8_t* copyFrom = DataOrEmpty(src);
        uint8_t* dst = out->data;
        for (uint32_t i = 0; i < len; i++) dst[i] = copyFrom[i];
        out->field_08 = len;
        out->data[len] = 0;
    }
    return out;
}
GP4_IMPL(0x00476320, FUN_00476320, "thiscall(u32{=0x00a52000}, u32{=0x00a52014,0x00a52024}) -> i32; gfields={0x00a52018:nptr[0x80]+1:u8{=0,1,2,0xfe,0xff,0x10}, 0x00a5201c:u32[0..0x40], 0x00a52020:u32[0..0x40], 0x00a52028:nptr[0x80]+1:u8{=0,1,2,0xfe,0xff,0x10}, 0x00a5202c:u32[0..0x40], 0x00a52030:u32[0..0x40]}")
