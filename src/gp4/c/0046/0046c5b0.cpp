#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct FlashObjectNode {  // one named object of a mesh, 0x94 bytes
    uint8_t Unknown00[0xc];
    float Local0C[16];
    uint8_t Unknown4C[0x40];
    float* World8C;
    uint8_t Unknown90[4];
};
struct FlashMeshData {
    uint8_t Unknown00[8];
    FlashObjectNode* Nodes08;
};
struct FlashMeshObject {
    uint8_t Unknown00[8];
    FlashMeshData* Data08;
    int32_t Node0C;
    uint8_t Unknown10[0x24];
};
struct FlashMesh {
    void** Vtable;
    uint8_t Unknown04[0x1ac];
    uint32_t ObjectCount1B0;
    FlashMeshObject* Objects1B4;
    uint8_t Unknown1B8[0x40];
    uint8_t SingleObject1F8;
    uint8_t Unknown1F9[3];
    int32_t Object1FC;
};
struct Flash {
    float Position00[3];
    int32_t State0C;
    int32_t Unknown10;
    float Unknown14;
};
struct FlashSystem {
    uint8_t Unknown00[8];
    FlashMesh* Mesh08;
    void* Table0C;
    void* Table10;
    uint8_t Unknown14[0x1c];
    Flash Flashes30[50];
    float Unknown4E0;
};
#pragma pack(pop)

#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)
#define DAT_005f0774 GP4_GLOBAL(float, 0x005f0774)
#define DAT_005f0778 GP4_GLOBAL(double, 0x005f0778)
#define S_FLASHENDREFLECT GP4_ARRAY(const char, 0x006409a4)

typedef void(__thiscall* DrawObject_t)(FlashMesh* mesh, int object, int, int);

// Draws the reflections of the active camera flashes: each flash object is mirrored in the ground
// height below it and drawn with its vertical scale negated, then the scale is put back.
// FUNCTION: GP4 0x0046c5b0
void __fastcall FUN_0046c5b0(FlashSystem* self, void* /*edx*/) {
    using namespace gp4::x87;
    if (self->Unknown4E0 < DAT_005f0778) return;

    gp4::thiscall_<0x00457580, uint32_t>(self->Table0C, 1.0f, -1);
    gp4::thiscall_<0x00457580, uint32_t>(self->Table10, 1.0f, -1);

    for (int i = 0; i < 50; i++) {
        const Flash* flash = &self->Flashes30[i];
        if (flash->State0C == -1 || flash->Unknown14 > DAT_005f0774) continue;

        FlashMesh* mesh = self->Mesh08;
        const int object = gp4::thiscall_<0x00457200, int>(mesh, S_FLASHENDREFLECT);
        float position[3] = {flash->Position00[0], flash->Position00[1], flash->Position00[2]};
        gp4::thiscall_<0x00457a90, void>(mesh, position[0], position[1], position[2], -1);
        float unused[1];
        gp4::thiscall_<0x00457b80, int>(mesh, position, unused, object);

        float ground;
        if (gp4::cdecl_<0x00453330, int>(position[0], position[1], position[2], &ground) == -1) continue;
        if (!(ground < position[1])) ground = position[1];

        const Ext height = ext_f32(position[1]) - ext_f32(ground);
        float matrix[16];
        if (mesh->SingleObject1F8) {
            const FlashMeshObject* entry = &mesh->Objects1B4[mesh->Object1FC];
            const float* local = entry->Data08->Nodes08[entry->Node0C].Local0C;
            const Ext mirrored = ext_f32(ground) - height - fchs(ext_f32(position[1]));
            for (int k = 0; k < 16; k++) ((uint32_t*)matrix)[k] = ((const uint32_t*)local)[k];
            matrix[13] = narrow_f32(mirrored);
        } else {
            const FlashMeshObject* entry = mesh->ObjectCount1B0 ? mesh->Objects1B4 : nullptr;
            const float* world = entry->Data08->Nodes08[entry->Node0C].World8C;
            for (int k = 0; k < 16; k++) ((uint32_t*)matrix)[k] = ((const uint32_t*)world)[k];
            matrix[13] = narrow_f32(ext_f32(matrix[13]) - (height + height));
        }

        float mirror[16];
        gp4::stdcall_<0x0055ccbb, void*>(mirror, 1.0f, -1.0f, 1.0f);  // D3DXMatrixScaling
        gp4::stdcall_<0x0055c3ee, void*>(matrix, mirror, matrix);     // D3DXMatrixMultiply

        float scaleX, scaleY, scaleZ;
        gp4::thiscall_<0x00457a20, void>(mesh, &scaleX, &scaleY, &scaleZ, -1);
        gp4::thiscall_<0x00457960, void>(mesh, scaleX, narrow_f32(ext_f32(scaleY) * ext_f32(DAT_005f06b0)), scaleZ, -1);
        gp4::thiscall_<0x004578c0, void>(mesh, matrix, -1);
        ((DrawObject_t)mesh->Vtable[4])(mesh, -1, 0, 0);
        gp4::thiscall_<0x00457960, void>(mesh, scaleX, scaleY, scaleZ, -1);
    }
}
GP4_IMPL(0x0046c5b0, FUN_0046c5b0,
         "thiscall(ptr[0x4ec]:{*bytes,"
         "0x08:ptr[0x2a0]:{*bytes,0:ptr[0x14]:u32{=0x005a8350},"
         "0x1b0:u32{=1,2,3},"
         "0x1b4:ptr[0x400]:{*bytes,0x4*4/0x34:u32{=0},0x8*4/0x34:ptr[0x10]:{0:ptr[0x60]:bytes,4:ptr[0x180]:bytes,"
         "8:ptr[0x500]:{*bytes,0x8c*4/0x94:ptr[0x40]:f32,0x90*4/0x94:u8{=0,1}},0xc:i32[0..3]},"
         "0xc*4/0x34:i32{=0}},"
         "0x1bc:ptr[0xf0]:bytes,"
         "0x1c0:ptr[0x250]:{*bytes,0x90*4/0x94:u8{=0,1},0x91*4/0x94:u8{=0,1}},"
         "0x1c4:ptr[0x40]:i32{=-1},"
         "0x1d0:ptr[0x440]:{0:u32{=0x73616c66,0x41414141},4:u32{=0x646e6568},"
         "8:u32{=0x6c666572},0xc:u32{=0x00746365}},"
         "0x1f8:u8{=0,1},0x1fc:i32{=0},0x294:u8{=0}},"
         "0x0c:ptr[0x200]:{0x1b0:u32[0..4],0x1b4:ptr[0x100]:{8*4/0x34:ptr[0x10]:{0:ptr[0x100]:f32},"
         "0xc*4/0x34:i32[0..4]}},"
         "0x10:ptr[0x200]:{0x1b0:u32[0..4],0x1b4:ptr[0x100]:{8*4/0x34:ptr[0x10]:{0:ptr[0x100]:f32},"
         "0xc*4/0x34:i32[0..4]}},"
         "0x30*50/0x18:f32{=-1.0,0.0,0.5,1.0}, 0x34*50/0x18:f32{=0.0,0.5,1.0,5.0}, 0x38*50/0x18:f32{=-1.0,0.0,0.5,1.0}, "
         "0x3c*50/0x18:i32{=0xffffffff,0xffffffff,0xffffffff,0xffffffff,0xffffffff,0}, "
         "0x44*50/0x18:f32{=-1.0,0.0,9999.0,20000.0},"
         "0x4e0:f32{=-1.0,3.4e38}}) -> void; gfields={"
         "0x0063ede4:f32{=0.0},0x0063edf4:f32{=0.0},"
         "0x009fb0ac:u32{=2},0x009fb0b0:u32{=2},"
         "0x009fb0b4:f32{=1.0},0x009fb0b8:f32{=1.0},"
         "0x009fb0a0:ptr[0x18]:{0*4/6:ptr[0x4]:u16{=0},4*4/6:u16{=1}},"
         "0x009fb0bc:ptr[0x18]:{0:u16{=0},2:u16{=1},4:u16{=2},6:u16{=2},"
         "8:f32{=0.0},0xc:f32{=2.0},0x10:f32{=0.0},0x14:f32{=0.0}},"
         "0x009fb0c0:ptr[0x24]:{0:f32{=-1000000.0},4:f32{=-1.0},8:f32{=-1000000.0},"
         "0xc:f32{=1000000.0},0x10:f32{=1.0},0x14:f32{=-1000000.0},"
         "0x18:f32{=0.0},0x1c:f32{=1.0},0x20:f32{=1000000.0}},"
         "0x009fb2d0:u32{=0x3f800000}}")
