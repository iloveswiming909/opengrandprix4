#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004bee60_Vertex {  // 0x1c bytes
    float X;
    float Y;
    float Z;
    float Rhw;
    uint32_t Color;
    float U;
    float V;
};
struct Unknown_004bee60 {
    void* Device;                       // +0
    uint8_t Unknown04[0x60];
    Unknown_004bee60_Vertex* Cursor;    // +0x64
    uint8_t Unknown68[0xdd8];
    uint32_t Rgb0e40;                   // +0xe40; its top byte (+0xe43) is cleared first
    int32_t Alpha0e44;
    int32_t Triangles0e48;
};
#pragma pack(pop)

// Appends a background quad (two triangles, six vertices) at (x, y) offset by the globals at
// 0x00a532b4 / 0x00a532b8, sized width by height.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004bee60
void __cdecl CGP4TVOverlay_AddBackgroundQuad(gp4::Regs* r, float x, float y, float width, float height) {
    Unknown_004bee60* self = reinterpret_cast<Unknown_004bee60*>(r->ecx);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 4, 3);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 5, 0);
    gp4::thiscall_<0x0044d310, void>(self->Device, 0, 6, 0);
    int32_t alpha = self->Alpha0e44;
    reinterpret_cast<uint8_t*>(self)[0xe43] = 0;
    uint32_t color = (static_cast<uint32_t>(alpha) << 24) | self->Rgb0e40;

    gp4::x87::Ext top = gp4::x87::ext_i64(static_cast<int64_t>(GP4_GLOBAL(uint32_t, 0x00a532b8))) +
                        gp4::x87::ext_f32(y);
    gp4::x87::Ext left = gp4::x87::ext_i64(static_cast<int64_t>(GP4_GLOBAL(uint32_t, 0x00a532b4))) +
                         gp4::x87::ext_f32(x);
    gp4::x87::Ext bottom = top + gp4::x87::ext_f32(height);
    gp4::x87::Ext right = left + gp4::x87::ext_f32(width);
    float x0 = gp4::x87::narrow_f32(left);
    float y0 = gp4::x87::narrow_f32(top);
    float x1 = gp4::x87::narrow_f32(right);
    float y1 = gp4::x87::narrow_f32(bottom);

    Unknown_004bee60_Vertex vertex;
    vertex.Z = 0.0f;
    vertex.Rhw = 1.0f;
    vertex.Color = color;
    vertex.U = 0.0f;
    vertex.V = 0.0f;

    vertex.X = x0; vertex.Y = y1; *self->Cursor = vertex; self->Cursor++;
    vertex.X = x0; vertex.Y = y0; *self->Cursor = vertex; self->Cursor++;
    vertex.X = x1; vertex.Y = y1; *self->Cursor = vertex; self->Cursor++;
    vertex.X = x1; vertex.Y = y0; *self->Cursor = vertex; self->Cursor++;
    vertex.X = x1; vertex.Y = y1; *self->Cursor = vertex; self->Cursor++;
    vertex.X = x0; vertex.Y = y0; *self->Cursor = vertex; self->Cursor++;
    self->Triangles0e48 += 2;
    // The caller reads ecx afterwards: it holds the advanced vertex cursor.
    r->ecx = reinterpret_cast<uint32_t>(self->Cursor);
}
GP4_IMPL(0x004bee60, CGP4TVOverlay_AddBackgroundQuad,
         "regs(ecx:ptr[0xe50]:{0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}, 0x64:ptr[0x100]:bytes, 0xe40:u32, 0xe44:u32, 0xe48:u32}, arg0:f32{=0.0,1.5,-3.25,640.0,0.1,16777216.0}, arg1:f32{=0.0,2.5,-7.75,480.0,0.3,33554432.0}, arg2:f32{=1.0,0.7,-100.5,1024.0}, arg3:f32{=1.0,0.9,-50.25,768.0}) -> (ecx); pop=16; globals=fuzz:i32")
