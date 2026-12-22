#include <gp4/gp4.h>

#pragma pack(push, 1)
// Row-major 4x4 float matrix stored inline in the 0x94 and 0x88 records.
struct Mat4_0045ad10 { float c[16]; };

// table+0x00 record, stride 0x14
struct Slot14_0045ad10 {
    int32_t f00;            // <- 0
    int32_t f04;            // <- -1
    uint8_t u08[8];
    float   f10;            // <- 1.0f
};

// table+0x04 record, stride 0x3c
struct Slot3c_0045ad10 {
    uint8_t u00[4];
    float   f04;            // <- 2.0f
    int32_t f08;            // <- 0
    int32_t f0c;            // <- 0
    int32_t f10;            // <- 0
    uint8_t u14[0x24];
    uint8_t f38;            // <- 0
    uint8_t u39[3];
};

// table+0x08 record, stride 0x94
struct Slot94_0045ad10 {
    float    f00;           // <- 1.0f
    float    f04;           // <- 1.0f
    float    f08;           // <- 1.0f
    Mat4_0045ad10 mat0c;    // <- identity
    Mat4_0045ad10 mat4c;    // <- identity
    Mat4_0045ad10* p8c;     // <- &mat4c
    uint8_t  f90;           // <- 0
    uint8_t  f91;           // <- 0
    uint8_t  u92[2];
};

// table+0x0c record, stride 0x0c: three dwords, all <- -1
struct Slot0c_0045ad10 { int32_t f[3]; };

// table+0x10 record, stride 0x10
struct Slot10_0045ad10 {
    int32_t f00;            // <- -1
    int32_t f04;            // <- -1
    int32_t f08;            // <- 0
    uint8_t u0c[4];
};

// table+0x14 record, stride 0x24: fully zeroed
struct Slot24_0045ad10 { uint8_t z[0x24]; };

// table+0x18 record, stride 0x88
struct Slot88_0045ad10 {
    uint8_t  f00;           // <- 0
    uint8_t  u01[0x3f];
    Mat4_0045ad10 mat40;    // <- copy of the paired Slot94's mat0c
    int32_t  f80;           // <- 0
    uint8_t  u84[4];
};

// the block at this+0x08: seven parallel per-slot arrays
struct SlotArrays_0045ad10 {
    Slot14_0045ad10* a00;
    Slot3c_0045ad10* a04;
    Slot94_0045ad10* a08;
    Slot0c_0045ad10* a0c;
    Slot10_0045ad10* a10;
    Slot24_0045ad10* a14;
    Slot88_0045ad10* a18;
};

// same object the caller 0x0045afc0 lays out (+0x10..+0x18 are this routine's own fields)
struct Unknown_0045afc0 {
    uint8_t  Unknown00[4];
    int32_t  Value04;
    SlotArrays_0045ad10* Table08;
    int32_t  Index0c;
    int32_t  f10;           // <- -1
    int32_t  f14;           // <- 0
    int32_t  f18;           // <- 0
};
#pragma pack(pop)

static void Identity4x4_0045ad10(Mat4_0045ad10& m) {
    for (int k = 0; k < 16; ++k) m.c[k] = 0.0f;
    m.c[0] = m.c[5] = m.c[10] = m.c[15] = 1.0f;
}

// Resets slot Index0c across the seven parallel arrays pointed to by Table08: two identity
// matrices plus a self-pointer and flags in the 0x94 record, an identity copy in the 0x88
// record, and sentinel/scalar defaults elsewhere; also clears the object's own +0x10..+0x18.
// FUNCTION: GP4 0x0045ad10
void __fastcall Slot_ResetTransform(Unknown_0045afc0* self, void* /*edx*/) {
    SlotArrays_0045ad10* t = self->Table08;
    const int i = self->Index0c;

    t->a18[i].f00 = 0;

    Slot94_0045ad10* r = &t->a08[i];
    Identity4x4_0045ad10(r->mat4c);
    Identity4x4_0045ad10(r->mat0c);
    r->p8c = &r->mat4c;
    r->f00 = 1.0f;
    r->f04 = 1.0f;
    r->f08 = 1.0f;
    r->f90 = 0;
    r->f91 = 0;

    t->a04[i].f38 = 0;
    t->a18[i].mat40 = r->mat0c;

    t->a00[i].f00 = 0;
    t->a00[i].f04 = -1;

    t->a10[i].f00 = -1;
    t->a10[i].f04 = -1;
    t->a10[i].f08 = 0;

    t->a14[i] = Slot24_0045ad10();
    t->a18[i].f80 = 0;

    t->a00[i].f10 = 1.0f;

    t->a0c[i].f[0] = -1;
    t->a0c[i].f[1] = -1;
    t->a0c[i].f[2] = -1;

    t->a04[i].f08 = 0;
    t->a04[i].f0c = 0;
    t->a04[i].f10 = 0;
    t->a04[i].f04 = 2.0f;

    self->f10 = -1;
    self->f14 = 0;
    self->f18 = 0;
}
GP4_IMPL(0x0045ad10, Slot_ResetTransform, "thiscall(ptr[0x20]:{0x8:ptr[0x20]:{0:ptr[0x70]:bytes, 4:ptr[0x140]:bytes, 8:ptr[0x300]:bytes, 0xc:ptr[0x40]:bytes, 0x10:ptr[0x60]:bytes, 0x14:ptr[0xa0]:bytes, 0x18:ptr[0x2c0]:bytes}, 0xc:i32[0..3]}) -> void")
