#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>
#include <gp4/types/Class_005f0588.h>

// Stack block of the Class_005f0588 parser object (ctor 0x0045a070 / dtor 0x0045a0e0).
// The mesh loader (vtable 0x005f0548 slot 3, 0x00456650 CGP4Mesh_Load) takes its address
// as the parser argument.
#pragma pack(push, 1)
struct ParserBlock_004569d0 {
    Class_005f0588 parser;              // +0x00
    uint8_t pad[0x214 - 0x14];
};
#pragma pack(pop)

// CGP4Mesh_Load: thiscall(mesh, parser, param) -> al (bool)
typedef int32_t (__fastcall* CGP4Mesh_Load_t)(Class_005f0548* self, void* /*edx*/,
                                              Class_005f0588* parser, int32_t param);

// Loads the mesh file `path` into the mesh object: copies the name to the object's name
// field, opens the parser on the file, then runs the mesh loader through vtable slot 3
// between the texture base path backup/restore. Returns the loader's boolean in al; the
// upper eax bits are whatever the parser destructor left.
// FUNCTION: GP4 0x004569d0
int32_t __fastcall LoadGP4MeshFile(Class_005f0548* self, void* /*edx*/, const char* path, int32_t param) {
    // Copy the file name to the object's name field, through the terminating NUL.
    char* dst = reinterpret_cast<char*>(&self->field_0a0);
    if (dst != path) {
        for (size_t k = 0; ; ++k) {
            dst[k] = path[k];
            if (path[k] == 0) break;
        }
    }
    ParserBlock_004569d0 block;
    gp4::thiscall_<0x0045a070, int32_t>(&block.parser);              // Class_005f0588_Constructor
    int32_t loaded = 0;
    if ((gp4::thiscall_<0x0045a110, int32_t>(&block.parser, path) & 0xff) != 0) {   // FUN_0045a110
        gp4::thiscall_<0x0044f5c0, void>(                            // BackupTextureBasePath
            *reinterpret_cast<void**>(reinterpret_cast<char*>(self->owner) + 4));
        gp4::thiscall_<0x0044f4f0, int32_t>(                         // SetTextureBasePath
            *reinterpret_cast<void**>(reinterpret_cast<char*>(self->owner) + 4), path);
        const void* const* vt = reinterpret_cast<const void* const*>(self->vtable);
        CGP4Mesh_Load_t load = reinterpret_cast<CGP4Mesh_Load_t>(vt[3]);
        if ((load(self, nullptr, &block.parser, param) & 0xff) != 0) {
            loaded = 1;
        }
        gp4::thiscall_<0x0044f5e0, void>(                            // RestoreTextureBasePath
            *reinterpret_cast<void**>(reinterpret_cast<char*>(self->owner) + 4));
    }
    const int32_t cleaned = gp4::thiscall_<0x0045a0e0, int32_t>(&block.parser);   // Class_005f0588_Destructor
    return (cleaned & ~0xff) | loaded;
}
// Every file holds one small GP4MESHBIN mesh: a node, a texture, no materials and a part without vertices. Its
// version keyword is wrong in some cases, so the loader fails. The version 4 keyword (0x32 of the loader's table
// 0x0063ef90) is set to "MSH4" in the table and in the file.
GP4_IMPL(0x004569d0, LoadGP4MeshFile,
         "thiscall(ptr[0x298]:{0:u32{=0x005f0548}, 0x18:i32{=0,1,2}, 0x1ac:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, "
         "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, "
         "0x14b:u8{=0x41,0x42}, 0x14c*7/1:u8{=0x41,0x42,0x5c,0}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, 0x224:f32{=1.0}, 0x22c*4/4:u32{=3}, 0x280:f32{=1.0}, 0x294:u8{=1}}, "
         "ptr[0x20]:{0:u8{=0x41,0x61}, 1*14/1:u8{=0x41,0x61,0x5c,0x2e,0}}, i32) -> i32; "
         "gfields={0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, 0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}, 0x0063f058:ptr[8]:{0:u32{=0x3448534d}}}; "
         "files={*.tga!:empty, *:buf[0x1b0]:{"
         "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d,0x3448534d,0x41414141}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x11:u32{=1}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=1}, "
         "0x4a*32/4:f32[-4..4], 0x25:u32{=0x18}, 0x29:u32{=0x615f6e22}, 0x2d:u8{=0x22}, "
         "0x2e:u32{=0x23}, 0x32:u32{=0xffffffff}, 0x36:u32{=0x24}, 0x3a:u32{=0xffffffff}, 0x3e:u32{=0x25}, 0x42:u32{=0xffffffff}, "
         "0x46:u32{=0x19}, 0x56:u32{=0x1a}, 0x66:u32{=0x1b}, 0x76:u32{=0x1c}, 0x86:u32{=0x1f}, 0x96:u32{=0x20}, 0x9e:u32{=0x31}, "
         "0xba:u32{=0x30}, 0xbe:u32{=0xffffffff}, 0xc2:u32{=0xffffffff}, 0xca:u32{=0x2c}, 0xce:u32[0..127], "
         "0xd2:u32{=0x22}, 0xd6:u32{=1}, 0xda:u32{=0x11}, 0xde:u32{=1}, 0xe2:u32{=0x742e6722}, 0xe6:u16{=0x6167}, 0xe8:u8{=0x22}, 0xe9:u32{=0x22}, "
         "0xed:u32{=2}, 0xf1:u32{=0x11}, 0xf5:u32{=0}, 0xf9:u32{=0x22}, "
         "0xfd:u32{=0x28}, 0x101:u32[0..400], 0x105:u32{=0}, 0x109:u32{=0,1,2,3}, 0x10d:u32{=0}, 0x111:u32{=1}, "
         "0x115:u32{=0x16}, 0x119:u32{=0x11}, 0x11d:u32{=5}, 0x121*5/0x14:u32[0..50], 0x125*5/0x14:u32[0..80], 0x129*5/0x14:u32[0..14], 0x12d*5/0x14:u32{=0,0xffffffff}, 0x131*5/0x14:u32{=0,1}, 0x185:u32{=0x22}, "
         "0x189:u32{=0x21}, 0x18d:u32{=0x11}, 0x191:u32{=1}, 0x195:u32{=0}, 0x199:u32{=1}, 0x19d:u32{=0}, 0x1a1:u32{=0x22}, 0x1a5*2/4:u32{=0xffffffff}}}")
