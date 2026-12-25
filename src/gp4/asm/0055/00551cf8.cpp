#include <gp4/gp4.h>

static uint16_t read_u16(const uint8_t* base, uint32_t offset) {
    return *reinterpret_cast<const uint16_t*>(base + offset);
}

static int16_t read_i16(const uint8_t* base, uint32_t offset) {
    return *reinterpret_cast<const int16_t*>(base + offset);
}

static void write_u16(uint8_t* base, uint32_t offset, uint16_t value) {
    *reinterpret_cast<uint16_t*>(base + offset) = value;
}

static int32_t aligned_component(const uint8_t* segment, uint32_t offset) {
    const int32_t value = (int32_t)read_i16(segment, offset);
    return (int32_t)((uint32_t)value & 0xffffffc0u);
}

static uint32_t scaled_low_sar8(int32_t component, int32_t scale) {
    const uint32_t product = (uint32_t)component * (uint32_t)scale;
    return (product >> 8) | ((product & 0x80000000u) ? 0xff000000u : 0u);
}

static uint32_t scaled_wide_shrd8(int32_t component, int32_t scale) {
    const int64_t product = (int64_t)component * (int64_t)scale;
    return (uint32_t)((uint64_t)product >> 8);
}

static uint32_t even_parity8(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (~value) & 1u;
}

static uint32_t cmp16_flags(uint32_t old_flags, uint16_t left, uint16_t right) {
    const uint32_t result = (uint16_t)(left - right);
    uint32_t flags = old_flags & ~0x8d5u;
    if ((uint16_t)left < (uint16_t)right) flags |= 0x001u;
    flags |= even_parity8(result) << 2;
    if (((uint32_t)left ^ (uint32_t)right ^ result) & 0x10u) flags |= 0x010u;
    if (result == 0) flags |= 0x040u;
    if (result & 0x8000u) flags |= 0x080u;
    if (((uint32_t)left ^ (uint32_t)right) & ((uint32_t)left ^ result) & 0x8000u) flags |= 0x800u;
    return flags;
}

// FUNCTION: GP4 0x00551cf8
void __cdecl TrackSideObj_PreparePlacementForSeg_EDI(gp4::Regs* r) {
    const uint8_t* segment = reinterpret_cast<const uint8_t*>(r->edi);
    const uint16_t definition_index16 = read_u16(segment, 0x1e);

    if (definition_index16 >= 0x3ff0) {
        r->eflags = cmp16_flags(r->eflags, definition_index16, 0x3ff0);
        return;
    }

    const uint32_t definition_index = definition_index16;
    uint8_t* const definitions = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x0086850c));
    uint8_t* const definition = definitions + definition_index * 0x10;

    GP4_GLOBAL(uint32_t, 0x00876f7c) = definition_index;
    const int32_t sideways = (int32_t)read_i16(definition, 4);
    GP4_GLOBAL(uint32_t, 0x00876f58) = (uint32_t)sideways;

    uint32_t point_x = (uint32_t)((int32_t)read_i16(segment, 4) * 0x40);
    uint32_t point_z = (uint32_t)((int32_t)read_i16(segment, 8) * 0x40);

    if (sideways != 0) {
        if (sideways < 0) {
            point_x += scaled_wide_shrd8(aligned_component(segment, 0x4c), sideways);
            point_z -= scaled_wide_shrd8(aligned_component(segment, 0x4e), sideways);
        }
        else {
            point_x += scaled_low_sar8(aligned_component(segment, 0x0c), sideways);
            point_z -= scaled_low_sar8(aligned_component(segment, 0x0e), sideways);
        }
    }

    const uint16_t object_type = read_u16(definition, 0) & 0xffu;
    const uint16_t along_bits = read_u16(definition, 8);
    if (along_bits != 0) {
        if (object_type == 1) {
            GP4_GLOBAL(uint16_t, 0x0080744c) = (uint16_t)(along_bits + 0x100u);
        }
        else if (object_type == 0xd) {
            GP4_GLOBAL(uint16_t, 0x008093f4) = (uint16_t)(along_bits + 0x100u);
        }
        else if (object_type == 5) {
            GP4_GLOBAL(uint16_t, 0x008091e0) = (uint16_t)(along_bits | 0x8000u);
        }
        else if (definition_index == 4 || definition_index == 5 || object_type < 4) {
            const int32_t along = (int32_t)(int16_t)along_bits;
            point_x += scaled_low_sar8(aligned_component(segment, 0x0e), along);
            point_z += scaled_low_sar8(aligned_component(segment, 0x0c), along);
        }
    }

    GP4_GLOBAL(uint32_t, 0x00934df0) = point_x;
    GP4_GLOBAL(uint32_t, 0x00934df4) = point_z;
    GP4_GLOBAL(uint16_t, 0x00954036) = read_u16(definition, 2);

    const uint16_t angle16 = (uint16_t)(read_u16(segment, 6) + read_u16(definition, 0x0c));
    const uint32_t angle32 = (uint32_t)(int32_t)(int16_t)angle16;
    const bool shift_carry = (angle32 & 0x20000000u) != 0;

    GP4_GLOBAL(uint16_t, 0x00934de8) = read_u16(definition, 0x0e);
    GP4_GLOBAL(uint16_t, 0x00934e50) = 0;
    GP4_GLOBAL(uint8_t, 0x0096546c) = 0xffu;
    gp4::cdecl_<0x00551cf5, void>();
    if (shift_carry) {
        GP4_GLOBAL(uint8_t, 0x0096546c) = 0;
    }

    gp4::Regs callee = *r;
    callee.st_in = 0;
    callee.st_out = 0;
    callee.st_xin_mask = 0;
    callee.st_xout_mask = 0;
    callee.eax = (callee.eax & 0xffff0000u) | object_type;
    gp4::call_regs(0x0055198c, callee);
    write_u16(definition, 0x0a, (uint16_t)callee.eax);
    r->eflags = callee.eflags;
}
GP4_IMPL(0x00551cf8, TrackSideObj_PreparePlacementForSeg_EDI, "regs(edi:ptr[0x56]:{*bytes,0x1e:u16[0..16]}) -> (eax, cf, pf, af, zf, sf, of); globals=layout=geom_008943a0+span_00551227+mask_005520a0+ring_00555b28+state_00552126+rows_0055218f+ends_005523ce; gfields={0x0086850c:ptr[0x110]:bytes,0x009339ac:u16[0..255],0x00866ecc:u32{=0x00894500},0x00891500:u32{=0x00894500},0x00866ef8:u32{=0x00894660},0x008943e8:u8{=0},0x00894548:u8{=0}}")
