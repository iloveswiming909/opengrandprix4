#include <gp4/gp4.h>

// Walks the twenty object pointers at 0x009fb3f8; for each non-null one it flushes the shared
// renderer object at 0x009fb44c (0x0044a980, 0x0044cc80, 0x0044d440) and then calls virtual slot 1
// of the object.
// FUNCTION: GP4 0x0045ebc0
void __cdecl FUN_0045ebc0() {
    typedef void(__fastcall * Slot_t)(void* self, void* edx);
    for (uint32_t off = 0; off < 0x50; off += 4) {
        void* obj = GP4_GLOBAL(void*, 0x009fb3f8 + off);
        if (obj != nullptr) {
            gp4::thiscall_<0x0044a980, int>(GP4_GLOBAL(void*, 0x009fb44c));
            gp4::thiscall_<0x0044cc80, int>(GP4_GLOBAL(void*, 0x009fb44c));
            gp4::thiscall_<0x0044d440, int>(GP4_GLOBAL(void*, 0x009fb44c));
            void* cur = GP4_GLOBAL(void*, 0x009fb3f8 + off);
            Slot_t slot = (*reinterpret_cast<Slot_t**>(cur))[1];
            slot(cur, nullptr);
        }
    }
}
GP4_IMPL(0x0045ebc0, FUN_0045ebc0, "cdecl() -> void; gfields={0x009fb3f8*20/4:nptr[8]:{0:ptr[16]:{4:u32{=0x005cb680}}}, 0x009fb44c:ptr[0x24c0]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8[0..3], 0x1fa4:u8[0..1], 0x1fac:u8[0..1], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x559:u8[0..2]}}")
