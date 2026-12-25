#include <gp4/gp4.h>

#define DAT_00b348e0 GP4_GLOBAL(uint8_t*, 0x00b348e0)
#define DAT_00b4763c GP4_GLOBAL(uint8_t*, 0x00b4763c)
#define DAT_00b471c4 GP4_GLOBAL(uint8_t*, 0x00b471c4)
#define DAT_00b47614 GP4_GLOBAL(uint8_t*, 0x00b47614)
#define DAT_00b47620 GP4_GLOBAL(uint8_t*, 0x00b47620)

// Tears down the objects owned by this object and the global renderer/UI objects. Returns the pointer at
// 0x00b471c4 when destroyGlobal is zero, otherwise 0 (after destroying that object).
// FUNCTION: GP4 0x005b7060
int32_t __fastcall FUN_005b7060(uint8_t* self, void* /*edx*/, int32_t arg) {
    const uint8_t destroyGlobal = static_cast<uint8_t>(arg);
    int32_t result = 0;
    self[0x68f] = 1;
    gp4::thiscall_<0x005c0330, void>(DAT_00b348e0, 0);
    GP4_GLOBAL(uint8_t, 0x009ed5c4) = 1;
    if (GP4_GLOBAL(int32_t, 0x00abc0b0) == 0) {
        while (self[0x68f] != 0) {
            gp4::thiscall_<0x005b6550, void>(self);
        }
    } else {
        gp4::thiscall_<0x005b6fc0, void>(self);
    }
    gp4::thiscall_<0x005bc2b0, void>(GP4_ARRAY(uint8_t, 0x00b30498));
    gp4::thiscall_<0x005c26a0, void>(DAT_00b348e0);
    uint8_t* device = DAT_00b348e0;
    if (device != 0) {
        gp4::thiscall_<0x005c02d0, void>(device);
        gp4::cdecl_<0x00446a60, void>(device);
    }
    gp4::thiscall_<0x005bb3d0, void>(GP4_ARRAY(uint8_t, 0x00b36aa0));
    gp4::thiscall_<0x005bb900, void>(GP4_ARRAY(uint8_t, 0x00b2ee40));
    uint8_t* buffer = DAT_00b4763c;
    if (buffer != 0) {
        gp4::thiscall_<0x005c2510, void>(buffer);
        gp4::cdecl_<0x00446a60, void>(buffer);
        DAT_00b4763c = 0;
    }
    uint8_t*& first = *reinterpret_cast<uint8_t**>(self + 8);
    if (first != 0) {
        gp4::thiscall_<0x005c1250, void>(first);
        first = 0;
    }
    uint8_t*& second = *reinterpret_cast<uint8_t**>(self + 0x26c8);
    if (second != 0) {
        gp4::thiscall_<0x005c1250, void>(second);
        second = 0;
    }
    uint8_t* array = *reinterpret_cast<uint8_t**>(self + 0x10);
    if (array != 0) {
        int32_t* block = reinterpret_cast<int32_t*>(array) - 1;
        gp4::stdcall_<0x005dbbb0, void>(array, 0x70, *block, reinterpret_cast<void*>(0x005c0490));
        gp4::cdecl_<0x00446a60, void>(block);
    }
    *reinterpret_cast<int32_t*>(self + 4) = 0;
    if (destroyGlobal != 0) {
        if (DAT_00b471c4 != 0) {
            gp4::thiscall_<0x005bcc50, void>(DAT_00b471c4);
            uint8_t* object = DAT_00b471c4;
            if (object != 0) {
                gp4::thiscall_<0x005bcc40, void>(object);
                gp4::cdecl_<0x00446a60, void>(object);
            }
            DAT_00b471c4 = 0;
        }
    } else {
        result = reinterpret_cast<int32_t>(DAT_00b471c4);
    }
    uint8_t* owned = *reinterpret_cast<uint8_t**>(self + 0x26a0);
    if (owned != 0) {
        gp4::thiscall_<0x005c23d0, void>(owned);
        gp4::cdecl_<0x00446a60, void>(owned);
    }
    gp4::thiscall_<0x005b8e10, void>(GP4_ARRAY(uint8_t, 0x00b36ac0), destroyGlobal != 0 ? 1 : 0);
    gp4::thiscall_<0x005b94e0, void>(GP4_ARRAY(uint8_t, 0x00b36ab8));
    gp4::thiscall_<0x005b96d0, void>(GP4_ARRAY(uint8_t, 0x00b2ec28));
    gp4::thiscall_<0x005b9e60, void>(GP4_ARRAY(uint8_t, 0x00b475c8));
    gp4::thiscall_<0x005badb0, void>(GP4_ARRAY(uint8_t, 0x00b308d8));
    uint8_t* list = DAT_00b47614;
    if (list != 0) {
        int32_t* block = reinterpret_cast<int32_t*>(list) - 1;
        gp4::stdcall_<0x005dbbb0, void>(list, 0xf0, *block, reinterpret_cast<void*>(0x005c2ad0));
        gp4::cdecl_<0x00446a60, void>(block);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x444) {
        uint8_t* extra = DAT_00b47620;
        if (extra != 0) {
            int32_t* block = reinterpret_cast<int32_t*>(extra) - 1;
            gp4::stdcall_<0x005dbbb0, void>(extra, 0x24, *block, reinterpret_cast<void*>(0x005c3a80));
            gp4::cdecl_<0x00446a60, void>(block);
        }
    }
    gp4::thiscall_<0x005bd190, void>(self + 0x26d0);
    return result;
}
GP4_IMPL(0x005b7060, FUN_005b7060, "thiscall(ptr[0x26f0]:{0x8:nptr[0x40]:{0x18:u32{=0}}, 0x10:nptr[0x80]+4:{0:u32{=0}}, 0x26a0:nptr[0x100]:{0:u32{=0}}, 0x26c8:nptr[0x40]:{0x18:u32{=0}}, 0x26dc:nptr[0x84]+4:{0:u32[0..3]}}, i32{=0,1}) -> i32; comfail=off; globals=layout=d3ddev_00b2e808; gfields={0x00b348e0:ptr[0x100]:{0x38:ptr[16]:com=IDirect3DVertexBuffer8, 0x44:u32{=1,2}}, 0x00abc0b0:u32{=1}, 0x00b4763c:nptr[0x40]:{0x20:nptr[16]:com=IDirect3DVertexBuffer8}, 0x00b471c4:nptr[0x40]:{8:u32{=0}}, 0x00b47614:nptr[0x80]+4:{0:u32{=0}}, 0x00b47620:nptr[0x80]+4:{0:u32{=0}}, 0x00b2ec24:u32{=0x443,0x444,0x445}, 0x00b304c0:u8{=0,1}}")
