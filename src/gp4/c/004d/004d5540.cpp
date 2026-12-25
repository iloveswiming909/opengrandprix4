#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f04e0 GP4_GLOBAL(float, 0x005f04e0)
#define DAT_005f0924 GP4_GLOBAL(float, 0x005f0924)

#pragma pack(push, 1)
// The two arrays are adjacent on the original stack: index 64 of one runs into the next.
struct VoiceTestLocals {
    uint8_t* buffers[64];
    uint8_t* voices[65];
};
#pragma pack(pop)

typedef void(__fastcall* DeletingDtor_t)(void*, void*, int);

// Driver test: creates up to 64 voices on the audio driver (+0x14c), each with a 1 KiB buffer of
// random samples, until one fails to start; then destroys them all. Returns the number started.
// The clamp to 64 is not exercised by the spec: 64 successful voices make the cleanup read past the
// array into the original's SEH link.
// FUNCTION: GP4 0x004d5540
int __fastcall FUN_004d5540(uint8_t* self, void* /*edx*/, int looped, int param, int count) {
    VoiceTestLocals locals;
    int started;

    gp4::cdecl_<0x005ae990, void>();
    if (count > 0x40) count = 0x40;
    if (*(void**)(self + 0x14c) == nullptr) {
        started = 0;
    } else {
        for (int k = 0; k < 64; ++k) locals.buffers[k] = nullptr;
        for (int k = 0; k < 65; ++k) locals.voices[k] = nullptr;
        started = 0;
        for (int i = 0; i < count; ++i) {
            locals.buffers[i] = (uint8_t*)gp4::cdecl_<0x00446a40, int>(0x400);
            for (int n = 0; n < 0x400; ++n) {
                int r = gp4::cdecl_<0x005db0e7, int>();
                gp4::Regs c{};
                c.st_in = 1;
                gp4::x87::set_in_st(c, 0,
                                    gp4::x87::ext_i32(r) * gp4::x87::ext_f32(DAT_005f04e0) *
                                        gp4::x87::ext_f32(DAT_005f0924));
                gp4::call_regs(0x005daabc, c);
                locals.buffers[i][n] = (uint8_t)c.eax;
            }
            uint8_t* voice = (uint8_t*)gp4::cdecl_<0x00446a40, int>(0xb0);
            if (voice != nullptr) {
                voice = (uint8_t*)gp4::thiscall_<0x005aa160, uint32_t>(voice, 1000, 0, *(void**)(self + 0x14c), 1);
            }
            locals.voices[i] = voice;
            gp4::thiscall_<0x005aae40, int>(voice, locals.buffers);
            gp4::thiscall_<0x005aae10, int>(voice, 0x400);
            gp4::thiscall_<0x005aad10, int>(voice, 10000);
            if ((uint8_t)looped == 1) {
                *(uint32_t*)(voice + 0x78) = 2;
            } else {
                *(uint32_t*)(voice + 0x78) = 0;
            }
            gp4::thiscall_<0x005ab040, int>(voice, param);
            gp4::thiscall_<0x005aae70, int>(voice, 1);
            if (gp4::thiscall_<0x005aa570, int>(voice) != 0) break;
            ++started;
        }
        for (int i = 0; i < started + 1; ++i) {
            uint8_t* voice = locals.voices[i];
            if (voice != nullptr) {
                gp4::thiscall_<0x005aa600, int>(voice);
                if (voice != nullptr) (*(DeletingDtor_t**)voice)[0](voice, nullptr, 1);
                locals.voices[i] = nullptr;
            }
            if (locals.buffers[i] != nullptr) {
                gp4::cdecl_<0x00446a60, int>(locals.buffers[i]);
                locals.buffers[i] = nullptr;
            }
        }
    }
    return started;
}
GP4_IMPL(0x004d5540, FUN_004d5540, "thiscall(ptr[0x150]:{0x14c:nptr[0x40]:{0:ptr[0x100]:{0x2c:u32{=0x005a8270,0x005a8270,0x005a82b0}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a8270}, 0x80:u32{=0x005a8270}, 0x84:u32{=0x005a9d40,0x005a9d40,0x005a8350}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}, 0xbc:u32{=0x005cb680}}}}, i32{=0,1}, i32[0..3], i32{=0,1,2,3}) -> i32; wall=1800")
