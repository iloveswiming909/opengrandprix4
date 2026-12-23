#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Listener_005a95c0 {
    uint8_t Unknown00[0x44];
    uint32_t Value44;
    uint8_t Unknown48[0x2c];
    float Matrix74[16];
    uint8_t Unknownb4[0x4c];
    uint32_t Value100;
    uint8_t Unknown104[4];
    uint32_t Value108;
    uint8_t Unknown10c[0x18];
    float VelocityX124;
    uint8_t Unknown128[4];
    float VelocityZ12c;
};
struct Emitter_005a95c0 {
    uint8_t Unknown00[0x20];
    float X20, Y24, Z28;
    float VelocityX2c;
    uint8_t Unknown30[4];
    float VelocityZ34;
    uint16_t Word38;
};
#pragma pack(pop)

static __forceinline int32_t Truncate_005a95c0(gp4::x87::Ext v, uint32_t* edxOut) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    *edxOut = c.edx;
    return (int32_t)c.eax;
}

// Updates a sound emitter from the listener: stereo position, distance volume and pitch from the velocities.
// Returns 1 without an emitter, else 0.
// FUNCTION: GP4 0x005a95c0
int32_t __fastcall FUN_005a95c0(Listener_005a95c0* self, void* /*edx*/, Emitter_005a95c0* emitter) {
    using namespace gp4::x87;
    if (emitter == 0) {
        return 1;
    }
    const float x = emitter->X20;
    const float z = emitter->Z28;
    float side;
    float forward = x;
    float distance = z;
    gp4::stdcall_<0x005a9a40, int>(x, emitter->Y24, z, (const float*)self->Matrix74, &side, &forward, &distance);

    Ext pan = distance < GP4_GLOBAL(float, 0x005f0b70)
                  ? ext_f32(distance) * ext_f32(GP4_GLOBAL(float, 0x005f0424)) * ext_f32(side)
                  : ext_f32(side);
    const bool negative = (fcom(pan, ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x100) != 0;
    side = narrow_f32(pan * pan);
    if (negative) {
        side = -side;
    }

    uint32_t edx;
    int32_t level = Truncate_005a95c0(ext_f32(side) * ext_f32(GP4_GLOBAL(float, 0x005f0774)), &edx);
    gp4::Regs setter = {};
    setter.ecx = (uint32_t)(uintptr_t)emitter;
    setter.edx = edx;
    const uint32_t levelArgs[1] = {(uint32_t)level};
    gp4::call_regs_stdcall(0x005ab300, setter, levelArgs);

    float nearRange = (float)gp4::thiscall_<0x005aaf50, double>(emitter);
    float farRange = gp4::thiscall_<0x005aaf60, float>(emitter);
    if (distance < nearRange) {
        distance = nearRange;
    }
    if (distance > farRange) {
        distance = farRange;
    }
    {
        Ext ratio = (ext_f32(distance) - ext_f32(nearRange)) / ext_f32(nearRange) + ext_f32(GP4_GLOBAL(float, 0x005f0428));
        distance = narrow_f32(ratio);
        if ((fcom(ratio, ext_f32(GP4_GLOBAL(float, 0x005f0428))) & 0x500) == 0x100) {
            distance = 1.0f;
        }
    }

    float inverseSquare = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) / (ext_f32(distance) * ext_f32(distance)));
    Ext volume = ext(gp4::cdecl_<0x005a7a40, double>(inverseSquare)) * ext_f32(GP4_GLOBAL(float, 0x005f9bf0));
    float volumeStored = narrow_f32(volume);
    if (forward < GP4_GLOBAL(float, 0x005f0420)) {
        float scaled = narrow_f32(ext_f32(forward) * ext_f32(GP4_GLOBAL(float, 0x005f0a1c)));
        volume = ext(gp4::cdecl_<0x005a7a50, double>(scaled)) + ext_f32(volumeStored);
    }
    if ((fcom(volume, ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x500) == 0x100) {
        volume = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    }
    int32_t volumeValue = Truncate_005a95c0(volume, &edx);
    gp4::Regs volumeSetter = {};
    volumeSetter.ecx = (uint32_t)(uintptr_t)emitter;
    volumeSetter.edx = edx;
    const uint32_t volumeArgs[1] = {(uint32_t)volumeValue};
    gp4::call_regs_stdcall(0x005ab320, volumeSetter, volumeArgs);
    gp4::thiscall_<0x005aad10, int>(emitter, (volumeSetter.ecx & 0xffff0000u) | emitter->Word38);

    float speed = (float)gp4::cdecl_<0x005a7a30, double>(narrow_f32(
        ext_f32(self->VelocityX124) * ext_f32(self->VelocityX124) + ext_f32(self->VelocityZ12c) * ext_f32(self->VelocityZ12c)));
    float heading = 0.0f;
    if (speed > GP4_GLOBAL(float, 0x005f0420)) {
        Ext inverse = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / ext_f32(speed);
        float cosine = narrow_f32(inverse * ext_f32(self->VelocityZ12c));
        float tangent = narrow_f32(inverse * ext_f32(self->VelocityX124) / ext_f32(cosine));
        heading = narrow_f32(ext(gp4::cdecl_<0x005a7a20, double>(tangent)) * ext_f32(GP4_GLOBAL(float, 0x005f9bec)));
        if (cosine < GP4_GLOBAL(float, 0x005f0420)) {
            heading = heading - GP4_GLOBAL(float, 0x005f0a40);
        }
        if (heading < GP4_GLOBAL(float, 0x005f9be8)) {
            heading = heading + GP4_GLOBAL(float, 0x005f9be4);
        }
    }

    const float vx = emitter->VelocityX2c;
    float vz = emitter->VelocityZ34;
    float emitterSpeed = (float)gp4::cdecl_<0x005a7a30, double>(
        narrow_f32(ext_f32(vx) * ext_f32(vx) + ext_f32(vz) * ext_f32(vz)));
    float emitterHeading = 0.0f;
    if (emitterSpeed > GP4_GLOBAL(float, 0x005f0420)) {
        Ext inverse = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / ext_f32(emitterSpeed);
        vz = narrow_f32(ext_f32(vz) * inverse);
        float tangent = narrow_f32(inverse * ext_f32(vx) / ext_f32(vz));
        emitterHeading = narrow_f32(ext(gp4::cdecl_<0x005a7a20, double>(tangent)) * ext_f32(GP4_GLOBAL(float, 0x005f9bec)));
        if (vz < GP4_GLOBAL(float, 0x005f0420)) {
            emitterHeading = emitterHeading - GP4_GLOBAL(float, 0x005f0a40);
        }
        if (emitterHeading < GP4_GLOBAL(float, 0x005f9be8)) {
            emitterHeading = emitterHeading + GP4_GLOBAL(float, 0x005f9be4);
        }
    }

    float nearAgain = (float)gp4::thiscall_<0x005aaf50, double>(emitter);
    float farAgain = gp4::thiscall_<0x005aaf60, float>(emitter);
    float pitch = (float)gp4::thiscall_<0x005a9b70, double>(self, self->Value100, self->Value108, speed, heading, x, z,
                                                            emitterSpeed, emitterHeading, nearAgain, farAgain, self->Value44);
    gp4::thiscall_<0x005ab2e0, int>(emitter, *reinterpret_cast<const int32_t*>(&pitch));
    return 0;
}
GP4_IMPL(0x005a95c0, FUN_005a95c0, "thiscall(ptr[0x140]:{0*0x50/4:f32{=0,0,0,1,0.01,-1,5,-10}, 0x124:f32{=0,0,1,-1,7.5,-30}, 0x12c:f32{=0,0,1,-1,7.5,-30}},nptr[0x100]:{0x1c:ptr[0x100]:{0:ptr[0x100]:{0x38:u32{=0x005a82a0}, 0x8c:u32{=0x005a82a0}, 0x90:u32{=0x005a82a0}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}, 0xa4:u32{=0x005a82a0}}, 0x4c:u32{=0,1}}, 0x20:f32{0,0,1,-1,0.1,50,-80}, 0x24:f32{0,0,1,-1,0.1,50,-80}, 0x28:f32{0,0,1,-1,0.1,50,-80}, 0x2c:f32{0,0,1,-1,10,-10}, 0x34:f32{0,0,1,-1,10,-10},0x38:u16, 0x3b:u8{=0,1}, 0x54:u16, 0x56:u8{=0,1}, 0x58:u32{0,1,2,3,100,0x10001}, 0x64:f32{=0.5,5,20,100,500}, 0x68:f32{=0.5,5,20,100,500}, 0x72:u8{=0,1}, 0x74:u16, 0x76:u8{=0,1}, 0x8d:u8{=0,1}, 0xa0:u16, 0xa2:u16[0..0x3000]}) -> i32")
