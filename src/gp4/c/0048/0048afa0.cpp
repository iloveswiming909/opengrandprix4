#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0048afa0 {
    uint8_t Unknown000[0x334];
    float Matrix334[16];        // 4x4 transform: row 1 (+0x344) is the up axis, row 3 (+0x364) the position
    uint8_t Unknown374[0x4a38 - 0x374];
    float GroundHeight4a38;
    uint32_t Plane4a3c[4];      // ground plane: normal (3 floats) and distance
    uint8_t PlaneValid4a4c;
};
#pragma pack(pop)

typedef gp4::x87::Ext Ext;

// Builds the ground plane under the object's position: plane through the point (0, c, 0) of the object's
// frame (transformed by the D3DX thunk 0x0055bdef) with the object's up axis as normal, or the collision
// mesh triangle plane (0x009fb084..90) when the mesh is hit just below and the triangle faces up.
// eax is left over from the last instruction that wrote it (callers' liveness says it is read).
// FUNCTION: GP4 0x0048afa0
uint32_t __fastcall FUN_0048afa0(Unknown_0048afa0* self, void* /*edx*/) {
    using namespace gp4::x87;
    float* m = self->Matrix334;
    uint32_t* mi = reinterpret_cast<uint32_t*>(m);
    float pos[3];
    pos[0] = m[12];
    pos[1] = m[13];
    pos[2] = m[14];
    float height;
    uint32_t result;
    int hit = gp4::cdecl_<0x00453330, int>(pos[0], pos[1], pos[2], &height);
    if (hit == -1) {
        self->GroundHeight4a38 = pos[1];
        self->Plane4a3c[0] = mi[4];
        self->Plane4a3c[1] = mi[5];
        self->Plane4a3c[2] = mi[6];
    } else {
        self->GroundHeight4a38 = height;
        Ext diff = ext_f32(pos[1]) - ext_f32(height);
        self->Plane4a3c[0] = GP4_GLOBAL(uint32_t, 0x009fb084);
        self->Plane4a3c[1] = GP4_GLOBAL(uint32_t, 0x009fb088);
        self->Plane4a3c[2] = GP4_GLOBAL(uint32_t, 0x009fb08c);
        self->Plane4a3c[3] = GP4_GLOBAL(uint32_t, 0x009fb090);
        const uint16_t sw = fcom(diff, ext_f32(GP4_GLOBAL(float, 0x005f0974)));
        if ((sw & 0x0500u) != 0x0100u) {
            // eax: high half of &self->Plane4a3c under the fnstsw status word (PE sticky)
            result = (reinterpret_cast<uint32_t>(self->Plane4a3c) & 0xffff0000u) | sw;
            goto done;
        }
        const float* n = reinterpret_cast<const float*>(self->Plane4a3c);
        Ext dot = ext_f32(m[5]) * ext_f32(n[1]) + ext_f32(n[0]) * ext_f32(m[4]);
        dot = dot + ext_f32(m[6]) * ext_f32(n[2]);
        result = fcom(dot, ext_f32(GP4_GLOBAL(float, 0x00644bb8))) & 0x4100u;
        if (result != 0) goto done;
        if ((hit & 2) == 0) goto done;
        self->Plane4a3c[0] = mi[4];
        self->Plane4a3c[1] = mi[5];
        self->Plane4a3c[2] = mi[6];
    }
    {
        uint32_t c;
        if (GP4_GLOBAL(uint8_t*, 0x00a519e8) == 0 || *reinterpret_cast<int*>(GP4_GLOBAL(uint8_t*, 0x00a519e8) + 0x64) != 0) {
            c = 0xbf028f5cu;
        } else {
            c = 0xbf0ccccdu;
        }
        uint32_t v[3];
        v[0] = 0;
        v[1] = c;
        v[2] = 0;
        float* fv = reinterpret_cast<float*>(v);
        gp4::stdcall_<0x0055bdef, float*>(fv, fv, m);
        self->Plane4a3c[0] = mi[4];
        self->Plane4a3c[1] = mi[5];
        self->Plane4a3c[2] = mi[6];
        result = (hit == -1) ? mi[4] : mi[5];
        const float* n = reinterpret_cast<const float*>(self->Plane4a3c);
        Ext d = ext_f32(fv[0]) * ext_f32(n[0]) + ext_f32(n[2]) * ext_f32(fv[2]);
        d = d + ext_f32(fv[1]) * ext_f32(n[1]);
        reinterpret_cast<float*>(self->Plane4a3c)[3] = narrow_f32(fchs(d));
    }
done:
    self->PlaneValid4a4c = 1;
    return result;
}
GP4_IMPL(0x0048afa0, FUN_0048afa0, "thiscall(ptr[0x4a58]:{*bytes, 0x334*12/4:f32[-1..1], 0x344:f32{=0.0,0.01}, 0x348:f32{=1.0,0.99,0.5,-1.0}, 0x34c:f32{=0.0,-0.01},0x364:f32[-41000..41000], 0x368:f32[-3..3], 0x36c:f32[-41000..41000], 0x370:f32{=1.0}}) -> u32; globals=layout=mesh_00453330; gfields={0x00a519e8:nptr[0x68]:{0x64:u32{=0,1}}, 0x009fb0bc:ptr[48]:{0*2/24:u16[0..2], 2*2/24:u16[0..2], 4*2/24:u16[0..2], 6*2/24:u16{=2,4,8,7,0xffff}, 8*2/24:f32{=0.0,0.00001,-0.00001}, 0xc*2/24:u32{0x3f000000,0x3f400000,0x3f800000}, 0x10*2/24:f32{=0.0,0.00001,-0.00001}, 0x14*2/24:f32{=0.0,-1.0,1.0,-2.0,2.0}}, 0x009fb2d0:u32{=0}}")
