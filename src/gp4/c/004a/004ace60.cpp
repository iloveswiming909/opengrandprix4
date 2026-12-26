#include <gp4/gp4.h>
#include <gp4/x87.h>

static int32_t F32Bits_004ace60(float f) { return *reinterpret_cast<int32_t*>(&f); }

// FUNCTION: GP4 0x004ace60
int32_t __cdecl FUN_004ace60(int32_t index) {
    gp4::thiscall_<0x004779a0, void>(GP4_GLOBAL(void*, 0x00a64f38), GP4_GLOBAL(int32_t, 0x00a64f4c), 0);
    gp4::thiscall_<0x004778a0, void>(GP4_GLOBAL(void*, 0x00a64f38), GP4_GLOBAL(int32_t, 0x00a64f4c), 0xffffff);
    gp4::thiscall_<0x00477a40, int32_t>(GP4_GLOBAL(void*, 0x00a64f38), GP4_GLOBAL(int32_t, 0x00a64f4c), 0);
    gp4::thiscall_<0x00477a20, void>(GP4_GLOBAL(void*, 0x00a64f38), GP4_GLOBAL(int32_t, 0x00a64f4c), 0x50);

    uint32_t str;
    float r0, mid, x0, x1;
    uint16_t* text;
    if (index == -1) {
        str = GP4_GLOBAL(uint32_t, 0x00a66158);
        r0 = GP4_GLOBAL(float, 0x00a6615c);
        mid = GP4_GLOBAL(float, 0x00a66160);
        x0 = GP4_GLOBAL(float, 0x00a66164);
        x1 = GP4_GLOBAL(float, 0x00a66168);
        text = GP4_ARRAY(uint16_t, 0x00a65f50);
    } else {
        uint32_t off = static_cast<uint32_t>(index) * 0x230;
        str = GP4_GLOBAL(uint32_t, 0x00a65164 + off);
        r0 = GP4_GLOBAL(float, 0x00a65168 + off);
        mid = GP4_GLOBAL(float, 0x00a6516c + off);
        x0 = GP4_GLOBAL(float, 0x00a65170 + off);
        x1 = GP4_GLOBAL(float, 0x00a65174 + off);
        text = GP4_ARRAY(uint16_t, 0x00a64f5c + off);
    }
    (void)mid;
    gp4::thiscall_<0x00477980, void>(GP4_GLOBAL(void*, 0x00a64f38), GP4_GLOBAL(int32_t, 0x00a64f4c), str, 0);

    uint16_t* p = text;
    float& y = *reinterpret_cast<float*>(&index);   // the arg slot doubles as the running line y
    y = r0;
    float w = 0.0f, h = 0.0f;
    for (;;) {
        uint16_t* nl = gp4::cdecl_<0x005dd9d5, uint16_t*>(p, 10);
        if (nl == nullptr) break;
        uint32_t k = static_cast<uint32_t>(nl - p) & 0xffff;
        p[k] = 0;
        gp4::thiscall_<0x00477a60, void>(GP4_GLOBAL(void*, 0x00a64f38), p,
                                         GP4_GLOBAL(int32_t, 0x00a64f4c), &w, &h);
        float x = gp4::x87::narrow_f32(
            (gp4::x87::ext_f32(x1) - gp4::x87::ext_f32(x0)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))
            + gp4::x87::ext_f32(x0)
            - gp4::x87::ext_f32(w) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424)));
        gp4::thiscall_<0x00477950, int32_t>(GP4_GLOBAL(void*, 0x00a64f38),
            F32Bits_004ace60(x), index, 0,
            GP4_GLOBAL(int32_t, 0x00a64f4c), static_cast<int32_t>(reinterpret_cast<uintptr_t>(p)), 1);
        p[k] = 10;
        p += k + 1;
        y = gp4::x87::narrow_f32(
            (gp4::x87::ext_f32(h) + gp4::x87::ext_f32(y)) + gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f09d0)));
    }
    gp4::thiscall_<0x00477a60, void>(GP4_GLOBAL(void*, 0x00a64f38), p,
                                     GP4_GLOBAL(int32_t, 0x00a64f4c), &w, &h);
    float x = gp4::x87::narrow_f32(
        (gp4::x87::ext_f32(x1) - gp4::x87::ext_f32(x0)) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))
        + gp4::x87::ext_f32(x0)
        - gp4::x87::ext_f32(w) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    return gp4::thiscall_<0x00477950, int32_t>(GP4_GLOBAL(void*, 0x00a64f38),
        F32Bits_004ace60(x), index, 0,
        GP4_GLOBAL(int32_t, 0x00a64f4c), static_cast<int32_t>(reinterpret_cast<uintptr_t>(p)), 1);
}
GP4_IMPL(0x004ace60, FUN_004ace60,
    "cdecl(i32[-1..6]) -> i32; gfields={0x00a64f38:ptr[0x10]:{0*4/4:ptr[0xb30]:{0x68*0x101/4:ptr[0x20]:f32[-100..100], "
    "0x468:u32{=2,3,7}, 0x474:u32{=0}}}, 0x00a64f4c:u32{=0,1,2}, "
    "0x00a65f50*3/2:u16{=0x61,0xa,0}, 0x00a64f5c*7/0x230:u16{=0x61,0xa,0}, "
    "0x00a64f5e*7/0x230:u16{=0x62,0xa,0}, 0x00a64f60*7/0x230:u16{=0x63,0xa,0}}")
