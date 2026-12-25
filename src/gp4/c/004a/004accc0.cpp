#include <gp4/gp4.h>
#include <gp4/x87.h>

// FUNCTION: GP4 0x004accc0
void __cdecl FUN_004accc0(int32_t index, uint32_t* viewport) {
    const uint32_t off = static_cast<uint32_t>(index) * 0x230;
    if (GP4_GLOBAL(uint8_t, 0x00a65178 + off) == 0) {
        return;
    }

    void* engine = GP4_GLOBAL(void*, 0x00a64f3c);
    gp4::thiscall_<0x0044a980, int>(engine);
    gp4::thiscall_<0x0044cc80, int>(engine);

    const int32_t width = GP4_GLOBAL(int32_t, 0x00a64f44);
    const int32_t height = GP4_GLOBAL(int32_t, 0x00a64f48);
    if (index == 4) {
        viewport[0] = 0;
        viewport[1] = 0;
        viewport[4] = 0;
        viewport[5] = 0x3f800000;
        viewport[2] = static_cast<uint32_t>(width);
        viewport[3] = static_cast<uint32_t>(height);
    }

    uint32_t fullViewport[6];
    fullViewport[0] = 0;
    fullViewport[1] = 0;
    fullViewport[2] = static_cast<uint32_t>(width);
    fullViewport[3] = static_cast<uint32_t>(height);
    fullViewport[4] = 0;
    fullViewport[5] = 0x3f800000;
    gp4::thiscall_<0x0044cad0, int>(engine, fullViewport);

    if (GP4_GLOBAL(uint32_t, 0x00a65160 + off) == 0) {
        int32_t rect[4];
        float textExtent;
        int32_t* out = gp4::cdecl_<0x004ac3d0, int32_t*>(
            rect, index, &textExtent, reinterpret_cast<float*>(&index), viewport);
        rect[0] = out[0];
        rect[1] = out[1];
        rect[2] = out[2];
        rect[3] = out[3];

        using gp4::x87::ext_i32;
        using gp4::x87::narrow_f32;
        GP4_GLOBAL(float, 0x00a6516c + off) = narrow_f32(ext_i32(rect[3]) / ext_i32(height));
        GP4_GLOBAL(float, 0x00a65168 + off) = narrow_f32(ext_i32(rect[1]) / ext_i32(height));
        GP4_GLOBAL(float, 0x00a65170 + off) = narrow_f32(ext_i32(rect[0]) / ext_i32(width));
        GP4_GLOBAL(float, 0x00a65174 + off) = narrow_f32(ext_i32(rect[2]) / ext_i32(width));

        void* created = gp4::cdecl_<0x0045b7a0, void*>(
            engine, rect, GP4_ARRAY(const char, 0x0064bd98), -1);
        GP4_GLOBAL(uint32_t, 0x00a65160 + off) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(created));
    }

    gp4::cdecl_<0x0045bd20, int>(reinterpret_cast<void*>(GP4_GLOBAL(uint32_t, 0x00a65160 + off)));
    gp4::cdecl_<0x004ace60, int>(index);
}
GP4_IMPL(0x004accc0, FUN_004accc0,
    "cdecl(i32[0..6], ptr[0x18]:bytes) -> void; emu=skip:win32 GetFullPathNameA; gfields={"
    "0x00a64f38:ptr[0x10]:{0*4/4:ptr[0xb30]:{0x68*0x101/4:ptr[0x20]:f32[-100..100], 0x468:u32{=2,3,7}, 0x474:u32{=0}}}, "
    "0x00a64f4c:u32{=0,1,2}, "
    "0x00a64f3c:ptr[0x2500]:{4:ptr[0x900]:{0x8ec:u8{=0,1}}, 8:ptr[16]:com=IDirect3DDevice8, 0x559:u8{=0,1,2}, 0x24b8:u8{=0,1}}, "
    "0x00a64f44:u32{=640,800}, 0x00a64f48:u32{=480,600}, "
    "0x00a64f58*7/0x230:ptr[0x10]:{0:u32{=0x4241,0x434241,0x4341,0x42}}, "
    "0x00a64f5c*7/0x230:u16{=0x61,0xa,0}, 0x00a64f5e*7/0x230:u16{=0x62,0xa,0}, 0x00a64f60*7/0x230:u16{=0x63,0xa,0}, "
    "0x00a65160*7/0x230:nptr[0x28]:{0:ptr[0x2500]:{4:ptr[0x28]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 0x38*2/0x4c:u32{=0,1,2}}}, 8:ptr[16]:com=IDirect3DDevice8, 0x1f7c:u32{=0,1,2}, 0x1f80:u32{=0,1}, 0x1f9c:u8{0,1,0xff}, 0x1f9d:u8{0,1,0xff}, 0x1fa8:u32{=0,0x009fb2d8}, 0x1fac:u8{0,1,0xff}, 0x1fb0:u32{=0,0x00a80000}, 0x1fc0:u32{=0,0x1c}, 0x1fd0:u32{=0,1}, 0x1fd4:u32{=0,1}, 0x24b8:u8{0,1}}, 4:i32{=-1,0,1}, 8:u32{=0,1,2}, 0xc:u32{=0x00a80000}, 0x24:u8{0,1}, 0x25:u8{0,1}, 0x27:u8{0,1}}, "
    "0x00a65164*7/0x230:u32{=0,1,2}, 0x00a65168*7/0x230:f32{=0.1,0.5}, 0x00a6516c*7/0x230:f32{=0.0,0.5}, "
    "0x00a65170*7/0x230:f32{=0.2,0.6}, 0x00a65174*7/0x230:f32{=0.4,0.9}, 0x00a65178*7/0x230:u8{=0,1}, "
    "0x00a65180*7/0x230:u32{=0xffffffff}}")
