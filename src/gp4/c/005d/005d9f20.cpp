#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005fa0cc GP4_GLOBAL(float, 0x005fa0cc)
#define DAT_005fab4c GP4_GLOBAL(float, 0x005fab4c)

#pragma pack(push, 1)
struct Unknown_005d9f20 {
    uint8_t Unknown00[8];
    IDirect3DVertexBuffer8* Vb08;
    uint8_t Unknown0c[0x24];
    uint8_t Flag30;
    uint8_t Unknown31[3];
    uint32_t Count34;
};
#pragma pack(pop)

// Locks the vertex buffer at +0x08 over the vertex range derived from the two
// scaled counts (ftol of count*arg*scale, via the original _ftol at 0x005daabc),
// writes the fill dword to +0xc of each 0x18-stride vertex, then unlocks.
// Callers read edx after the call: it is the _ftol high dword on the early
// exits and 0 after the modelled Lock/Unlock stubs; the __int64 return puts
// exactly those values in edx:eax.
// FUNCTION: GP4 0x005d9f20
int64_t __fastcall VertexBuffer_FillRange(Unknown_005d9f20* self, void* edx_in, float m0, float m1, int32_t fill) {
    if (self->Flag30 == 0)
        return static_cast<int64_t>(static_cast<uint64_t>(reinterpret_cast<uint32_t>(edx_in)) << 32);
    const uint32_t count = self->Count34;
    const gp4::x87::Ext n = gp4::x87::ext_i64(static_cast<int64_t>(count));
    gp4::Regs r = {};
    gp4::x87::set_in_st(r, 0, n * gp4::x87::ext_f32(m0) * gp4::x87::ext_f32(DAT_005fa0cc));
    r.st_in = 1;
    gp4::call_regs(0x005daabc, r);
    const int32_t i3 = static_cast<int32_t>(r.eax);
    gp4::x87::set_in_st(r, 0, n * gp4::x87::ext_f32(m1) * gp4::x87::ext_f32(DAT_005fab4c));
    r.st_in = 1;
    gp4::call_regs(0x005daabc, r);
    const int32_t i4 = static_cast<int32_t>(r.eax);
    const uint64_t hi_ftol = static_cast<uint64_t>(r.edx) << 32;
    const uint32_t off6 = static_cast<uint32_t>(i3) * 6;                    // edi
    const uint32_t span6 = 0u - off6 - static_cast<uint32_t>(i4) * 6;        // esi
    if (span6 == 0 || span6 > count * 3)
        return static_cast<int64_t>(hi_ftol | (static_cast<uint32_t>(i4) * 6));
    IDirect3DVertexBuffer8* vb = self->Vb08;
    if (vb == nullptr)
        return static_cast<int64_t>(hi_ftol);
    uint8_t* locked = nullptr;
    vb->Lock(off6 * 24, span6 * 24, &locked, 0);
    if (locked == nullptr)
        return 0;
    uint8_t* p = locked;
    uint32_t k = span6;
    do {
        *reinterpret_cast<int32_t*>(p + 0xc) = fill;
        p += 0x18;
    } while (--k != 0);
    return static_cast<int64_t>(static_cast<uint32_t>(vb->Unlock()));
}
GP4_IMPL(0x005d9f20, VertexBuffer_FillRange, "thiscall(ptr[0x40]:{0x8:nptr[16]:com=IDirect3DVertexBuffer8, 0x30:u8{=0,1}, 0x34:u32[0..8]}, f32{=-2.0,-1.0,-0.5,0.0,0.5,1.0,2.0}, f32{=-2.0,-1.0,-0.5,0.0,0.5,1.0,2.0}, i32) -> i32")
