#include <gp4/gp4.h>

// Drains the two queue tables at 0x00643b20 (9 slots) and 0x00643b48 (4 slots per step): each slot holds an
// index into the 0x4c-byte records at self+0x24; while the record is in use it is released through
// 0x00451220, then the slot is set to -1. The original reuses its argument slot as the inner counter.
// FUNCTION: GP4 0x004841d0
static __declspec(noinline) uint32_t* Escape_004841d0(uint32_t* p) { return p; }

void __cdecl RenderManager_DrainReleaseQueues(uint32_t argSlot) {
    uint8_t* self = reinterpret_cast<uint8_t*>(argSlot);
    uint32_t& arg = *Escape_004841d0(&argSlot);
    for (uint32_t outer = 0; outer < 0x24; outer += 0xc) {
        for (arg = 0; arg < 3; arg++) {
            int32_t* slot = reinterpret_cast<int32_t*>(&GP4_ARRAY(uint8_t, 0x00643b20)[outer + arg * 4]);
            if (*slot != -1) {
                while (*slot != -1 && *reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(self + 0x24) + *slot * 0x4c) != 0) {
                    gp4::thiscall_<0x00451220, int>(self, *slot);
                }
                *slot = -1;
            }
            if (outer < 0x18) {
                int32_t* s2 = reinterpret_cast<int32_t*>(&GP4_ARRAY(uint8_t, 0x00643b48)[(outer + arg) * 4]);
                for (int n = 4; n != 0; n--, s2 += 3) {
                    if (*s2 != -1) {
                        while (*s2 != -1 && *reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(self + 0x24) + *s2 * 0x4c) != 0) {
                            gp4::thiscall_<0x00451220, int>(self, *s2);
                        }
                        *s2 = -1;
                    }
                }
            }
        }
    }
}
GP4_IMPL(0x004841d0, RenderManager_DrainReleaseQueues, "cdecl(ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}) -> void; globals=layout=wheelqueues_00643b20")
