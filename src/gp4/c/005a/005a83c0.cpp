#include <gp4/gp4.h>

typedef void(__fastcall* DeleteFn)(void* self, void* edx, int flags);

// Releases the two owned sub-objects (+4, +8), the array of owned objects at +0x18 (count at +0x36), and
// frees the fifteen buffers the object holds; the vtable pointer is stamped at the start.
// FUNCTION: GP4 0x005a83c0
void __fastcall FUN_005a83c0(uint32_t* self, void* /*edx*/) {
    self[0] = 0x005f9a40;
    if (self[1] != 0) {
        void* obj = reinterpret_cast<void*>(self[1]);
        (*reinterpret_cast<DeleteFn*>(*reinterpret_cast<uint32_t*>(obj)))(obj, nullptr, 1);
    }
    if (self[2] != 0) {
        void* obj = reinterpret_cast<void*>(self[2]);
        (*reinterpret_cast<DeleteFn*>(*reinterpret_cast<uint32_t*>(obj)))(obj, nullptr, 1);
    }
    for (int i = 0; i < static_cast<int>(*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self) + 0x36)); i++) {
        void* obj = reinterpret_cast<void**>(self[6])[i];
        if (obj != nullptr) {
            (*reinterpret_cast<DeleteFn*>(*reinterpret_cast<uint32_t*>(obj)))(obj, nullptr, 1);
        }
    }
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[6]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[7]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[8]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[9]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0xb]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0xc]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[10]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[5]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0x15]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0x17]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0x16]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0x18]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0x19]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0x1a]));
    gp4::cdecl_<0x00446a60, int32_t>(reinterpret_cast<void*>(self[0x1b]));
}
GP4_IMPL(0x005a83c0, FUN_005a83c0, "thiscall(ptr[0x80]:{0x4:nptr[0x10]:{0:ptr[0x10]:{0*4/4:u32{=0x005a82b0}}}, 0x8:nptr[0x10]:{0:ptr[0x10]:{0*4/4:u32{=0x005a82b0}}}, 0x18:ptr[0x40]:{0*4/4:nptr[0x10]:{0:ptr[0x10]:{0*4/4:u32{=0x005a82b0}}}}, 0x36:u16[0..3]}) -> void")
