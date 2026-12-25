#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct OverlayVertex { float x; float y; float z; float rhw; uint32_t colour; float u; float v; };
struct OverlayRect { float u0; float v0; float u1; float v1; float u2; float v2; float u3; float v3; };
#pragma pack(pop)

// The original reuses three of its argument slots for ratioX, baseX and baseY.
static __declspec(noinline) int DrawRect(uint8_t* self, float originX, float originY,
                                         float* scaleXSlot, float* scaleYSlot, int* indexSlot) {
    using namespace gp4::x87;
    float scaleX = *scaleXSlot;
    float scaleY = *scaleYSlot;
    int index = *indexSlot;
    OverlayRect* rect = reinterpret_cast<OverlayRect*>(self + 0x17b0 + index * 0x20);
    const float* left = reinterpret_cast<const float*>(self + 0x18d0);
    Ext width = ext_f32(*reinterpret_cast<float*>(self + 0x18d8)) - ext_f32(*left);
    Ext height = ext_f32(*reinterpret_cast<float*>(self + 0x18ec)) -
                 ext_f32(*reinterpret_cast<float*>(self + 0x18d4));
    OverlayVertex vertex;
    vertex.z = 0.0f;
    vertex.rhw = 1.0f;
    vertex.colour = (*reinterpret_cast<uint32_t*>(self + 0xe44) << 24) | 0x0fffffff;
    float ratioX = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) / width);
    float spanX = narrow_f32((ext_f32(rect->u1) - ext_f32(rect->u0)) * ext_f32(ratioX) * ext_f32(scaleX));
    Ext ratioY = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / height;
    float spanY = narrow_f32((ext_f32(rect->v3) - ext_f32(rect->v0)) * ratioY * ext_f32(scaleY));
    float baseX = narrow_f32((ext_f32(rect->u0) - ext_f32(*left)) * ext_f32(ratioX) * ext_f32(scaleX) +
                             ext_f32(originX));
    *(self + 0xe43) = 0;
    float baseY = narrow_f32((ext_f32(rect->v0) - ext_f32(*reinterpret_cast<float*>(self + 0x18d4))) *
                             ratioY * ext_f32(scaleY) + ext_f32(originY));
    Ext x0 = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532b8)))) +
             ext_f32(baseX);
    Ext y0 = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532b4)))) +
             ext_f32(baseY);
    Ext y1 = ext_f32(spanY) + y0;

    OverlayVertex*& out = *reinterpret_cast<OverlayVertex**>(self + 0x64);
    const float* extra = reinterpret_cast<const float*>(self + (index + 0xbe) * 0x20);

    vertex.x = narrow_f32(x0);
    vertex.y = narrow_f32(y1);
    vertex.u = rect->u3;
    vertex.v = rect->v3;
    *out = vertex;
    out++;

    vertex.x = narrow_f32(x0);
    vertex.y = narrow_f32(y0);
    vertex.u = rect->u0;
    vertex.v = rect->v0;
    Ext x1 = x0 + ext_f32(spanX);
    *out = vertex;
    out++;

    vertex.x = narrow_f32(x1);
    vertex.y = narrow_f32(y1);
    vertex.u = *extra;
    vertex.v = rect->v2;
    *out = vertex;
    out++;

    vertex.x = narrow_f32(x1);
    vertex.y = narrow_f32(y0);
    vertex.u = rect->u1;
    vertex.v = rect->v1;
    *out = vertex;
    out++;

    vertex.x = narrow_f32(x1);
    vertex.y = narrow_f32(y1);
    vertex.u = *extra;
    vertex.v = rect->v2;
    *out = vertex;
    out++;

    vertex.x = narrow_f32(x0);
    vertex.y = narrow_f32(y0);
    vertex.u = rect->u0;
    vertex.v = rect->v0;
    *out = vertex;
    out++;

    *reinterpret_cast<float*>(indexSlot) = ratioX;
    *scaleXSlot = baseX;
    *scaleYSlot = baseY;
    int count = *reinterpret_cast<int*>(self + 0xe48) + 2;
    *reinterpret_cast<int*>(self + 0xe48) = count;
    return count;
}

// FUNCTION: GP4 0x004c3c90
void __cdecl FUN_004c3c90(gp4::Regs* r, float originX, float originY, float scaleX, float scaleY,
                          int index) {
    r->ecx = static_cast<uint32_t>(DrawRect(reinterpret_cast<uint8_t*>(r->ecx), originX, originY,
                                            &scaleX, &scaleY, &index));
}
GP4_IMPL(0x004c3c90, FUN_004c3c90, "regs(ecx:ptr[0x18f8]:{*bytes, 0x64:ptr[0xc0]:bytes, 0x17b0*82/4:f32{=0.0,1.0,0.25,0.5,3.0,100.0,-7.3,0.1}}, arg0:f32{=0.0,1.0,0.3,640.0,17.25}, arg1:f32{=0.0,1.0,0.7,480.0,33.125}, arg2:f32{=1.0,0.5,1.3,800.0}, arg3:f32{=1.0,0.5,1.7,600.0}, arg4:i32{=1,2,3,4,5,6,7,8}) -> (ecx); pop=20; gfields={0x00a532b8:u32[0..2000], 0x00a532b4:u32[0..2000]}")
