#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Point_005c4260 { float X; float Y; Point_005c4260* Next08; };

struct Node_005c4260 {
    uint8_t Unknown00[0x630];
    Node_005c4260* Next630;
};

struct Unknown_005c4260 {
    uint32_t Color00;
    uint8_t Unknown04[4];
    Point_005c4260* Points08;
    Node_005c4260* Nodes0c;
    uint8_t Buffer10[0x2c];
    int32_t Count3c;
};
#pragma pack(pop)

// Maps the graph's data ranges to screen scale and offset, rebuilds the line buffer at +0x10 from the point list at
// +8 (when the count at +0x3c is positive) and draws every label node in the list at +0xc with the same transform.
// Callers read edx: it is the incoming edx, the first point's X bits or the last callee's edx, returned in the
// high half of the result.
// FUNCTION: GP4 0x005c4260
uint64_t __fastcall FUN_005c4260(Unknown_005c4260* self, uint32_t edx, int32_t a1, int32_t a2, float a3, float a4,
                                 int32_t a5, float a6, int32_t a7, float a8, float a9, float a10, float a11,
                                 float a12) {
    Point_005c4260* point = self->Points08;
    const float scaleX = a3 / ((a10 - a9) * a6);
    const float scaleY = -(a4 / ((a12 - a11) * a8));
    const float offX = -(a6 * a9 * scaleX);
    const float offY = a4 - a8 * a11 * scaleY;
    if (self->Count3c > 0) {
        gp4::thiscall_<0x005bca90, void>(self->Buffer10);
        gp4::thiscall_<0x005bc300, int32_t>(self->Buffer10, self->Count3c - 1, point->X * scaleX + offX,
                                            point->Y * scaleY + offY, self->Color00, 1);
        const float baseX = point->X;
        const float baseY = point->Y;
        edx = *(const uint32_t*)&point->X;
        point = point->Next08;
        for (int32_t i = 0; i < self->Count3c - 1; i++) {
            edx = (uint32_t)(gp4::thiscall_<0x005bc560, uint64_t>(self->Buffer10, (point->X + baseX) * scaleX,
                                                                  (point->Y - baseY) * scaleY, self->Color00) >> 32);
            point = point->Next08;
        }
    }
    for (Node_005c4260* node = self->Nodes0c; node != nullptr; node = node->Next630) {
        edx = (uint32_t)(gp4::thiscall_<0x005c3da0, uint64_t>(node, offX, offY, scaleX, scaleY,
                                                              GP4_ARRAY(const char, 0x009ed758)) >> 32);
    }
    return (uint64_t)edx << 32;
}
GP4_IMPL(0x005c4260, FUN_005c4260,
         "thiscall(ptr[0x48]:{*bytes, 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100], 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100], 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100], 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100]}}}}, 0xc:nptr[0x638]:{*bytes, 0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1c:u8{=0,1}, 0x40:u32{=0x005fa138}, 0xda:u8{=0,1}, 0x88:u32{=0,2,10}, 0x8c:u32{=0,2,10}, 0xe0:u32{=0}, 0xe4:u32{=0}, 0x108:u32{=0}, 0xc4:f32{=0,10.5,-3.0,100.0}, 0xc8:f32{=0,7.25,50.0}, 0xcc:f32{=1.0,20.0}, 0xd0:f32{=1.0,30.0}, 0x134:nptr[16]:com=IDirect3DVertexBuffer8, 0x13c:u32{=0}, 0x178:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x180:u32{=0,1,2,0x10000,0x10001}, 0x19c:u8{=0,1}, 0x1a4:f32, 0x1c4:f32{=1.0,0.5}, 0x1cc:i32{=1}, 0x1d0:i32[0..3], 0x1d4:i32[0..3], 0x1d8:u8{=0,1}, 0x1fc:f32, 0x608:nptr[0x100]:bytes, 0x60c:u32{=0,0,1}, 0x614:u32{=0,1}, 0x620:f32[-10..10], 0x624:f32[-10..10], 0x628:i32, 0x62d:u8{=0,0,1}, 0x630:u32{=0}}, 0x30:nptr[16]:com=IDirect3DVertexBuffer8, 0x3c:i32[-1..3]}, i32, i32, f32[-100..100], f32[-100..100], i32, f32{=1.0,2.5,-3.0}, i32, f32{=1.0,0.5,7.0}, f32[-100..0], f32[1..100], f32[-100..0], f32[1..100]) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048]}")
