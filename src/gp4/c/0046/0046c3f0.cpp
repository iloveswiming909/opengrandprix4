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
// The renderer, its manager and the shaders are those of the mesh loader's spec (0x004569d0). Every flash file is the
// same GP4MESHBIN image: four objects, one per name (one letter sometimes differs), and one subset each.
#define FLASH_MANAGER \
    "ptr[0x900]:{4:ptr[0x10]:{4:u32{=0}, 8:ptr[16]:com=IDirect3DDevice8}, " \
    "8:u32[0..2], 0xc:u32{=0,1}, 0x18:u32{=0,8,0x10,0x20}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, " \
    "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, " \
    "0x14b:u8{=0x41,0x42}, 0x14c*7/1:u8{=0x41,0x42,0x5c,0}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}"
#define FLASH_GLOBALS \
    "0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, " \
    "0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}, 0x0063f058:ptr[8]:{0:u32{=0x3448534d}}"
#define FLASH_FILES "files={flash*.gp4!:buf[0x400]:{" \
    "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x11:u32{=1}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=4}, " \
    /* flashstart */ \
    "0x51*32/4:f32[-4..4], 0x25:u32{=0x18}, 0x29:u32{=0x616c6622}, 0x2d:u32{=0x74736873}, 0x31:u32{=0x22747261}, 0x2a:u8{=0x66,0x66,0x66,0x66,0x66,0x78}, " \
    "0x35:u32{=0x23}, 0x39:u32{=0xffffffff}, 0x3d:u32{=0x24}, 0x41:u32{=0xffffffff}, 0x45:u32{=0x25}, 0x49:u32{=0xffffffff}, 0x4d:u32{=0x19}, 0x5d:u32{=0x1a}, 0x6d:u32{=0x1b}, 0x7d:u32{=0x1c}, " \
    "0x8d:u32{=0x1f}, 0x9d:u32{=0x20}, 0xa5:u32{=0x31}, 0xc1:u32{=0x30}, 0xc5*2/4:u32{=0xffffffff}, 0xd1:u32{=0x2c}, 0xd5:u32[0..127], " \
    /* flashend */ \
    "0x103*32/4:f32[-4..4], 0xd9:u32{=0x18}, 0xdd:u32{=0x616c6622}, 0xe1:u32{=0x6e656873}, 0xe5:u16{=0x2264}, 0xde:u8{=0x66,0x66,0x66,0x66,0x66,0x78}, " \
    "0xe7:u32{=0x23}, 0xeb:u32{=0xffffffff}, 0xef:u32{=0x24}, 0xf3:u32{=0xffffffff}, 0xf7:u32{=0x25}, 0xfb:u32{=0xffffffff}, 0xff:u32{=0x19}, 0x10f:u32{=0x1a}, 0x11f:u32{=0x1b}, 0x12f:u32{=0x1c}, " \
    "0x13f:u32{=0x1f}, 0x14f:u32{=0x20}, 0x157:u32{=0x31}, 0x173:u32{=0x30}, 0x177*2/4:u32{=0xffffffff}, 0x183:u32{=0x2c}, 0x187:u32[0..127], " \
    /* flashstartreflect */ \
    "0x1be*32/4:f32[-4..4], 0x18b:u32{=0x18}, 0x18f:u32{=0x616c6622}, 0x193:u32{=0x74736873}, 0x197:u32{=0x72747261}, 0x19b:u32{=0x656c6665}, 0x19f:u16{=0x7463}, 0x1a1:u8{=0x22}, 0x190:u8{=0x66,0x66,0x66,0x66,0x66,0x78}, " \
    "0x1a2:u32{=0x23}, 0x1a6:u32{=0xffffffff}, 0x1aa:u32{=0x24}, 0x1ae:u32{=0xffffffff}, 0x1b2:u32{=0x25}, 0x1b6:u32{=0xffffffff}, 0x1ba:u32{=0x19}, 0x1ca:u32{=0x1a}, 0x1da:u32{=0x1b}, 0x1ea:u32{=0x1c}, " \
    "0x1fa:u32{=0x1f}, 0x20a:u32{=0x20}, 0x212:u32{=0x31}, 0x22e:u32{=0x30}, 0x232*2/4:u32{=0xffffffff}, 0x23e:u32{=0x2c}, 0x242:u32[0..127], " \
    /* flashendreflect */ \
    "0x277*32/4:f32[-4..4], 0x246:u32{=0x18}, 0x24a:u32{=0x616c6622}, 0x24e:u32{=0x6e656873}, 0x252:u32{=0x66657264}, 0x256:u32{=0x7463656c}, 0x25a:u8{=0x22}, 0x24b:u8{=0x66,0x66,0x66,0x66,0x66,0x78}, " \
    "0x25b:u32{=0x23}, 0x25f:u32{=0xffffffff}, 0x263:u32{=0x24}, 0x267:u32{=0xffffffff}, 0x26b:u32{=0x25}, 0x26f:u32{=0xffffffff}, 0x273:u32{=0x19}, 0x283:u32{=0x1a}, 0x293:u32{=0x1b}, 0x2a3:u32{=0x1c}, " \
    "0x2b3:u32{=0x1f}, 0x2c3:u32{=0x20}, 0x2cb:u32{=0x31}, 0x2e7:u32{=0x30}, 0x2eb*2/4:u32{=0xffffffff}, 0x2f7:u32{=0x2c}, 0x2fb:u32[0..127], " \
    /* texture g.tga, no materials */ \
    "0x2ff:u32{=0x22}, 0x303:u32{=1}, 0x307:u32{=0x11}, 0x30b:u32{=1}, 0x30f:u32{=0x742e6722}, 0x313:u16{=0x6167}, 0x315:u8{=0x22}, 0x316:u32{=0x22}, " \
    "0x31a:u32{=2}, 0x31e:u32{=0x11}, 0x322:u32{=0}, 0x326:u32{=0x22}, " \
    /* one part without vertices, five subsets, the first four owned by one object each */ \
    "0x32a:u32{=0x28}, 0x32e:u32[0..400], 0x332:u32{=0}, 0x336:u32{=0,1,2,3}, 0x33a:u32{=0}, 0x33e:u32{=1}, " \
    "0x342:u32{=0x16}, 0x346:u32{=0x11}, 0x34a:u32{=5}, 0x34e*5/0x14:u32[0..50], 0x352*5/0x14:u32[0..80], 0x356*5/0x14:u32[0..14], 0x35a*5/0x14:u32{=0,0xffffffff}, 0x35e*5/0x14:u32{=0,1}, 0x3b2:u32{=0x22}, " \
    "0x3b6:u32{=0x21}, 0x3ba:u32{=0x11}, 0x3be:u32{=4}, 0x3c2:u32{=0}, 0x3c6:u32{=1}, 0x3ca:u32{=0}, 0x3ce:u32{=1}, 0x3d2:u32{=1}, 0x3d6:u32{=1}, " \
    "0x3da:u32{=2}, 0x3de:u32{=1}, 0x3e2:u32{=2}, 0x3e6:u32{=3}, 0x3ea:u32{=1}, 0x3ee:u32{=3}, 0x3f2:u32{=0x22}, 0x3f6*2/4:u32{=0xffffffff}}, *!:empty}"
GP4_IMPL(0x0046c3f0, FUN_0046c3f0,
    "thiscall(ptr[0x4ec]:bytes, ptr[0x10]:{4:" FLASH_MANAGER ", 8:ptr[16]:com=IDirect3DDevice8}, i32) -> i32; "
    "corr={arg1+4*+4*+4:copy_always[arg1+4]}; "
    "gfields={" FLASH_GLOBALS "}; " FLASH_FILES "; comfail=off; maxinsn=16000000; wall=1800")
