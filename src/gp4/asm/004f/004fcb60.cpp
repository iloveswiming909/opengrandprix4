#include <gp4/gp4.h>
#include <gp4/x87.h>

union FloatBits_004fcb60 {
    float f;
    uint32_t u;
};
union DoubleBits_004fcb60 {
    double d;
    uint32_t u[2];
};

// Drops a point (x, y, z) onto the collision mesh below it: repeatedly queries the mesh, steps the
// height down by DAT_005f04d8 until the hit height equals DAT_005f0aec (or the query fails or the
// helper 0x005dde06 reports nonzero). Writes the last hit id to *hitId and leaves the height in st0;
// the callers also read the leftover ecx.
// FUNCTION: GP4 0x004fcb60
void __cdecl FUN_004fcb60(gp4::Regs* r, uint32_t x, uint32_t y, uint32_t z, int32_t* hitId) {
    FloatBits_004fcb60 hit;     // local_1c: distance returned by the mesh query
    FloatBits_004fcb60 result;  // local_18: last accepted hit
    hit.f = 10000.0f;
    result.f = -10000.0f;
    int32_t last = -1;
    *hitId = -1;
    uint32_t ecx = r->ecx;
    for (;;) {
        const uint32_t qargs[4] = {x, y, z, reinterpret_cast<uint32_t>(&hit)};
        gp4::Regs q = *r;
        q.st_in = 0;
        q.st_out = 0;
        gp4::call_regs_cdecl(0x00453330, q, qargs);
        int32_t id = static_cast<int32_t>(q.eax);
        *hitId = id;
        ecx = q.ecx;
        if (id == -1) break;
        DoubleBits_004fcb60 d;
        d.d = static_cast<double>(hit.f);
        const uint32_t dargs[2] = {d.u[0], d.u[1]};
        gp4::Regs c = *r;
        c.st_in = 0;
        c.st_out = 0;
        gp4::call_regs_cdecl(0x005dde06, c, dargs);
        ecx = c.ecx;
        if (c.eax != 0) {
            *hitId = -1;
            break;
        }
        FloatBits_004fcb60 ny;
        ny.f = gp4::x87::narrow_f32(gp4::x87::ext_f32(hit.f) - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04d8)));
        ecx = hit.u;
        last = *hitId;
        result.f = hit.f;
        y = ny.u;
        if (hit.f == GP4_GLOBAL(float, 0x005f0aec)) {
            *hitId = last;
            r->ecx = ecx;
            r->st[0] = static_cast<double>(result.f);
            return;
        }
    }
    *hitId = last;
    r->ecx = ecx;
    r->st[0] = static_cast<double>(result.f);
}
GP4_IMPL(0x004fcb60, FUN_004fcb60, "regs(arg0:f32[-1000..1000], arg1:f32[-1000..1000], arg2:f32[-1000..1000], arg3:ptr[4]) -> (st0, ecx); pop=16; model=0x453330")
