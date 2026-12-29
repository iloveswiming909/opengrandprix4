#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ResourceManager_00481810 {
    uint8_t Unknown00[0x2c];
    void** Meshes2c;
};
struct RenderEngine_00481810 {
    uint8_t Unknown00[4];
    ResourceManager_00481810* Manager04;
};
struct CGP4Vdu_00481810 {
    void* Text00;                      // CGP4VduText, null when its allocation fails
    uint32_t Unknown04;                // second argument
    uint8_t Unknown08;
    uint8_t Enabled09;                 // 0x00645954 is set
    uint8_t Unknown0a;
    uint8_t Unknown0b;
    RenderEngine_00481810* Engine0c;
    void* Mesh10;                      // the pit monitor
    uint8_t Unknown14;
    uint8_t Unknown15[3];
    uint32_t Unknown18;
    uint8_t Unknown1c[0x10];           // +0x28: the vertex buffer 0x00481c30 creates
    int32_t MeshIndex2c;
};
#pragma pack(pop)
static_assert(sizeof(CGP4Vdu_00481810) == 0x30, "object size");

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

#define DAT_00645954 GP4_GLOBAL(int32_t, 0x00645954)
#define DAT_00a4b92c GP4_GLOBAL(uint8_t, 0x00a4b92c)
#define DAT_00a4b930 GP4_GLOBAL(uint32_t, 0x00a4b930)

// Constructor of the pit monitor (VDU): loads its mesh, builds the text object and the vertex buffer of the
// screen. Returns this.
// The spec's mesh file is the small GP4MESHBIN image of 0x004569d0; in some cases its version keyword is wrong and
// the mesh stays empty.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00481810
CGP4Vdu_00481810* __fastcall CGP4Vdu_Ctor(CGP4Vdu_00481810* self, void* /*edx*/, RenderEngine_00481810* engine,
                                          uint32_t arg2, void* textSource) {
    self->Engine0c = engine;
    self->Unknown08 = 0;
    self->Unknown0a = 1;
    self->Unknown14 = 0;
    self->Enabled09 = DAT_00645954 != 0 ? 1 : 0;
    self->Unknown18 = 0;

    char path[200];
    const char* const name = GP4_ARRAY(const char, 0x006438f4);        // "cars\pit_monitor.gp4"
    char ch;
    int32_t i = 0;
    do {
        ch = name[i];
        path[i] = ch;
        i++;
    } while (ch != 0);
    const int32_t index = gp4::thiscall_<0x00450c20, int32_t>(engine->Manager04, path, 0, 0, 3, 1, 3, 3);
    self->MeshIndex2c = index;
    void* mesh = index == -1 ? nullptr : self->Engine0c->Manager04->Meshes2c[index];
    self->Mesh10 = mesh;
    gp4::thiscall_<0x00457810, uint32_t>(mesh, 1, -1);

    void* memory = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x5c);
    self->Text00 = memory == nullptr
                       ? nullptr
                       : gp4::thiscall_<0x004820d0, void*>(memory, engine, textSource, self->Mesh10);
    self->Unknown04 = arg2;
    gp4::thiscall_<0x00481c30, void>(self);
    DAT_00a4b92c = 0;
    DAT_00a4b930 = 0;
    return self;
}
GP4_IMPL(0x00481810, CGP4Vdu_Ctor,
         "thiscall(ptr[0x40]:bytes, ptr[0x10]:{4:ptr[0x48]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, "
         "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, "
         "0x14b:u8{=0x41,0x42}, 0x14c*7/1:u8{=0x41,0x42,0x5c,0}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, 0x2c:ptr[0x40]:{0*16/4:u32{=0}}@heap, 0x38:u32{=0xffffffff,0,1,2,3}, 0x44:u32{=4}}}, u32, "
         "ptr[0x100]:{0x10:u32[0..3], 0x14:u8{=0,0x41}, 0x18:ptr[0x80]+1:u8{=1,2,0x41,0x42}, 0x1c:u32[0..0x10], 0x20:u32{=0x20}, "
         "0x24*4/16:u8{=0,0x41}, 0x28*4/16:ptr[0x80]+1:u8{=1,2,0x41,0x42}, 0x2c*4/16:u32[0..0x10], 0x30*4/16:u32{=0x20}}) -> i32; "
         "gfields={0x00645954:u32{=0,1,0x100}, 0x00a4b92c:u32, 0x00a4b930:u32, "
         "0x00a4dc28:ptr[0xc]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=1}, 0xb90:ptr[0x3000]:{8:u32{=0}}, 0xb98:u32{=0xffffffff}}}, "
         "0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, "
         "0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}, 0x0063f058:ptr[8]:{0:u32{=0x3448534d}}}; "
         "files={*.tga!:empty, *.gp4:buf[0x1b0]:{"
         "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d,0x3448534d,0x41414141}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x11:u32{=1}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=1}, "
         "0x4a*32/4:f32[-4..4], 0x25:u32{=0x18}, 0x29:u32{=0x615f6e22}, 0x2d:u8{=0x22}, "
         "0x2e:u32{=0x23}, 0x32:u32{=0xffffffff}, 0x36:u32{=0x24}, 0x3a:u32{=0xffffffff}, 0x3e:u32{=0x25}, 0x42:u32{=0xffffffff}, "
         "0x46:u32{=0x19}, 0x56:u32{=0x1a}, 0x66:u32{=0x1b}, 0x76:u32{=0x1c}, 0x86:u32{=0x1f}, 0x96:u32{=0x20}, 0x9e:u32{=0x31}, "
         "0xba:u32{=0x30}, 0xbe:u32{=0xffffffff}, 0xc2:u32{=0xffffffff}, 0xca:u32{=0x2c}, 0xce:u32[0..127], "
         "0xd2:u32{=0x22}, 0xd6:u32{=1}, 0xda:u32{=0x11}, 0xde:u32{=1}, 0xe2:u32{=0x742e6722}, 0xe6:u16{=0x6167}, 0xe8:u8{=0x22}, 0xe9:u32{=0x22}, "
         "0xed:u32{=2}, 0xf1:u32{=0x11}, 0xf5:u32{=0}, 0xf9:u32{=0x22}, "
         "0xfd:u32{=0x28}, 0x101:u32[0..400], 0x105:u32{=0}, 0x109:u32{=0,1,2,3}, 0x10d:u32{=0}, 0x111:u32{=1}, "
         "0x115:u32{=0x16}, 0x119:u32{=0x11}, 0x11d:u32{=5}, 0x121*5/0x14:u32[0..50], 0x125*5/0x14:u32[0..80], 0x129*5/0x14:u32[0..14], 0x12d*5/0x14:u32{=0,0xffffffff}, 0x131*5/0x14:u32{=0,1}, 0x185:u32{=0x22}, "
         "0x189:u32{=0x21}, 0x18d:u32{=0x11}, 0x191:u32{=1}, 0x195:u32{=0}, 0x199:u32{=1}, 0x19d:u32{=0}, 0x1a1:u32{=0x22}, 0x1a5*2/4:u32{=0xffffffff}}}; "
         "comfail=off:IDirect3DVertexBuffer8::Lock; allocfail=0x5c#1; wall=1800")
