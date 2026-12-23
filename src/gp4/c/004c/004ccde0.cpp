#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0e18.h>

#pragma pack(push, 1)
// One entry of the list in the block at +0x70 (starts at block+0x112c).
struct SoundRequest_004ccde0 {
    int32_t state;        // 1 = pending
    uint8_t pad04[8];
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint8_t pad18[8];
    uint32_t flag20;
    uint32_t flag24;
    uint32_t strength;    // 0 = nothing to play; full volume above 0x4000
    uint8_t pad2c[0x14];
};
struct SoundRequestBlock_004ccde0 {
    uint32_t unused00;
    int32_t count;
    uint8_t pad08[0x1124];
    SoundRequest_004ccde0 entries[1];
};
#pragma pack(pop)

// CRT __ftol: truncates st0 and returns the low dword.
static __forceinline int32_t FtolExt(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// A random pitch offset: rand() / 0x7fff (the maximum comes from 0x005a7a70) scaled and shifted.
static __forceinline int32_t RandomPitch() {
    const int32_t value = gp4::cdecl_<0x005a7a60, int32_t>() & 0xffff;
    const float valueAsFloat = (float)value;
    gp4::Regs c = {};
    c.eax = (uint32_t)value;
    gp4::call_regs(0x005a7a70, c);
    const int32_t maximum = (int32_t)(c.eax & 0xffff);
    return FtolExt(gp4::x87::ext_f32(valueAsFloat) / gp4::x87::ext_i32(maximum) *
                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0e30)) -
                   gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0e2c)));
}

// Starts the sound `id` at the request's position.
static __forceinline void PlayRequest(Class_005f0e18* self, uint16_t& id, uint32_t strength, uint32_t x,
                                      uint32_t y, uint32_t z) {
    const int32_t pitch = RandomPitch();
    int32_t attenuation = 0;
    if (strength <= 0x4000) {
        attenuation = 1000 - FtolExt(gp4::x87::ext_i64((int64_t)(uint64_t)strength) *
                                     gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0e28)));
    }
    gp4::thiscall_<0x005a77a0, int32_t>(self->objects_068[6], (uint32_t)id);
    gp4::thiscall_<0x005a7680, int32_t>(self->objects_068[6], (uint32_t)id, 1u);
    gp4::thiscall_<0x005a7420, int32_t>(self->objects_068[6], (uint32_t)id, x, y, z);
    gp4::thiscall_<0x005a7580, int32_t>(self->objects_068[6], (uint32_t)id, 0u);
    gp4::thiscall_<0x005a7460, int32_t>(self->objects_068[6], (uint32_t)id, attenuation);
    gp4::thiscall_<0x005a7540, int32_t>(self->objects_068[6], (uint32_t)id, (int32_t)(int16_t)pitch + 0x5622);
    gp4::thiscall_<0x005a75c0, int32_t>(self->objects_068[6], (uint32_t)id, 0x41200000u, 0x4b989680u);
    gp4::thiscall_<0x005a7770, int32_t>(self->objects_068[6], (uint32_t)id);
}

// FUNCTION: GP4 0x004ccde0
int32_t __fastcall FUN_004ccde0(Class_005f0e18* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    uint8_t* const block = (uint8_t*)self->objects_068[2];
    int32_t remaining = reinterpret_cast<SoundRequestBlock_004ccde0*>(block)->count;
    SoundRequest_004ccde0* request = reinterpret_cast<SoundRequestBlock_004ccde0*>(block)->entries;
    if (request == nullptr) {
        return 1;
    }
    if (remaining > 0) {
        do {
            if (request->state == 1) {
                const uint32_t strength = request->strength;
                if (strength != 0) {
                    const uint32_t x = request->x;
                    const uint32_t y = request->y;
                    const uint32_t z = request->z;
                    if (request->flag24 == 0 || request->flag20 == 0) {
                        PlayRequest(self, self->id_084, strength, x, y, z);
                    } else {
                        PlayRequest(self, self->id_086, strength, x, y, z);
                    }
                }
            }
            ++request;
        } while (--remaining != 0);
    }
    return 0;
}
GP4_IMPL(0x004ccde0, FUN_004ccde0,
         "thiscall(ptr[0x88]:{0x70:ptr[0x1200]:{4:i32[0..3], 0x112c*3/0x40:u32{=0,1,1,1}, 0x1138*3/0x40:f32[-100..100], 0x113c*3/0x40:f32[-100..100], 0x1140*3/0x40:f32[-100..100], 0x114c*3/0x40:u32{=0,1}, 0x1150*3/0x40:u32{=0,1}, 0x1154*3/0x40:u32{=0,1,0x100,0x3fff,0x4000,0x4001,0x10000,0x80000000,0xffffffff}}, 0x80:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16{=2,3}, 8:ptr[0x10]:{0*4/4:nptr[0xb0]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16[5..8], 8:ptr[0x40]:{0x10:u32{=0}}, 0xc:ptr[0x20]:bytes}, 0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0,1,2,0xffff}, 0x56:u8{=0,1}, 0x70:u16{=0,1,2,0xffff}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0x8c:i8{=-1,0}, 0x9c:f32[-4..4]}}, 0xc:ptr[8]:bytes}}}, 0x84:u16{=0,1}, 0x86:u16{=1,2}}) -> i32")
