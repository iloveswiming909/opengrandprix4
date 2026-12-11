#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec2f_004debd0 { float X; float Z; };
struct Unknown_004debd0 {
    uint8_t Unknown00[0x28];
    float Rot28;
    uint32_t Unknown2C;
    float Rot30;
    uint32_t Unknown34;
    uint32_t Unknown38;
    uint32_t Unknown3C;
    uint32_t Unknown40;
    uint32_t Unknown44;
    float Rot48;
    uint32_t Unknown4C;
    float Rot50;
    uint32_t Unknown54;
    uint32_t Unknown58;
    uint32_t Unknown5C;
    uint32_t Unknown60;
    uint32_t Unknown64;
    uint32_t Pos68;
    uint32_t Unknown6C;
    uint32_t Pos70;
    uint8_t Unknown74[0xc];
    uint8_t Flag80;
    int8_t Count81;
    uint8_t Unknown82[2];
    uint8_t* Bytes84;
    uint8_t** Pairs88;
    Vec2f_004debd0* Outer8C;
    Vec2f_004debd0* Inner90;
    Vec2f_004debd0* Dir94;
    Vec2f_004debd0* Pos98;
};
#pragma pack(pop)
struct EdxEax_004debd0 { int Eax; int Edx; };

// FUNCTION: GP4 0x004debd0
EdxEax_004debd0 __fastcall FUN_004debd0(Unknown_004debd0* self, void* /*edx*/, int /*unused*/) {
    using namespace gp4::x87;
    int i = 0;
    self->Flag80 = 1;
    self->Count81 = 4;
    int j = 0;
    do {
        self->Bytes84[j++] = 0;
    } while (j < self->Count81 + 2);
    j = 0;
    if (self->Count81 > 0) {
        do {
            self->Bytes84[j++] = 2;
        } while (j < self->Count81);
    }
    uint32_t* p98 = (uint32_t*)self->Pos98;
    p98[0] = GP4_GLOBAL(uint32_t, 0x00a94e94);
    p98[1] = GP4_GLOBAL(uint32_t, 0x00a94e98);
    uint32_t* p94 = (uint32_t*)self->Dir94;
    p94[0] = GP4_GLOBAL(uint32_t, 0x00a94e58);
    p94[1] = GP4_GLOBAL(uint32_t, 0x00a94e5c);
    self->Pairs88[0][0] = 1;
    self->Pairs88[0][1] = 3;
    self->Pairs88[1][0] = 0;
    self->Pairs88[1][1] = 2;
    self->Pairs88[2][0] = 1;
    self->Pairs88[2][1] = 3;
    self->Pairs88[3][0] = 0;
    self->Pairs88[3][1] = 2;
    self->Pos68 = GP4_GLOBAL(uint32_t, 0x00a94e94);
    self->Unknown6C = 0;
    self->Unknown34 = 0;
    self->Pos70 = GP4_GLOBAL(uint32_t, 0x00a94e98);
    self->Unknown2C = 0;
    self->Unknown44 = 0;
    self->Unknown40 = 0;
    self->Unknown38 = 0;
    self->Unknown54 = 0;
    self->Unknown4C = 0;
    self->Unknown60 = 0;
    self->Unknown5C = 0;
    self->Unknown58 = 0;
    self->Unknown64 = 0x3f800000;
    self->Unknown3C = 0x3f800000;
    *(uint32_t*)&self->Rot28 = GP4_GLOBAL(uint32_t, 0x00a94e5c);
    *(uint32_t*)&self->Rot50 = GP4_GLOBAL(uint32_t, 0x00a94e5c);
    self->Rot30 = narrow_f32(fchs(ext_f32(GP4_GLOBAL(float, 0x00a94e58))));
    *(uint32_t*)&self->Rot48 = GP4_GLOBAL(uint32_t, 0x00a94e58);
    int n = self->Count81;
    if (n > 0) {
        const Vec2f_004debd0* t = GP4_ARRAY(const Vec2f_004debd0, 0x00662340);
        const Vec2f_004debd0* u = GP4_ARRAY(const Vec2f_004debd0, 0x00662360);
        do {
            self->Inner90[i].X = narrow_f32(ext_f32(t[i].Z) * ext_f32(self->Rot48)
                                            + ext_f32(t[i].X) * ext_f32(self->Rot28)
                                            + ext_f32(self->Pos98->X));
            self->Inner90[i].Z = narrow_f32(ext_f32(t[i].Z) * ext_f32(self->Rot50)
                                            + ext_f32(self->Rot30) * ext_f32(t[i].X)
                                            + ext_f32(self->Pos98->Z));
            self->Outer8C[i].X = narrow_f32((ext_f32(t[i].X) + ext_f32(u[i].X)) * ext_f32(self->Rot28)
                                            + (ext_f32(t[i].Z) + ext_f32(u[i].Z)) * ext_f32(self->Rot48)
                                            + ext_f32(self->Pos98->X));
            self->Outer8C[i].Z = narrow_f32((ext_f32(t[i].Z) + ext_f32(u[i].Z)) * ext_f32(self->Rot50)
                                            + (ext_f32(t[i].X) + ext_f32(u[i].X)) * ext_f32(self->Rot30)
                                            + ext_f32(self->Pos98->Z));
            i++;
            n = self->Count81;
        } while (i < n);
    }
    // the original leaves movsx(Count81) in edx; callers read edx:eax
    EdxEax_004debd0 r = { i, n };
    return r;
}
GP4_IMPL(0x004debd0, FUN_004debd0, "thiscall(ptr[0xa0]:{*bytes, 0x84:ptr[0x10]:bytes, 0x88:ptr[0x18]:{0:ptr[8]:bytes, 4:ptr[8]:bytes, 8:ptr[8]:bytes, 0xc:ptr[8]:bytes}, 0x8c:ptr[0x30]:bytes, 0x90:ptr[0x30]:bytes, 0x94:ptr[0x10]:bytes, 0x98:ptr[0x10]:bytes}, i32{=0}) -> i32; gfields={0x00a94e58:f32, 0x00a94e5c:f32, 0x00a94e94:f32, 0x00a94e98:f32}")
