#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MeshNode_0046c3f0 {
    uint8_t Unknown00[8];
    uint32_t** Rows08;
    uint32_t RowIndex0c;
    uint8_t Unknown10[0x24];
};
struct Mesh_0046c3f0 {
    uint8_t Unknown000[0x1b0];
    uint32_t Count1b0;
    MeshNode_0046c3f0* Nodes1b4;
};
struct CrowdFlashEntry_0046c3f0 {
    int32_t State00;
    uint8_t Unknown04[0x14];
};
struct CrowdFlash_0046c3f0 {
    void* Owner00;
    Mesh_0046c3f0* Objects04[4];
    uint32_t Unknown14;
    int32_t MeshIndices18[4];
    uint32_t Unknown28;
    uint32_t Unknown2c;
    uint8_t Unknown30[0xc];
    CrowdFlashEntry_0046c3f0 Entries3c[50];
};
#pragma pack(pop)

static void CopyString_0046c3f0(char* dst, const char* src) {
    int i = 0;
    char c;
    do {
        c = src[i];
        dst[i] = c;
        ++i;
    } while (c != '\0');
}

// Constructor for the crowd start/finish flash objects: loads the four flash meshes, resolves
// their named objects, applies shader 8 and marks the selected node rows, then initialises the
// fifty crowd slots. Returns this. If any object name is absent the constructor returns early.
// FUNCTION: GP4 0x0046c3f0
uint32_t __fastcall FUN_0046c3f0(CrowdFlash_0046c3f0* self, void* /*edx*/, void* owner, uint32_t arg2) {
    char path[200];
    char objectName[200];

    self->Owner00 = owner;
    self->Unknown14 = arg2;

    for (int i = 0; i < 4; ++i) {
        switch (i) {
        case 0:
            CopyString_0046c3f0(path, GP4_ARRAY(const char, 0x00640a48));
            CopyString_0046c3f0(objectName, GP4_ARRAY(const char, 0x00640a3c));
            break;
        case 1:
            CopyString_0046c3f0(path, GP4_ARRAY(const char, 0x00640a20));
            CopyString_0046c3f0(objectName, GP4_ARRAY(const char, 0x00640a14));
            break;
        case 2:
            CopyString_0046c3f0(path, GP4_ARRAY(const char, 0x006409ec));
            CopyString_0046c3f0(objectName, GP4_ARRAY(const char, 0x006409d8));
            break;
        case 3:
            CopyString_0046c3f0(path, GP4_ARRAY(const char, 0x006409b4));
            CopyString_0046c3f0(objectName, GP4_ARRAY(const char, 0x006409a4));
            break;
        }

        void* resourceManager = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->Owner00) + 4);
        const int32_t meshIndex = gp4::thiscall_<0x00450c20, int32_t>(
            resourceManager, path, 0, 0, 3, 1, 3, 3);
        self->MeshIndices18[i] = meshIndex;

        Mesh_0046c3f0* mesh;
        if (meshIndex == -1) {
            mesh = 0;
        } else {
            uint8_t* manager = reinterpret_cast<uint8_t*>(resourceManager);
            uint32_t* meshTable = *reinterpret_cast<uint32_t**>(manager + 0x2c);
            mesh = reinterpret_cast<Mesh_0046c3f0*>(meshTable[meshIndex]);
        }
        self->Objects04[i] = mesh;

        const uint32_t objectIndex = gp4::thiscall_<0x00457200, uint32_t>(mesh, objectName);
        if (objectIndex == 0xffffffffu) {
            return reinterpret_cast<uint32_t>(self);
        }

        const uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(8);
        gp4::Regs regs = {};
        regs.ecx = reinterpret_cast<uint32_t>(mesh);
        regs.edx = objectIndex;
        const uint32_t shaderArgs[3] = {shader, 0xffffffffu, 1u};
        gp4::call_regs_stdcall<3>(0x00457260, regs, shaderArgs);

        MeshNode_0046c3f0* node;
        if (objectIndex < mesh->Count1b0) {
            node = mesh->Nodes1b4 + objectIndex;
        } else {
            node = 0;
        }
        uint32_t* row = node->Rows08[0] + node->RowIndex0c * 5;
        *row |= 0x100;
        row = node->Rows08[0] + node->RowIndex0c * 5;
        *row |= 4;
    }

    self->Unknown28 = 100;
    self->Unknown2c = 50;
    for (int i = 0; i < 50; ++i) {
        self->Entries3c[i].State00 = -1;
    }
    return reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x0046c3f0, FUN_0046c3f0, "thiscall(ptr[0x4ec]:bytes, ptr[8]:{4:ptr[0x48]:{0x04:ptr[0x08]:{0x04:ptr[0x44]:layout=vec_00450b20}, 0x2c:ptr[0x40]:{0*16/4:u32{=0}}@heap, 0x38:u32{=0xffffffff}, 0x44:u32{=4}}}, i32) -> i32")
