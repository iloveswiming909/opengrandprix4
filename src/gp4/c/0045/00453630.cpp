#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00453630_Cell {
    uint16_t* Tris00;    // triangle indices of this grid cell
    uint16_t Count04;    // number of entries in Tris00
};
struct Unknown_00453630_Tri {
    uint16_t Vert00[3];  // vertex indices into [0x9fb0c0]
    uint16_t Code06;     // surface code
    float A08;
    float B0C;
    float C10;
    float D14;
};
struct Unknown_00453630_Vert {
    float X00;
    float Y04;
    float Z08;
};
#pragma pack(pop)

// The original reuses argument slots 4/5 as locals (fst [esp+0x24], fstp dword
// [esp+0x28], mov dword [esp+0x24],0/ecx); those writes land in the caller's
// stack frame. Routing the slot addresses through a noinline helper keeps MSVC
// from proving what they point at: stores/loads are then real memory ops, and
// the compiler cannot reuse any of the five argument slots as scratch for
// inlined float arguments either (their addresses are reachably aliased).
static __declspec(noinline) float* caller_slot(void* p) { return static_cast<float*>(p); }

// CRT __ftol: consumes the value on the x87 stack, returns eax.
static int32_t ftol_005daabc(const gp4::x87::Ext& v) {
    gp4::Regs r{};
    gp4::x87::set_in_st(r, 0, v);
    r.st_in = 1;
    gp4::call_regs(0x005daabc, r);
    return static_cast<int32_t>(r.eax);
}

// FUNCTION: GP4 0x00453630
uint8_t __cdecl CollisionMesh_BeginQuery(float param_1, float param_2, float param_3, int32_t param_4, float param_5) {
    using namespace gp4::x87;

    float* const s1 = caller_slot(&param_1);   // caller's arg-1 dword (x)
    float* const s2 = caller_slot(&param_2);   // caller's arg-2 dword (y)
    float* const s3 = caller_slot(&param_3);   // caller's arg-3 dword (z)
    float* const s4 = caller_slot(&param_4);   // caller's arg-4 dword (mode), reused as f32 temp
    float* const s5 = caller_slot(&param_5);   // caller's arg-5 dword (radius), reused as f32 temp

    const float x = *s1;
    const float y = *s2;
    const float z = *s3;
    const float rad = *s5;

    GP4_GLOBAL(float, 0x009fb070) = x;
    GP4_GLOBAL(float, 0x009fb074) = y;
    GP4_GLOBAL(float, 0x009fb078) = z;
    GP4_GLOBAL(int32_t, 0x009fb038) = param_4;
    GP4_GLOBAL(uint32_t, 0x009fb054) = 0;

    const Ext zero = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    const uint32_t gridW = GP4_GLOBAL(uint32_t, 0x009fb0ac);
    const uint32_t gridH = GP4_GLOBAL(uint32_t, 0x009fb0b0);
    const Ext cellW = ext_f32(GP4_GLOBAL(float, 0x009fb0b4));
    const Ext cellH = ext_f32(GP4_GLOBAL(float, 0x009fb0b8));

    uint32_t cellX;
    uint32_t cellZ;

    if ((fcom(ext_f32(rad), zero) & 0x4500u) == 0x4000u) {
        // point query: one column/row clamped into the grid
        GP4_GLOBAL(uint8_t, 0x009fb058) = 0;
        bool inb = true;
        Ext xr = ext_f32(x) - ext_f32(GP4_GLOBAL(float, 0x0063ede4));
        if ((fcom(xr, zero) & 0x0500u) == 0x0100u) {
            xr = zero;
            inb = false;
        }
        const Ext zr = ext_f32(z) - ext_f32(GP4_GLOBAL(float, 0x0063edf4));
        *s5 = narrow_f32(zr);
        if ((fcom(zr, zero) & 0x0500u) == 0x0100u) {
            *s5 = 0.0f;
            inb = false;
        }
        const double fx = gp4::cdecl_<0x005db88c, double>(narrow(xr / cellW));
        *s4 = narrow_f32(ext(fx));
        const double fz = gp4::cdecl_<0x005db88c, double>(narrow(ext_f32(*s5) / cellH));
        int32_t cx = ftol_005daabc(ext_f32(*s4));
        const int32_t cz = ftol_005daabc(ext(fz));
        GP4_GLOBAL(int32_t, 0x009fb080) = cx;
        GP4_GLOBAL(int32_t, 0x009fb040) = cz;
        if (static_cast<uint32_t>(cx) >= gridW) {
            cx = static_cast<int32_t>(gridW - 1);
            GP4_GLOBAL(int32_t, 0x009fb080) = cx;
            inb = false;
        }
        if (static_cast<uint32_t>(cz) >= gridH) {
            GP4_GLOBAL(int32_t, 0x009fb040) = static_cast<int32_t>(gridH - 1);
            return 0;
        }
        if (!inb) {
            return 0;
        }
        GP4_GLOBAL(int32_t, 0x009fb094) = cx;
        GP4_GLOBAL(int32_t, 0x009fb04c) = cz;
        cellX = static_cast<uint32_t>(cx);
        cellZ = static_cast<uint32_t>(cz);
    } else {
        // box query: rectangle of cells between the min and max corners
        GP4_GLOBAL(uint8_t, 0x009fb058) = 1;
        GP4_GLOBAL(float, 0x009fb060) = x - rad;
        const float zmin = z - rad;
        GP4_GLOBAL(float, 0x009fb09c) = zmin;
        GP4_GLOBAL(float, 0x009fb068) = x + rad;
        GP4_GLOBAL(float, 0x009fb050) = z + rad;
        *s5 = zmin;

        Ext xr = ext_f32(GP4_GLOBAL(float, 0x009fb060)) - ext_f32(GP4_GLOBAL(float, 0x0063ede4));
        if ((fcom(xr, zero) & 0x0500u) == 0x0100u) {
            xr = zero;
        }
        Ext zr = ext_f32(*s5) - ext_f32(GP4_GLOBAL(float, 0x0063edf4));
        *s5 = narrow_f32(zr);
        if ((fcom(zr, zero) & 0x0500u) == 0x0100u) {
            *s5 = 0.0f;
        }
        const double fx = gp4::cdecl_<0x005db88c, double>(narrow(xr / cellW));
        *s4 = narrow_f32(ext(fx));
        const double fz = gp4::cdecl_<0x005db88c, double>(narrow(ext_f32(*s5) / cellH));
        int32_t cx = ftol_005daabc(ext_f32(*s4));
        int32_t cz = ftol_005daabc(ext(fz));
        GP4_GLOBAL(int32_t, 0x009fb080) = cx;
        GP4_GLOBAL(int32_t, 0x009fb040) = cz;
        if (static_cast<uint32_t>(cx) >= gridW) {
            cx = static_cast<int32_t>(gridW - 1);
            GP4_GLOBAL(int32_t, 0x009fb080) = cx;
        }
        if (static_cast<uint32_t>(cz) >= gridH) {
            cz = static_cast<int32_t>(gridH - 1);
            GP4_GLOBAL(int32_t, 0x009fb040) = cz;
        }

        Ext xm = ext_f32(GP4_GLOBAL(float, 0x009fb068)) - ext_f32(GP4_GLOBAL(float, 0x0063ede4));
        *reinterpret_cast<uint32_t*>(s5) = GP4_GLOBAL(uint32_t, 0x009fb050);
        if ((fcom(xm, zero) & 0x0500u) == 0x0100u) {
            xm = zero;
        }
        Ext zm = ext_f32(*s5) - ext_f32(GP4_GLOBAL(float, 0x0063edf4));
        *s5 = narrow_f32(zm);
        if ((fcom(zm, zero) & 0x0500u) == 0x0100u) {
            *s5 = 0.0f;
        }
        const double fx2 = gp4::cdecl_<0x005db88c, double>(narrow(xm / cellW));
        *s4 = narrow_f32(ext(fx2));
        const double fz2 = gp4::cdecl_<0x005db88c, double>(narrow(ext_f32(*s5) / cellH));
        int32_t cx2 = ftol_005daabc(ext_f32(*s4));
        int32_t cz2 = ftol_005daabc(ext(fz2));
        GP4_GLOBAL(int32_t, 0x009fb094) = cx2;
        GP4_GLOBAL(int32_t, 0x009fb04c) = cz2;
        if (static_cast<uint32_t>(cx2) >= gridW) {
            cx2 = static_cast<int32_t>(gridW - 1);
            GP4_GLOBAL(int32_t, 0x009fb094) = cx2;
        }
        if (static_cast<uint32_t>(cz2) >= gridH) {
            cz2 = static_cast<int32_t>(gridH - 1);
            GP4_GLOBAL(int32_t, 0x009fb04c) = cz2;
        }
        cellX = GP4_GLOBAL(uint32_t, 0x009fb080);
        cellZ = GP4_GLOBAL(uint32_t, 0x009fb040);
    }

    GP4_GLOBAL(uint32_t, 0x009fb044) = cellX;
    GP4_GLOBAL(uint32_t, 0x009fb05c) = cellZ;
    uint32_t cellIndex = gridW * cellZ + cellX;
    GP4_GLOBAL(uint32_t, 0x009fb07c) = cellIndex;
    if (GP4_GLOBAL(int32_t, 0x009fb038) != 1) {
        return 1;
    }

    const Unknown_00453630_Cell* cells =
        reinterpret_cast<const Unknown_00453630_Cell*>(GP4_GLOBAL(uint32_t, 0x009fb0a0));
    const Unknown_00453630_Tri* tris =
        reinterpret_cast<const Unknown_00453630_Tri*>(GP4_GLOBAL(uint32_t, 0x009fb0bc));
    const Unknown_00453630_Vert* verts =
        reinterpret_cast<const Unknown_00453630_Vert*>(GP4_GLOBAL(uint32_t, 0x009fb0c0));
    const Ext ey = ext_f32(GP4_GLOBAL(float, 0x009fb074));

    const Unknown_00453630_Cell* cell = cells + cellIndex;
    uint32_t i = GP4_GLOBAL(uint32_t, 0x009fb054);
    while (i < cell->Count04) {
        const Unknown_00453630_Tri* tri = tris + cell->Tris00[i];
        if ((fcom(ext_f32(verts[tri->Vert00[0]].Y04), ey) & 0x0500u) == 0x0100u) {
            return 1;
        }
        if ((fcom(ext_f32(verts[tri->Vert00[1]].Y04), ey) & 0x0500u) == 0x0100u) {
            return 1;
        }
        if ((fcom(ext_f32(verts[tri->Vert00[2]].Y04), ey) & 0x0500u) == 0x0100u) {
            return 1;
        }
        ++i;
        GP4_GLOBAL(uint32_t, 0x009fb054) = i;
    }
    for (;;) {
        ++cellX;
        GP4_GLOBAL(uint32_t, 0x009fb044) = cellX;
        if (cellX > GP4_GLOBAL(uint32_t, 0x009fb094)) {
            cellX = GP4_GLOBAL(uint32_t, 0x009fb080);
            GP4_GLOBAL(uint32_t, 0x009fb044) = cellX;
            ++cellZ;
            GP4_GLOBAL(uint32_t, 0x009fb05c) = cellZ;
        }
        GP4_GLOBAL(uint32_t, 0x009fb054) = 0;
        if (cellZ > GP4_GLOBAL(uint32_t, 0x009fb04c)) {
            return 0;
        }
        cellIndex = gridW * cellZ + cellX;
        GP4_GLOBAL(uint32_t, 0x009fb07c) = cellIndex;
        cell = cells + cellIndex;
        if (cell->Count04 == 0) {
            continue;
        }
        i = 0;
        do {
            const Unknown_00453630_Tri* tri = tris + cell->Tris00[i];
            if ((fcom(ext_f32(verts[tri->Vert00[0]].Y04), ey) & 0x0500u) == 0x0100u) {
                return 1;
            }
            if ((fcom(ext_f32(verts[tri->Vert00[1]].Y04), ey) & 0x0500u) == 0x0100u) {
                return 1;
            }
            if ((fcom(ext_f32(verts[tri->Vert00[2]].Y04), ey) & 0x0500u) == 0x0100u) {
                return 1;
            }
            ++i;
            GP4_GLOBAL(uint32_t, 0x009fb054) = i;
        } while (i < cell->Count04);
    }
}
GP4_IMPL(0x00453630, CollisionMesh_BeginQuery, "cdecl(f32[-41000..41000], f32[-100000..100000], f32[-41000..41000], i32{=0,1}, f32{=0.0,0.0,30000.0,-20000.0}) -> u8; globals=layout=mesh_00453330")
