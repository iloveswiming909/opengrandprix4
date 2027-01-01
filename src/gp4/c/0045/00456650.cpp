#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>
#include <gp4/types/Class_005f0588.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

extern "C" size_t __cdecl strlen(const char* s);

// The loader's keywords (indexes of the table 0x0063ef90) that open the sections of a mesh file.
enum MeshSection : uint32_t {
    kSectionTextures = 1,
    kSectionMaterials = 2,
    kSectionNodes = 0x17,
    kSectionNamedMatrices = 0x34,   // from version 5
    kSectionMatrices = 0x3b,        // from version 7
};

#pragma pack(push, 1)
struct MeshPart {
    uint8_t Unknown000[0x178];
    int32_t VertexCount178;
    uint8_t Unknown17c[0x50];
};
#pragma pack(pop)

typedef void(__fastcall* MeshSlot6_t)(Class_005f0548* self, void* edx, uint32_t index);

static void SkipLine(void* parser) {
    gp4::thiscall_<0x0045a2c0, void>(parser);
}

// Reads the keyword of the next section and tells whether it is the expected one.
static bool OpenSection(Class_005f0548* self, uint32_t section) {
    SkipLine(self->loader_21c);
    if (gp4::thiscall_<0x0045a330, uint32_t>(self->loader_21c) != section) return false;
    SkipLine(self->loader_21c);
    return true;
}

static bool HasMagic(const Class_005f0588* parser, const char* magic) {
    return gp4::cdecl_<0x005dbc90, int>(parser->field_08, magic, strlen(magic)) == 0;   // strncmp
}

static uint32_t Version(const Class_005f0548* self) {
    return *reinterpret_cast<const uint32_t*>(&self->pad_004[0x10]);
}

// Loads a mesh from a GP4MESHTXT or GP4MESHBIN file held by the parser: header, nodes, the matrix lists of newer
// versions, textures, materials and the parts. Leaves the total vertex count at +0x1f4 (not on a missing section).
// The tests run the binary form of version 7 whole; the text form only up to its version keyword.
// FUNCTION: GP4 0x00456650
uint8_t __fastcall CGP4Mesh_Load(Class_005f0548* self, void* /*edx*/, Class_005f0588* parser, int32_t option) {
    uint8_t loaded = 0;
    self->loader_21c = parser;
    gp4::thiscall_<0x004545e0, void>(self);

    const char* const textMagic = GP4_ARRAY(const char, 0x0063eee8);      // "GP4MESHTXT"
    const char* const binaryMagic = GP4_ARRAY(const char, 0x0063eedc);    // "GP4MESHBIN"
    if (HasMagic(parser, textMagic)) {
        parser->flag_10 = 0;
        gp4::thiscall_<0x0045a1c0, void>(parser, strlen(textMagic));
    } else if (HasMagic(parser, binaryMagic)) {
        parser->flag_10 = 1;
        gp4::thiscall_<0x0045a1c0, void>(parser, strlen(binaryMagic));
    }

    SkipLine(self->loader_21c);
    if ((gp4::thiscall_<0x00454800, int32_t>(self, &self->field_1ec, &self->flag_218) & 0xff) != 0) {
        if (!OpenSection(self, kSectionNodes)) return 0;
        gp4::thiscall_<0x00455200, int32_t>(self);          // MeshBin_ReadNodeTable
        if (Version(self) >= 7) {
            if (!OpenSection(self, kSectionMatrices)) return 0;
            gp4::thiscall_<0x00455d50, int32_t>(self);      // MeshFile_ReadMatrixSection
        }
        if (Version(self) >= 5) {
            if (!OpenSection(self, kSectionNamedMatrices)) return 0;
            gp4::thiscall_<0x00456190, int32_t>(self);      // MeshBin_ReadNamedMatrixList
        }
        if (!OpenSection(self, kSectionTextures)) return 0;
        gp4::thiscall_<0x004549a0, void>(self);
        if (!OpenSection(self, kSectionMaterials)) return 0;
        gp4::thiscall_<0x00454ab0, int32_t>(self);
        gp4::thiscall_<0x00456ea0, void>(self);             // texture list to array
        gp4::thiscall_<0x00456fb0, void>(self);             // material list to array

        const uint32_t count = self->field_1ec;
        self->records = nullptr;
        if (count != 0) {
            uint32_t* block = static_cast<uint32_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
                GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * sizeof(MeshPart) + 4));
            uint8_t* parts = nullptr;
            if (block != nullptr) {
                *block = count;
                parts = reinterpret_cast<uint8_t*>(block + 1);
                gp4::stdcall_<0x005dbb2e, void>(parts, sizeof(MeshPart), count, 0x00464e40, 0x00464e60);  // vector constructor
            }
            self->records = parts;
        }
        for (uint32_t i = 0; i < self->field_1ec; ++i) {
            const void* const* vtable = static_cast<const void* const*>(self->vtable);
            reinterpret_cast<MeshSlot6_t>(vtable[6])(self, nullptr, i);
            SkipLine(self->loader_21c);
            gp4::thiscall_<0x00464e20, void>(self->records + i * sizeof(MeshPart), self, i);
            gp4::thiscall_<0x004664d0, int32_t>(self->records + i * sizeof(MeshPart), parser, self->flag_218, option);
        }
        gp4::thiscall_<0x00458360, int32_t>(self, -1);
        loaded = 1;
    }

    self->field_1f4 = 0;
    const MeshPart* parts = reinterpret_cast<const MeshPart*>(self->records);
    for (uint32_t i = 0; i < self->field_1ec; ++i) {
        self->field_1f4 += parts[i].VertexCount178;
    }
    return loaded;
}
// The keywords of versions 6 and 7 (0x39 and 0x3a of the table 0x0063ef90) are set to "MSH6" and "MSH7" in the
// table and in the image. The version 6 cases stop at the texture section: the image is laid out for version 7.
// Every whole mesh has the flag at +0x218 set; versions below 5 are not run.
GP4_IMPL(0x00456650, CGP4Mesh_Load,
         "thiscall(ptr[0x298]:{0:u32{=0x005f0548}, 0x18:i32{=0,1,2}, 0x1ac:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, "
         "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, "
         "0x14b*4/1:u8{=0x41,0x42}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, 0x224:f32{=1.0}, 0x22c*4/4:u32{=3}, 0x280:f32{=1.0}, 0x294:u8{=1}}, "
         "ptr[0x214]:{8:ptr[0x300]:{"
         "0:u32{=0x4d345047}, 4:u32{=0x42485345,0x42485345,0x42485345,0x42485345,0x54485345}, 8:u16{=0x4e49,0x4e49,0x4e49,0x4e49,0x5458}, "
         "0xa:u32{=0x3748534d,0x3748534d,0x3748534d,0x3748534d,0x3648534d,0x41414141}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, "
         "0x11:u32{=0,1,2,3}, 0x15:u32{=0,1,2}, 0x19:u32{=0x13}, 0x1d:u32{=0x17,0x17,0x17,0x17,0x17,0x18}, 0x21:u32{=0x11}, 0x25:u32{=1}, "
         // the node
         "0x4e*32/4:f32[-4..4], 0x29:u32{=0x18}, 0x2d:u32{=0x615f6e22}, 0x31:u8{=0x22}, "
         "0x32:u32{=0x23}, 0x36:u32{=0xffffffff}, 0x3a:u32{=0x24}, 0x3e:u32{=0xffffffff}, 0x42:u32{=0x25}, 0x46:u32{=0xffffffff}, "
         "0x4a:u32{=0x19}, 0x5a:u32{=0x1a}, 0x6a:u32{=0x1b}, 0x7a:u32{=0x1c}, 0x8a:u32{=0x1f}, 0x9a:u32{=0x20}, 0xa2:u32{=0x31}, "
         "0xbe:u32{=0x30}, 0xc2:u32{=0xffffffff}, 0xc6:u32{=0xffffffff}, 0xce:u32{=0x2c}, 0xd2:u32[0..127], 0xd6:u32{=0x22,0,5}, 0xda:u32{=0x34,0x34,1}, 0xde:u32{=0x22}, "
         // one matrix, one named matrix
         "0xe2:u32{=0x3b,0x3b,0x3b,0x3b,0x3b,0x34}, 0xe6:u32{=0x11}, 0xea:u32{=1}, 0xee*3/4:u32, 0xfa:u32{=0x36}, 0xfe*16/4:f32, 0x13e:u32{=0x22}, "
         "0x142:u32{=0x34,0x34,0x34,0x34,0x34,0x3b}, 0x146:u32{=0x11}, 0x14a:u32{=1}, 0x14e:u32{=0x35}, 0x152:u32{=0x615f6e22}, 0x156:u8{=0x22}, "
         "0x157:u32[0..3],0x15b:u32{=0x36}, 0x15f*16/4:f32, 0x19f:u32{=0x22}, "
         // the texture g.tga, no materials
         "0x1a3:u32{=1,1,1,1,1,2}, 0x1a7:u32{=0x11}, 0x1ab:u32{=1}, 0x1af:u32{=0x742e6722}, 0x1b3:u16{=0x6167}, 0x1b5:u8{=0x22}, 0x1b6:u32{=0x22}, "
         "0x1ba:u32{=2,2,2,2,2,1}, 0x1be:u32{=0x11}, 0x1c2:u32{=0}, 0x1c6:u32{=0x22}, "
         // one part without faces, so no Direct3D mesh; the second of two parts finds no keyword
         "0x1ca:u32{=0x28}, 0x1ce:u32{=0}, 0x1d2:u32[0..400], 0x1d6:u32{=0,1,2,3}, 0x1da:u32{=0}, 0x1de:u32{=1}, "
         "0x1e2:u32{=0x16}, 0x1e6:u32{=0x11}, 0x1ea:u32{=5}, 0x1ee*5/0x14:u32[0..50], 0x1f2*5/0x14:u32[0..80], 0x1f6*5/0x14:u32[0..14], 0x1fa*5/0x14:u32{=0,0xffffffff}, 0x1fe*5/0x14:u32{=0,1}, 0x252:u32{=0x22}, "
         "0x256:u32{=0x21}, 0x25a:u32{=0x11}, 0x25e:u32{=1}, 0x262:u32{=0}, 0x266:u32{=1}, 0x26a:u32{=0}, 0x26e:u32{=0x22}, 0x272*2/4:u32{=0xffffffff}, "
         "0x280:u8{=0x0a}, 0x281*8/1:u8{=0x7e}}}, i32) -> u8; "
         "gfields={0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, "
         "0x0063f074:ptr[8]:{0:u32{=0x3648534d}}, 0x0063f078:ptr[8]:{0:u32{=0x3748534d}}, "
         "0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}}; files={*!:empty}; wall=1800")
