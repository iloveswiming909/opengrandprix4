#include <gp4/gp4.h>

// Renderer object accessed by FUN_004f55d0; offsets confirmed against the disassembly.
#pragma pack(push, 1)
struct Unknown_004f55d0 {
    uint8_t pad00[0x10];
    uint8_t* p_10;         // 0x10: byte flags indexed by outer i
    int32_t* p_14;         // 0x14: int counts indexed by outer i
    uint8_t pad18[0x18];
    int32_t f_30;          // 0x30: outer loop count
    uint8_t pad34[0xb0];
    int32_t f_e4;          // 0xe4: stores the argument
    uint8_t padE8[0xac];
    void* p_194;           // 0x194: this for 0x004e3b10
    uint8_t pad198[0x60];
    void* p_1f8;           // 0x1f8: this for 0x004de0b0
    uint8_t* p_1fc;        // 0x1fc: byte array indexed by outer i
    uint8_t pad200[0xc];
    uint8_t* p_20c;        // 0x20c: byte array indexed by record k
    uint8_t pad210[0x8];
    uint8_t* p_218;        // 0x218: record array, stride 0xa0
    int32_t f_21c;         // 0x21c: table index scratch
    uint8_t pad220[0x430];
    uint8_t* p_650;        // 0x650: record array, stride 0x20 (destination records)
    uint8_t* p_654;        // 0x654: record array, stride 0x18 (source records)
    uint8_t pad658[0x10];
    int32_t f_668;         // 0x668: body counter gating the loops
    uint8_t pad66c[0x4];
};
#pragma pack(pop)
static_assert(sizeof(Unknown_004f55d0) == 0x670, "layout");

#define DAT_00a539c0 GP4_GLOBAL(uint32_t, 0x00a539c0)

// FUNCTION: GP4 0x004f55d0
void __fastcall FUN_004f55d0(Unknown_004f55d0* self, void* /*edx*/, int32_t arg) {
    int32_t k = 0;
    self->f_e4 = arg;
    if (arg != 0) {
        gp4::thiscall_<0x004f4e20, int>(self, arg);
    }
    if (self->f_668 == 0) {
        return;
    }
    for (int32_t i = 0; i < self->f_30; i++) {
        if (self->p_1fc[i] == 0) {
            k += self->p_14[i];
            continue;
        }
        for (int32_t j = 0; j < self->p_14[i]; j++, k++) {
            uint8_t* dst = self->p_650 + k * 0x20;
            uint8_t* src = self->p_654 + k * 0x18;
            uint8_t* rec = self->p_218 + k * 0xa0;
            if (self->p_20c[k] == 0) {
                continue;
            }
            if (dst[0xc] == 0) {
                continue;
            }
            if (src[0xc] == 0) {
                continue;
            }
            if (*(int32_t*)(src + 8) == 0xf) {
                int32_t v = *(int32_t*)(rec + 0x28);
                self->f_21c = v;
                uint8_t* p = *(uint8_t**)(dst + 0x1c);
                uint8_t* q = *(uint8_t**)(p + 4);
                *(int32_t*)(rec + 0x58) = *(int32_t*)(q + v * 0x50 + 0x20);
                *(int32_t*)(rec + 0x5c) = *(int32_t*)(q + v * 0x50 + 0x24);
                *(int32_t*)(rec + 0x60) = *(int32_t*)(q + v * 0x50 + 0x30);
                *(int32_t*)(rec + 0x64) = *(int32_t*)(q + v * 0x50 + 0x34);
            }
            *(int32_t*)(dst + 0x14) = *(int32_t*)(src + 0x14);
            *(int32_t*)(dst + 0x00) = *(int32_t*)(src + 0x00);
            *(int32_t*)(dst + 0x10) = *(int32_t*)(src + 0x10);
            *(int32_t*)(dst + 0x08) = *(int32_t*)(src + 0x08);
            if (self->p_10[i] == 0) {
                uint8_t* dat = (uint8_t*)DAT_00a539c0;
                int32_t car = *(int32_t*)((uint8_t*)*(int32_t**)(dat + 0x44) + i * 0x88 + 0x28);
                gp4::thiscall_<0x004de0b0, int>(self->p_1f8, i, car);
                self->p_10[i] = 1;
            }
            int32_t r = gp4::thiscall_<0x004e3b10, int>(self->p_194, i, j,
                *(int32_t*)src, *(int32_t*)(src + 0x10), dst + 0x18);
            *(int32_t*)(dst + 0x1c) = r;
            dst[0xd] = src[0xd];
            *(int32_t*)(dst + 0x04) = *(int32_t*)(src + 0x04);
            dst[0xc] = 0;
            src[0xc] = 0;
            self->f_668--;
        }
    }
}
GP4_IMPL(0x004f55d0, FUN_004f55d0, "thiscall(ptr[0x670]:{0x10:ptr[0x10]:u8{=0,1}, 0x14:ptr[0x10]:i32[0..3], 0x30:u32[0..4], 0x194:ptr[0x40]:{0x28:ptr[0x400]:u8{=0}, 0x38:i32[0..3]}, 0x1f8:ptr[0x100]:{0x7c:i32{=0}, 0x84:ptr[0x80]:bytes, 0x88:ptr[0x160]:{0*88/4:ptr[0x80]:bytes}, 0x8c:ptr[0x300]:f32, 0x90:ptr[0x300]:f32, 0x94:ptr[0xc0]:f32, 0x98:ptr[0xc0]:f32, 0x9c:f32[0..3]}, 0x1fc:ptr[0x10]:u8{=0,1}, 0x20c:ptr[0x10]:u8{=0,1}, 0x218:ptr[0x780]:i32[0..1], 0x650:ptr[0x180]:{0*96/4:i32[0..1], 0x1c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x3c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x5c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x7c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x9c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0xbc:ptr[0x10]:{4:ptr[0x90]:bytes}, 0xdc:ptr[0x10]:{4:ptr[0x90]:bytes}, 0xfc:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x11c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x13c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x15c:ptr[0x10]:{4:ptr[0x90]:bytes}, 0x17c:ptr[0x10]:{4:ptr[0x90]:bytes}}, 0x654:ptr[0x120]:u32{=0,1,0xf}, 0x668:u32[0..4]}, i32{=0}) -> void; gfields={0x00a539c0:ptr[0x70]:{0x44:ptr[0x220]:i32[0..21], 0x48:ptr[0xdc0]:f32}, 0x00aa1b54:u8{=0,1}, 0x00aa1b20:i32[0..4], 0x00a539bc:ptr[0x10]:{0:u8{=0,1}}, 0x00aa0820:ptr[0x30]:f32, 0x00aa1ae8:ptr[0x100]:f32, 0x00662380*48/4:f32, 0x00662440*44/4:f32}")
