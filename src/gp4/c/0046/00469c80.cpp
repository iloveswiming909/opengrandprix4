#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_005f0514 GP4_GLOBAL(float, 0x005f0514)
#define DAT_009fb348 GP4_GLOBAL(uint32_t, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(uint32_t, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(uint32_t, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(uint32_t, 0x009fb448)
#define DAT_00a03568 GP4_GLOBAL(uint32_t, 0x00a03568)
#define DAT_00a0356a GP4_GLOBAL(uint8_t, 0x00a0356a)
#define DAT_00a03570 GP4_GLOBAL(float, 0x00a03570)
#define DAT_00a03574 GP4_GLOBAL(float, 0x00a03574)
#define DAT_00a03578 GP4_GLOBAL(float, 0x00a03578)
#define DAT_00a0357c GP4_GLOBAL(float, 0x00a0357c)
#define DAT_00a03580 GP4_GLOBAL(float, 0x00a03580)
#define DAT_00a03584 GP4_GLOBAL(float, 0x00a03584)
#define DAT_00a03588 GP4_GLOBAL(float, 0x00a03588)
#define DAT_00a0358c GP4_GLOBAL(float, 0x00a0358c)

// Queue a device render state on the state cache (DAT_009fb3e4).
static void QueueState_00469c80(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, void>((void*)DAT_009fb3e4, state, value);
}

static void StageState_00469c80(uint32_t stage, uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d310, void>((void*)DAT_009fb3e4, stage, state, value);
}

// Texture id of a slot: [DAT_009fb348 + 0x24] holds records of stride 0x4c, +0x38 = id.
static int32_t SlotTexture_00469c80(int32_t slot) {
    if (slot == -1) {
        return 0;
    }
    uint32_t table = *(uint32_t*)(DAT_009fb348 + 0x24);
    return *(int32_t*)(table + 0x38 + slot * 0x4c);
}

// Cached texture of one stage: value at +0x1f7c, dirty byte at +0x1f9c, +0x1fa4 pending.
static void CacheTexture_00469c80(int stage, int32_t texture) {
    uint8_t* cache = (uint8_t*)DAT_009fb3e4;
    if (*(int8_t*)(cache + 0x1f9c + stage) < 0 || *(int32_t*)(cache + 0x1f7c + stage * 4) != texture) {
        *(int32_t*)(cache + 0x1f7c + stage * 4) = texture;
        *(uint8_t*)(cache + 0x1f9c + stage) = 1;
        *(uint8_t*)(cache + 0x1fa4) = 1;
    }
}

static void SetViewMatrix_00469c80(uint32_t matrix) {
    IDirect3DDevice8* dev = *(IDirect3DDevice8**)(DAT_009fb3e4 + 8);
    dev->SetTransform(0x10, (const D3DMATRIX*)matrix);
}

// FUNCTION: GP4 0x00469c80
void __fastcall FUN_00469c80(uint8_t* self, void* /*edx*/, int32_t* batch, int32_t count, int32_t passArg) {
    uint32_t pass = (uint32_t)passArg & 0xff;
    if (pass >= *(uint32_t*)(self + 0x5c)) {
        return;
    }
    *(uint32_t*)(self + 0x5c) = (*(int32_t*)(self + 0xa8) != -1) + 1;

    int32_t* textureSlots = *(int32_t**)(DAT_009fb448 + 0x20c);
    DAT_009fb3ec = (uint32_t)batch;
    uint32_t previous = *(uint32_t*)(DAT_009fb3e4 + 0x24a0);
    *(uint32_t*)(DAT_009fb3e4 + 0x24a0) = (uint32_t)self;
    if (previous != (uint32_t)self) {
        gp4::cdecl_<0x004695c0, int>();
    }

    if ((uint8_t)passArg == 1) {
        QueueState_00469c80(0xe, 0);
        QueueState_00469c80(0xf, 1);
        QueueState_00469c80(0x1b, 1);
        QueueState_00469c80(0x30, 0);
        QueueState_00469c80(0x1c, 0);
        CacheTexture_00469c80(0, SlotTexture_00469c80(*(int32_t*)(self + 0xa8)));
        SetViewMatrix_00469c80(*(uint32_t*)(self + 0xac));
        StageState_00469c80(0, 0xd, 3);
        StageState_00469c80(0, 0xe, 3);
        StageState_00469c80(0, 0x18, 2);
        StageState_00469c80(0, 0xb, 0x20000);
        StageState_00469c80(0, 2, 2);
        StageState_00469c80(0, 1, 2);
        StageState_00469c80(0, 3, 0);
        StageState_00469c80(0, 5, 2);
        StageState_00469c80(0, 4, 2);
        StageState_00469c80(0, 6, 0);
        QueueState_00469c80(0xe, 0);
        QueueState_00469c80(0x8f, 0);
        if (batch[9] == 3) {
            StageState_00469c80(1, 0x18, 0);
            CacheTexture_00469c80(1, SlotTexture_00469c80(textureSlots[batch[0]]));
            StageState_00469c80(1, 0xb, 0);
            StageState_00469c80(1, 2, 2);
            StageState_00469c80(1, 1, 3);
            StageState_00469c80(1, 3, 1);
            StageState_00469c80(1, 5, 2);
            StageState_00469c80(1, 4, 2);
            StageState_00469c80(1, 6, 0);
            StageState_00469c80(2, 1, 1);
            StageState_00469c80(2, 4, 1);
            CacheTexture_00469c80(2, 0);
            QueueState_00469c80(0xf, 1);
            QueueState_00469c80(0x18, 0xd0);
            QueueState_00469c80(0x19, 5);
        } else {
            CacheTexture_00469c80(1, 0);
            StageState_00469c80(1, 1, 1);
            StageState_00469c80(1, 4, 1);
            QueueState_00469c80(0xf, 0);
        }
        QueueState_00469c80(0x1d, 0);
        QueueState_00469c80(0x1b, 1);
        QueueState_00469c80(0x13, 1);
        QueueState_00469c80(0x14, 3);
    } else {
        QueueState_00469c80(0x30, 1);
        QueueState_00469c80(0x1c, 1);
        QueueState_00469c80(0xe, 1);
        StageState_00469c80(0, 0xb, 0);

        // Material record of this batch kind; its colour drives the constant at 0x00a03570.
        uint32_t kind = *(uint32_t*)(DAT_009fb3ec + 0x24);
        uint32_t materials = DAT_009fb448;
        uint8_t* material = 0;
        if (kind < *(uint32_t*)(materials + 0x1b0)) {
            material = (uint8_t*)(*(uint32_t*)(materials + 0x1b4) + kind * 0x34);
        }
        uint32_t entry = *(uint32_t*)(material + 0xc);
        uint32_t colour = *(uint32_t*)(*(uint32_t*)(*(uint32_t*)(material + 8) + 0x14) + entry * 0x24 + 4);
        uint8_t changed = 0;
        if (DAT_00a03568 != colour) {
            changed = 1;
            DAT_00a03568 = colour;
            if (colour != 0) {
                int32_t red = DAT_00a0356a;
                DAT_00a0357c = 1.0f;
                int32_t green = (colour >> 8) & 0xff;
                int64_t blue = colour & 0xff;
                DAT_00a03570 = gp4::x87::narrow_f32(gp4::x87::ext_i32(red) * gp4::x87::ext_f32(DAT_005f0514));
                DAT_00a03580 = DAT_00a03570;
                DAT_00a03574 = gp4::x87::narrow_f32(gp4::x87::ext_i32(green) * gp4::x87::ext_f32(DAT_005f0514));
                DAT_00a03584 = DAT_00a03574;
                DAT_00a0358c = DAT_00a0357c;
                DAT_00a03578 = gp4::x87::narrow_f32(gp4::x87::ext_i64(blue) * gp4::x87::ext_f32(DAT_005f0514));
                DAT_00a03588 = DAT_00a03578;
            } else {
                DAT_00a03580 = 1.0f;
                float x = DAT_00a03580;
                DAT_00a03584 = 1.0f;
                float y = DAT_00a03584;
                DAT_00a03588 = 1.0f;
                DAT_00a0358c = 1.0f;
                DAT_00a03570 = x;
                float z = DAT_00a03588;
                DAT_00a03574 = y;
                float w = DAT_00a0358c;
                DAT_00a03578 = z;
                DAT_00a0357c = w;
            }
        }
        uint8_t* cache = (uint8_t*)DAT_009fb3e4;
        if (*(int8_t*)(cache + 0x1fac) < 0 || *(uint32_t*)(cache + 0x1fa8) != 0x00a03570 || changed == 1) {
            *(uint32_t*)(cache + 0x1fa8) = 0x00a03570;
            *(uint8_t*)(cache + 0x1fac) = 1;
        }

        CacheTexture_00469c80(0, SlotTexture_00469c80(textureSlots[batch[0]]));
        StageState_00469c80(1, 0x18, 0);
        StageState_00469c80(0, 0x18, 0);
        QueueState_00469c80(0x1d, 0);
        QueueState_00469c80(0x13, 5);
        QueueState_00469c80(0x14, 6);

        bool seven = *(uint32_t*)(DAT_009fb448 + 0x1b0) == 7;
        if (self[0xb4] != 0) {
            StageState_00469c80(0, 0x18, 2);
            int32_t k = batch[9];
            if (seven ? k == 4 : k == 1) {
                SetViewMatrix_00469c80(*(uint32_t*)(self + 0xc0));
            } else if (k == 5) {
                SetViewMatrix_00469c80(*(uint32_t*)(self + 0xbc));
            } else {
                SetViewMatrix_00469c80(*(uint32_t*)(self + 0xb8));
            }
        } else {
            StageState_00469c80(0, 0x18, 0);
        }
        gp4::thiscall_<0x0044cb50, int>((void*)DAT_009fb3e4);

        int32_t k = batch[9];
        bool opaque = false;
        bool lit;
        if (seven) {
            opaque = k == 3;
            lit = !(k == 1 || k == 4 || k == 5 || k == 6);
        } else if (k == 0) {
            QueueState_00469c80(0x16, 1);
            StageState_00469c80(0, 0xd, 3);
            StageState_00469c80(0, 0xe, 3);
            QueueState_00469c80(0x80, 0);
            opaque = true;
            lit = true;
        } else {
            StageState_00469c80(0, 0xd, 1);
            StageState_00469c80(0, 0xe, 1);
            QueueState_00469c80(0x80, 0);
            lit = false;
        }

        if (lit) {
            QueueState_00469c80(0xe, 1);
            QueueState_00469c80(0x8f, 0);
            if (opaque) {
                QueueState_00469c80(0x18, seven ? 0 : 1);
                QueueState_00469c80(0xf, 1);
                QueueState_00469c80(0x1b, 1);
            } else {
                QueueState_00469c80(0x1b, 0);
                QueueState_00469c80(0xf, 0);
            }
            QueueState_00469c80(0x13, 5);
            QueueState_00469c80(0x14, 6);
            StageState_00469c80(0, 2, 2);
            StageState_00469c80(0, 1, 4);
            StageState_00469c80(0, 3, 0);
            StageState_00469c80(0, 5, 2);
            StageState_00469c80(0, 4, 2);
            StageState_00469c80(0, 6, 0);
            StageState_00469c80(1, 1, 1);
            StageState_00469c80(1, 4, 1);
            CacheTexture_00469c80(1, 0);
        } else {
            QueueState_00469c80(0xf, 0);
            QueueState_00469c80(0x1b, 0);
            int32_t index = batch[1];
            if (index >= 0) {
                gp4::thiscall_<0x004697f0, void>(self, textureSlots[index], pass);
            } else {
                gp4::thiscall_<0x004697f0, void>(self, -1, pass);
            }
        }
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
        uint32_t cache = DAT_009fb3e4;
        gp4::thiscall_<0x0044d440, void>((void*)cache);
        IDirect3DDevice8* dev = *(IDirect3DDevice8**)(cache + 8);
        dev->DrawIndexedPrimitive(4, lowest, highest - lowest, startTriangle * 3, primitives);
    }
}
GP4_IMPL(0x00469c80, FUN_00469c80, "thiscall(ptr[0x100]:{*bytes, 0x5c:u32{=0,1,2,3}, 0x64*16/4:f32, 0xa4:f32, 0xa8:i32[-1..8], 0xac:ptr[0x40]:bytes, 0xb0:i32[-1..8], 0xb4:u8{0,1}, 0xb8:ptr[0x40]:bytes, 0xbc:ptr[0x40]:bytes, 0xc0:ptr[0x40]:bytes}, ptr[0x100]:{*bytes, 0:i32[0..7], 4:i32[-1..7], 0x24:u32{=0,1,2,3,4,5,6}}, i32[0..3], i32{=0,1,2,0x101}) -> void; gfields={0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0xe74:u8, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f80:i32{=0,1,2}, 0x1f84:i32{=0,1,2}, 0x1f9c:u8{0,1,0xff}, 0x1f9d:u8{0,1,0xff}, 0x1f9e:u8{0,1,0xff}, 0x1fa4:u8, 0x1fa8:u32{=0,0x00a03570}, 0x1fac:u8{0,1,0xff}, 0x2420*16/4:f32}, 0x009fb348:ptr[0x28]:{0x24:ptr[0x400]:{0x38*9/0x4c:i32{=0,1,2}}}, 0x009fb448:ptr[0x220]:{0x1b0:u32{=7,8}, 0x1b4:ptr[0x1a0]:{8*8/0x34:ptr[0x18]:{0x14:ptr[0x80]:{4*3/0x24:u32{=0,0x102030,0xffaabbcc}}}, 0xc*8/0x34:u32{=0,1,2}}, 0x20c:ptr[0x40]:i32[-1..8]}, 0x00a03568:u32{=0,0x102030,0xffaabbcc}, 0x009fa964:u32{=0,1}}")
