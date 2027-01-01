#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00475a60 {
    uint8_t Unknown00;
    uint8_t Pad01[3];
    uint8_t* Data04;  // refcount byte lives at Data04[-1]
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

// Assigns to a counted string the substring [pos, pos+count) of src (clamped), unsharing or growing first.
// FUNCTION: GP4 0x00475a60
Unknown_00475a60* __fastcall FUN_00475a60(Unknown_00475a60* self, void* /*edx*/, const Unknown_00475a60* src, uint32_t pos, uint32_t count) {
    if (src->Length08 < pos) {
        gp4::cdecl_<0x005ec3ec, int>();
    }
    uint32_t avail = src->Length08 - pos;
    if (avail < count) count = avail;
    if (!(0xffffffffu - self->Length08 > count)) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    if (count == 0) return self;
    uint32_t newLen = self->Length08 + count;
    if (newLen > 0xfffffffdu) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    uint8_t* data = self->Data04;
    if (data == nullptr || data[-1] == 0 || data[-1] == 0xff) {
        if (newLen == 0) {
            if (data == nullptr) return self;
            self->Length08 = 0;
            data[0] = 0;
            return self;
        }
        if (!(self->Capacity0c >= newLen)) {
            gp4::thiscall_<0x00472030, int>(self, newLen);
        }
    } else {
        if (newLen == 0) {
            uint8_t rc = static_cast<uint8_t>(data[-1] - 1);
            data[-1] = rc;
            gp4::Regs r{};
            r.ecx = reinterpret_cast<uint32_t>(self);
            r.eax = reinterpret_cast<uint32_t>(data);
            r.edx = self->Length08;
            const uint32_t args[1] = {0};
            gp4::call_regs_stdcall(0x00471df0, r, args);
            return self;
        }
        gp4::thiscall_<0x00472030, int>(self, newLen);
    }
    const uint8_t* from = src->Data04;
    if (from == nullptr) from = &GP4_GLOBAL(uint8_t, 0x005f07d4);
    from += pos;
    uint8_t* dst = self->Data04 + self->Length08;
    for (uint32_t i = 0; i < count; i++) dst[i] = from[i];
    self->Length08 = newLen;
    self->Data04[newLen] = 0;
    return self;
}
GP4_IMPL(0x00475a60, FUN_00475a60, "thiscall(ptr[0x20]:{4:nptr[0x100]+1:u8{=0,1,2,0xff,0x10}, 8:u32{=0,1,2,5,0x10,0x20,0x30,0xfffffffd}, 0xc:u32[0..0x30]}, ptr[0x20]:{4:nptr[0x100]:bytes, 8:u32[0..0x30]}, u32[0..0x32], u32{=0,1,5,0x10,0x20,0xffffffff}) -> i32; env=throw; corr={arg0+8:const_if_zero[arg0+4,0], arg0+0xc:const_if_zero[arg0+4,0]}")
