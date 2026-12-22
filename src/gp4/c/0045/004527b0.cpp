#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004527b0_Vert {
    float X00;
    float Y04;
    float Z08;
};
struct Unknown_004527b0_Tri {
    uint16_t Vert00[3];      // vertex indices into the mesh at [0x9fb0c0]
    uint8_t Unknown06[0x12]; // surface code and plane: not read here
};
#pragma pack(pop)

// Cell callback the caller pushes: 0x452c30 (cell counter) in the counting pass and
// 0x452c60 (slot writer) in the fill pass. Args: triangle index, cell x, cell y, then the
// clamped cell range minx, miny, maxx, maxy.
typedef void(__cdecl* CellCallback_004527b0)(int index, int x, int y, int minx, int miny,
                                             int maxx, int maxy);

// ftol(floor(v)): the CRT floor 0x005db88c takes a double and leaves the result on the
// x87 stack; the CRT float-to-int routine 0x005daabc truncates it to eax.
static int FloorToInt_004527b0(double v) {
    const double f = gp4::cdecl_<0x005db88c, double>(v);
    gp4::Regs r = {};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, gp4::x87::ext(f));
    gp4::call_regs(0x005daabc, r);
    return (int)r.eax;
}

// Walks the collision-mesh triangles (0x18-byte records at [0x9fb0bc], count [0x9fb0c4],
// vertices at [0x9fb0c0]). A triangle is used only when all three x are inside
// [0x63ede4..0x63ede8] and all three z inside [0x63edf4..0x63edf8]. Its x/z bounding box
// is shifted by the grid origin, clamped below at [0x5f0420] (0.0), divided by the cell
// size [0x9fb0b4]/[0x9fb0b8], floored by the CRT and clamped to the grid dimensions
// [0x9fb0ac]x[0x9fb0b0]; cb is then invoked once per covered cell. Returns the triangle
// counter (the count at loop exit).
// FUNCTION: GP4 0x004527b0
int __cdecl CollisionMesh_MapTrianglesToCells(CellCallback_004527b0 cb) {
    using namespace gp4::x87;
    const Ext c0 = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    uint32_t i = 0;
    for (; i < GP4_GLOBAL(uint32_t, 0x009fb0c4); ++i) {
        const Unknown_004527b0_Tri* tris = GP4_GLOBAL(const Unknown_004527b0_Tri*, 0x009fb0bc);
        const Unknown_004527b0_Vert* verts = GP4_GLOBAL(const Unknown_004527b0_Vert*, 0x009fb0c0);
        const Unknown_004527b0_Vert* v0 = &verts[tris[i].Vert00[0]];
        const Unknown_004527b0_Vert* v1 = &verts[tris[i].Vert00[1]];
        const Unknown_004527b0_Vert* v2 = &verts[tris[i].Vert00[2]];
        const float x0 = v0->X00, x1 = v1->X00, x2 = v2->X00;
        const float y0 = v0->Y04, y1 = v1->Y04, y2 = v2->Y04;
        const float z0 = v0->Z08, z1 = v1->Z08, z2 = v2->Z08;
        (void)y0; (void)y1; (void)y2;
        const Ext minX = ext_f32(GP4_GLOBAL(float, 0x0063ede4));
        const Ext maxX = ext_f32(GP4_GLOBAL(float, 0x0063ede8));
        const Ext minZ = ext_f32(GP4_GLOBAL(float, 0x0063edf4));
        const Ext maxZ = ext_f32(GP4_GLOBAL(float, 0x0063edf8));
        const Ext ex0 = ext_f32(x0), ex1 = ext_f32(x1), ex2 = ext_f32(x2);
        const Ext ez0 = ext_f32(z0), ez1 = ext_f32(z1), ez2 = ext_f32(z2);
        uint32_t s;
        // x below the grid minimum or above the maximum, z likewise: skip the triangle
        // (and eax,0x100 on C0 for the low bound; test ah,0x41/jp on C0|C3 for the high).
        if ((fcom(ex0, minX) & 0x100u) != 0) continue;
        if ((fcom(ex1, minX) & 0x100u) != 0) continue;
        if ((fcom(ex2, minX) & 0x100u) != 0) continue;
        s = fcom(ex0, maxX) & 0x4100u; if (s == 0 || s == 0x4100u) continue;
        s = fcom(ex1, maxX) & 0x4100u; if (s == 0 || s == 0x4100u) continue;
        s = fcom(ex2, maxX) & 0x4100u; if (s == 0 || s == 0x4100u) continue;
        if ((fcom(ez0, minZ) & 0x100u) != 0) continue;
        if ((fcom(ez1, minZ) & 0x100u) != 0) continue;
        if ((fcom(ez2, minZ) & 0x100u) != 0) continue;
        s = fcom(ez0, maxZ) & 0x4100u; if (s == 0 || s == 0x4100u) continue;
        s = fcom(ez1, maxZ) & 0x4100u; if (s == 0 || s == 0x4100u) continue;
        s = fcom(ez2, maxZ) & 0x4100u; if (s == 0 || s == 0x4100u) continue;

        // min/max of the three x (test ah,5 on C0|C2 for min; and eax,0x4100 on C0|C3 for
        // max): the original stores the selected vertex float, never the compared value.
        float minx, maxx, minz, maxz;
        if ((fcom(ex0, ex1) & 0x500u) == 0x100u) {
            minx = ((fcom(ex0, ex2) & 0x500u) == 0x100u) ? x0 : x2;
        } else {
            minx = ((fcom(ex1, ex2) & 0x500u) == 0x100u) ? x1 : x2;
        }
        if ((fcom(ex0, ex1) & 0x4100u) != 0) {
            maxx = ((fcom(ex1, ex2) & 0x4100u) != 0) ? x2 : x1;
        } else {
            maxx = ((fcom(ex0, ex2) & 0x4100u) != 0) ? x2 : x0;
        }
        if ((fcom(ez0, ez1) & 0x500u) == 0x100u) {
            minz = ((fcom(ez0, ez2) & 0x500u) == 0x100u) ? z0 : z2;
        } else {
            minz = ((fcom(ez1, ez2) & 0x500u) == 0x100u) ? z1 : z2;
        }
        if ((fcom(ez0, ez1) & 0x4100u) != 0) {
            maxz = ((fcom(ez1, ez2) & 0x4100u) != 0) ? z2 : z1;
        } else {
            maxz = ((fcom(ez0, ez2) & 0x4100u) != 0) ? z2 : z0;
        }

        const float cellx = GP4_GLOBAL(float, 0x009fb0b4);
        const float cellz = GP4_GLOBAL(float, 0x009fb0b8);
        // Low ends: stored as f32 (0 when under the base). High ends: the x difference
        // stays on the x87 stack at extended precision, the z one is narrowed to f32.
        float sxmin, szmin, szmax;
        Ext d = ext_f32(minx) - minX;
        sxmin = ((fcom(c0, d) & 0x4100u) != 0) ? narrow_f32(d) : 0.0f;
        d = ext_f32(minz) - minZ;
        szmin = ((fcom(c0, d) & 0x4100u) != 0) ? narrow_f32(d) : 0.0f;
        const uint32_t bx = (uint32_t)FloorToInt_004527b0(narrow(ext_f32(sxmin) / ext_f32(cellx)));
        const uint32_t bz = (uint32_t)FloorToInt_004527b0(narrow(ext_f32(szmin) / ext_f32(cellz)));
        Ext dxmax = ext_f32(maxx) - minX;
        if ((fcom(c0, dxmax) & 0x4100u) == 0)
            dxmax = c0;
        d = ext_f32(maxz) - minZ;
        szmax = ((fcom(c0, d) & 0x4100u) != 0) ? narrow_f32(d) : 0.0f;
        const uint32_t ex = (uint32_t)FloorToInt_004527b0(narrow(dxmax / ext_f32(cellx)));
        const uint32_t ez = (uint32_t)FloorToInt_004527b0(narrow(ext_f32(szmax) / ext_f32(cellz)));

        // Cell indices clamped to dimension-1 (unsigned compares).
        uint32_t lo_x = bx, hi_x = ex, lo_z = bz, hi_z = ez;
        const uint32_t w = GP4_GLOBAL(uint32_t, 0x009fb0ac) - 1;
        if (w < lo_x) lo_x = w;
        if (w < hi_x) hi_x = w;
        const uint32_t h = GP4_GLOBAL(uint32_t, 0x009fb0b0) - 1;
        if (h < lo_z) lo_z = h;
        if (h < hi_z) hi_z = h;

        if (lo_z <= hi_z) {
            uint32_t y = lo_z;
            do {
                if (lo_x <= hi_x) {
                    uint32_t x = lo_x;
                    do {
                        cb((int)i, (int)x, (int)y, (int)lo_x, (int)lo_z, (int)hi_x,
                           (int)hi_z);
                        ++x;
                    } while (x <= hi_x);
                }
                ++y;
            } while (y <= hi_z);
        }
    }
    return (int)i;
}
GP4_IMPL(0x004527b0, CollisionMesh_MapTrianglesToCells, "cdecl(u32{=0x00452c30,0x00452c60}) -> i32; gfields={0x009fb0a0:ptr[24]:{0*4/6:ptr[64]:bytes,4*4/6:u16[0..7]},0x009fb0ac:u32{=1,2},0x009fb0b0:u32{=1,2},0x009fb0b4:f32[1..80],0x009fb0b8:f32[1..80],0x009fb0bc:ptr[96]:{0*4/24:u16[0..2],2*4/24:u16[0..2],4*4/24:u16[0..2]},0x009fb0c0:ptr[36]:{0*3/12:f32[-30..30],4*3/12:f32[-1..1],8*3/12:f32[-30..30]},0x009fb0c4:u32[0..4],0x0063ede4:f32[-40..-20],0x0063ede8:f32[20..40],0x0063edf4:f32[-40..-20],0x0063edf8:f32[20..40]}")
