#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct OverlayVertex { float x; float y; float z; float rhw; uint32_t colour; float u; float v; };
struct OverlayRect { float u0; float v0; float u1; float v1; float u2; float v2; float u3; float v3; };
#pragma pack(pop)

static __declspec(noinline) void QueueState(void* device, int state, int value) {
    gp4::thiscall_<0x0044d290, int>(device, state, value);
}

// Appends a 3-digit number as textured quads (two triangles per digit), right digit first.
// FUNCTION: GP4 0x004c3850
void __fastcall CGP4TVOverlay_Add3DigitNumber(uint8_t* self, void* /*edx*/, float originX,
                                              float originY, uint32_t number) {
    using namespace gp4::x87;
    void** device = reinterpret_cast<void**>(self);
    gp4::thiscall_<0x0044d310, int>(*device, 0, 4, 2);
    gp4::thiscall_<0x0044d310, int>(*device, 0, 5, 2);
    gp4::thiscall_<0x0044d310, int>(*device, 0, 6, 0);
    QueueState(*device, 0x8d, 0);
    gp4::thiscall_<0x0044d310, int>(*device, 0, 1, 2);
    gp4::thiscall_<0x0044d310, int>(*device, 0, 2, 2);
    gp4::thiscall_<0x0044d310, int>(*device, 0, 3, 0);
    *(self + 0xe43) = 0;

    Ext width = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532bc)))) *
                ext_f32(*reinterpret_cast<float*>(self + 0x68)) * ext_f32(GP4_GLOBAL(float, 0x005f08fc));
    uint32_t colour = (*reinterpret_cast<uint32_t*>(self + 0xe44) << 24) | 0x0fffffff;
    float height = narrow_f32(
        ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532c0)))) *
        ext_f32(GP4_GLOBAL(float, 0x005f0978)));
    float top = narrow_f32(
        ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532b8)))) +
        ext_f32(originY));
    Ext left = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a532b4)))) +
               ext_f32(originX);
    Ext bottom = ext_f32(top) + ext_f32(height);

    OverlayVertex*& out = *reinterpret_cast<OverlayVertex**>(self + 0x64);
    int remaining = 3;
    do {
        uint32_t digit = number % 10;
        if (number != 0)
            number /= 10;
        OverlayRect* rect = reinterpret_cast<OverlayRect*>(self + 0x1630 + digit * 0x20);
        OverlayVertex vertex;
        vertex.z = 0.0f;
        vertex.rhw = 1.0f;
        vertex.colour = colour;

        vertex.x = narrow_f32(left);
        vertex.y = narrow_f32(bottom);
        vertex.u = narrow_f32(ext_f32(rect->u3));
        vertex.v = narrow_f32(ext_f32(rect->v3));
        *out = vertex;
        out++;

        vertex.x = narrow_f32(left);
        vertex.y = top;
        vertex.u = narrow_f32(ext_f32(rect->u0));
        vertex.v = narrow_f32(ext_f32(rect->v0));
        *out = vertex;
        out++;

        Ext right = left + width;
        vertex.x = narrow_f32(right);
        vertex.y = narrow_f32(bottom);
        vertex.u = narrow_f32(ext_f32(rect->u2));
        vertex.v = narrow_f32(ext_f32(rect->v2));
        *out = vertex;
        out++;

        vertex.x = narrow_f32(right);
        vertex.y = top;
        vertex.u = narrow_f32(ext_f32(rect->u1));
        vertex.v = narrow_f32(ext_f32(rect->v1));
        *out = vertex;
        out++;

        vertex.x = narrow_f32(right);
        vertex.y = narrow_f32(bottom);
        vertex.u = narrow_f32(ext_f32(rect->u2));
        vertex.v = narrow_f32(ext_f32(rect->v2));
        *out = vertex;
        out++;

        vertex.x = narrow_f32(left);
        vertex.y = top;
        vertex.u = narrow_f32(ext_f32(rect->u0));
        vertex.v = narrow_f32(ext_f32(rect->v0));
        *out = vertex;
        out++;

        left = left - width;
        *reinterpret_cast<int*>(self + 0xe48) += 2;
    } while (--remaining != 0);
}
GP4_IMPL(0x004c3850, CGP4TVOverlay_Add3DigitNumber,
         "thiscall(ptr[0x1778]:{*bytes, 0:ptr[0x2000]:{*bytes, 0x34*8/4:i32{=0,1,2}, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}, 0x64:ptr[0x200]:bytes, 0x68:f32{=1.0,0.5,0.3,1.7,3.0}, 0x1630*80/4:f32{=0.0,1.0,0.25,0.5,3.0,100.0,-7.3,0.1}}, f32{=0.0,1.0,0.3,640.0,17.25}, f32{=0.0,1.0,0.7,480.0,33.125}, u32) -> void; gfields={0x00a532b4:u32[0..2000], 0x00a532b8:u32[0..2000], 0x00a532bc:u32[0..2000], 0x00a532c0:u32[0..2000]}")
