#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_wVec_OutYawAngle GP4_GLOBAL(uint16_t, 0x0089120a)
#define g_wVec_OutPitchAngle GP4_GLOBAL(uint16_t, 0x0089120c)

// Table value for an angle (16-bit abs, byte offset into the sine table).
static int32_t tableAt(uint16_t angle) {
    if (static_cast<int16_t>(angle) < 0) {
        angle = static_cast<uint16_t>(-angle);
    }
    const uint32_t byteOffset = (angle >> 2) & 0xfffeu;
    return *reinterpret_cast<const int16_t*>(0x007c5c5cu + byteOffset);
}

// Pitch/yaw of a signed-byte vector (x,y,z at edx): stores two 16-bit results at 0x89120a/c and
// returns in eax (high byte of the first result in al, ah from the second call).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_wVec_OutPitchAngle, g_wVec_OutYawAngle.
// FUNCTION: GP4 0x0050aa00
void __cdecl Vec_CalcYawPitchOfByteVec_EDX_RetAL_AH(gp4::Regs* r) {
    const int8_t* v = reinterpret_cast<const int8_t*>(r->edx);
    const int16_t cx = static_cast<int16_t>(v[1]);
    const int16_t bx = static_cast<int16_t>(v[2]);
    const int16_t di = static_cast<int16_t>(v[0]);
    gp4::Regs c = *r;
    c.eax = static_cast<uint32_t>(static_cast<int32_t>(di));
    c.edx = static_cast<uint32_t>(static_cast<int32_t>(bx));
    gp4::call_regs(0x00401315, c);
    uint16_t ax = static_cast<uint16_t>(c.eax);
    g_wVec_OutYawAngle = ax;
    if (static_cast<int16_t>(ax) < 0) ax = static_cast<uint16_t>(-ax);
    if (ax >= 0x4000) ax = static_cast<uint16_t>(0x8000 - ax);
    int16_t dx;
    uint16_t out;
    if (ax < 0x2000) {
        const int32_t p = tableAt(ax) * cx;
        out = static_cast<uint16_t>(static_cast<uint32_t>(p) >> 14);
        dx = bx;
    } else {
        const int32_t p = tableAt(static_cast<uint16_t>(0x4000 - ax)) * cx;
        out = static_cast<uint16_t>(static_cast<uint32_t>(p) >> 14);
        dx = di;
    }
    if (dx < 0) dx = static_cast<int16_t>(-dx);
    gp4::Regs c2 = *r;
    c2.eax = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(out)));
    c2.edx = static_cast<uint32_t>(static_cast<int32_t>(dx));
    gp4::call_regs(0x00401315, c2);
    g_wVec_OutPitchAngle = static_cast<uint16_t>(c2.eax);
    r->eax = (c2.eax & 0xff00u) | ((static_cast<uint32_t>(g_wVec_OutYawAngle) >> 8) & 0xffu);
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
}
GP4_IMPL(0x0050aa00, Vec_CalcYawPitchOfByteVec_EDX_RetAL_AH, "regs(edx:ptr[0x10]:bytes) -> (eax, edx)")
