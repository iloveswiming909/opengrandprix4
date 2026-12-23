#include <gp4/gp4.h>
#include <gp4/x87.h>

// Renderer object; offsets confirmed against the disassembly of 0x004f5220 and the
// accepted neighbour 0x004f55d0 (same object).
#pragma pack(push, 1)
struct Unknown_004f5220 {
    uint8_t pad00[0x14];
    int32_t* p_14;          // 0x14: int counts indexed by i
    int32_t* p_18;          // 0x18: first record key indexed by i
    uint8_t pad1c[0x178];
    void* p_194;            // 0x194: this for 0x004e3620 / 0x004e37c0
    uint8_t pad198[0x64];
    uint8_t* p_1fc;         // 0x1fc: byte flags indexed by i
    uint8_t pad200[0xc];
    uint8_t* p_20c;         // 0x20c: byte flags indexed by record k
    uint8_t pad210[0x8];
    uint8_t* p_218;         // 0x218: record array, stride 0xa0
    uint8_t pad21c[0x8];
    int32_t f_224;          // 0x224: pending counter
    uint8_t pad228[0x428];
    uint8_t* p_650;         // 0x650: record array, stride 0x20
    uint8_t* p_654;         // 0x654: record array, stride 0x18
    int32_t* p_658;         // 0x658: int array indexed by i
    int32_t* p_65c;         // 0x65c: DAT_00a9ec64 key indexed by record k
    int32_t* p_660;         // 0x660: int array indexed by record k
    uint8_t* p_664;         // 0x664: byte flags indexed by record k
    uint8_t pad668[0x8];
};
#pragma pack(pop)
static_assert(sizeof(Unknown_004f5220) == 0x670, "layout");

#define DAT_00a9ec64 GP4_ARRAY(uint8_t, 0x00a9ec64)
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

// Test inputs pin the p_65c key to 0 (only the DAT_00a9ec64 pair at 0x00a9ec64 is
// crafted) and the p_194 object's +0x30 count to 0, so the todo callees 0x004e3620
// and 0x004e37c0 take their early-out path; both layouts need strengthening.

// FUNCTION: GP4 0x004f5220
void __fastcall FUN_004f5220(Unknown_004f5220* self, void* /*edx*/, int32_t i, int32_t arg2, float arg3) {
    if (self->p_1fc[i] == 0) {
        return;
    }
    int32_t k = self->p_18[i];
    if (self->p_14[i] > 0) {
        for (int32_t j = 0; j < self->p_14[i]; j++, k++) {
            if (self->p_20c[k] == 0) {
                continue;
            }
            int32_t* field = (int32_t*)(self->p_218 + k * 0xa0 + 0x38);
            if (g_bCrewSys_TeamPitCrewMode != 0 && (k == 0xf || k == 0x10)) {
                *field += arg2;
            } else {
                // fild arg2; fmul arg3 keeps an 80-bit product; __ftol (0x005daabc)
                // truncates toward zero and returns it in eax.
                gp4::x87::Ext prod = gp4::x87::ext_i32(arg2) * gp4::x87::ext_f32(arg3);
                gp4::Regs c{};
                c.st_in = 1;
                gp4::x87::set_in_st(c, 0, prod);
                gp4::call_regs(0x005daabc, c);
                *field += (int32_t)c.eax;
            }
            uint8_t* rec650 = self->p_650 + k * 0x20;
            uint8_t* rec654 = self->p_654 + k * 0x18;
            uint8_t* p = *(uint8_t**)(rec650 + 0x1c);
            int32_t v = 0;
            if (p != nullptr) {
                int32_t idx0 = *(int32_t*)p;
                uint8_t* q = *(uint8_t**)(p + 4);
                v = *(int32_t*)(q + idx0 * 0x50 - 0x48);
            }
            if (*field < 0) {
                *field = v;
            }
            if (v <= 0) {
                continue;
            }
            if (*field < v) {
                continue;
            }
            if (rec654[0xc] != 0) {
                *field -= v;
            } else {
                *field = v;
            }
            rec650[0xc] = 1;
            if (rec654[0xc] == 0) {
                uint8_t* base = *(uint8_t**)(DAT_00a9ec64 + self->p_65c[k] * 8);
                uint8_t* entry = base + *(int32_t*)(rec650 + 4) * 0x10;
                int32_t count2 = *(int32_t*)entry;
                if (count2 > 0) {
                    int32_t* list = *(int32_t**)(entry + 8);
                    int32_t n = 0;
                    while (n < count2 && list[n] != 0x11) {
                        n++;
                    }
                    if (n < count2 && n != -1) {
                        if (self->p_664[k] == 0) {
                            // 13 dwords (the callee pops them with ret 52): 0x11, i, eleven zeros.
                            gp4::thiscall_<0x004f4c00, int>(self, 0x11, i, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        }
                        self->p_664[k] = 1;
                    }
                }
            }
            uint8_t* base = *(uint8_t**)(DAT_00a9ec64 + self->p_65c[k] * 8);
            uint8_t* entry = base + *(int32_t*)(rec650 + 4) * 0x10;
            int32_t* list = *(int32_t**)(entry + 8);
            if (*list == 8) {
                *(int32_t*)rec650 = 0;
                *(int32_t*)(rec650 + 4) = 0;
                *(int32_t*)(rec650 + 8) = self->p_660[k];
                rec650[0xc] = 1;
                rec650[0xd] = 0;
                gp4::thiscall_<0x004e37c0, int>(self->p_194, *(int32_t*)(rec650 + 0x10));
                *(int32_t*)(rec650 + 0x10) = -1;
                *(int32_t*)(rec650 + 0x14) = 0;
                gp4::thiscall_<0x004e3620, int>(self->p_194, *(int32_t*)(rec650 + 0x18));
                *(int32_t*)(rec650 + 0x18) = -1;
                *(int32_t*)(rec650 + 0x1c) = 0;
                rec654[0xc] = 0;
                *(int32_t*)(rec654 + 0x10) = -1;
                *(int32_t*)(rec654 + 0x14) = 0;
                *field = 0;
                self->p_20c[k] = 0;
                self->p_658[i]--;
            }
        }
    }
    if (self->p_658[i] == 0) {
        self->p_1fc[i] = 0;
        self->f_224--;
    }
}
GP4_IMPL(0x004f5220, FUN_004f5220, "thiscall(ptr[0x670]:{0x14:ptr[0x10]:i32[-1..3], 0x18:ptr[0x10]:i32[0..0x10], 0x194:ptr[0x40]:{0x30:i32{=0}}, 0x1fc:ptr[0x10]:u8{=0,1}, 0x20c:ptr[0x20]:u8{=0,1}, 0x218:ptr[0xC00]:i32[-2..3], 0x224:i32[0..4], 0x650:ptr[0x300]:{0x4*0x18/0x20:i32[0..3], 0x1c*0x18/0x20:nptr[0x10]:{0:i32[1..3], 4:ptr[0x100]:i32[-2..3]}}, 0x654:ptr[0x200]:u32{=0,1}, 0x658:ptr[0x10]:i32[0..1], 0x65c:ptr[0x80]:i32{=0}, 0x660:ptr[0x80]:i32[0..3], 0x664:ptr[0x20]:u8{=0,1}}, i32[0..3], i32[-4..4], i32{0x3f800000}) -> void; gfields={0x00a9ec64:ptr[0x40]:{0x00:i32[0..2], 0x08:ptr[0x10]:i32{=8,0x11}, 0x10:i32[0..2], 0x18:ptr[0x10]:i32{=8,0x11}, 0x20:i32[0..2], 0x28:ptr[0x10]:i32{=8,0x11}, 0x30:i32[0..2], 0x38:ptr[0x10]:i32{=8,0x11}}, 0x00aa1b54:u8{=0,1}, 0x00a9f528:u32{=0,1}, 0x00a9f52c:u32{=0,1}}")
