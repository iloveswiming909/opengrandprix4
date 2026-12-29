#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Mat_0049d010 { float m[16]; };
struct Vec_0049d010 { float x, y, z; };
#pragma pack(pop)

#define cockpitPointer GP4_GLOBAL(uint8_t*, 0x00a4fcc8)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)

static float LookAngle(int32_t view)
{
    gp4::x87::Ext a = gp4::x87::ext(gp4::thiscall_<0x0046f720, double>(cockpitPointer, view));
    return gp4::x87::narrow_f32(a - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04bc)));
}

static void Multiply(Mat_0049d010* out, const Mat_0049d010* a, const Mat_0049d010* b)
{
    gp4::stdcall_<0x0055c3ee, int>(out, a, b);
}

static void Transform(Vec_0049d010* out, const Vec_0049d010* v, const Mat_0049d010* m)
{
    gp4::stdcall_<0x0055bdef, int>(out, v, m);
}

static int32_t Wrap16(int32_t v)
{
    if (v > 0x8000) {
        v += (int32_t)0xffff0000;
    }
    return v;
}

// Kept out of line so that the compiler cannot reuse the caller's argument slots for locals.
static __declspec(noinline) void CockpitCamera(Mat_0049d010* viewMatrix, Mat_0049d010* offsetMatrix, int32_t slot, int32_t view)
{
    Mat_0049d010 viewCopy = *viewMatrix;
    *(Mat_0049d010*)(cockpitPointer + 4) = viewCopy;

    Mat_0049d010 invView;   // S+0x58
    Mat_0049d010 rot;       // S+0x98

    if (*(int32_t*)cockpitPointer == 3) {
        float angle = LookAngle(view);
        gp4::stdcall_<0x0055ce65, int>(&viewCopy, angle);
        Multiply(viewMatrix, viewMatrix, &viewCopy);
    } else {
        invView = *viewMatrix;
        gp4::stdcall_<0x0055c8fa, int>(&invView, 0, &invView);
        Vec_0049d010 origin = { 0.0f, 0.0f, 0.0f };
        Transform(&origin, &origin, &invView);
        Vec_0049d010 eye = origin;
        Vec_0049d010 at = { 0.0f, 0.0f, 1.0f };
        float angle = LookAngle(view);
        rot = invView;
        rot.m[12] = 0.0f;
        rot.m[13] = 0.0f;
        rot.m[14] = 0.0f;
        Vec_0049d010 up = { 0.0f, 1.0f, 0.0f };
        Transform(&up, &up, &rot);
        gp4::Regs r = {};
        r.st_in = 1;
        r.st_out = 1;
        gp4::x87::set_in_st(r, 0, gp4::x87::ext_f32(up.x));
        gp4::call_regs(0x005da930, r);
        float roll = gp4::x87::narrow_f32(gp4::x87::out_st(r, 0) - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04bc)));
        float yaw = gp4::x87::narrow_f32(gp4::x87::fchs(gp4::x87::ext_f32(angle)));
        gp4::stdcall_<0x0055d1c9, int>(&rot, yaw, 0.0f, roll);
        Transform(&at, &at, &rot);
        Transform(&at, &at, &invView);

#define dirX GP4_GLOBAL(float, 0x00a53294)
#define dirY GP4_GLOBAL(float, 0x00a53298)
#define dirZ GP4_GLOBAL(float, 0x00a5329c)
        dirX = gp4::x87::narrow_f32(gp4::x87::ext_f32(at.x) - gp4::x87::ext_f32(eye.x));
        dirY = gp4::x87::narrow_f32(gp4::x87::ext_f32(at.y) - gp4::x87::ext_f32(eye.y));
        gp4::x87::Ext dz = gp4::x87::ext_f32(at.z) - gp4::x87::ext_f32(eye.z);
        dirZ = gp4::x87::narrow_f32(dz);
        gp4::x87::Ext len = gp4::x87::fsqrt(dz * gp4::x87::ext_f32(dirZ)
            + gp4::x87::ext_f32(dirY) * gp4::x87::ext_f32(dirY)
            + gp4::x87::ext_f32(dirX) * gp4::x87::ext_f32(dirX));
        if (!(gp4::x87::fcom(len, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4100)) {
            gp4::x87::Ext k = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428)) / len;
            dirX = gp4::x87::narrow_f32(gp4::x87::ext_f32(dirX) * k);
            dirY = gp4::x87::narrow_f32(gp4::x87::ext_f32(dirY) * k);
            dirZ = gp4::x87::narrow_f32(k * gp4::x87::ext_f32(dirZ));
        }

        gp4::x87::Ext a = gp4::x87::ext(gp4::thiscall_<0x0046f720, double>(cockpitPointer, view));
        gp4::x87::Ext s = gp4::x87::fabs(a - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04bc)))
            * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0980))
            * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0a88));
        invView.m[12] = 0.0f;
        invView.m[13] = 0.0f;
        invView.m[14] = 0.0f;
        Vec_0049d010 up2 = { 0.0f, 1.0f, 0.0f };
        eye.x = gp4::x87::narrow_f32(gp4::x87::ext_f32(eye.x) - gp4::x87::ext_f32(dirX) * s);
        eye.y = gp4::x87::narrow_f32(gp4::x87::ext_f32(eye.y) - gp4::x87::ext_f32(dirY) * s);
        eye.z = gp4::x87::narrow_f32(gp4::x87::ext_f32(eye.z) - s * gp4::x87::ext_f32(dirZ));
        Transform(&up2, &up2, &invView);
        gp4::stdcall_<0x0055d435, int>(viewMatrix, &eye, &at, &up2);
    }

    uint8_t* car = GP4_ARRAY(uint8_t*, 0x00a51fd8)[GP4_ARRAY(int32_t, 0x00a51108)[currentView]];
    gp4::thiscall_<0x00470910, int>(cockpitPointer, *(float*)(car + 0x4a28), *(int32_t*)(car + 0x20));
    gp4::thiscall_<0x0047acb0, int>(GP4_GLOBAL(void*, 0x00a53358));

    bool looked = false;
    bool centre = true;
    if (GP4_GLOBAL(uint8_t, 0x00852d8c) == 0) {
        typedef int16_t(__stdcall * KeyState_t)(int);
        const KeyState_t keyState = GP4_IAT(KeyState_t, 0x005f02c8);
        if (keyState(0x58) < 0) {
            looked = true;
            gp4::thiscall_<0x0046f7d0, int>(cockpitPointer, currentView - 1);
        }
        if (keyState(0x43) < 0) {
            gp4::thiscall_<0x0046f750, int>(cockpitPointer, currentView - 1);
            centre = false;
        } else if (looked) {
            centre = false;
        }
    }
    if (centre) {
        gp4::thiscall_<0x0046f5d0, void>(cockpitPointer, currentView - 1);
    }

    if (*(int32_t*)cockpitPointer == 0) {
        Mat_0049d010 offset;   // S+0xd8
        if (view == 1 && GP4_GLOBAL(int32_t, 0x00a53ad0) == 1) {
            rot = *offsetMatrix;
            gp4::stdcall_<0x0055cd4b, int>(&invView, GP4_GLOBAL(uint32_t, 0x00645aac),
                GP4_GLOBAL(uint32_t, 0x00645ab4), GP4_GLOBAL(uint32_t, 0x00645ab0));
            rot.m[12] = 0.0f;
            rot.m[13] = 0.0f;
            rot.m[14] = 0.0f;
            Multiply(&invView, &invView, &rot);
            gp4::stdcall_<0x0055cd4b, int>(&offset, offsetMatrix->m[12], offsetMatrix->m[13], offsetMatrix->m[14]);
        } else {
            const int32_t* input = (const int32_t*)(GP4_ARRAY(uint8_t, 0x00a511a0) + slot * 12);
            int32_t v0 = input[0];
            int32_t v1 = input[1];
            int32_t v2 = input[2];
            float angleX = gp4::x87::narrow_f32(gp4::x87::ext_i32(Wrap16(v2)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0a84)));
            float angleY = gp4::x87::narrow_f32(gp4::x87::ext_i32(Wrap16(v0)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0a84)));
            Mat_0049d010 rx;   // S+0x158
            Mat_0049d010 ry;   // S+0x118
            gp4::stdcall_<0x0055cf02, int>(&rx, angleX);
            gp4::stdcall_<0x0055cdc9, int>(&ry, angleY);
            Multiply(&rx, &rx, &ry);
            float angleZ = gp4::x87::narrow_f32(gp4::x87::ext_i32(Wrap16(v1)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0a34)));
            gp4::stdcall_<0x0055ce65, int>(&ry, angleZ);
            Multiply(&rot, &rx, &ry);
            gp4::stdcall_<0x0055cd4b, int>(&invView, GP4_GLOBAL(uint32_t, 0x00645aac),
                GP4_GLOBAL(uint32_t, 0x00645ab4), GP4_GLOBAL(uint32_t, 0x00645ab0));
            Multiply(&invView, &invView, &rot);
            gp4::stdcall_<0x0055cd4b, int>(&offset, offsetMatrix->m[12], offsetMatrix->m[13], offsetMatrix->m[14]);
        }
        Multiply(&invView, &invView, &offset);
    }
    gp4::thiscall_<0x0046fdc0, void>(cockpitPointer, &rot, &invView);
}

// Sets up the cockpit camera matrices for a view and updates the cockpit.
// FUNCTION: GP4 0x0049d010
void __cdecl FUN_0049d010(int32_t view, int32_t slot, Mat_0049d010* offsetMatrix, Mat_0049d010* viewMatrix)
{
    CockpitCamera(viewMatrix, offsetMatrix, slot, view);
}
GP4_IMPL(0x0049d010, FUN_0049d010, "cdecl(i32{=0,1,2}, i32[0..3], ptr[0x40]:f32[-10..10], ptr[0x40]:f32[-10..10]) -> void; globals=fuzz:i32+layout=ptr_00679d30+order_00418f8f+carst_0040f6d0; gfields={0x00a4fcc8:ptr[0xd90]:{*bytes, 0:u32{=0,0,1,3}, 0xc3c:i32{=-1,0x20,0x30,0x31,0x39,0x41}, 0xc40:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0xc44:i32{=-1,0x20,0x30,0x31,0x39,0x41}, 0xc48:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0xc4c:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0xc7c:u8{0,1}, 0xc84*11/4:u32{=0x0,0x3f800000,0xbf800000,0x40000000,0xc0000000,0x3fc90fdb}, 0xd88:ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{8*3/0x34:ptr[0x40]:{0:ptr[0x40]:bytes, 4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1bc:ptr[0xc0]:bytes, 0x1c0:ptr[0x1c8]:f32[-10..10], 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}, 4*3/0xc:i32{=-1}, 8*3/0xc:i32{=-1}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}, 0xd8c:ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{8*3/0x34:ptr[0x40]:{0:ptr[0x40]:bytes, 4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1bc:ptr[0xc0]:bytes, 0x1c0:ptr[0x1c8]:f32[-10..10], 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}, 4*3/0xc:i32{=-1}, 8*3/0xc:i32{=-1}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}}, 0x00645950:i32{=1,2}, 0x00a51108*4/4:i32[0..3], 0x00a51fd8*4/4:ptr[0x4a30]:{*bytes, 0x20:i32[-8..20], 0x4a28:f32[-10..10]}, 0x00a53358:ptr[0x100]:bytes, 0x00852d8c:u8{=0,0,1}, 0x00a53ad0:i32{=0,1}, 0x00a511a0*12/4:i32[0..65535], 0x00a4a1ec:f32[-1..1], 0x00a4a204:u8{=0,1}, 0x006418b8:f32[-1..1], 0x0086612c:i32{=-2721,-2500,-218,-217,-216,-100,-1,0,4,8,9,20}, 0x00866134:i32{=0,1,2,0x1234,0x4000,0x8000,0xffff}, 0x00866128:i32{=-300,-253,-252,-100,-1,0,1,2,5,8,9,10}, 0x008660f8:i32{=-1,0x20,0x2d,0x30,0x35,0x39,0x41}, 0x008660fc:i32{=0x20,0x2d,0x30,0x35,0x39,0x41}, 0x00866100:i32{=0x20,0x2d,0x30,0x35,0x39,0x41}, 0x00866104:i32{=0x20,0x2d,0x30,0x35,0x39,0x41}, 0x00866108:i32{=-1,0,1,5}, 0x0086610c:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x00866110:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x00866114:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x008660d0:i32{=-1,0x20,0x30,0x31,0x39}, 0x008660d4:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x008660d8:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x008660dc:i32{=-1,-0x20,0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660e0:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660e4:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660e8:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660ec:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660f0:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x00866124:i32{=-1,0,1,5,9,10,42,99,100,-5,-15}, 0x008660cc:i32{=-1,0,1,2,3}, 0x008660c0:i32{=-2,-1,0,1,2,3,4,5,6}, 0x008660bc:i32{=-1,0,1,2,3}, 0x008660b8:i32{=-1,0,1,2}}")
