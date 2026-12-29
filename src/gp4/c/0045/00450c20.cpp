#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>

#pragma pack(push, 1)
struct MeshTable_450c20 {
    uint8_t Unknown00[0x2c];
    Class_005f0548** Items2c;
};
#pragma pack(pop)

typedef void (__stdcall* OutputDebugStringA_fn)(const char*);

// FUNCTION: GP4 0x00450c20
int32_t __fastcall FUN_00450c20(MeshTable_450c20* self, void* /*edx*/, const char* path,
                                uint32_t type, int32_t mode, int32_t a3, int32_t a4, int32_t a5,
                                int32_t a6) {
    uint32_t index = gp4::thiscall_<0x00450cb0, uint32_t>(self, type, mode);
    Class_005f0548* mesh = self->Items2c[index];
    mesh->values_22c[0] = a3;
    mesh->values_22c[1] = a4;
    mesh->values_22c[2] = a5;
    mesh->values_22c[3] = a6;
    gp4::thiscall_<0x004569d0, int32_t>(mesh, path, 0);
    const bool ok = gp4::thiscall_<0x004596f0, bool>(mesh);
    if (!ok) {
        const OutputDebugStringA_fn dbg = GP4_IAT(OutputDebugStringA_fn, 0x5f0290);
        dbg(GP4_ARRAY(const char, 0x0063eab4));
        dbg(path);
        dbg(GP4_ARRAY(const char, 0x0063ea9c));
    }
    return static_cast<int32_t>(index);
}
#define M_ "ptr[0x2a0]:{0:ptr[0x10]:{0xc:u32{=0x005a82a0,0x00456650}}, 0x1ac:ptr[0xc]:{4:ptr[0x400]:{0x24:ptr[0x260]:layout=texrecs_00451540, 0x28:ptr[0x2a0]:layout=texrefs_00451370, 0x14b*260/1:u8{=0,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48}}}, 0x1ec:u32{=1}, 0x1f0:ptr[0x1cc]:{0x130:u32{=0,1}}}"
GP4_IMPL(0x00450c20, FUN_00450c20, "thiscall(ptr[0x48]:{0x04:ptr[0x08]:{0x04:ptr[0x44]:layout=vec_00450b20}, 0x2c:ptr[0x40]:{0:" M_ ", 4*15/4:u32{=0}}@heap, 0x38:u32{=0}, 0x44:u32{=1,2,3,4}}, ptr[0x20]:u8{0x41,0x61,0x5c,0x2e,0x6a,0x61,0x6d,0}, u32{=0,1,2,3,4}, i32{=0}, i32, i32, i32, i32) -> i32; gfields={0x00a05c28:u32{=0}}; emu=skip:win32 GetFullPathNameA")
