#include <gp4/gp4.h>

// Passes the dword-rounded 0xa000-byte block at 0x0068d5bc to 0x004dd7f0 on the object held in 0x00a539c0.
static __declspec(noinline) int BlockBytes(const int32_t* begin, const int32_t* end) {
    return (int)(end - begin) * 4;
}

// FUNCTION: GP4 0x0049efc0
void __cdecl FUN_0049efc0() {
    gp4::thiscall_<0x004dd7f0, int>(GP4_GLOBAL(void*, 0x00a539c0), GP4_ARRAY(int32_t, 0x0068d5bc),
                                    BlockBytes(GP4_ARRAY(int32_t, 0x0068d5bc), GP4_ARRAY(int32_t, 0x006975bc)));
}
GP4_IMPL(0x0049efc0, FUN_0049efc0, "cdecl() -> void; gfields={0x00a539c0:ptr[0x100]:{0x48:ptr[0xe00]:bytes, 0x58:ptr[0x100]:bytes, 0x60:ptr[0x100]:bytes}, 0x0068d5bc*2048/4:u32, 0x0068d5c0:u32[0..8], 0x006971fb:u8{0,1,0x7f,0x80}}")
