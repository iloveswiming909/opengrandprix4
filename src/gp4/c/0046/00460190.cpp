#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_009fb348 GP4_GLOBAL(uint32_t, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint32_t, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint32_t, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(uint32_t, 0x009fb448)

// Queue a device render state on the state cache (DAT_009fb3e4).
static void QueueState_00460190(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, void>((void*)DAT_009fb3e4, state, value);
}

static void StageState_00460190(uint32_t stage, uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d310, void>((void*)DAT_009fb3e4, stage, state, value);
}

// Cached texture of one stage: value at +0x1f7c, dirty byte at +0x1f9c, +0x1fa4 pending.
static void CacheTexture_00460190(int stage, int32_t texture) {
    uint8_t* cache = (uint8_t*)DAT_009fb3e4;
    if (*(int8_t*)(cache + 0x1f9c + stage) < 0 || *(int32_t*)(cache + 0x1f7c + stage * 4) != texture) {
        *(int32_t*)(cache + 0x1f7c + stage * 4) = texture;
        *(uint8_t*)(cache + 0x1f9c + stage) = 1;
        *(uint8_t*)(cache + 0x1fa4) = 1;
    }
}

// Material record (stride 0x34) of a batch kind.
static uint8_t* Material_00460190(uint32_t kind) {
    uint32_t materials = DAT_009fb448;
    if (kind < *(uint32_t*)(materials + 0x1b0)) {
        return (uint8_t*)(*(uint32_t*)(materials + 0x1b4) + kind * 0x34);
    }
    return 0;
}

// FUNCTION: GP4 0x00460190
void __fastcall FUN_00460190(uint8_t* self, void* /*edx*/, int32_t* batch, int32_t count, int32_t passArg) {
    if (((uint32_t)passArg & 0xff) >= *(uint32_t*)(self + 0x5c)) {
        return;
    }

    uint8_t* material = Material_00460190((uint32_t)batch[9]);
    float fade = *(float*)(**(uint32_t**)(material + 8) + *(uint32_t*)(material + 0xc) * 0x14 + 0x10);
    if (fade <= DAT_005f04e4) {
        self[0x60] = 0;
        return;
    }

    DAT_009fb3ec = (uint32_t)batch;
    int32_t* lightSlots = *(int32_t**)(DAT_009fb448 + 0x204);
    int32_t* textureSlots = *(int32_t**)(DAT_009fb448 + 0x20c);
    uint32_t previous = *(uint32_t*)(DAT_009fb3e4 + 0x24a0);
    *(uint32_t*)(DAT_009fb3e4 + 0x24a0) = (uint32_t)self;
    if (previous != (uint32_t)self) {
        QueueState_00460190(0x8d, 0);
        QueueState_00460190(0x91, 0);
        QueueState_00460190(0x93, 0);
        QueueState_00460190(0x92, 0);
        QueueState_00460190(0x94, 0);
        CacheTexture_00460190(1, 0);
        StageState_00460190(0, 0xb, 0);
        StageState_00460190(0, 2, 2);
        StageState_00460190(0, 1, 4);
        StageState_00460190(0, 3, 0);
        StageState_00460190(0, 5, 2);
        StageState_00460190(0, 4, 2);
        StageState_00460190(1, 1, 1);
        StageState_00460190(1, 4, 1);
        QueueState_00460190(0x18, 1);
        QueueState_00460190(0x19, 7);
        QueueState_00460190(0x13, 5);
        QueueState_00460190(0x14, 6);
        QueueState_00460190(0x2f, 0);
        StageState_00460190(1, 0x18, 0);
        StageState_00460190(0, 0x18, 0);
    }

    StageState_00460190(0, 0xd, 1);
    StageState_00460190(0, 0xe, 1);
    QueueState_00460190(0x80, 0);

    int32_t light = lightSlots[batch[8]];
    int32_t slot = textureSlots[batch[0]];

    uint32_t matrix = 0;
    if (light != -1) {
        matrix = *(uint32_t*)(DAT_009fb348 + 0x28) + 4 + light * 0x54;
    }
    uint8_t* cache = (uint8_t*)DAT_009fb3e4;
    if (*(int8_t*)(cache + 0x1fac) < 0 || *(uint32_t*)(cache + 0x1fa8) != matrix) {
        *(uint32_t*)(cache + 0x1fa8) = matrix;
        *(uint8_t*)(cache + 0x1fac) = 1;
    }

    int32_t texture = 0;
    if (slot != -1) {
        texture = *(int32_t*)(*(uint32_t*)(DAT_009fb348 + 0x24) + 0x38 + slot * 0x4c);
    }
    CacheTexture_00460190(0, texture);

    uint8_t alphaTest;
    if (slot == -1) {
        alphaTest = 0;
    } else {
        uint8_t* record = (uint8_t*)(*(uint32_t*)(DAT_009fb348 + 0x24) + slot * 0x4c);
        if (record[0x20] != 0) {
            QueueState_00460190(0xf, 1);
            QueueState_00460190(0x1b, 1);
            QueueState_00460190(0x18, 1);
            goto blended;
        }
        alphaTest = record[0x21];
    }
    QueueState_00460190(0xf, alphaTest);
    QueueState_00460190(0x1b, 0);
    QueueState_00460190(0x18, 0x80);
blended:

    if ((slot != -1 && *(uint8_t*)(*(uint32_t*)(DAT_009fb348 + 0x24) + 0x22 + slot * 0x4c) != 0) ||
        (light != -1 && *(uint8_t*)(*(uint32_t*)(DAT_009fb348 + 0x28) + 0x48 + light * 0x54) != 0)) {
        StageState_00460190(0, 0xd, 3);
        StageState_00460190(0, 0xe, 3);
    } else {
        StageState_00460190(0, 0xd, 1);
        StageState_00460190(0, 0xe, 1);
    }

    if (light != -1 && *(uint8_t*)(*(uint32_t*)(DAT_009fb348 + 0x28) + 0x50 + light * 0x54) != 0) {
        QueueState_00460190(0x16, 1);
    } else {
        gp4::thiscall_<0x0044cb50, int>((void*)DAT_009fb3e4);
    }

    material = Material_00460190((uint32_t)batch[9]);
    uint32_t flags = *(uint32_t*)(**(uint32_t**)(material + 8) + *(uint32_t*)(material + 0xc) * 0x14);
    uint32_t specular = 0;
    if ((flags >> 5) & 1) {
        uint32_t lightMatrix = 0;
        if (light != -1) {
            lightMatrix = *(uint32_t*)(DAT_009fb348 + 0x28) + 4 + light * 0x54;
        }
        if (*(float*)(lightMatrix + 0x40) > DAT_005f0420) {
            specular = 1;
        }
    }
    QueueState_00460190(0x1d, specular);

    if (fade < DAT_005f0428) {
        if (fade <= DAT_005f04e4) {
            self[0x60] = 0;
        } else {
            gp4::Regs c = {};
            c.st_in = 1;
            gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(fade) * gp4::x87::ext_f32(DAT_005f0448));
            gp4::call_regs(0x005daabc, c);
            uint32_t a = c.eax;
            QueueState_00460190(0x3c, (((((a << 8) | a) << 8) | a) << 8) | a);
            StageState_00460190(0, 2, 2);
            StageState_00460190(0, 1, 4);
            StageState_00460190(0, 3, 1);
            StageState_00460190(0, 5, 2);
            StageState_00460190(0, 4, 4);
            StageState_00460190(0, 6, 3);
            StageState_00460190(1, 1, 1);
            StageState_00460190(1, 4, 1);
            QueueState_00460190(0xf, 1);
            QueueState_00460190(0x1b, 1);
            QueueState_00460190(0x18, 1);
            self[0x60] = 1;
        }
    } else {
        StageState_00460190(0, 2, 2);
        StageState_00460190(0, 1, 4);
        StageState_00460190(0, 3, 0);
        StageState_00460190(0, 5, 2);
        StageState_00460190(0, 4, 2);
        StageState_00460190(0, 6, 0);
        StageState_00460190(1, 1, 1);
        StageState_00460190(1, 4, 1);
        self[0x60] = 1;
    }

    if (count != 0) {
        uint32_t primitives = 0;
        uint32_t lowest = 0xffffffff;
        uint32_t highest = 0;
        uint32_t startTriangle = *(uint32_t*)(DAT_009fb3ec + 0x2c);
        uint32_t record = DAT_009fb3ec;
        int32_t left = count;
        do {
            primitives += *(uint32_t*)(record + 0x30);
            uint32_t first = *(uint32_t*)(record + 0x34);
            if (first < lowest) {
                lowest = first;
            }
            uint32_t end = first + *(uint32_t*)(record + 0x38);
            if (end > highest) {
                highest = end;
            }
            record += 0x40;
            DAT_009fb3ec = record;
        } while (--left != 0);
        uint32_t state = DAT_009fb3e4;
        gp4::thiscall_<0x0044d440, void>((void*)state);
        IDirect3DDevice8* dev = *(IDirect3DDevice8**)(state + 8);
        dev->DrawIndexedPrimitive(4, lowest, highest - lowest, startTriangle * 3, primitives);
    }
}
GP4_IMPL(0x00460190, FUN_00460190, "thiscall(ptr[0x100]:{*bytes, 0x5c:u32{=0,1,2,3}}, ptr[0x100]:{*bytes, 0:i32[0..3], 0x20:i32[0..3], 0x24:u32{=0,1,2,3}}, i32[0..3], i32{=0,1,2,0x101}) -> void; seed=1; gfields={0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0xe74:u8, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f80:i32{=0,1,2}, 0x1f84:i32{=0,1,2}, 0x1f9c:u8{0,1,0xff}, 0x1f9d:u8{0,1,0xff}, 0x1f9e:u8{0,1,0xff}, 0x1fa4:u8, 0x1fa8:u32{=0}, 0x1fac:u8{0,1,0xff}, 0x2420*16/4:f32}, 0x009fb348:ptr[0x30]:{0x24:ptr[0x140]:{0x20*4/0x4c:u8{=0,1}, 0x21*4/0x4c:u8, 0x22*4/0x4c:u8{=0,1}, 0x38*4/0x4c:i32{=0,1,2}}, 0x28:ptr[0x160]:{0x44*4/0x54:f32{=-1.0,0.0,0.5,1.0,100.0}, 0x48*4/0x54:u8{=0,1}, 0x50*4/0x54:u8{=0,1}}}, 0x009fb448:ptr[0x220]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x8]:{0:ptr[0x48]:{0*3/0x14:u32{=0,0,0,0,1,0xffffffdf,0xffffffdf,0x20,0x21}, 0x10*3/0x14:f32{=-1.0,0.0,0.001,0.5,0.99,1.0,2.0}}}, 0xc*4/0x34:u32{=0,1,2}}, 0x204:ptr[0x10]:u32{=0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0xffffffff}, 0x20c:ptr[0x10]:i32[-1..3]}, 0x009fa964:u32{=0,1}}")
