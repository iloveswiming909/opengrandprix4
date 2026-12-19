#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Entry_00485080 {
    uint8_t Unknown00[8];
    uint8_t* Block08;  // +0x14 holds the pointer to the 0x24-byte rows
    uint32_t Row0c;
    uint8_t Unknown10[0x24];
};
struct Mesh_00485080 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Entry_00485080* Entries1b4;
};
struct Cockpit_00485080 {
    uint8_t Unknown00[0xd7c];
    float Value0d7c;
    float Value0d80;
};
#pragma pack(pop)

#define DAT_005f092c GP4_GLOBAL(float, 0x005f092c)
#define DAT_005f0930 GP4_GLOBAL(float, 0x005f0930)
#define DAT_005f0934 GP4_GLOBAL(float, 0x005f0934)
#define DAT_005f0938 GP4_GLOBAL(float, 0x005f0938)
#define DAT_00644280 GP4_GLOBAL(uint32_t, 0x00644280)
#define DAT_00644284 GP4_GLOBAL(uint32_t, 0x00644284)
#define DAT_00644288 GP4_GLOBAL(uint32_t, 0x00644288)
#define cockpitMesh GP4_GLOBAL(Mesh_00485080*, 0x00a4d5ec)
#define cockpitPointer GP4_GLOBAL(Cockpit_00485080*, 0x00a4fcc8)

static uint32_t* rowOf(Mesh_00485080* mesh, uint32_t index) {
    Entry_00485080* e = 0;
    if (index < mesh->Count1b0) {
        e = &mesh->Entries1b4[index];
    }
    return (uint32_t*)(*(uint8_t**)(e->Block08 + 0x14) + 4 + e->Row0c * 0x24);
}

// Writes the mirror shader constants (a colour dword, fixed values and two scaled cockpit values) into the
// rows of the two mesh entries selected by DAT_00644280 / DAT_00644284.
// FUNCTION: GP4 0x00485080
void __cdecl SetCockpitMirrorShaderParameters(void) {
    Cockpit_00485080* cp = cockpitPointer;
    Mesh_00485080* mesh = cockpitMesh;
    const gp4::x87::Ext a = gp4::x87::ext_f32(cp->Value0d7c) * gp4::x87::ext_f32(DAT_005f0938);
    const gp4::x87::Ext b = gp4::x87::ext_f32(cp->Value0d80) * gp4::x87::ext_f32(DAT_005f0934);
    uint32_t* row1 = rowOf(mesh, DAT_00644280);
    uint32_t* row2 = rowOf(mesh, DAT_00644284);
    const float vA = gp4::x87::narrow_f32(a + gp4::x87::ext_f32(DAT_005f0930));
    row1[0] = DAT_00644288;
    row2[0] = DAT_00644288;
    row1[5] = *(const uint32_t*)&vA;
    row1[1] = 0xbe8f5c29u;
    row1[2] = 0;
    const float vB = gp4::x87::narrow_f32(b + gp4::x87::ext_f32(DAT_005f092c));
    row1[3] = 0;
    row1[4] = 0x3f800000u;
    row1[6] = 0;
    row2[1] = 0xbe8f5c29u;
    row2[2] = 0;
    row2[3] = 0;
    row2[5] = *(const uint32_t*)&vB;
    row2[6] = 0;
    row2[4] = 0x3f800000u;
}
GP4_IMPL(0x00485080, SetCockpitMirrorShaderParameters, "cdecl() -> void; gfields={0x00a4fcc8:ptr[0xd90]:f32[-100..100], 0x00a4d5ec:ptr[0x200]:{0x1b0:u32{=2}, 0x1b4:ptr[0x70]:{0x8:ptr[0x20]:{0x14:ptr[0x100]:bytes}, 0xc:u32[0..3], 0x3c:ptr[0x20]:{0x14:ptr[0x100]:bytes}, 0x40:u32[0..3]}}, 0x00644280:u32{=0,1}, 0x00644284:u32{=0,1}}")
