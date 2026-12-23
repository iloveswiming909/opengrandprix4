#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f042c GP4_GLOBAL(float,    0x005f042c)
#define DAT_005f0570 GP4_GLOBAL(float,    0x005f0570)
#define DAT_005f0660 GP4_GLOBAL(float,    0x005f0660)
#define DAT_005f0f98 GP4_GLOBAL(float,    0x005f0f98)
#define DAT_005f0f9c GP4_GLOBAL(float,    0x005f0f9c)
#define DAT_00a539c0 GP4_GLOBAL(uint32_t*, 0x00a539c0)
#define DAT_00aa0820 GP4_GLOBAL(uint32_t*, 0x00aa0820)
#define DAT_00aa1ae8 GP4_GLOBAL(uint32_t*, 0x00aa1ae8)
#define DAT_00aa1b54 GP4_GLOBAL(uint8_t,  0x00aa1b54)

#pragma pack(push, 1)
struct Unknown_004fc810 {
    uint8_t Unknown00[0x23c];
    int32_t Flag23c;        // 0 -> +DAT_005f0f9c, !=0 -> -DAT_005f0f9c
};
#pragma pack(pop)

static uint32_t fbits_004fc810(float f) { union { float f; uint32_t u; } v; v.f = f; return v.u; }

// The original leaves ecx = the DAT_00a539c0 table pointer (crew mode on and
// Flag23c != 0) or the table base read through it (other paths) at ret 8, and
// the caller reads ecx. A __fastcall helper keeps ecx = its first argument: the
// body only calls the naked gp4_current_esp (opaque side effect, so the call is
// never optimized away) which never touches ecx.
static __declspec(noinline) void __fastcall pin_ecx_004fc810(uint32_t v) {
    (void)v;
    (void)gp4::current_esp();
}

// Fills the 3-dword record i of the DAT_00aa0820 table from the three floats at
// param_2 + i*12 (middle dword 1499.0f), queries the collision mesh four times
// through 0x004fcb60, builds plane i with Plane_BuildFromPoints, then stores the
// record and a scaled height into the table at DAT_00a539c0->+0x44 + i*0x88.
// FUNCTION: GP4 0x004fc810
int32_t __fastcall FUN_004fc810(Unknown_004fc810* self, void* /*edx*/, float* param_2, int32_t param_3) {
    using namespace gp4::x87;
    const int32_t i = param_3;          // entry value; the 0x004fcb60 callee rewrites param_3's slot
    float* p2data = param_2;            // entry value of param_2
    float** p2slot = &param_2;          // the original rewrites param_2's own slot

    uint32_t* rec = DAT_00aa0820 + i * 3;
    uint32_t* aa1rec = DAT_00aa1ae8 + i * 16;
    float* aa1f = reinterpret_cast<float*>(aa1rec);

    rec[0] = *reinterpret_cast<uint32_t*>(p2data + i * 3);
    rec[1] = 0x44bb8000u;               // 1499.0f
    rec[2] = *reinterpret_cast<uint32_t*>(p2data + i * 3 + 1);

    float r1 = gp4::thiscall_<0x004fcb60, float>(self, rec[0], rec[1], rec[2],
                                                 reinterpret_cast<uint32_t>(&param_3));
    rec[1] = fbits_004fc810(r1);

    float F1;
    if (DAT_00aa1b54 == 0) {
        Ext e = ext_f32(p2data[i * 3 + 2]);
        e = e * ext_f32(DAT_005f042c);
        e = e * ext_f32(DAT_005f0f98);
        F1 = narrow_f32(e);
        *p2slot = p2data + i * 3 + 2;
        gp4::stdcall_<0x0055ce65, void>(reinterpret_cast<uint32_t>(aa1rec), F1);
    } else {
        int32_t flag = self->Flag23c;
        *p2slot = p2data + i * 3 + 2;
        Ext e = ext_f32(p2data[i * 3 + 2]);
        if (flag == 0) e = e + ext_f32(DAT_005f0f9c);
        else           e = e - ext_f32(DAT_005f0f9c);
        e = e * ext_f32(DAT_005f042c);
        e = e * ext_f32(DAT_005f0f98);
        F1 = narrow_f32(e);
        gp4::stdcall_<0x0055ce65, void>(reinterpret_cast<uint32_t>(aa1rec), F1);
        uint32_t* dst = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + (i * 3 + 0xae) * 4);
        dst[0] = rec[0];
        dst[1] = rec[1];
        dst[2] = rec[2];
    }

    Ext eA = ext_f32(aa1f[2]);
    eA = eA * ext_f32(DAT_005f0570);
    eA = eA + ext_f32(*reinterpret_cast<float*>(&rec[0]));
    const float A = narrow_f32(eA);

    Ext eB = ext_f32(aa1f[0]);
    eB = eB * ext_f32(DAT_005f0570);
    eB = eB + ext_f32(*reinterpret_cast<float*>(&rec[2]));
    const float B = narrow_f32(eB);

    Ext eC = ext_f32(aa1f[0]);          // fst: narrowed to memory, the Ext stays on the stack
    eC = eC * ext_f32(DAT_005f0660);
    eC = eC + ext_f32(*reinterpret_cast<float*>(&rec[0]));
    const float C = narrow_f32(eC);

    Ext eD = ext_f32(aa1f[2]);
    eD = eD + eD;                       // fadd st(0), st(0)
    eD = eD + ext_f32(*reinterpret_cast<float*>(&rec[2]));
    const float D = narrow_f32(eD);

    const float E = narrow_f32(eC);     // the kept Ext, stored a second time

    Ext eG = ext_f32(aa1f[2]);
    eG = eG * ext_f32(DAT_005f0660);
    eG = eG + ext_f32(*reinterpret_cast<float*>(&rec[2]));
    const float G = narrow_f32(eG);

    const float r2 = gp4::thiscall_<0x004fcb60, float>(self, fbits_004fc810(A), 0x44bb8000u,
                                                       fbits_004fc810(B), reinterpret_cast<uint32_t>(&param_3));
    const float r3 = gp4::thiscall_<0x004fcb60, float>(self, fbits_004fc810(C), 0x44bb8000u,
                                                       fbits_004fc810(D), reinterpret_cast<uint32_t>(&param_3));
    const float r4 = gp4::thiscall_<0x004fcb60, float>(self, fbits_004fc810(E), 0x44bb8000u,
                                                       fbits_004fc810(G), reinterpret_cast<uint32_t>(&param_3));

    gp4::thiscall_<0x004fcc30, void>(self, i, A, r2, B, C, r3, D, E, r4, G);

    uint32_t* g1 = DAT_00a539c0;
    uint32_t* base2 = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(g1) + 0x44);
    uint8_t* out = reinterpret_cast<uint8_t*>(base2) + i * 0x88;
    *reinterpret_cast<uint32_t*>(out + 0x50) = rec[0];
    *reinterpret_cast<uint32_t*>(out + 0x54) = rec[1];
    *reinterpret_cast<uint32_t*>(out + 0x58) = rec[2];

    Ext ef = ext_f32(**p2slot);         // loaded through param_2's slot, like the original
    const uint8_t crew = DAT_00aa1b54;  // late reads, like the original's 0x4fcadd / 0x4fcae7
    const int32_t flag = self->Flag23c;
    if (crew != 0) {
        if (flag != 0) ef = ef - ext_f32(DAT_005f0f9c);
        else           ef = ef + ext_f32(DAT_005f0f9c);
    }
    ef = ef * ext_f32(DAT_005f042c);
    ef = ef * ext_f32(DAT_005f0f98);
    *reinterpret_cast<float*>(out + 0x5c) = narrow_f32(ef);

    const int32_t ret = i * 0x88;       // eax = i*0x88
    if (crew != 0 && flag != 0) pin_ecx_004fc810(reinterpret_cast<uint32_t>(g1));
    else                        pin_ecx_004fc810(reinterpret_cast<uint32_t>(base2));
    return ret;
}
GP4_IMPL(0x004fc810, FUN_004fc810,
         "thiscall(ptr[0x600]:{0x23c:i32{=0,1}}, ptr[0x110]:f32[-100..100], i32[0..21]) -> i32; gfields={0x00a539c0:ptr[0x48]:{0x44:ptr[0xc00]:bytes}, 0x00aa0820:ptr[0x110]:bytes, 0x00aa1ae8:ptr[0x550]:f32[-100..100], 0x00aa1b54:u8{=0,1}}")
