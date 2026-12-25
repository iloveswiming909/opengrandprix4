#include <gp4/gp4.h>

#pragma pack(push, 1)
// 12-byte table entry whose first dword is the id; the table ends with id 0.
struct Unknown_00503b70_Entry { uint32_t Id00; uint32_t Unknown04; uint32_t Unknown08; };
#pragma pack(pop)

// FUNCTION: GP4 0x00503b70
int __stdcall FUN_00503b70(Unknown_00503b70_Entry* entry) {
    while (entry->Id00 != 0) {
        gp4::stdcall_<0x00503f70, int>(entry);
        entry = entry + 1;
    }
    return 1;
}
GP4_IMPL(0x00503b70, FUN_00503b70, "stdcall(ptr[0x40]:{0:u32{=0,1,0x34,0x4a,0x73}, 0xc:u32{=0,1,0x35,0x52}, 0x18:u32{=0,0x8c,0xfb}, 0x24:u32{=0}}) -> i32")
