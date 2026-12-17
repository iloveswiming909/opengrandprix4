#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Matrix4_0045b260 {
    float M[16];
};
// 0x3c-byte cached entry: extent value, source value, input vector, transformed vector, valid flag.
struct Record3c_0045b260 {
    float Value00;
    float Value04;
    float Vec08[3];
    uint8_t Unknown14[0x18];
    float Vec2c[3];
    uint8_t Valid38;
    uint8_t Unknown39[3];
};
struct Record94_0045b260 {
    uint8_t Unknown00[0xc];
    Matrix4_0045b260 Matrix0c;
    uint8_t Unknown4c[0x40];
    Matrix4_0045b260* Matrix8c;
    uint8_t Flag90;
    uint8_t Unknown91[3];
};
struct Table_0045b260 {
    uint8_t Unknown00[4];
    Record3c_0045b260* Records04;
    Record94_0045b260* Records08;
};
struct Link34_0045b260 {
    uint8_t Unknown00[8];
    Table_0045b260* Table08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct Owner_0045b260 {
    uint8_t Unknown00[0x1b4];
    Link34_0045b260* Links1b4;
    uint8_t Unknown1b8[0x40];
    uint8_t Active1f8;
    uint8_t Unknown1f9[3];
    int32_t Index1fc;
};
struct Unknown_0045b260 {
    uint8_t Unknown00[4];
    Owner_0045b260* Owner04;
    Table_0045b260* Table08;
    int32_t Index0c;
};
#pragma pack(pop)

// fabs of a float value (sign bit cleared), as the x87 fabs on a dword load.
static inline float absf(float x) {
    uint32_t bits = *reinterpret_cast<uint32_t*>(&x) & 0x7fffffffu;
    return *reinterpret_cast<float*>(&bits);
}

// Lazily computes the cached entry Index0c of the table: transforms its vector by the entry's matrix (or by the
// owner's active link's matrix) with the D3DX thunk 0x0055bdef; when the 0x94 record's flag is set, also
// transforms (v04, v04, v04) by the matrix with its translation cleared (thunk 0x0055be02) and stores
// max(DAT_005f05c0, |x|, |y|, |z|) as Value00, else copies Value04. Returns the transformed vector and Value00.
// FUNCTION: GP4 0x0045b260
int __fastcall FUN_0045b260(Unknown_0045b260* self, void* /*edx*/, float* outVec, uint32_t* outValue) {
    if (self->Table08->Records04[self->Index0c].Valid38 == 0) {
        Owner_0045b260* owner = self->Owner04;
        const Matrix4_0045b260* src;
        if (owner != 0 && owner->Active1f8 != 0) {
            Link34_0045b260* link = &owner->Links1b4[owner->Index1fc];
            src = &link->Table08->Records08[link->Index0c].Matrix0c;
        } else {
            src = self->Table08->Records08[self->Index0c].Matrix8c;
        }
        Matrix4_0045b260 m = *src;
        Record3c_0045b260* rec = &self->Table08->Records04[self->Index0c];
        gp4::stdcall_<0x0055bdef, float*>(rec->Vec2c, rec->Vec08, &m);
        if (self->Table08->Records08[self->Index0c].Flag90 != 0) {
            m.M[12] = 0.0f;
            m.M[13] = 0.0f;
            m.M[14] = 0.0f;
            float v[3];
            v[0] = self->Table08->Records04[self->Index0c].Value04;
            v[1] = self->Table08->Records04[self->Index0c].Value04;
            v[2] = self->Table08->Records04[self->Index0c].Value04;
            gp4::stdcall_<0x0055be02, float*>(v, v, &m);
            const float a1 = absf(v[1]);
            const float a2 = absf(v[2]);
            const float a0 = absf(v[0]);
            const float m12 = a1 > a2 ? a1 : a2;
            const float mx = a0 > m12 ? a0 : m12;
            const double lim = GP4_GLOBAL(double, 0x005f05c0);
            self->Table08->Records04[self->Index0c].Value00 = lim > mx ? (float)lim : mx;
        } else {
            self->Table08->Records04[self->Index0c].Value00 = self->Table08->Records04[self->Index0c].Value04;
        }
        self->Table08->Records04[self->Index0c].Valid38 = 1;
    }
    const float* vec = self->Table08->Records04[self->Index0c].Vec2c;
    outVec[0] = vec[0];
    outVec[1] = vec[1];
    outVec[2] = vec[2];
    uint32_t raw = *reinterpret_cast<const uint32_t*>(&self->Table08->Records04[self->Index0c].Value00);
    *outValue = raw;
    // `mov al, 1` over the stored value: the low byte becomes 1, the upper bytes stay.
    uint32_t result = raw;
    reinterpret_cast<uint8_t*>(&result)[0] = 1;
    return static_cast<int>(result);
}
GP4_IMPL(0x0045b260, FUN_0045b260, "thiscall(ptr[0x10]:{4:nptr[0x208]:{0x1b4:ptr[0xd8]:{0x8*4/0x34:ptr[0x10]:{8:ptr[0x260]:f32}, 0xc*4/0x34:i32[0..3]}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..3]}, 8:ptr[0x10]:{4:ptr[0x100]:{*bytes, 0x4*4/0x3c:f32{=0.0,1e-20,1e-6,0.5,-3.0}, 0x8*4/0x3c:f32, 0xc*4/0x3c:f32, 0x10*4/0x3c:f32, 0x38*4/0x3c:u8{=0,1}}, 8:ptr[0x260]:{*bytes, 0x8c*4/0x94:ptr[0x48]:f32, 0x90*4/0x94:u8{=0,1}}}, 0xc:i32[0..3]}, ptr[0x10]:bytes, ptr[0x8]:bytes) -> i32")
// flags: epilogue add esp artefact, not compared (lead gate rule)
