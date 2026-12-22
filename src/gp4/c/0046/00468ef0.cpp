#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#define DAT_009fb3e4 GP4_GLOBAL(uint8_t*, 0x009fb3e4)
#define DAT_009fb448 GP4_GLOBAL(uint8_t*, 0x009fb448)
#define DAT_009fb3ec GP4_GLOBAL(uint8_t*, 0x009fb3ec)
#define DAT_009fb348 GP4_GLOBAL(uint8_t*, 0x009fb348)
#define DAT_0063f6c0 GP4_GLOBAL(uint8_t, 0x0063f6c0)
#define DAT_005f0448 GP4_GLOBAL(const float, 0x005f0448)

static __forceinline void RenderState(int state, int value) {
    gp4::thiscall_<0x0044d290, void>(DAT_009fb3e4, state, value);
}

static __forceinline void StageState(int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, void>(DAT_009fb3e4, stage, type, value);
}

static __forceinline void SetCached(uint8_t* cache, int valueOffset, int flagOffset, uint32_t value) {
    if (*(int8_t*)(cache + flagOffset) < 0 || *(uint32_t*)(cache + valueOffset) != value) {
        *(uint32_t*)(cache + valueOffset) = value;
        cache[flagOffset] = 1;
        cache[0x1fa4] = 1;
    }
}

static __forceinline uint32_t Ftol(float a, float b) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(a) * gp4::x87::ext_f32(b));
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

static __forceinline uint32_t Texture(int32_t index) {
    if (index == -1) {
        return 0;
    }
    return *(uint32_t*)(*(uint8_t**)(DAT_009fb348 + 0x24) + index * 0x4c + 0x38);
}

static __forceinline bool SurfaceFlag(int32_t index) {
    return index != -1 && *(*(uint8_t**)(DAT_009fb348 + 0x28) + index * 0x54 + 0x50) != 0;
}

// FUNCTION: GP4 0x00468ef0
void __fastcall FUN_00468ef0(uint8_t* self, void* /*edx*/, uint8_t* batch, int count, int passArg) {
    uint32_t pass = passArg & 0xff;
    if (pass >= *(uint32_t*)(self + 0x5c)) {
        return;
    }
    uint8_t* scene = DAT_009fb448;
    int32_t* otherTable = *(int32_t**)(scene + 0x20c);
    int32_t* surfaceTable = *(int32_t**)(scene + 0x204);
    DAT_009fb3ec = batch;
    uint32_t recordIndex = *(uint32_t*)(batch + 0x24);
    uint8_t* record;
    if (recordIndex < *(uint32_t*)(scene + 0x1b0)) {
        record = *(uint8_t**)(scene + 0x1b4) + recordIndex * 0x34;
    } else {
        record = 0;
    }
    uint32_t* material = (uint32_t*)(*(uint8_t**)(*(uint8_t**)(record + 8) + 0x14) + 4
                                     + *(int32_t*)(record + 0xc) * 0x24);

    uint8_t* cache = DAT_009fb3e4;
    uint8_t* previous = *(uint8_t**)(cache + 0x24a0);
    *(uint8_t**)(cache + 0x24a0) = self;
    if (previous != self) {
        RenderState(0x8d, 0);
        RenderState(0x1c, 0);
        RenderState(0x30, 0);
        StageState(1, 1, 1);
        StageState(1, 4, 1);
        cache = DAT_009fb3e4;
        if (*(int8_t*)(cache + 0x1f9d) < 0 || *(uint32_t*)(cache + 0x1f80) != 0) {
            *(uint32_t*)(cache + 0x1f80) = 0;
            cache[0x1f9d] = 1;
            cache[0x1fa4] = 1;
        }
    }

    cache = DAT_009fb3e4;
    int32_t surface = surfaceTable[*(int32_t*)(batch + 0x20)];
    uint32_t extra;
    if (surface == -1) {
        extra = 0;
    } else {
        extra = (uint32_t)(*(uint8_t**)(DAT_009fb348 + 0x28) + surface * 0x54 + 4);
    }
    if (*(int8_t*)(cache + 0x1fac) < 0 || *(uint32_t*)(cache + 0x1fa8) != extra) {
        *(uint32_t*)(cache + 0x1fa8) = extra;
        cache[0x1fac] = 1;
    }
    DAT_0063f6c0 = 1;

    switch (pass) {
    case 0: {
        uint32_t alpha = Ftol(*(float*)&material[1], DAT_005f0448);
        RenderState(0x3c, (alpha << 24) | material[0]);
        StageState(0, 0xb, 0);
        StageState(0, 2, 0);
        StageState(0, 1, 3);
        StageState(0, 3, 3);
        StageState(0, 5, 0);
        StageState(0, 4, 3);
        StageState(0, 6, 3);
        RenderState(0x2f, 0);
        RenderState(0x1d, 0);
        if (SurfaceFlag(surfaceTable[*(int32_t*)(batch + 0x20)])) {
            RenderState(0x16, 1);
        } else {
            gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);
        }
        StageState(0, 0x18, 0);
        int32_t other = *(int32_t*)batch;
        uint32_t texture;
        if (other == -1 || (other = otherTable[other]) == -1) {
            texture = 0;
        } else {
            texture = Texture(other);
        }
        SetCached(DAT_009fb3e4, 0x1f7c, 0x1f9c, texture);
        RenderState(0x13, 5);
        RenderState(0x14, 6);
        RenderState(0x1b, 1);
        break;
    }
    case 1: {
        StageState(0, 0x18, 2);
        StageState(0, 0xd, 1);
        StageState(0, 0xe, 1);
        RenderState(0x80, 0);
        RenderState(0x81, 0);
        SetCached(DAT_009fb3e4, 0x1f7c, 0x1f9c, Texture((int32_t)material[4]));
        uint32_t matrix[16];
        matrix[14] = 0;
        matrix[13] = 0;
        matrix[12] = 0;
        matrix[11] = 0;
        matrix[9] = 0;
        matrix[7] = 0;
        matrix[6] = 0;
        matrix[4] = 0;
        matrix[3] = 0;
        matrix[2] = 0;
        matrix[1] = 0;
        matrix[15] = 0x3f800000;
        matrix[10] = 0x3f800000;
        matrix[5] = 0x3f800000;
        matrix[0] = 0x3f800000;
        matrix[8] = material[5];
        (*(IDirect3DDevice8**)(DAT_009fb3e4 + 8))->SetTransform(0x10, (const D3DMATRIX*)matrix);
        uint32_t alpha = Ftol(*(float*)&material[3], DAT_005f0448);
        uint32_t colour = material[2];
        if (SurfaceFlag(surfaceTable[*(int32_t*)(batch + 0x20)])) {
            RenderState(0x16, 1);
        } else {
            gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);
        }
        RenderState(0x3c, (alpha << 24) | colour);
        StageState(0, 2, 2);
        StageState(0, 1, 4);
        StageState(0, 3, 3);
        StageState(0, 5, 2);
        StageState(0, 4, 3);
        StageState(0, 6, 3);
        RenderState(0x2f, 1);
        RenderState(0x1d, 0);
        gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);
        RenderState(0x13, 5);
        RenderState(0x14, 2);
        break;
    }
    }

    if (count != 0) {
        uint8_t* entry = DAT_009fb3ec;
        uint32_t primitives = 0;
        uint32_t lowest = 0xffffffff;
        uint32_t highest = 0;
        uint32_t firstIndex = *(uint32_t*)(entry + 0x2c);
        int remaining = count;
        do {
            primitives += *(uint32_t*)(entry + 0x30);
            uint32_t start = *(uint32_t*)(entry + 0x34);
            if (start < lowest) {
                lowest = start;
            }
            uint32_t end = start + *(uint32_t*)(entry + 0x38);
            if (end > highest) {
                highest = end;
            }
            entry += 0x40;
            DAT_009fb3ec = entry;
        } while (--remaining != 0);
        cache = DAT_009fb3e4;
        gp4::thiscall_<0x0044d440, void>(cache);
        (*(IDirect3DDevice8**)(cache + 8))->DrawIndexedPrimitive(4, lowest, highest - lowest,
                                                                 firstIndex * 3, primitives);
    }
}
GP4_IMPL(0x00468ef0, FUN_00468ef0, "thiscall(u32{=0x00a00000}, ptr[0x100]:{0:i32{=0xffffffff,0,1,2}, 0x20:u32[0..3], 0x24:u32[0..2], 0x2c:u32[0..100], 0x30*4/0x40:u32[0..300], 0x34*4/0x40:u32[0..300], 0x38*4/0x40:u32[0..300]}, i32{=0,1,2,3}, i32{=0,1,2,3,0x100,0x101}) -> void; comfail=off; gfields={0x00a0005c:u32{=0,1,2,3,3}, 0x009fb3e4:ptr[0x24a8]:{8:ptr[0x10]:com=IDirect3DDevice8, 0x1f7c:u32{=0,1}, 0x1f80:u32{=0,1}, 0x1f9c:u8{=0,1,0x80}, 0x1f9d:u8{=0,1,0x80}, 0x1fa8:u32{=0,1}, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32{=0,0x00a00000}}, 0x009fb448:ptr[0x210]:{0x1b0:u32{=3,4}, 0x1b4:ptr[0xa0]:{8*3/0x34:ptr[0x18]:{0x14:ptr[0x90]:{4*3/0x24:u32, 8*3/0x24:f32[0..1], 0xc*3/0x24:u32, 0x10*3/0x24:f32[0..1], 0x14*3/0x24:u32{=0xffffffff,0,1,2}, 0x18*3/0x24:f32[-2..2]}}, 0xc*3/0x34:u32[0..2]}, 0x204:ptr[0x10]:{0*4/4:u32{=0xffffffff,0,1,2}}, 0x20c:ptr[0x10]:{0*4/4:u32{=0xffffffff,0,1,2}}}, 0x009fb348:ptr[0x2c]:{0x24:ptr[0x140]:{0x38*3/0x4c:u32[0..3]}, 0x28:ptr[0x100]:{0x50*3/0x54:u8{=0,1}}}}")
