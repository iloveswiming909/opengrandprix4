#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Stream_004d22a0 {
    uint32_t Vptr00;
    uint8_t Unknown04[0x18];
    void* Child1c;
    uint8_t Unknown20[0x18];
    uint16_t Word38;
    uint8_t Unknown3a;
    uint8_t Flag3b;
    uint8_t Unknown3c[0x18];
    uint16_t Id54;
    uint8_t Flag56;
};
struct Music_004d22a0 {
    uint8_t Unknown00[0x68];
    uint8_t Flag68;
    uint8_t Unknown69[3];
    Stream_004d22a0* Stream6c;
    uint8_t Drive70;
    uint8_t Unknown71[3];
    uint8_t* Sound74;
    uint8_t Track78;
    uint8_t Started79;
    uint8_t Unknown7a[2];
    int32_t Field7c;
    uint8_t Flag80;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d22a0
void __cdecl Music_AdvanceToNextTrackWhenFinished(gp4::Regs* r)
{
    gp4::Regs c = *r;
    Music_004d22a0* self = reinterpret_cast<Music_004d22a0*>(c.ecx);
    c.ecx = reinterpret_cast<uint32_t>(self->Stream6c);
    if (c.ecx == 0 || self->Flag68 != 1 || self->Flag80 != 0) {
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        return;
    }
    gp4::call_regs(0x005aaf70, c);
    if ((uint8_t)c.eax != 0) {
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        return;
    }
    c.ecx = reinterpret_cast<uint32_t>(self->Stream6c);
    uint16_t word = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self->Stream6c) + 0x38);
    c.edi = (c.edi & 0xffff0000u) | word;
    self->Flag68 = 0;
    gp4::call_regs(0x005ab3c0, c);
    c.ecx = reinterpret_cast<uint32_t>(self->Stream6c);
    self->Field7c = static_cast<int32_t>(c.eax);
    gp4::call_regs(0x005aa600, c);
    c.ecx = reinterpret_cast<uint32_t>(self->Stream6c);
    if (c.ecx != 0) {
        Stream_004d22a0* stream = reinterpret_cast<Stream_004d22a0*>(static_cast<uintptr_t>(c.ecx));
        const uint32_t* vt = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(stream->Vptr00));
        c.eax = stream->Vptr00;
        const uint32_t args[1] = {1u};
        gp4::call_regs_stdcall(vt[0], c, args);
    }
    uint8_t track = self->Track78;
    self->Stream6c = nullptr;
    track = static_cast<uint8_t>(track + 1);
    c.eax = (c.eax & 0xffffff00u) | track;
    self->Track78 = track;
    if (track >= 3) {
        self->Track78 = 0;
    }
    c.ecx = reinterpret_cast<uint32_t>(self);
    self->Field7c = 0;
    gp4::call_regs(0x004d2150, c);
    c.ecx = reinterpret_cast<uint32_t>(self->Stream6c);
    if (c.ecx != 0) {
        const uint32_t args[1] = {c.edi};
        gp4::call_regs_stdcall(0x005aad10, c, args);
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x004d22a0, Music_AdvanceToNextTrackWhenFinished, "regs(eax:u32, edx:u32, edi:u32, ecx:ptr[0x100]:{*bytes, 0x68:u8{=0,1}, 0x6c:nptr[0xb0]:{*bytes, 0:ptr[4]:{0:u32{=0x005a82b0}}, 0x1c:ptr[0x60]:{0*4/4:ptr[0x100]:{0x2c:u32{=0x005a82b0,0x005a8270}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}}, 0x20:ptr[0x48]:bytes, 0x4c:u32{=0,1}}, 0x38:u16{=0,1,2,0x2710}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,1,2}, 0x56:u8{=0,1}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0xa2:u16[0..0x3000]}, 0x70:u8, 0x74:ptr[0x240]:{0x238:ptr[8]:{0:ptr[0xc8]:{0x2c:u32{=0x005a82b0,0x005a8270}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}, 0x84:u32{=0x005a8350}, 0x8c:u32{=0x005a82a0}, 0x90:u32{=0x005a82a0}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}, 0xbc:u32{=0x005cb680}}}}, 0x78:u8{=0,1,2,3}, 0x7c:u32, 0x80:u8{=0,1}}) -> (eax); gfields={0x008339ae:u8{=3}}; allocfail=1; seed=25")
