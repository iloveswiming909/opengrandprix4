#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ProgressInfo { uint32_t Unknown00; uint32_t Value; };
#pragma pack(pop)

// Shows popup 0x109, then fills control 0x19a with the value at info+4.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00503940
void __stdcall MenuBridge_ShowProgressPopup(const ProgressInfo* info) {
    gp4::cdecl_<0x005b4ac0, void>(0x109, 0);
    gp4::cdecl_<0x005b4b70, void>(0x19a, 0);
    gp4::cdecl_<0x005b4b90, void>(0x19a, info->Value);
}
GP4_IMPL(0x00503940, MenuBridge_ShowProgressPopup, "stdcall(ptr[0x10]:{4:i32}) -> void; gfields={0x00b2dd0c:nptr[0x2800]:{0x648:u8{=0}}, 0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1}, 0x50:u32{=0}, 0x4c:u32{=0}}, 0x009ed5b4:u32{=0,2,4}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=1,2,3,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
