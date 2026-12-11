#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Vtable slot 25 of Class_005fa138: lazily creates (size 0x1da8, ctor 0x005cf850) or destroys the
// helper object kept at +0x158, depending on whether global 0x00b47650 equals the field at +0x28.
// FUNCTION: GP4 0x005bff30
void __fastcall FUN_005bff30(Class_005fa138* self, void* /*edx*/) {
    gp4::thiscall_<0x005c0050, int>(self);
    if (GP4_GLOBAL(uint8_t, 0x009ed5cd) == 0) {
        if (GP4_GLOBAL(uint32_t, 0x00b47650) == static_cast<uint32_t>(self->field_28)) {
            if (self->field_158 == nullptr) {
                void* obj = gp4::cdecl_<0x00446a40, void*>(0x1da8u);
                void* made = nullptr;
                if (obj != nullptr) {
                    uint32_t a1bc = GP4_FIELD(uint32_t, self, 0x1bc);
                    float f = gp4::thiscall_<0x005cc430, float>(reinterpret_cast<void*>(self->field_138));
                    made = gp4::thiscall_<0x005cf850, void*>(obj, f, self->field_18c, a1bc, self->field_74[0],
                                                              self->field_138);
                }
                self->field_158 = made;
                gp4::thiscall_<0x005be310, int>(self, 0);
            }
        } else if (self->field_158 != nullptr) {
            gp4::thiscall_<0x005cfd20, int>(self->field_158);
            gp4::cdecl_<0x00446a60, int>(reinterpret_cast<uint32_t>(self->field_158));
            self->field_158 = nullptr;
        }
    }
    gp4::thiscall_<0x005cebf0, int>(self);
}
GP4_IMPL(0x005bff30, FUN_005bff30, "thiscall(ptr[0x5e0]:{0:u32{=0x005fa138}, 0x5d4:u32{=0}, 0x28:u32{=0,1}, 0x4c:u32{=0}, 0x9c:u32{=0}, 0x138:ptr[0x2151c]:layout=fontnode_hit_00b2ec28, 0x158:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x178:i32[0..3], 0x18c:i32{=1,2}}) -> void; gfields={0x009ed5cd:u8{=0,1}, 0x00b47650:u32{=0,1}, 0x00b308e0*4/4:u32{=0}}; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808")
