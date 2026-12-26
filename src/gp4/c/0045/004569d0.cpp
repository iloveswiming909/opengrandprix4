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
GP4_IMPL(0x004569d0, LoadGP4MeshFile, "thiscall(ptr[0x2a0]:{0:ptr[0x10]:{0xc:u32{=0x005a82a0,0x00456650}}, 0x1ac:ptr[0xc]:{4:ptr[0x400]:{0x24:ptr[0x260]:layout=texrecs_00451540, 0x28:ptr[0x2a0]:layout=texrefs_00451370, 0x14b*260/1:u8{=0,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48}}}}, ptr[0x20]:u8{0x41,0x61,0x5c,0x2e,0,0x3a}, i32{=0}) -> i32; gfields={0x00a05c28:u32{=0}}; emu=skip:win32 GetFullPathNameA")
