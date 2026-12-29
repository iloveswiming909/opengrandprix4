#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;

#define ENGINE GP4_GLOBAL(uint8_t*, 0x00a4dc28)

struct Matrix4 { float m[16]; };

static void QueueState(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, int>(ENGINE, state, value);
}
static uint32_t& U32At(uint8_t* p, int off) { return *reinterpret_cast<uint32_t*>(p + off); }
static IDirect3DDevice8* Device(uint8_t* engine) { return *reinterpret_cast<IDirect3DDevice8**>(engine + 8); }

static void DisableLight0() {
    uint8_t* engine = ENGINE;
    if (Device(engine)->LightEnable(0, 0) >= 0)
        U32At(engine, 0x534) = 0;
}

static void SwapCullMode() {
    uint8_t* engine = ENGINE;
    const uint32_t mode = U32At(engine, 0x554);
    if (mode == 3)
        U32At(engine, 0x554) = 2;
    else if (mode == 2)
        U32At(engine, 0x554) = 3;
}

static int32_t FloatToInt(const Ext& v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static Ext ClampChannel(uint32_t channel) {
    Ext v = gp4::x87::ext_i64(static_cast<int64_t>(channel)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0928));
    const float limit = GP4_GLOBAL(float, 0x005f0448);
    if ((gp4::x87::fcom(gp4::x87::ext_f32(limit), v) & 0x500) == 0x100)
        v = gp4::x87::ext_f32(limit);
    return v;
}

static uint8_t* HorizonNode(uint32_t index) {
    uint8_t* track = GP4_GLOBAL(uint8_t*, 0x00a512b4);
    if (index < U32At(track, 0x1b0))
        return *reinterpret_cast<uint8_t**>(track + 0x1b4) + index * 52;
    return nullptr;
}

// Reads a flag argument through its address, which keeps the caller-owned argument slot unchanged.
static __declspec(noinline) bool IsSet(const uint8_t* flag) {
    return *flag != 0;
}

// Draws the sky dome and the horizon nodes, optionally as a mirrored reflection pass.
// The spec keeps node indices below the node count: HorizonNode's null result is dereferenced by the original.
// FUNCTION: GP4 0x004990b0
void __cdecl FUN_004990b0(uint8_t* camera, uint8_t ownProjection, uint8_t reflection, float horizonValue,
                          uint8_t depthState) {
    struct {
        uint32_t ambient;
        float domeScale;
        uint8_t projectionSet;
        float domeHeight;
        Matrix4 savedProjection;
    } frame;
    frame.projectionSet = 0;
    frame.savedProjection = *reinterpret_cast<Matrix4*>(ENGINE + 0x2098);
    Matrix4 projection;
    if (IsSet(&ownProjection)) {
        const float limit = GP4_GLOBAL(float, 0x006459d8);
        const float height = *reinterpret_cast<float*>(camera + 0x90);
        if (height < limit) {
            gp4::Regs c{};
            c.st_in = 2;
            c.st_out = 1;
            gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x006459dc)));
            gp4::x87::set_in_st(c, 1, (gp4::x87::ext_f32(limit) - gp4::x87::ext_f32(height)) /
                                          gp4::x87::ext_f32(limit));
            gp4::call_regs(0x005dbcd0, c);
            Ext fov = (gp4::x87::out_st(c, 0) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x006459d4)) +
                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428))) *
                      gp4::x87::ext_f32(height);
            const float maxFov = GP4_GLOBAL(float, 0x006459e0);
            if ((gp4::x87::fcom(fov, gp4::x87::ext_f32(maxFov)) & 0x500) != 0x100)
                fov = gp4::x87::ext_f32(maxFov);
            frame.projectionSet = 1;
            for (int i = 0; i < 16; ++i)
                projection.m[i] = 0.0f;
            projection.m[11] = 1.0f;
            const float zFar = *reinterpret_cast<float*>(camera + 0x9c);
            const float zNear = *reinterpret_cast<float*>(camera + 0x98);
            const Ext depth = gp4::x87::ext_f32(zFar) / (gp4::x87::ext_f32(zFar) - gp4::x87::ext_f32(zNear));
            projection.m[0] = gp4::x87::narrow_f32(
                gp4::x87::ext(GP4_GLOBAL(double, 0x005f07c0)) /
                gp4::x87::fptan(fov * gp4::x87::ext(GP4_GLOBAL(double, 0x005f07c8))));
            projection.m[5] = gp4::x87::narrow_f32(
                gp4::x87::ext(GP4_GLOBAL(double, 0x005f07c0)) /
                gp4::x87::fptan((fov / gp4::x87::ext_f32(GP4_GLOBAL(float, 0x00a532d0))) *
                                gp4::x87::ext(GP4_GLOBAL(double, 0x005f07c8))));
            projection.m[10] = gp4::x87::narrow_f32(depth);
            projection.m[14] = gp4::x87::narrow_f32(
                gp4::x87::fchs(depth * gp4::x87::ext_f32(*reinterpret_cast<float*>(camera + 0x98))));
        }
    }

    DisableLight0();
    QueueState(0x89, 0);
    if (IsSet(&depthState)) {
        QueueState(7, 1);
        QueueState(0x17, 2);
        QueueState(0xe, 0);
    } else {
        QueueState(7, 0);
    }

    frame.domeScale = 1.0f;
    Matrix4 world;
    Matrix4 nodeMatrix;
    Matrix4 translation;
    if (reflection) {
        SwapCullMode();
        gp4::stdcall_<0x0055ccbb, int>(&world, 1.025f, -1.0f, 1.025f);
        gp4::stdcall_<0x0055ccbb, int>(&nodeMatrix, 1.25f, -1.0f, 1.25f);
        frame.domeScale = 1.25f;
        const float horizon = gp4::thiscall_<0x004c7b10, float>(GP4_GLOBAL(void*, 0x00a53348));
        gp4::stdcall_<0x0055cd4b, int>(&translation, 0.0f, horizon, 0.0f);
        gp4::stdcall_<0x0055c3ee, int>(&nodeMatrix, &nodeMatrix, &translation);
    } else {
        for (int i = 0; i < 16; ++i)
            nodeMatrix.m[i] = 0.0f;
        nodeMatrix.m[0] = nodeMatrix.m[5] = nodeMatrix.m[10] = nodeMatrix.m[15] = 1.0f;
        world = nodeMatrix;
    }

    if (U32At(GP4_GLOBAL(uint8_t*, 0x00a53aa0), 0x98) != 0) {
        float lift = 25.0f;
        if (!reflection)
            lift = 0.0f;
        const float y = gp4::x87::narrow_f32(
            gp4::x87::ext(gp4::thiscall_<0x004c7af0, float>(GP4_GLOBAL(void*, 0x00a53348))) +
            gp4::x87::ext_f32(lift));
        gp4::stdcall_<0x0055cd4b, int>(&translation, 0.0f, y, 0.0f);
    } else {
        gp4::stdcall_<0x0055cd4b, int>(&translation, 0.0f, GP4_GLOBAL(float, 0x006459e4), 0.0f);
    }
    gp4::stdcall_<0x0055c3ee, int>(&world, &world, &translation);

    {
        uint8_t* engine = ENGINE;
        *reinterpret_cast<Matrix4*>(engine + 0x2018) = world;
        Device(engine)->SetTransform(0x100, reinterpret_cast<const D3DMATRIX*>(&world));
    }

    if (GP4_GLOBAL(uint32_t, 0x00a6633c) != 0) {
        const float a51f98 = GP4_GLOBAL(float, 0x00a51f98);
        const Ext base = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x00645908)) *
                         gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0a68));
        const Ext ratio = (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x006459c8)) - gp4::x87::ext_f32(a51f98)) /
                          (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x00a5328c)) - gp4::x87::ext_f32(a51f98));
        const float fogEnd = gp4::x87::narrow_f32(base / ratio);
        const float fogStart = 0.0f;
        QueueState(0x24, *reinterpret_cast<const uint32_t*>(&fogStart));
        QueueState(0x25, *reinterpret_cast<const uint32_t*>(&fogEnd));
        QueueState(0x8c, 3);
        QueueState(0x22, GP4_GLOBAL(uint32_t, 0x006459c4));
        QueueState(0x30, 0);
        QueueState(0x1c, 1);
    } else {
        QueueState(0x1c, 0);
    }

    {
        frame.domeHeight = U32At(GP4_GLOBAL(uint8_t*, 0x00a53aa0), 0x98) != 0
            ? horizonValue
            : gp4::x87::narrow_f32(gp4::x87::ext_f32(horizonValue) *
                                   gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424)));
        gp4::thiscall_<0x0046ece0, int>(GP4_GLOBAL(void*, 0x00a53980),
                                        reflection ? static_cast<uint8_t*>(nullptr) : camera,
                                        frame.domeHeight, 1.0f, 0);
    }

    if (GP4_GLOBAL(uint8_t, 0x00a51978) != 0) {
        if (frame.projectionSet) {
            uint8_t* engine = ENGINE;
            *reinterpret_cast<Matrix4*>(engine + 0x2098) = projection;
            Device(engine)->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(&projection));
        }
        DisableLight0();
        QueueState(0x89, 1);
        gp4::thiscall_<0x0044d3b0, int>(ENGINE, 0x8b, &frame.ambient);
        const Ext red = ClampChannel((frame.ambient >> 16) & 0xff);
        const Ext green = ClampChannel((frame.ambient >> 8) & 0xff);
        const Ext blue = ClampChannel(frame.ambient & 0xff);
        uint32_t color = static_cast<uint32_t>(FloatToInt(red)) << 8;
        color |= static_cast<uint32_t>(FloatToInt(green));
        color <<= 8;
        color |= static_cast<uint32_t>(FloatToInt(blue));
        QueueState(0x8b, color);

        if (GP4_GLOBAL(uint32_t, 0x00a6633c) != 0) {
            const Ext start = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x006459cc));
            const Ext ratio = (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x006459c8)) - start) /
                              (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x006459d0)) - start);
            const float fogEnd = gp4::x87::narrow_f32(
                (gp4::x87::ext_f32(frame.domeScale) / ratio) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x00645908)));
            const float fogStart = 0.0f;
            QueueState(0x24, *reinterpret_cast<const uint32_t*>(&fogStart));
            QueueState(0x25, *reinterpret_cast<const uint32_t*>(&fogEnd));
            QueueState(0x8c, 3);
            QueueState(0x22, GP4_GLOBAL(uint32_t, 0x006459c4));
            QueueState(0x30, 0);
            QueueState(0x1c, 1);
        } else {
            QueueState(0x1c, 0);
        }

        if (IsSet(&depthState)) {
            QueueState(7, 1);
            QueueState(0x17, 2);
            QueueState(0xe, 0);
        }

        for (int i = 0; i < GP4_GLOBAL(uint8_t, 0x00a51978); ++i) {
            uint8_t* node;
            if (!reflection) {
                if (!frame.projectionSet) {
                    const uint8_t hidden = static_cast<uint8_t>(gp4::thiscall_<0x00458490, int>(
                        GP4_GLOBAL(void*, 0x00a512b4), camera, GP4_ARRAY(uint32_t, 0x00a4fbc8)[i]));
                    if (hidden)
                        continue;
                }
                node = HorizonNode(GP4_ARRAY(uint32_t, 0x00a4fbc8)[i]);
                uint8_t* table = **reinterpret_cast<uint8_t***>(node + 8);
                *reinterpret_cast<float*>(table + U32At(node, 0xc) * 20 + 0x10) = 1.0f;
            } else {
                node = HorizonNode(GP4_ARRAY(uint32_t, 0x00a4fbc8)[i]);
                uint8_t* table = **reinterpret_cast<uint8_t***>(node + 8);
                *reinterpret_cast<float*>(table + U32At(node, 0xc) * 20 + 0x10) = horizonValue;
            }
            uint8_t* entry = **reinterpret_cast<uint8_t***>(node + 8) + U32At(node, 0xc) * 20;
            if (*reinterpret_cast<float*>(entry + 0x10) < GP4_GLOBAL(float, 0x005f0428))
                U32At(entry, 0) |= 0x40;
            else
                U32At(entry, 0) &= ~0x40u;
            void* track = GP4_GLOBAL(void*, 0x00a512b4);
            typedef void (__fastcall* DrawNode_t)(void*, void*, uint32_t, Matrix4*, int);
            (*reinterpret_cast<DrawNode_t**>(track))[4](track, nullptr, GP4_ARRAY(uint32_t, 0x00a4fbc8)[i],
                                                        &nodeMatrix, 0);
        }

        QueueState(0x8b, frame.ambient);
        if (frame.projectionSet) {
            uint8_t* engine = ENGINE;
            *reinterpret_cast<Matrix4*>(engine + 0x2098) = frame.savedProjection;
            Device(engine)->SetTransform(3, reinterpret_cast<const D3DMATRIX*>(&frame.savedProjection));
        }
    }

    QueueState(0xe, 1);
    QueueState(0x17, 4);
    QueueState(0x89, 0);
    if (GP4_GLOBAL(uint32_t, 0x00a6633c) != 0) {
        QueueState(0x8c, 3);
        QueueState(0x22, GP4_GLOBAL(uint32_t, 0x006459c4));
        QueueState(0x24, GP4_GLOBAL(uint32_t, 0x006459cc));
        QueueState(0x25, GP4_GLOBAL(uint32_t, 0x006459d0));
        QueueState(0x30, 0);
        QueueState(0x1c, 1);
    } else {
        QueueState(0x30, 0);
        QueueState(0x1c, 0);
    }
    U32At(ENGINE, 0x24a0) = 0;
    if (reflection)
        SwapCullMode();
}
GP4_IMPL(0x004990b0, FUN_004990b0,
    "cdecl(ptr[0xa8]:{0*20/4:f32[-10..10],0x60*10/4:i32[0..7],0x90:f32{=0.0,0.5,2.0,50.0,100000.0},0x98:f32{=0.5,1.0},0x9c:f32{=100.0,5000.0}},u32{=0,1},u32{=0,1},f32{=0.25,0.5,1.0,2.0},u32{=0,1}) -> void; "
    "gfields={0x00a4dc28:ptr[0x24b0]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*0x100/4:u32{=0,1},0x8c:u32{=0,1,2,3},0x434*0x100/1:i8,0x44a:u8{0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*0x100/1:u8{0xff,0,1,2},0x58a:u8{0xff,3},0x674*0x100/8:u32{=0,1},0xe74:u8{=0,1,2},0x2018*48/4:f32},"
    "0x00a53980:ptr[0x100]:{0x28:u32{0,1},0x2c:ptr[0x24b0]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x34*0x100/4:u32{=0,1},0x8c:u32{=0,1,2,3},0x434*0x100/1:i8,0x44a:u8{0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*0x100/1:u8{0xff,0,1,2},0x58a:u8{0xff,3},0x674*0x100/8:u32{=0,1},0xe74:u8{=0,1,2},0xe78*0x100/4:u32{=0,1,2},0x1278*0x100/1:i8,0x1378*0x100/4:u32{=0xffffffff,0,1,2},0x1778*0x100/8:u32{=0,1},0x177c*0x100/8:u8{=0,1,2},0x177d*0x100/8:u8{=0,1,2,3},0x1f78:u8{=0,1,2},0x1f7c:u32{0,1,0x1234},0x1f80:u32{0,1},0x1f84:u32{0,1},0x1f9c:u8{0,1,0x80,0xff},0x1f9d:u8{0,1,0x80,0xff},0x1f9e:u8{0,1,0x80,0xff},0x1fa4:u8{0,1},0x1fa8:u32{0x00a49a80},0x1fac:u8{0,1,0x80,0xff},0x1fb0:u32{0x11111111,0x22222222},0x1fc0:u32{0x18,0x20},0x2018*16/4:f32,0x24a0:u32},0x30*16/4:u32{0,1,0x1234}},"
    "0x00645908:f32{=1.0,2.5},0x006459c4:u32{=0x00808080,0x00c0d0e0},0x006459c8:f32{=1000.0,3000.0},0x006459cc:f32{=10.0,200.0},"
    "0x006459d0:f32{=5000.0,8000.0},0x006459d4:f32{=0.5,2.0},0x006459d8:f32{=1.0,60.0},0x006459dc:f32{=1.0,2.0},0x006459e0:f32{=1.5,70.0},0x006459e4:f32{=-5.0,12.0},"
    "0x009fa980:u32{=0,1},0x00a49ad4:u32{0x11111111,0x22222222},0x00a49ad8:u32{=0,2,4,6,8,16,32},0x00a49470*48/4:f32,0x00a49778*48/4:f32,"
    "0x00a53348:ptr[0x200]:f32{=0.0,1.0,3.5,-2.0},0x00a53aa0:ptr[0xa0]:{0x98:u32{=0,1}},"
    "0x00a512b4:ptr[0x200]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}},0x1b0:u32{=2},"
    "0x1b4:ptr[0x70]:{8*2/0x34:ptr[0x10]:{0:ptr[0x40]:bytes,"
    "4:ptr[0x80]:{*bytes,4*2/0x3c:f32{=0.0,0.5,3.0},8*2/0x3c:f32[-10..10],0xc*2/0x3c:f32[-10..10],0x10*2/0x3c:f32[-10..10],0x2c*2/0x3c:f32[-10..10],0x30*2/0x3c:f32[-10..10],0x34*2/0x3c:f32[-10..10],0*2/0x3c:f32{=0.0,0.5,3.0},0x38*2/0x3c:u8{=0,1}},"
    "8:ptr[0x130]:{*bytes,0x8c*2/0x94:ptr[0x48]:f32[-2..2],0x90*2/0x94:u8{=0,1}}},0xc*2/0x34:u32{=0,1}},"
    "0x1bc:ptr[0x80]:f32[-10..10],0x1f8:u8{=0,1},0x1fc:u32{=0,1}},"
    "0x00a4fbc8*16/4:u32{=0,1},0x00a51978:u8{=0,1,2},0x00a6633c:u32{=0,1},0x00a532d0:f32{=1.25,1.5},0x00a51f98:f32{=0.0,1.0},0x00a5328c:f32{=100.0,1000.0}}")
