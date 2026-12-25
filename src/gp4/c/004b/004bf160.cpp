#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004bf160_Vertex {  // 0x1c bytes
    float X;
    float Y;
    float Z;
    float Rhw;
    uint32_t Color;
    float U;
    float V;
};
struct Unknown_004bf160 {
    uint8_t* Device;                    // +0
    uint8_t Unknown04[0x20];
    int32_t Texture24;                  // +0x24
    int32_t Texture28;                  // +0x28
    uint8_t Unknown2c[0x38];
    Unknown_004bf160_Vertex* Cursor;    // +0x64
    float Scale68;                      // +0x68
    uint8_t Unknown6c[0xdd7];
    uint8_t Alpha0e43;
    int32_t Alpha0e44;
    int32_t Triangles0e48;
};
#pragma pack(pop)

#define DAT_00a532b4 GP4_GLOBAL(uint32_t, 0x00a532b4)
#define DAT_00a532b8 GP4_GLOBAL(uint32_t, 0x00a532b8)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define FLT(a) gp4::x87::ext_f32(GP4_GLOBAL(float, a))

static __forceinline gp4::x87::Ext U32(uint32_t v) {
    return gp4::x87::ext_i64(static_cast<int64_t>(v));
}

static __forceinline float Copy(float v) {
    return gp4::x87::narrow_f32(gp4::x87::ext_f32(v));
}

static __forceinline void Emit(Unknown_004bf160* self, float x, float y, uint32_t color, const float* uv) {
    Unknown_004bf160_Vertex vertex;
    vertex.X = x;
    vertex.Y = y;
    vertex.Z = 0.0f;
    vertex.Rhw = 1.0f;
    vertex.Color = color;
    vertex.U = Copy(uv[0]);
    vertex.V = Copy(uv[1]);
    *self->Cursor = vertex;
    self->Cursor++;
}

// Kept out of line so the compiler cannot derive this callee's address from the other callee's.
static __declspec(noinline) void DisableState8d(uint8_t* device) {
    gp4::thiscall_<0x0044d290, void>(device, 0x8d, 0);
}

// Appends a textured sprite quad (two triangles, six vertices) at (x, y) offset by the globals at
// 0x00a532b4 / 0x00a532b8. The kind selects the sprite size and texture; align 1 puts x at the left
// edge, otherwise at the right edge. Returns the opposite edge in st0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004bf160
void __cdecl CGP4TVOverlay_AddSpriteQuad(gp4::Regs* r, uint32_t kind, float x, float y, const float* uv, int32_t align) {
    Unknown_004bf160* self = reinterpret_cast<Unknown_004bf160*>(r->ecx);
    float width;
    gp4::x87::Ext heightExt;
    int32_t texture;
    switch (kind) {
    case 0:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc / 15) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f093c);
        texture = self->Texture24;
        break;
    case 1:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc / 22) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f0bac);
        texture = self->Texture24;
        break;
    case 2:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f06b4));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f0ba0);
        texture = self->Texture24;
        break;
    case 3:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc / 34) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f0ba4);
        texture = self->Texture24;
        break;
    case 4:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f0b9c) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f0b9c);
        texture = self->Texture28;
        break;
    case 5:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f0978) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f0b98);
        texture = self->Texture28;
        break;
    case 6:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f09f8) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f08fc);
        texture = self->Texture28;
        break;
    case 7:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f09f8) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f08fc);
        texture = self->Texture28;
        break;
    case 8:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f04d8) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f04dc);
        texture = self->Texture28;
        break;
    case 9:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f08fc) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f08fc);
        texture = self->Texture28;
        break;
    case 10:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc / 14) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f0ba8);
        texture = self->Texture28;
        break;
    case 11:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f0628) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f04d8);
        texture = self->Texture28;
        break;
    case 12:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f04dc) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f06e0);
        texture = self->Texture24;
        break;
    default:
        width = gp4::x87::narrow_f32(U32(DAT_00a532bc) * FLT(0x005f08fc) * gp4::x87::ext_f32(self->Scale68));
        heightExt = U32(DAT_00a532c0) * FLT(0x005f08fc);
        texture = self->Texture24;
        break;
    }
    float height = gp4::x87::narrow_f32(heightExt);

    uint8_t* device = self->Device;
    if (static_cast<int8_t>(device[0x1f9c]) < 0 || *reinterpret_cast<int32_t*>(device + 0x1f7c) != texture) {
        *reinterpret_cast<int32_t*>(device + 0x1f7c) = texture;
        device[0x1f9c] = 1;
        device[0x1fa4] = 1;
    }
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 4, 2);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 5, 2);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 6, 0);
    DisableState8d(self->Device);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 1, 2);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 2, 2);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 3, 0);

    uint32_t color = (static_cast<uint32_t>(self->Alpha0e44) << 24) | 0x0fffffff;
    self->Alpha0e43 = 0;

    gp4::x87::Ext top = U32(DAT_00a532b8) + gp4::x87::ext_f32(y);
    gp4::x87::Ext left = U32(DAT_00a532b4) + gp4::x87::ext_f32(x);
    if (align != 1)
        left = left - gp4::x87::ext_f32(width);
    gp4::x87::Ext bottom = top + gp4::x87::ext_f32(height);
    float x0 = gp4::x87::narrow_f32(left);
    float y0 = gp4::x87::narrow_f32(top);
    float y1 = gp4::x87::narrow_f32(bottom);
    float x1 = gp4::x87::narrow_f32(left + gp4::x87::ext_f32(width));

    Emit(self, x0, y1, color, uv + 6);
    Emit(self, x0, y0, color, uv);
    Emit(self, x1, y1, color, uv + 4);
    Emit(self, x1, y0, color, uv + 2);
    Emit(self, x1, y1, color, uv + 4);
    Emit(self, x0, y0, color, uv);
    self->Triangles0e48 += 2;

    // The callers read ecx (triangle count) and edx (vertex cursor) afterwards.
    r->ecx = static_cast<uint32_t>(self->Triangles0e48);
    r->edx = reinterpret_cast<uint32_t>(self->Cursor);
    gp4::x87::set_out_st(r, 0, gp4::x87::ext_f32(align == 1 ? x1 : x0));
}
GP4_IMPL(0x004bf160, CGP4TVOverlay_AddSpriteQuad,
         "regs(ecx:ptr[0xe50]:{0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f9c:u8{=0,1,0x80}}, 0x24:i32{=0,1,2}, 0x28:i32{=0,1,2}, 0x64:ptr[0x100]:bytes, 0x68:f32{=1.0,0.7,1.25,0.1}, 0xe40:u32, 0xe44:u32, 0xe48:u32}, arg0:u32{=0,1,2,3,4,5,6,7,8,9,10,11,12,13,100,0xffffffff}, arg1:f32{=0.0,1.5,-3.25,640.0,0.1,16777216.0}, arg2:f32{=0.0,2.5,-7.75,480.0,0.3,33554432.0}, arg3:ptr[0x28]:f32{=0.0,1.0,0.5,0.25,0.1}, arg4:i32{=0,1,2}) -> (ecx, edx, st0); pop=20; globals=fuzz:i32")
