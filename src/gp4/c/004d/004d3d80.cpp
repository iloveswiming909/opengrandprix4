#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0f20.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f065c GP4_GLOBAL(float, 0x005f065c)
#define DAT_005f0774 GP4_GLOBAL(float, 0x005f0774)
#define DAT_005f0a38 GP4_GLOBAL(float, 0x005f0a38)
#define DAT_005f0e8c GP4_GLOBAL(float, 0x005f0e8c)
#define DAT_005f0eac GP4_GLOBAL(float, 0x005f0eac)

#pragma pack(push, 1)
// Object at [values_06c[0] + 0x68]; the four-entry groups are picked by arg_068.
struct SoundSource {
    uint8_t pad_00[0xc];
    int32_t heading;        // 0x0c
    uint8_t pad_10[0x18];
    uint32_t level[4];      // 0x28
    uint32_t squealSlip[4]; // 0x38
    uint32_t squealOn[4];   // 0x48
    uint32_t skid[4];       // 0x58
    uint32_t mutedA[4];     // 0x68
    uint32_t mutedB[4];     // 0x78
};
struct SourceOwner {
    uint8_t pad_00[0x68];
    SoundSource* source;    // 0x68
};
// Object at link_058.
struct SoundPlacement {
    uint8_t pad_00[0x14];
    float x;                // 0x14
    uint32_t y;             // 0x18
    float z;                // 0x1c
    uint32_t velocityX;     // 0x20
    uint32_t velocityY;     // 0x24
    uint32_t velocityZ;     // 0x28
};
#pragma pack(pop)

static __forceinline int32_t Volume(gp4::x87::Ext v) {
    using namespace gp4::x87;
    if ((fcom(v, ext_f32(DAT_005f0420)) & 0x500) == 0x100) {
        v = ext_f32(DAT_005f0420);
    }
    gp4::Regs c{};
    c.st_in = 1;
    set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static __forceinline void PlayVoice(void* sound, uint32_t voice, int32_t volume, uint32_t frequency,
                                    float x, uint32_t y, float z, const SoundPlacement* place,
                                    uint32_t vx, const uint16_t* handle) {
    gp4::thiscall_<0x005a7460, int>(sound, voice, volume);
    gp4::thiscall_<0x005a7540, int>(sound, (uint32_t)*handle, frequency);
    gp4::thiscall_<0x005a7580, void>(sound, (uint32_t)*handle, 1);
    gp4::thiscall_<0x005a7680, int>(sound, (uint32_t)*handle, 1);
    gp4::thiscall_<0x005a7420, int>(sound, (uint32_t)*handle, x, y, z);
    gp4::thiscall_<0x005a73e0, int>(sound, (uint32_t)*handle, vx, place->velocityY, place->velocityZ);
    gp4::thiscall_<0x005a7770, int>(sound, (uint32_t)*handle);
}

// FUNCTION: GP4 0x004d3d80
int __fastcall FUN_004d3d80(Class_005f0f20* self, void* /*edx*/) {
    using namespace gp4::x87;
    SoundSource* src = reinterpret_cast<SourceOwner*>(self->values_06c[0])->source;
    if (src == nullptr) {
        return 1;
    }
    const SoundPlacement* place = static_cast<const SoundPlacement*>(self->link_058);
    const uint32_t wheel = self->arg_068;
    const Ext heading = ext_i32(src->heading) * ext_f32(DAT_005f0eac);
    const float x0 = place->x;
    const uint32_t y = place->y;
    const float z0 = place->z;
    const uint32_t vx = place->velocityX;

    uint32_t skid = 0;
    uint32_t mutedA = 0;
    uint32_t mutedB = 0;
    uint32_t squealOn = 0;
    uint32_t level = 0;
    int32_t offset = 0;
    float squealScale = 0.0f;
    bool silent = false;
    switch (wheel) {
    case 0:
        skid = src->skid[2];
        mutedB = src->mutedB[2];
        mutedA = src->mutedA[2];
        squealOn = src->squealOn[2];
        level = src->level[2];
        offset = -45;
        squealScale = narrow_f32(ext_i64((int64_t)(uint64_t)src->squealSlip[2]) * ext_f32(DAT_005f0a38));
        silent = mutedB == 0;
        break;
    case 1:
        skid = src->skid[3];
        mutedB = src->mutedB[3];
        mutedA = src->mutedA[3];
        squealOn = src->squealOn[3];
        level = src->level[3];
        offset = 45;
        squealScale = narrow_f32(ext_i64((int64_t)(uint64_t)src->squealSlip[3]) * ext_f32(DAT_005f0a38));
        silent = mutedB == 0;
        break;
    case 2:
        skid = src->skid[0];
        mutedB = src->mutedB[0];
        mutedA = src->mutedA[0];
        squealOn = src->squealOn[0];
        level = src->level[0];
        offset = -135;
        squealScale = narrow_f32(ext_i64((int64_t)(uint64_t)src->squealSlip[0]) * ext_f32(DAT_005f0a38));
        silent = mutedB == 0;
        break;
    case 3:
        skid = src->skid[1];
        mutedB = src->mutedB[1];
        mutedA = src->mutedA[1];
        squealOn = src->squealOn[1];
        level = src->level[1];
        offset = 135;
        squealScale = narrow_f32(ext_i64((int64_t)(uint64_t)src->squealSlip[1]) * ext_f32(DAT_005f0a38));
        silent = mutedB == 0;
        break;
    }

    void* const sound = reinterpret_cast<void*>(self->values_06c[5]);
    if (mutedA != 0 || !silent) {
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[1]);
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[3]);
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[0]);
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[2]);
        return 0;
    }

    const bool squealing = squealOn > 0;
    const bool skidding = skid > 0;
    const bool heavy = level > 0x20;
    const float angle = narrow_f32((ext_i32(offset) + heading) * ext_f32(DAT_005f0e8c));
    const float radius = 2.0f;
    const float x = narrow_f32(ext(gp4::cdecl_<0x005a79f0, double>(angle)) * ext_f32(radius) + ext_f32(x0));
    const float z = narrow_f32(ext(gp4::cdecl_<0x005a7a00, double>(angle)) * ext_f32(radius) + ext_f32(z0));

    if (squealing) {
        const float amount = narrow_f32(ext_i64((int64_t)(uint64_t)squealOn) * ext_f32(squealScale));
        Ext r = ext(gp4::cdecl_<0x005a7a50, double>(amount));
        if (!heavy) {
            const int32_t volume = Volume(ext_f32(DAT_005f0774) - r);
            PlayVoice(sound, self->words_084[1], volume, 0x5622, x, y, z, place, vx, &self->words_084[1]);
        } else {
            const int32_t volume = Volume(ext_f32(DAT_005f0774) - r * ext_f32(DAT_005f065c));
            PlayVoice(sound, self->words_084[0], volume, 0x5622, x, y, z, place, vx, &self->words_084[0]);
        }
    } else {
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[1]);
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[0]);
    }

    if (skidding) {
        const float amount = narrow_f32(ext_i64((int64_t)(uint64_t)skid) * ext_f32(squealScale));
        const Ext r = ext(gp4::cdecl_<0x005a7a50, double>(amount));
        const Ext v = ext_f32(DAT_005f0774) - r;
        if (!heavy) {
            const int32_t volume = Volume(v);
            PlayVoice(sound, self->words_084[3], volume, 0x2b11, x, y, z, place, vx, &self->words_084[3]);
        } else {
            const int32_t volume = Volume(v);
            PlayVoice(sound, self->words_084[2], volume, 0x2b11, x, y, z, place, vx, &self->words_084[2]);
        }
    } else {
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[3]);
        gp4::thiscall_<0x005a77a0, int>(sound, (uint32_t)self->words_084[2]);
    }
    return 0;
}
GP4_IMPL(0x004d3d80, FUN_004d3d80,
         "thiscall(ptr[0x8c]:{0x58:ptr[0x30]:{0x14*6/4:f32[-1000..1000]}, 0x68:u32{=0,1,2,3,4}, "
         "0x6c:ptr[0x70]:{0x68:nptr[0x88]:{0xc:i32[-100000..100000], 0x28*4/4:u32{=0,1,0x20,0x21,0x80000000}, "
         "0x38*4/4:u32{=1,100,100000,0xffffffff}, 0x48*4/4:u32{=0,1,100000,0x80000000}, 0x58*4/4:u32{=0,1,100,5000,0x80000000}, "
         "0x68*4/4:u32{=0,0,0,1}, 0x78*4/4:u32{=0,0,0,1}}}, "
         "0x80:ptr[0x10]:{4:ptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16{=4}, 8:ptr[0x10]:{0*4/4:nptr[0x100]:{"
         "0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=8}, 6:u16{=8}, 8:ptr[0x40]:{0*4/4:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}, 0x1c:ptr[0x2a0]:{0:u32{=0x005f9eb8}, 4:ptr[0x18]:{0xc:ptr[0x10]:u32{=0,1,2}, 0x10:ptr[4]:bytes}, "
         "0x10:nptr[0x38]:{4:u32{=0,1}, 8:u32[0..4], 0x1c:u8[0..3], 0x20:ptr[0x40]:{0*4/0x10:ptr[0x14]:{0*4/5:u8, 2*4/5:u8{=0,1,2,3,255}, 3*4/5:u8{=0,1}}, 4*4/0x10:ptr[0x10]:{0*4/4:u8, 1*4/4:u8{=0,1,2,3,255}, 2*4/4:u8{=0,1}}, 8*4/0x10:ptr[4]:bytes}, 0x28:ptr[8]:u8{=0,1}, 0x2c:ptr[8]:u8{=0,1}}, "
         "0x1c:ptr[0x10]:{0*4/4:ptr[0x40]:{0xc:u32{=0}, 0x10:i32{=-1,0,1}}}, 0x20:ptr[0x10]:bytes, 0x2c:ptr[4]:u8{=0,1}, 0x36:u16[0..4], 0x3c:u8{=0,1}, 0x4c:u32{=0,1,2}, "
         "0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=8}, 6:u16{=8}, 8:ptr[0x40]:{0*4/4:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}, 0x18:ptr[0x40]:{0*4/4:nptr[0x100]:bytes}, 0x130*24/4:f32[-4..4], 0x190*4/1:u8{=0,1,2,3,255}, 0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSound3DBuffer}}, "
         "0x3b:u8{=0}, 0x54:u16{=0,1,2,3,0xffff}, 0x56:u8{=0,1}, 0x70:u16{=0,1,2,3,0xffff}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0x8c:i8{=-1,0}, 0x9c:f32[-4..4], 0xa2:u16}}, 0xc:ptr[8]:bytes}}}, "
         "0x84*4/2:u16{=0,1,2,3}}) -> i32; gfields={0x00a05c28:u32{=0,1}, 0x00a05c2c:u32{=0,1}, 0x00a05c30:u32{=0,1}}")
