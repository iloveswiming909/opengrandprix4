#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00470c50 {
    uint8_t Unknown00[0x48];
    int32_t Field48;
    void* Field4c;
    void* Field50;
    uint8_t Unknown54[0xc9c - 0x54];
    int32_t FieldC9C;
    uint8_t UnknownCA0[0xcb4 - 0xca0];
    int32_t FieldCB4;
    int32_t FieldCB8;
};
#pragma pack(pop)

#define DAT_009fa95c GP4_GLOBAL(int32_t, 0x009fa95c)

// Selects the mirror cockpit texture ("MirroredCar.tga"): asks the texture manager for the
// texture record, stores its record ids, sets the texture base path to "cars\cockpits\",
// binds the render object and keeps the resulting handle at +0x48.
// FUNCTION: GP4 0x00470c50
int __fastcall FUN_00470c50(Unknown_00470c50* self, void* /*edx*/) {
    const int32_t flag = DAT_009fa95c;
    const int32_t cb4 = self->FieldCB4;
    const int32_t cb8 = self->FieldCB8;

    gp4::Regs regs{};
    regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->Field50));
    regs.edx = static_cast<uint32_t>(cb8);
    const uint32_t create_args[5] = {static_cast<uint32_t>(cb4), static_cast<uint32_t>(cb8), 0x17, 0x50,
                                     static_cast<uint32_t>(flag != 1)};
    gp4::call_regs_stdcall<5>(0x0045e2d0, regs, create_args);
    const int32_t texture = static_cast<int32_t>(regs.eax);
    self->FieldC9C = texture;

    void* const host = self->Field4c;
    void* const texmgr = GP4_FIELD(void*, host, 4);
    const int32_t index = gp4::thiscall_<0x0045e770, int>(self->Field50, texture);
    uintptr_t record = 0;
    if (index != -1) {
        record = static_cast<uintptr_t>(GP4_FIELD(uint32_t, texmgr, 0x24)) +
                 static_cast<uint32_t>(index) * 0x4c;
    }

    self->FieldCB4 = GP4_FIELD(int32_t, reinterpret_cast<void*>(record), 0x18);
    self->FieldCB8 = GP4_FIELD(int32_t, reinterpret_cast<void*>(record), 0x1c);
    self->Field48 = 0;

    gp4::Regs backup{};
    backup.eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(host));
    backup.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(texmgr));
    backup.edx = static_cast<uint32_t>(self->FieldCB8);
    gp4::call_regs(0x0044f5c0, backup);

    uint32_t path_arg[1] = {
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(const char, 0x00642974)))};
    backup.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(texmgr));
    gp4::call_regs_stdcall<1>(0x0044f4f0, backup, path_arg);

    const int32_t texindex = gp4::thiscall_<0x00450710, int>(
        texmgr, GP4_ARRAY(const char, 0x00642964), 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
    gp4::thiscall_<0x0044f5e0, void>(texmgr);

    uint32_t local[4] = {0, 0, static_cast<uint32_t>(self->FieldCB4),
                         static_cast<uint32_t>(self->FieldCB8)};
    const int32_t result = gp4::cdecl_<0x0045b890, int>(
        static_cast<int32_t>(reinterpret_cast<intptr_t>(host)),
        static_cast<int32_t>(reinterpret_cast<intptr_t>(&local[0])), texindex, -1);
    self->Field48 = result;
    return result;
}
// The engine (+0x4c), its texture manager and the owner of the render-texture atlas (+0x50) are one object
// graph, as in the game: the corr rules tie the back links. The texture file exists but is empty.
GP4_IMPL(0x00470c50, FUN_00470c50,
         "thiscall(ptr[0xcc0]:{0xcb4:u32{=32,64,100}, 0xcb8:u32{=32,64,100}, "
         "0x4c:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x570:u32{=0xffffffff}, 4:ptr[0xba0]:{4:u32{=0}, "
         "8:u32{=3}, 0x18:u32{=0,8}, 0x24:ptr[0x260]:{0*3/0x4c:u32{=0,1,2,3}, "
         "0x004:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x31}}, 0x050:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x32}}, "
         "0x09c:ptr[0x10]:{0:u32{=0x415c3a43}, 4:u32{=0x33}}}@heap, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=8}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, 0x8ec:u8{=0,1,2,3}, 0x8f0:u32{=0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}}, "
         "0x50:ptr[0x118]:{4:u32{=0}, 8:u32[0..8], 0xc:ptr[0xe0]:bytes@heap, 0x10:u32{=1}, 0x14:ptr[0x20]:bytes@heap, "
         "0x104:u8{=0,1}, 0x108:u32{=8}, 0x10c:u32{=8}, 0x110:ptr[0x100]:{0*16/1:u8{=0,0,0,1}}}}) -> i32; "
         "corr={arg0+0x4c*+4*+4:copy_always[arg0+0x4c], arg0+0x50*+4:copy_always[arg0+0x4c]}; "
         "gfields={0x009fa95c:u32{=0,1}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0}}; "
         "files={*!:empty}; comfail=off:IDirect3DVertexBuffer8::Lock+IDirect3DTexture8::GetSurfaceLevel; wall=1800")
