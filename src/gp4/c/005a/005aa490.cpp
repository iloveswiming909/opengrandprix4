#include <gp4/gp4.h>

typedef void(__fastcall* DeleteFn)(void* obj, void* edx, int flags);

// Destructor body: stamps the two vtable pointers (+0 and +0xc); when the table object at +0x14
// exists, deletes every element it holds (count read through 0x005ac790, element fetched through
// 0x005ac770), then releases the table through vtable slot 0x2c and clears +0x14. Frees the
// buffers at +8 and (when flag +0x73 is 1 and +0x7d is not) at +0xa8, then runs the base
// destructor 0x005ab6f0.
// FUNCTION: GP4 0x005aa490
void __fastcall FUN_005aa490(uint8_t* self, void* /*edx*/) {
    *reinterpret_cast<uint32_t*>(self) = 0x005f9c08;
    *reinterpret_cast<uint32_t*>(self + 0x0c) = 0x005f9c00;
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x14);
    if (table != nullptr) {
        uint16_t count;
        gp4::thiscall_<0x005ac790, int32_t>(table, &count);
        for (uint16_t i = 0; i < count; i++) {
            uint8_t* elem;
            gp4::thiscall_<0x005ac770, int32_t>(*reinterpret_cast<uint8_t**>(self + 0x14), static_cast<uint32_t>(i), &elem);
            if (elem != nullptr) {
                uint32_t vtbl = *reinterpret_cast<uint32_t*>(elem);
                reinterpret_cast<DeleteFn>(*reinterpret_cast<uint32_t*>(vtbl))(elem, nullptr, 1);
            }
        }
        uint8_t* t = *reinterpret_cast<uint8_t**>(self + 0x14);
        if (t != nullptr) {
            uint32_t vtbl = *reinterpret_cast<uint32_t*>(t);
            reinterpret_cast<DeleteFn>(*reinterpret_cast<uint32_t*>(vtbl + 0x2c))(t, nullptr, 1);
        }
        *reinterpret_cast<uint32_t*>(self + 0x14) = 0;
    }
    uint32_t buf = *reinterpret_cast<uint32_t*>(self + 8);
    if (buf != 0u) {
        gp4::cdecl_<0x00446a60, int32_t>(buf);
    }
    if (self[0x73] == 1) {
        uint32_t buf2 = *reinterpret_cast<uint32_t*>(self + 0xa8);
        if (buf2 != 0u && self[0x7d] != 1) {
            gp4::cdecl_<0x00446a60, int32_t>(buf2);
        }
    }
    gp4::thiscall_<0x005ab6f0, void>(self);
}
GP4_IMPL(0x005aa490, FUN_005aa490, "thiscall(ptr[0x100]:{8:nptr[0x40]:bytes, 0x14:nptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16[0..8], 6:u16[0..8], 8:ptr[0x40]:{0*8/4:nptr[0x20]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}, 0xc:ptr[0x20]:bytes}, 0x73:u8{=0,1}, 0x7d:u8{=0,1}, 0xa8:nptr[0x40]:bytes}) -> void")
