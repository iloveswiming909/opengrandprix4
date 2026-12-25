#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f06f4 GP4_GLOBAL(float, 0x005f06f4)

static int32_t ftol_005daabc(gp4::x87::Ext value) {
    gp4::Regs r{};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, value);
    gp4::call_regs(0x005daabc, r);
    return static_cast<int32_t>(r.eax);
}

static uint32_t convert_u16_channel(uint8_t* dest, int dest_offset, float* src, int src_index) {
    gp4::x87::Ext scaled = gp4::x87::ext_f32(src[src_index]) * gp4::x87::ext_f32(DAT_005f06f4);
    src[src_index] = gp4::x87::narrow_f32(scaled);
    uint32_t converted = static_cast<uint32_t>(ftol_005daabc(scaled));
    *reinterpret_cast<uint16_t*>(dest + dest_offset) = static_cast<uint16_t>(converted);
    return converted;
}

static __declspec(noinline) uint32_t impl_00466200(uint8_t* dest, uint32_t mode, float* src) {
    switch (mode) {
    case 3:
        reinterpret_cast<uint32_t*>(dest)[3] = reinterpret_cast<uint32_t*>(src)[3];
    case 2:
        reinterpret_cast<uint32_t*>(dest)[2] = reinterpret_cast<uint32_t*>(src)[2];
    case 1:
        reinterpret_cast<uint32_t*>(dest)[1] = reinterpret_cast<uint32_t*>(src)[1];
    case 0: {
        uint32_t copied = reinterpret_cast<uint32_t*>(src)[0];
        reinterpret_cast<uint32_t*>(dest)[0] = copied;
        return copied - 1u;
    }
    case 4: {
        uint32_t packed = static_cast<uint32_t>(ftol_005daabc(
            gp4::x87::ext_f32(src[0]) * gp4::x87::ext_f32(DAT_005f0448)));
        packed = (packed << 8) | static_cast<uint32_t>(ftol_005daabc(
            gp4::x87::ext_f32(src[1]) * gp4::x87::ext_f32(DAT_005f0448)));
        packed = (packed << 8) | static_cast<uint32_t>(ftol_005daabc(
            gp4::x87::ext_f32(src[2]) * gp4::x87::ext_f32(DAT_005f0448)));
        uint32_t last = static_cast<uint32_t>(ftol_005daabc(
            gp4::x87::ext_f32(src[3]) * gp4::x87::ext_f32(DAT_005f0448)));
        packed = (packed << 8) | last;
        *reinterpret_cast<uint32_t*>(dest) = packed;
        return last - 1u;
    }
    case 5: {
        gp4::x87::Ext scale = gp4::x87::ext_f32(DAT_005f0448);
        gp4::x87::Ext scaled3 = gp4::x87::ext_f32(src[3]) * scale;
        src[3] = gp4::x87::narrow_f32(scaled3);
        gp4::x87::Ext scaled2 = gp4::x87::ext_f32(src[2]) * scale;
        src[2] = gp4::x87::narrow_f32(scaled2);
        gp4::x87::Ext scaled1 = gp4::x87::ext_f32(src[1]) * scale;
        src[1] = gp4::x87::narrow_f32(scaled1);
        gp4::x87::Ext scaled0 = gp4::x87::ext_f32(src[0]) * scale;
        src[0] = gp4::x87::narrow_f32(scaled0);
        dest[0] = static_cast<uint8_t>(ftol_005daabc(scaled0));
        dest[1] = static_cast<uint8_t>(ftol_005daabc(gp4::x87::ext_f32(src[1])));
        dest[2] = static_cast<uint8_t>(ftol_005daabc(gp4::x87::ext_f32(src[2])));
        uint32_t last = static_cast<uint32_t>(ftol_005daabc(gp4::x87::ext_f32(src[3])));
        dest[3] = static_cast<uint8_t>(last);
        return last - 1u;
    }
    case 7:
        convert_u16_channel(dest, 6, src, 3);
        convert_u16_channel(dest, 4, src, 2);
    case 6: {
        convert_u16_channel(dest, 2, src, 1);
        uint32_t last = convert_u16_channel(dest, 0, src, 0);
        return last - 1u;
    }
    default:
        return mode - 1u;
    }
}

// FUNCTION: GP4 0x00466200
uint32_t __cdecl FUN_00466200(uint8_t* dest, uint32_t mode, float* src) {
    return impl_00466200(dest, mode, src) + 1u;
}
GP4_IMPL(0x00466200, FUN_00466200, "cdecl(ptr[0x10]:bytes, u32{=0,1,2,3,4,5,6,7,8,0xffffffff}, ptr[0x10]:f32) -> u32")
