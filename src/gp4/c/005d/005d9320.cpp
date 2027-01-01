#include <gp4/gp4.h>

#define DAT_009ed5d4 GP4_GLOBAL(const char*, 0x009ed5d4)
#define DAT_00b2e810 GP4_GLOBAL(uint8_t*, 0x00b2e810)

#pragma pack(push, 1)
struct Unknown_005d9320 {
    uint32_t Mesh00;
    uint32_t Alloc04;
    uint8_t pad08[8];
    uint32_t Vec10;
    uint32_t Vec14;
    uint32_t Vec18;
    uint8_t pad1c[0x14];
    uint8_t IsBin30;
    uint8_t pad31[0x7f];
    uint32_t ZeroB0;
    uint32_t ZeroB4;
    uint32_t ZeroB8;
    uint8_t padBc[4];
};
struct Mesh_005d9320 {
    uint8_t pad00[0x1b0];
    uint32_t Count1b0;
    uint8_t* Records1b4;
    uint8_t pad1b8[0x34];
    uint32_t Count1ec;
};
#pragma pack(pop)

static char* AppendText(char* dst, const char* src) {
    while (*src != 0) {
        *dst = *src;
        ++dst;
        ++src;
    }
    *dst = 0;
    return dst;
}

// Builds "<base>Objects\<name>" in a 256-byte stack buffer, zeroes the centre
// fields, flags a ".bin" suffix, and on that path hands the buffer to the menu
// mesh loader. Otherwise a "None" name just clears the mesh slot; any other name
// allocates a mesh slot, loads the mesh file, refreshes the environment fields,
// copies them into each record's texture slots and applies the shader to all.
// FUNCTION: GP4 0x005d9320
void __cdecl FUN_005d9320(gp4::Regs* r, const char* name) {
    Unknown_005d9320* const self = reinterpret_cast<Unknown_005d9320*>(r->ecx);
    char buffer[0x100];
    self->ZeroB0 = 0;
    self->ZeroB4 = 0;
    self->ZeroB8 = 0;
    char* end = AppendText(buffer, DAT_009ed5d4);
    end = AppendText(end, GP4_ARRAY(const char, 0x009edb68));
    end = AppendText(end, name);
    const uint32_t len = static_cast<uint32_t>(end - buffer);
    const bool isBin = len >= 4 && end[-4] == '.' && end[-3] == 'b' && end[-2] == 'i' && end[-1] == 'n';
    self->IsBin30 = isBin;
    gp4::Regs c = {};
    c.ecx = r->ecx;
    if (isBin) {
        const uint32_t args[1] = {reinterpret_cast<uint32_t>(buffer)};
        gp4::call_regs_stdcall(0x005d9720, c, args);
        r->edx = c.edx;
        return;
    }
    self->Mesh00 = 0;
    const char* none = GP4_ARRAY(const char, 0x0064b0d8);
    const char* a = name;
    while (*a == *none && *a != 0) {
        ++a;
        ++none;
    }
    if (*a == *none) {
        // A caller further up pushes edx with only its low byte set: the rest is what this function left there.
        r->edx = (reinterpret_cast<uint32_t>(end) & 0xffffff00u) | static_cast<uint8_t>(*a);
        return;
    }
    const uint32_t index = gp4::thiscall_<0x00450cb0, uint32_t>(GP4_FIELD(uint8_t*, DAT_00b2e810, 4), 3, 0);  // AllocateMesh
    self->Alloc04 = index;
    Mesh_005d9320* mesh = 0;
    if (index != 0xffffffffu) mesh = GP4_FIELD(Mesh_005d9320**, GP4_FIELD(uint8_t*, DAT_00b2e810, 4), 0x2c)[index];
    self->Mesh00 = reinterpret_cast<uint32_t>(mesh);
    gp4::thiscall_<0x004569d0, int32_t>(mesh, buffer, 0);  // LoadGP4MeshFile
    gp4::thiscall_<0x005d9680, void>(self);
    mesh = reinterpret_cast<Mesh_005d9320*>(self->Mesh00);
    for (uint32_t i = 0; i < mesh->Count1b0; ++i) {
        uint8_t* const record = mesh->Records1b4 + i * 0x34;
        uint32_t* const colour = reinterpret_cast<uint32_t*>(GP4_FIELD(uint8_t*, GP4_FIELD(uint8_t*, record, 8), 0x14) +
                                                             GP4_FIELD(uint32_t, record, 0xc) * 36 + 4);
        colour[2] = self->Vec14;
        colour[1] = self->Vec10;
        colour[0] = self->Vec18;
    }
    r->edx = reinterpret_cast<uint32_t>(mesh);
    for (uint32_t i = 0; i < reinterpret_cast<Mesh_005d9320*>(self->Mesh00)->Count1ec; ++i) {
        const uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(0x12);  // GetShader
        c.ecx = self->Mesh00;
        const uint32_t args[3] = {shader, 0xffffffffu, 1};
        gp4::call_regs_stdcall(0x00457260, c, args);  // ApplyShaderToObject
        r->edx = c.edx;
    }
}
GP4_IMPL(0x005d9320, FUN_005d9320, "regs(ecx:ptr[0x100]:bytes, arg0:ptr[0x20]:{0:u32{=0x656e6f4e,0x69622e78,0x69622e78,0x6873656d,0x69627878,0x6978,0x4e}, 4:u32{=0,0x6e}}) -> (edx); pop=4; gfields={0x009ed5d4:ptr[0x10]:{0:u32{=0x5c41,0x5c2e}}, 0x00b2e810:ptr[8]:{4:ptr[0x40]:{0x2c:u32{=0xa70000}}}, 0x00a70000:u32{=0xa70100}, 0x00a70004:u32{=0xa70100}, 0x00a702b0:u32{=0,1,2}, 0x00a702b4:u32{=0xa70400}, 0x00a702ec:u32{=0,1,2}, 0x00a70408:u32{=0xa70500}, 0x00a7040c:u32{=0,1}, 0x00a7043c:u32{=0xa70540}, 0x00a70440:u32{=0,2}, 0x00a70514:u32{=0xa70600}, 0x00a70554:u32{=0xa70700}}; model=0x450cb0+0x4569d0+0x5d9680+0x45ee70+0x457260+0x5d9720")
