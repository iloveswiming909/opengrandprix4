#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef uint32_t (__stdcall *GetTickCount_t)();
typedef void (__fastcall *Vec3Method_t)(void* self, void* edx, float x, float y, float z);
typedef void (__fastcall *Method_t)(void* self);
typedef void (__fastcall *DeleteMethod_t)(void* self, void* edx, int flags);

// Sound benchmark: creates `count` looping voices filled with noise, plays them, updates volume,
// frequency, pan (and, in 3D mode, positions) twenty times, starting them on even passes and stopping them on
// odd ones, then stops and frees them. Sibling of 0x004d5d50, which starts them on every pass.
// Returns the elapsed milliseconds.
// FUNCTION: GP4 0x004d6030
int __fastcall FUN_004d6030(uint8_t* self, void* /*edx*/, int use3d, int count)
{
    gp4::cdecl_<0x005ae990, void>();
    uint8_t* samples[64] = {};
    void* voices[64] = {};
    int i;
    for (i = 0; i < count; i++) {
        samples[i] = (uint8_t*)gp4::cdecl_<0x00446a40, int>(0x100);
        for (int b = 0; b < 0x100; b++) {
            int r = gp4::cdecl_<0x005db0e7, int>();
            gp4::Regs c{};
            c.st_in = 1;
            gp4::x87::set_in_st(c, 0,
                                gp4::x87::ext_i32(r) *
                                    gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04e0)) *
                                    gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0924)));
            gp4::call_regs(0x005daabc, c);
            samples[i][b] = (uint8_t)c.eax;
        }
        void* mem = (void*)gp4::cdecl_<0x00446a40, int>(0xb0);
        void* voice = nullptr;
        if (mem != nullptr) {
            voice = (void*)gp4::thiscall_<0x005aa160, uint32_t>(
                mem, 1000, 0, *(void**)(self + 0x14c), 1);
        }
        voices[i] = voice;
        gp4::thiscall_<0x005aae40, int>(voice, (int)samples);
        gp4::thiscall_<0x005aae10, int>(voice, 0x400);
    }
    uint32_t start = GP4_IAT(GetTickCount_t, 0x005f0228)();
    int playing = 0;
    for (i = 0; i < count; i++) {
        uint8_t* voice = (uint8_t*)voices[i];
        gp4::thiscall_<0x005ab040, int>(voice, use3d);
        *(int*)(voice + 0x78) = 2;
        gp4::thiscall_<0x005aae70, int>(voice, 1);
        gp4::thiscall_<0x005aad10, int>(voice, 6000);
        if (gp4::thiscall_<0x005aa570, int>(voice) == 0) {
            playing++;
        }
    }
    for (uint32_t pass = 0; pass < 0x14; pass++) {
        for (int j = 0; j < playing; j++) {
            void* voice = voices[j];
            uint32_t step = pass / 1000;
            gp4::thiscall_<0x005aad10, int>(voice, (int)(step + 6000));
            gp4::thiscall_<0x005aada0, int>(voice, (int)(step + 0x5622));
            gp4::thiscall_<0x005ab070, int>(voice, (int)(step - 10000));
            if ((pass & 1) == 0) {
                gp4::thiscall_<0x005aa570, int>(voice);
            } else {
                gp4::thiscall_<0x005aa600, void>(voice);
            }
            if ((uint8_t)use3d == 1) {
                float f = (float)j;
                gp4::thiscall_<0x005aa660, void>(voice, f, f, f);
                gp4::thiscall_<0x005aa930, void>(voice, f, f, f);
                void* driver = *(void**)(self + 0x14c);
                (*(Vec3Method_t*)(*(uint8_t**)driver + 0xf8))(driver, nullptr, f, f, f);
                driver = *(void**)(self + 0x14c);
                (*(Vec3Method_t*)(*(uint8_t**)driver + 0x100))(driver, nullptr, f, f, f);
                if (j % 100 == 0) {
                    driver = *(void**)(self + 0x14c);
                    (*(Method_t*)(*(uint8_t**)driver + 0x138))(driver);
                }
            }
        }
    }
    for (i = 0; i < playing; i++) {
        gp4::thiscall_<0x005aa600, void>(voices[i]);
    }
    uint32_t end = GP4_IAT(GetTickCount_t, 0x005f0228)();
    for (i = 0; i < count; i++) {
        gp4::cdecl_<0x00446a60, int>(samples[i]);
        void* voice = voices[i];
        if (voice != nullptr) {
            (**(DeleteMethod_t**)voice)(voice, nullptr, 1);
        }
    }
    return (int)(end - start);
}
GP4_IMPL(0x004d6030, FUN_004d6030, "thiscall(ptr[0x150]:{0x14c:ptr[0x10]:{0:ptr[0x140]:{0x2c:u32{=0x005a8270},0x38:u32{=0x005a82a0},0x3c:u32{=0x005a82b0},0x78:u32{=0x005a8270},0x80:u32{=0x005a8270,0x005a82b0},0x84:u32{=0x005a9d40,0x005a9d40,0x005a9d40,0x005a8350},0x8c:u32{=0x005a82a0},0x90:u32{=0x005a82a0},0x94:u32{=0x005a9d30},0x98:u32{=0x005a9d30},0x9c:u32{=0x005a82a0},0xa0:u32{=0x005a82a0},0xa4:u32{=0x005a82a0},0xbc:u32{=0x005cb680},0xf8:u32{=0x005a8350},0x100:u32{=0x005a8350},0x138:u32{=0x005cb680}}}}, i32{=0,1}, i32{=0,1,2,3,16}) -> i32; maxinsn=40000000; wall=1800")
