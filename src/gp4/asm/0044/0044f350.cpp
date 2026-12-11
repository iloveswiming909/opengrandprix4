#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
struct Slot_0044f350 {
    uint32_t Unknown00;
    uint32_t Unknown04;
    uint32_t** Object08;
};
struct Unknown_0044f350 {
    uint8_t Unknown00[0xb80];
    uint32_t Count80;
    uint8_t Unknown84[0xc];
    Slot_0044f350* Slots90;
    uint8_t Unknown94[4];
    uint32_t Last98;
};
#pragma pack(pop)

// Looks up the object pointer stored at *handle among the slots (0xc bytes each, Count80 of them from Slots90, field
// +8). When found, clears *handle, releases the object through its vtable slot +8 (object pointer as the argument,
// the vtable pointer in ecx), clears the slot and remembers its index at +0xb98; returns the callee's eax. Returns -1
// when handle is null, *handle is 0, or nothing matches. Callers read eax, ecx, edx and the flags as left.
// FUNCTION: GP4 0x0044f350
void __cdecl FUN_0044f350(gp4::Regs* r, uint32_t** handle) {
    Unknown_0044f350* self = reinterpret_cast<Unknown_0044f350*>(r->ecx);
    r->eax = 0xffffffffu;
    if (handle == nullptr) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        return;
    }
    uint32_t** key = *reinterpret_cast<uint32_t***>(handle);
    if (key == nullptr) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        return;
    }
    const uint32_t count = self->Count80;
    if (count == 0) {
        r->edx = 0;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        return;
    }
    r->edx = count;
    uint32_t i = 0;
    while (i < count && reinterpret_cast<uint32_t**>(self->Slots90[i].Object08) != key) {
        i++;
    }
    if (i == count) {
        r->ecx = reinterpret_cast<uint32_t>(&self->Slots90[count - 1].Object08) + 0xc;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(count, count));
        return;
    }
    *reinterpret_cast<uint32_t*>(handle) = 0;
    const uint32_t scaled = i * 3u;
    const uint32_t shifted = scaled << 2;
    uint32_t shl = gp4::flags::szp(shifted, 32);
    shl |= (scaled >> 30) & 1u;
    shl |= ((((scaled << 1) ^ shifted) >> 31) & 1u) << 11;
    uint32_t** obj = self->Slots90[i].Object08;
    gp4::Regs c = *r;
    c.eflags = gp4::flags::merge(r->eflags, shl);
    c.eax = reinterpret_cast<uint32_t>(obj);
    c.ecx = reinterpret_cast<uint32_t>(*obj);
    const uint32_t args[1] = {c.eax};
    gp4::call_regs_stdcall((*obj)[2], c, args);
    self->Slots90[i].Object08 = nullptr;
    self->Last98 = i;
    c.edx = reinterpret_cast<uint32_t>(self->Slots90);
    *r = c;
}
GP4_IMPL(0x0044f350, FUN_0044f350, "regs(edx:u32, ecx:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}, arg0:nptr[8]:{0:u32{=0x00a80100,0x00a80200,0x00a80400,0}}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=4; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
