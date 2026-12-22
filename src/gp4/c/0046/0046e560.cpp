#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Triple { uint32_t A, B, C; };
#pragma pack(pop)

using namespace gp4::x87;

typedef void (__stdcall *OutputDebugStringA_t)(const char*);

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0544 GP4_GLOBAL(float, 0x005f0544)
#define DAT_005f0564 GP4_GLOBAL(float, 0x005f0564)
#define DAT_005f06e0 GP4_GLOBAL(float, 0x005f06e0)
#define DAT_00a49a78 GP4_GLOBAL(float, 0x00a49a78)
#define DAT_00a49ac4 GP4_GLOBAL(uint32_t, 0x00a49ac4)
#define DAT_00a49ac8 GP4_GLOBAL(uint32_t, 0x00a49ac8)
#define DAT_00a49acc GP4_GLOBAL(uint32_t, 0x00a49acc)
#define DAT_00a49ad0 GP4_GLOBAL(uint32_t, 0x00a49ad0)
#define DAT_00a49adc GP4_GLOBAL(float, 0x00a49adc)
#define DAT_00a49ae0 GP4_GLOBAL(uint32_t, 0x00a49ae0)
#define DAT_00a49770 GP4_GLOBAL(uint32_t, 0x00a49770)
#define g_pWeatherManager GP4_GLOBAL(uint8_t*, 0x00a53348)
#define VBs_00a49ad4 GP4_ARRAY(IDirect3DVertexBuffer8*, 0x00a49ad4)
#define Counts_00a49ad8 GP4_ARRAY(int32_t, 0x00a49ad8)
#define Mins_00a49778 GP4_ARRAY(float, 0x00a49778)
#define Maxs_00a49470 GP4_ARRAY(float, 0x00a49470)
#define MinsU_00a49778 GP4_ARRAY(uint32_t, 0x00a49778)
#define MaxsU_00a49470 GP4_ARRAY(uint32_t, 0x00a49470)

// Original: fld base; fcomp v; fnstsw ax; test ah,5; jnp skip -> store v when the
// result has even parity of (C0|C2): base >= v (ordered), or unordered (NaN).
static bool MinUpd(float base, float v) {
    uint32_t sw = fcom(ext_f32(base), ext_f32(v)) & 0x500;
    return sw == 0 || sw == 0x500;
}

// Original: fld base; fcomp v; fnstsw ax; and eax,0x4100; je skip -> store v when
// C0 or C3 set: base <= v (ordered), or unordered (NaN sets C0 too).
static bool MaxUpd(float base, float v) {
    return (fcom(ext_f32(base), ext_f32(v)) & 0x4100) != 0;
}

static void CopyVertex(uint8_t*& cursor, const float* v) {
    for (int k = 0; k < 6; ++k)
        reinterpret_cast<uint32_t*>(cursor)[k] = reinterpret_cast<const uint32_t*>(v)[k];
    cursor += 0x18;
}

// Fills one locked sky-dome vertex buffer (index selects VBs_00a49ad4/Counts_00a49ad8):
// an 8x8 grid of cells, six vertices per cell written by SkyDome_WriteVertex, tracking
// per-cell min/max into Mins_00a49778/Maxs_00a49470 (padded by DAT_005f0424).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_pWeatherManager.
// FUNCTION: GP4 0x0046e560
int32_t __fastcall CSkyDome_SetupVertices(float* self, void* /*edx*/, int32_t index) {
    uint8_t* locked;
    IDirect3DVertexBuffer8* vb = VBs_00a49ad4[index * 2];
    if (vb->Lock(0, 0x2400, &locked, 0x2000) < 0) {
        char msg[104];
        gp4::cdecl_<0x005db088, int32_t>(msg, GP4_ARRAY(const char, 0x0064123c), index);
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(msg);
        return 0;
    }

    float p4 = self[0];
    Counts_00a49ad8[index * 2] = 0;
    uint8_t* src = g_pWeatherManager;
    float scaled = narrow_f32(ext_f32(p4) * ext_f32(DAT_005f06e0));
    DAT_00a49ac4 = *reinterpret_cast<uint32_t*>(src + 0x4c);
    DAT_00a49770 = *reinterpret_cast<uint32_t*>(src + 0x50);
    DAT_00a49ae0 = *reinterpret_cast<uint32_t*>(src + 0x40);
    DAT_00a49adc = gp4::cdecl_<0x004c7aa0, float>();
    DAT_00a49a78 = *reinterpret_cast<float*>(src + 0x3c);
    Triple tr;
    Triple* tp = gp4::stdcall_<0x004c7ab0, Triple*>(&tr);
    DAT_00a49ac8 = tp->A;
    DAT_00a49acc = tp->B;
    DAT_00a49ad0 = tp->C;
    for (int k = 0; k < 0xc0; ++k) MinsU_00a49778[k] = 0;
    for (int k = 0; k < 0xc0; ++k) MaxsU_00a49470[k] = 0;

    uint8_t* cursor = locked;
    int32_t i = 0;
    int32_t off = 0;
    float p6 = self[1];
    do {
        int32_t i1 = i + 1;
        int32_t j = 0;
        do {
            int32_t j1 = j + 1;
            uint32_t mnu[3] = { 0x7f7fffff, 0x7f7fffff, 0x7f7fffff };
            uint32_t mxu[3] = { 0xff7fffff, 0xff7fffff, 0xff7fffff };
            float* mn = reinterpret_cast<float*>(mnu);
            float* mx = reinterpret_cast<float*>(mxu);
            float vert[6];

            gp4::thiscall_<0x0046e290, int32_t>(self, i, j1, p4, scaled, p6, vert, 0.0f, 0.0f);
            if (MinUpd(DAT_005f0544, vert[0])) mn[0] = vert[0];
            if (MinUpd(DAT_005f0544, vert[1])) mn[1] = vert[1];
            if (MinUpd(DAT_005f0544, vert[2])) mn[2] = vert[2];
            if (MaxUpd(DAT_005f0564, vert[0])) mx[0] = vert[0];
            if (MaxUpd(DAT_005f0564, vert[1])) mx[1] = vert[1];
            if (MaxUpd(DAT_005f0564, vert[2])) mx[2] = vert[2];
            CopyVertex(cursor, vert);

            gp4::thiscall_<0x0046e290, int32_t>(self, i1, j1, p4, scaled, p6, vert, 0.0f, 1.0f);
            if (MinUpd(mn[0], vert[0])) mn[0] = vert[0];
            if (MinUpd(mn[1], vert[1])) mn[1] = vert[1];
            if (MinUpd(mn[2], vert[2])) mn[2] = vert[2];
            if (MaxUpd(mx[0], vert[0])) mx[0] = vert[0];
            if (MaxUpd(mx[1], vert[1])) mx[1] = vert[1];
            if (MaxUpd(mx[2], vert[2])) mx[2] = vert[2];
            CopyVertex(cursor, vert);

            gp4::thiscall_<0x0046e290, int32_t>(self, i1, j, p4, scaled, p6, vert, 1.0f, 1.0f);
            if (MinUpd(mn[0], vert[0])) mn[0] = vert[0];
            if (MinUpd(mn[1], vert[1])) mn[1] = vert[1];
            if (MinUpd(mn[2], vert[2])) mn[2] = vert[2];
            if (MaxUpd(mx[0], vert[0])) mx[0] = vert[0];
            if (MaxUpd(mx[1], vert[1])) mx[1] = vert[1];
            if (MaxUpd(mx[2], vert[2])) mx[2] = vert[2];
            CopyVertex(cursor, vert);
            Counts_00a49ad8[index * 2] += 1;

            gp4::thiscall_<0x0046e290, int32_t>(self, i, j1, p4, scaled, p6, vert, 0.0f, 0.0f);
            if (MinUpd(mn[0], vert[0])) mn[0] = vert[0];
            if (MinUpd(mn[1], vert[1])) mn[1] = vert[1];
            if (MinUpd(mn[2], vert[2])) mn[2] = vert[2];
            if (MaxUpd(mx[0], vert[0])) mx[0] = vert[0];
            if (MaxUpd(mx[1], vert[1])) mx[1] = vert[1];
            if (MaxUpd(mx[2], vert[2])) mx[2] = vert[2];
            CopyVertex(cursor, vert);

            gp4::thiscall_<0x0046e290, int32_t>(self, i1, j, p4, scaled, p6, vert, 1.0f, 1.0f);
            if (MinUpd(mn[0], vert[0])) mn[0] = vert[0];
            if (MinUpd(mn[1], vert[1])) mn[1] = vert[1];
            if (MinUpd(mn[2], vert[2])) mn[2] = vert[2];
            if (MaxUpd(mx[0], vert[0])) mx[0] = vert[0];
            if (MaxUpd(mx[1], vert[1])) mx[1] = vert[1];
            if (MaxUpd(mx[2], vert[2])) mx[2] = vert[2];
            CopyVertex(cursor, vert);

            gp4::thiscall_<0x0046e290, int32_t>(self, i, j, p4, scaled, p6, vert, 1.0f, 0.0f);
            if (MinUpd(mn[0], vert[0])) mn[0] = vert[0];
            if (MinUpd(mn[1], vert[1])) mn[1] = vert[1];
            if (MinUpd(mn[2], vert[2])) mn[2] = vert[2];
            if (MaxUpd(mx[0], vert[0])) mx[0] = vert[0];
            if (MaxUpd(mx[1], vert[1])) mx[1] = vert[1];
            if (MaxUpd(mx[2], vert[2])) mx[2] = vert[2];
            CopyVertex(cursor, vert);

            mn[0] = narrow_f32(ext_f32(mn[0]) - ext_f32(DAT_005f0424));
            mn[1] = narrow_f32(ext_f32(mn[1]) - ext_f32(DAT_005f0424));
            mn[2] = narrow_f32(ext_f32(mn[2]) - ext_f32(DAT_005f0424));
            mx[0] = narrow_f32(ext_f32(mx[0]) + ext_f32(DAT_005f0424));
            mx[1] = narrow_f32(ext_f32(mx[1]) + ext_f32(DAT_005f0424));
            mx[2] = narrow_f32(ext_f32(mx[2]) + ext_f32(DAT_005f0424));
            Counts_00a49ad8[index * 2] += 1;
            Mins_00a49778[(off >> 2) + 0] = mn[0];
            Mins_00a49778[(off >> 2) + 1] = mn[1];
            Mins_00a49778[(off >> 2) + 2] = mn[2];
            Maxs_00a49470[(off >> 2) + 0] = mx[0];
            Maxs_00a49470[(off >> 2) + 1] = mx[1];
            Maxs_00a49470[(off >> 2) + 2] = mx[2];
            off += 0xc;
            j = j1;
        } while (j < 8);
        i = i1;
    } while (static_cast<uint32_t>(off) < 0x300);

    if (vb->Unlock() < 0) {
        char msg[104];
        gp4::cdecl_<0x005db088, int32_t>(msg, GP4_ARRAY(const char, 0x006411f8), index);
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(msg);
        return 0;
    }
    return 1;
}
GP4_IMPL(0x0046e560, CSkyDome_SetupVertices,
    "thiscall(ptr[0x100]:{0:f32[0.25..64],4:f32[-4..4],0x8:f32[-4..4],0x14:f32[-8..8],0x18:f32[-8..8],0x1c:f32[-8..8]}, i32{=0}) -> i32; maxinsn=200000000; wall=1800; gfields={0x00a53348:ptr[0x54]:{0x3c:f32[-8..8],0x40:i32,0x4c:i32,0x50:i32}, 0x00a49ad4:ptr[0x40]:com=IDirect3DVertexBuffer8}")
