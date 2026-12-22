#include <gp4/gp4.h>

typedef int32_t(__thiscall* Release_t)(void* self, int32_t arg);

// Destructor body of the stream/sound-bank object: stamps the vtables, releases the child objects of the
// bank at +0x5c (each one through vtable slot 0, then the bank itself through slot +0x2c), releases the
// object at +0x54, frees the block at +0x60 and runs the member and base destructors.
// Callers read eax/edx afterwards: they are the HeapFree result and its leftover edx (0x00446a60 is
// cdecl, so it is called with call_regs_cdecl; candidate by b08, cdecl call by the lead).
// FUNCTION: GP4 0x004d4990
void __cdecl Class_005f0f38_Destructor(gp4::Regs* r) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    *reinterpret_cast<uint32_t*>(self) = 0x005f0f38;
    *reinterpret_cast<uint32_t*>(self + 0x0c) = 0x005f0f30;
    gp4::cdecl_<0x005ae990, void>();
    void* bank = *reinterpret_cast<void**>(self + 0x5c);
    if (bank != nullptr) {
        uint16_t count;
        gp4::thiscall_<0x005ac790, int32_t>(bank, &count);
        for (uint16_t i = 0; i < count; i++) {
            void* child = nullptr;
            gp4::thiscall_<0x005ac770, int32_t>(*reinterpret_cast<void**>(self + 0x5c), static_cast<uint32_t>(i), &child);
            if (child != nullptr) {
                reinterpret_cast<Release_t>(**reinterpret_cast<uint32_t**>(child))(child, 1);
            }
        }
        void* b = *reinterpret_cast<void**>(self + 0x5c);
        if (b != nullptr) {
            reinterpret_cast<Release_t>(*reinterpret_cast<uint32_t*>(*reinterpret_cast<uint32_t*>(b) + 0x2c))(b, 1);
        }
    }
    void* obj = *reinterpret_cast<void**>(self + 0x54);
    if (obj != nullptr) {
        reinterpret_cast<Release_t>(*reinterpret_cast<uint32_t*>(*reinterpret_cast<uint32_t*>(obj) + 0x2c))(obj, 1);
    }
    gp4::Regs c = *r;
    const uint32_t freeArgs[1] = {*reinterpret_cast<uint32_t*>(self + 0x60)};
    gp4::call_regs_cdecl(0x00446a60, c, freeArgs);
    c.ecx = reinterpret_cast<uint32_t>(self + 0x0c);
    gp4::call_regs(0x005a7390, c);
    c.ecx = reinterpret_cast<uint32_t>(self);
    gp4::call_regs(0x005ac6f0, c);
    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x004d4990, Class_005f0f38_Destructor, "regs(ecx:ptr[0x100]:{0x54:nptr[0x40]:{0:ptr[0x40]:{0x2c:u32{=0x0046b3c0}}}, 0x5c:nptr[0x40]:{0:u32{=0x005f9c4c}, 4:u16[0..3], 6:u16[0..3], 8:ptr[0x40]:{0*8/4:nptr[0x40]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}, 0xc:ptr[0x20]:bytes}, 0x60:u32{=0}}, eax:u32, edx:u32) -> (eax, edx)")
