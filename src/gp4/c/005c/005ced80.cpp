#include <gp4/gp4.h>
#include <gp4/x87.h>

// FUNCTION: GP4 0x005ced80
void __cdecl FUN_005ced80(gp4::Regs* r) {
    uint8_t* self = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ecx));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    if (self[0x9a] != 0) {
        const int32_t state = *reinterpret_cast<int32_t*>(self + 0x4c);
        uint32_t active = 0;
        if (state == 0) active = *reinterpret_cast<uint32_t*>(self + 0xa0);
        else if (state == 2) active = *reinterpret_cast<uint32_t*>(self + 0xa4);
        else if (state == 10) active = *reinterpret_cast<uint32_t*>(self + 0xc8);
        if (active != 0) {
            c.ecx = active;
            const uint32_t args[2] = {r->ecx, 1u};
            gp4::call_regs_stdcall(0x005c3aa0, c, args);
        }
    } else {
        const int32_t value = *reinterpret_cast<int32_t*>(self + 0x48);
        if (*reinterpret_cast<int32_t*>(self + 0x4c) != value) {
            uint32_t active = 0;
            if (value == 0) active = *reinterpret_cast<uint32_t*>(self + 0xa0);
            else if (value == 2) active = *reinterpret_cast<uint32_t*>(self + 0xa4);
            else if (value == 10) active = *reinterpret_cast<uint32_t*>(self + 0xc8);
            if (active != 0) {
                c.ecx = active;
                const uint32_t args[2] = {r->ecx, 1u};
                gp4::call_regs_stdcall(0x005c3aa0, c, args);
            }
            *reinterpret_cast<int32_t*>(self + 0x4c) = value;
        }
    }
    *r = c;
    r->st_in = 0;
    r->st_out = 1;
    gp4::x87::set_out_st(r, 0, gp4::x87::ext_f32(*reinterpret_cast<const float*>(self + 0x90)) +
                                gp4::x87::ext_f32(*reinterpret_cast<const float*>(self + 0x88)));
}
GP4_IMPL(0x005ced80, FUN_005ced80, "regs(ecx:ptr[0x100]:{*bytes, 4:f32{=0.0,1.5,100.0}, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}, 0x48:u32{=0,1,2,10}, 0x4c:u32{=0,1,2,10}, 0x88:f32{=0.25,1.5,100.0}, 0x90:f32{=0.25,4.0,1000.0}, 0x9a:u8{=0,1}, 0xa0:nptr[0x100]:{*bytes, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}}, 0xa4:nptr[0x100]:{*bytes, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}}, 0xc8:nptr[0x100]:{*bytes, 8:u8{=0,1}, 0xc:f32{=0.0,-1000000000.0,1000000000.0}, 0x10:u32{=0}, 0x1c:u32{=0,1,2}}}) -> (eax, ecx, edx, st0, cf, pf, af, zf, sf, of); globals=fuzz:i32")
