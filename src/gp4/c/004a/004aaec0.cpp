#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::fcom;
using gp4::x87::fsqrt;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Mat4_004aaec0 { float v[16]; };
#pragma pack(pop)

static uint8_t* P004aaec0(uint32_t p) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p)); }
static float F004aaec0(uint8_t* p, uint32_t o) { return *reinterpret_cast<float*>(p + o); }
static uint32_t U004aaec0(uint8_t* p, uint32_t o) { return *reinterpret_cast<uint32_t*>(p + o); }
static int32_t I004aaec0(uint8_t* p, uint32_t o) { return *reinterpret_cast<int32_t*>(p + o); }
static uint8_t& B004aaec0(uint8_t* p, uint32_t o) { return p[o]; }
static void SetF004aaec0(uint8_t* p, uint32_t o, float v) { *reinterpret_cast<float*>(p + o) = v; }
static void SetU004aaec0(uint8_t* p, uint32_t o, uint32_t v) { *reinterpret_cast<uint32_t*>(p + o) = v; }
static void SetI004aaec0(uint8_t* p, uint32_t o, int32_t v) { *reinterpret_cast<int32_t*>(p + o) = v; }
static bool C0EqC2_004aaec0(const Ext& a, const Ext& b) {
    const uint16_t s = fcom(a, b) & 0x500;
    return s == 0 || s == 0x500;
}
static bool C0EqC3_004aaec0(const Ext& a, const Ext& b) {
    const uint16_t s = fcom(a, b) & 0x4100;
    return s == 0 || s == 0x4100;
}
static void Copy16_004aaec0(uint8_t* dst, const uint8_t* src) {
    uint32_t* d = reinterpret_cast<uint32_t*>(dst);
    const uint32_t* s = reinterpret_cast<const uint32_t*>(src);
    for (int i = 0; i < 16; ++i) d[i] = s[i];
}
static Ext Pow_004aaec0() {
    gp4::Regs c = {};
    c.st_in = 2;
    gp4::x87::set_in_st(c, 0, ext(GP4_GLOBAL(double, 0x005f07e8)));
    gp4::x87::set_in_st(c, 1, ext_f32(GP4_GLOBAL(float, 0x005f07ac)) /
                            ext_f32(GP4_GLOBAL(float, 0x00a53288)));
    c.st_out = 1;
    gp4::call_regs(0x005dbcd0, c);
    return gp4::x87::out_st(c, 0);
}
// The callee leaves (zFirst + zLast) * 0.5 in st0; taken as a double it is exact unless the two
// float depths differ by more than 2^29 in magnitude.
static Ext Project_004aaec0(uint8_t* item, uint32_t off, const Mat4_004aaec0& m1,
                            const Mat4_004aaec0& m2, float* maxOut, float* minOut) {
    Mat4_004aaec0 itemMatrix;
    Copy16_004aaec0(reinterpret_cast<uint8_t*>(&itemMatrix), item + off + 0x374);
    const double projected = gp4::cdecl_<0x004aaae0, double>(
        item + off + 0x31c, item + off + 0x328, itemMatrix, m1, m2, minOut, maxOut);
    return ext(projected);
}
static void QSort_004aaec0(void* base, uint32_t count, uint32_t size, uint32_t compare) {
    gp4::cdecl_<0x005daeba, void>(base, count, size, compare);
}

static __declspec(noinline) void Body_004aaec0(uint8_t* self, uint8_t** items,
                                             const Mat4_004aaec0& m1,
                                             const Mat4_004aaec0& m2,
                                             const int32_t* clip, float scale,
                                             float limit, int32_t mode) {
    if (mode == 0) {
        float* table = GP4_ARRAY(float, 0x0064b358);
        uint32_t row = 0;
        do {
            for (int k = 0; k < 0x19; ++k) {
                if (row == GP4_GLOBAL(uint32_t, 0x00a64f20) && B004aaec0(self, 0x46a0) != 0) {
                    *table = 1.0f;
                } else {
                    *table = narrow_f32((ext_f32(*table) + ext_f32(GP4_GLOBAL(float, 0x005f0428))) *
                                        ext_f32(GP4_GLOBAL(float, 0x005f0424)));
                }
                ++table;
            }
            ++row;
        } while (table < GP4_ARRAY(float, 0x0064b358) + 0x226);
    }

    SetI004aaec0(self, 0x3c30, 0);
    SetI004aaec0(self, 0x3c3c, 0);
    SetF004aaec0(self, 0x3c40, 0.0f);
    int queueCount = 0;
    if (mode != 2 && *reinterpret_cast<int8_t*>(self + 0x3c38) != -1) {
        const int32_t index = *reinterpret_cast<int8_t*>(self + 0x3c38);
        B004aaec0(self, 0x3cb9) = 1;
        SetI004aaec0(self, 0x3c4c, index);
        SetU004aaec0(self, 0x3cb0, 0x447a0000);
        SetU004aaec0(self, 0x3cb4, 0x3f800000);
        B004aaec0(self, 0x3cbb) = 0;
        B004aaec0(self, 0x3cba) = 1;
        SetU004aaec0(self, 0x3c54, 0x3e800000);
        SetU004aaec0(self, 0x3c50, 0);
        queueCount = 1;
        uint8_t* item = items[index];
        Copy16_004aaec0(self + 0x3c64, item + 0x334);
        SetU004aaec0(self, 0x3c58, U004aaec0(item, 0x364));
        SetU004aaec0(self, 0x3c5c, U004aaec0(item, 0x368));
        SetU004aaec0(self, 0x3c60, U004aaec0(item, 0x36c));
        SetU004aaec0(self, 0x3ca4, 0xffffffffu);
        SetU004aaec0(self, 0x3ca8, 0xffffffffu);
    }

    const float distanceScale = narrow_f32(Pow_004aaec0());
    uint8_t* context = P004aaec0(U004aaec0(self, 0x469c));
    const float maxDistance = narrow_f32(ext_i64(U004aaec0(context, 0xf0)));

    for (int32_t itemIndex = 0; itemIndex < I004aaec0(self, 0x3c44); ++itemIndex) {
        uint8_t* item = items[itemIndex];
        if (B004aaec0(item, 0x4a54) == 0 || B004aaec0(item, 0x4a05) != 0) continue;
        uint8_t* out = self + 0x3cbc + queueCount * 0x78;
        for (uint32_t k = 0; k < 0x19; ++k) {
            if (B004aaec0(item, 0x4a05) != 0) continue;
            const uint32_t off = k * 0x2a0;
            if (k == 1) {
                B004aaec0(item, 0x575) = 1;
                uint8_t* flag = item + 0x2d5;
                for (int i = 0; i < 0x19; ++i, flag += 0x2a0) {
                    if (*flag == 0) {
                        B004aaec0(item, 0x4a05) = 0;
                        break;
                    }
                }
                continue;
            }
            if (k != 0) {
                if (B004aaec0(item, off + 0x2d5) != 0 ||
                    (U004aaec0(item, off + 0x17c) != 0x19 &&
                     B004aaec0(item, off + 0x174) != 0)) {
                    gp4::thiscall_<0x004874a0, void>(item, k, F004aaec0(item, 0x30));
                    continue;
                }
            }

            float maxOut[3];
            float minOut[3];
            Ext projected = Project_004aaec0(item, off, m1, m2, maxOut, minOut) * ext_f32(distanceScale);
            const float projectedF = narrow_f32(projected);
            if ((fcom(projected, ext_f32(maxDistance)) & 0x4100) == 0) goto rejected;
            if (!C0EqC2_004aaec0(ext_f32(minOut[2]), ext_f32(limit)) &&
                !C0EqC2_004aaec0(ext_f32(maxOut[2]), ext_f32(limit))) goto rejected;
            if ((fcom(ext_i32(clip[0]), ext_f32(maxOut[0])) & 0x4100) == 0) goto rejected;
            if (!C0EqC2_004aaec0(ext_i32(clip[2]), ext_f32(minOut[0]))) goto rejected;
            if ((fcom(ext_i32(clip[1]), ext_f32(maxOut[1])) & 0x4100) == 0) goto rejected;
            if (!C0EqC2_004aaec0(ext_i32(clip[3]), ext_f32(minOut[1]))) goto rejected;

            uint8_t* rec = self + 8 + I004aaec0(self, 0x3c30) * 0x1c;
            SetI004aaec0(rec, 0, itemIndex);
            SetU004aaec0(rec, 4, k);
            if (itemIndex == static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x00a64f20)) &&
                B004aaec0(self, 0x46a0) != 0) {
                SetF004aaec0(rec, 8, 0.0f);
            } else {
                SetF004aaec0(rec, 8, projectedF);
            }
            SetF004aaec0(self, 0x3c40,
                         narrow_f32(ext_f32(projectedF) + ext_f32(F004aaec0(self, 0x3c40))));

            Ext scaledDepth;
            if (itemIndex == static_cast<int32_t>(GP4_GLOBAL(uint32_t, 0x00a64f20)) &&
                B004aaec0(self, 0x46a0) != 0) {
                scaledDepth = ext_i64(GP4_GLOBAL(uint32_t, 0x00a532bc));
            } else {
                const Ext dx = ext_f32(minOut[0]) - ext_f32(maxOut[0]);
                const Ext dy = ext_f32(minOut[1]) - ext_f32(maxOut[1]);
                scaledDepth = fsqrt(dy * dy + dx * dx) * ext_f32(scale);
            }
            const float scaledDepthF = narrow_f32(scaledDepth);
            uint8_t* amountSource = P004aaec0(U004aaec0(item, off + 0x178));
            float weight = narrow_f32(ext_f32(F004aaec0(amountSource, 0xb8)) * ext_f32(scaledDepthF) *
                                      ext_i32(I004aaec0(context, 0xec)) *
                                      ext_f32(GP4_GLOBAL(float, 0x005f04e4)));

            const Ext weightE = ext_f32(weight);
            if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), weightE) & 0x4100) != 0) {
                if (!C0EqC2_004aaec0(ext_f32(GP4_GLOBAL(float, 0x005f0428)), weightE)) {
                    weight = 1.0f;
                } else if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), weightE) & 0x4100) == 0) {
                    weight = 0.0f;
                }
            } else {
                weight = 0.0f;
            }

            if (mode == 0) {
                float* slot = GP4_ARRAY(float, 0x0064b358) + itemIndex * 0x19 + k;
                const Ext w = ext_f32(weight);
                if ((fcom(ext_f32(*slot), w) & 0x4100) != 0) weight = *slot;
                *slot = weight;
            }

            SetF004aaec0(rec, 0xc, weight);
            gp4::thiscall_<0x004874a0, void>(item, k, weight);
            const int amount = gp4::thiscall_<0x0048aa70, int>(item, k, weight);
            SetI004aaec0(rec, 0x18, amount);
            SetI004aaec0(self, 0x3c3c, I004aaec0(self, 0x3c3c) + amount);

            if (k == 0 && itemIndex != *reinterpret_cast<int8_t*>(self + 0x3c38)) {
                bool visible = false;
                if ((fcom(ext_i32(clip[2]), ext_f32(maxOut[0])) & 0x100) == 0 &&
                    !C0EqC3_004aaec0(ext_i32(clip[0]), ext_f32(minOut[0])) &&
                    (fcom(ext_i32(clip[3]), ext_f32(maxOut[1])) & 0x100) == 0 &&
                    !C0EqC3_004aaec0(ext_i32(clip[1]), ext_f32(minOut[1]))) {
                    visible = true;
                }
                *reinterpret_cast<float*>(out) = visible ? 1.0f : 0.0f;
                out[-3] = 0;
                *reinterpret_cast<int32_t*>(out - 0x70) = itemIndex;
                *reinterpret_cast<float*>(out - 0xc) = scaledDepthF;
                const Ext ratio = ext_f32(scaledDepthF) / ext_i64(GP4_GLOBAL(uint32_t, 0x00a532bc));
                Ext alpha = ratio;
                if (!C0EqC2_004aaec0(ext_f32(GP4_GLOBAL(float, 0x005f0428)), ratio)) {
                    alpha = ext_f32(GP4_GLOBAL(float, 0x005f0428));
                }
                const float alphaF = narrow_f32(alpha);
                *reinterpret_cast<float*>(out - 8) = alphaF;
                *reinterpret_cast<float*>(out - 0x6c) = F004aaec0(rec, 8);
                SetU004aaec0(out - 0x64, 0, U004aaec0(item, 0x364));
                SetU004aaec0(out - 0x60, 0, U004aaec0(item, 0x368));
                SetU004aaec0(out - 0x5c, 0, U004aaec0(item, 0x36c));

                if (B004aaec0(item, 0x4a4c) == 0) {
                    gp4::thiscall_<0x0048afa0, uint32_t>(item);
                }
                Ext fade = ext_f32(F004aaec0(out - 0x60, 0)) - ext_f32(F004aaec0(item, 0x4a38));
                fade = fade - ext_f32(GP4_GLOBAL(float, 0x005f0628));
                if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), fade) & 0x4100) != 0) {
                    if (!C0EqC2_004aaec0(ext_f32(GP4_GLOBAL(float, 0x005f0428)), fade)) {
                        fade = ext_f32(GP4_GLOBAL(float, 0x005f0428));
                    } else if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0420)), fade) & 0x4100) == 0) {
                        fade = ext_f32(GP4_GLOBAL(float, 0x005f0420));
                    }
                } else {
                    fade = ext_f32(GP4_GLOBAL(float, 0x005f0420));
                }
                *reinterpret_cast<float*>(out - 0x68) = narrow_f32(fade);
                Copy16_004aaec0(out - 0x58, item + 0x334);
                SetU004aaec0(out - 0x18, 0, 0xffffffffu);
                SetU004aaec0(out - 0x14, 0, 0xffffffffu);
                out[-1] = (fcom(ext_f32(alphaF), ext_f32(GP4_GLOBAL(float, 0x0064bbf0))) & 0x4100) == 0;
                out[-2] = (fcom(ext_f32(alphaF), ext_f32(GP4_GLOBAL(float, 0x0064bbf4))) & 0x4100) == 0;
                ++queueCount;
                out += 0x78;
            }
            SetI004aaec0(self, 0x3c30, I004aaec0(self, 0x3c30) + 1);
            continue;

        rejected:
            if (k != 0x19) {
                B004aaec0(item, off + 0x2d5) = 1;
                uint8_t* flag = item + 0x2d5;
                bool anyZero = false;
                for (int i = 0; i < 0x19; ++i, flag += 0x2a0) {
                    if (*flag == 0) { anyZero = true; break; }
                }
                if (anyZero) B004aaec0(item, 0x4a05) = 0;
            } else {
                uint8_t* flag = item + 0x2d5;
                for (int i = 0; i < 0x19; ++i, flag += 0x2a0) *flag = 1;
                B004aaec0(item, 0x4a05) = 1;
            }
        }
    }

    SetI004aaec0(self, 0x3c48, queueCount);
    QSort_004aaec0(self + 8, static_cast<uint32_t>(I004aaec0(self, 0x3c30)), 0x1c, 0x004aa920);
    QSort_004aaec0(self + 0x3c4c, static_cast<uint32_t>(I004aaec0(self, 0x3c48)), 0x78, 0x004aa960);
}

// FUNCTION: GP4 0x004aaec0
void __cdecl FUN_004aaec0(gp4::Regs* r) {
    uint8_t* self = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ecx));
    uint8_t** items = GP4_REGS_ARG(0, uint8_t**);
    Mat4_004aaec0 m1;
    Mat4_004aaec0 m2;
    for (int i = 0; i < 16; ++i) {
        m1.v[i] = GP4_REGS_ARG(1 + i, float);
        m2.v[i] = GP4_REGS_ARG(17 + i, float);
    }
    const int32_t* clip = GP4_REGS_ARG(33, const int32_t*);
    const float scale = GP4_REGS_ARG(34, float);
    const float limit = GP4_REGS_ARG(35, float);
    const int32_t mode = GP4_REGS_ARG(36, int32_t);
    Body_004aaec0(self, items, m1, m2, clip, scale, limit, mode);
}

GP4_IMPL(0x004aaec0, FUN_004aaec0,
    "regs(ecx:ptr[0x4700]:{0x3c38:u8{=0xff,0,1}, 0x3c44:i32{=0,1,2,3}, "
    "0x469c:ptr[0x100]:{0xec:i32{=0,1,1000}, 0xf0:u32{=0,1,100,10000}}, 0x46a0:u8{=0,1}}, "
    "arg0:ptr[0x100]:{0*4/4:ptr[0x4b00]:{*bytes, 0x30:f32{=0.0,0.5,1.0,-1.0}, "
    "0x174*25/0x2a0:u8{=0,1}, 0x178*25/0x2a0:ptr[0xc0]:{0xb8:f32{=0.0,0.5,1.0,-1.0}}, "
    "0x17c*25/0x2a0:u32{=0x19,0,1}, 0x2d5*25/0x2a0:u8{=0,1}, "
    "0x31c*25/0x2a0:f32[-100..100], 0x320*25/0x2a0:f32[-100..100], 0x324*25/0x2a0:f32[-100..100], "
    "0x328*25/0x2a0:f32[-100..100], 0x32c*25/0x2a0:f32[-100..100], 0x330*25/0x2a0:f32[-100..100], "
    "0x374*25/0x2a0:f32[-4..4], 0x378*25/0x2a0:f32[-4..4], 0x37c*25/0x2a0:f32[-4..4], "
    "0x380*25/0x2a0:f32[-4..4], 0x384*25/0x2a0:f32[-4..4], 0x388*25/0x2a0:f32[-4..4], "
    "0x38c*25/0x2a0:f32[-4..4], 0x390*25/0x2a0:f32[-4..4], 0x394*25/0x2a0:f32[-4..4], "
    "0x398*25/0x2a0:f32[-4..4], 0x39c*25/0x2a0:f32[-4..4], 0x3a0*25/0x2a0:f32[-4..4], "
    "0x3a4*25/0x2a0:f32[-4..4], 0x3a8*25/0x2a0:f32[-4..4], 0x3ac*25/0x2a0:f32[-4..4], "
    "0x3b0*25/0x2a0:f32[-4..4], 0x334*16/4:f32[-4..4], 0x364:f32[-4..4], "
    "0x368:f32[-4..4], 0x36c:f32[-4..4], 0x370:f32{=1.0}, 0x4a05:u8{=0,0,0,1}, "
    "0x4a4c:u8{=0,1}, 0x4a38:f32[-4..4], 0x4a54:u8{=1,1,1,0}}}, "
    "arg1:f32[-4..4], arg2:f32[-4..4], arg3:f32[-4..4], arg4:f32[-4..4], "
    "arg5:f32[-4..4], arg6:f32[-4..4], arg7:f32[-4..4], arg8:f32[-4..4], "
    "arg9:f32[-4..4], arg10:f32[-4..4], arg11:f32[-4..4], arg12:f32[-4..4], "
    "arg13:f32[-4..4], arg14:f32[-4..4], arg15:f32[-4..4], arg16:f32[-4..4], "
    "arg17:f32[-4..4], arg18:f32[-4..4], arg19:f32[-4..4], arg20:f32[-4..4], "
    "arg21:f32[-4..4], arg22:f32[-4..4], arg23:f32[-4..4], arg24:f32[-4..4], "
    "arg25:f32[-4..4], arg26:f32[-4..4], arg27:f32[-4..4], arg28:f32[-4..4], "
    "arg29:f32[-4..4], arg30:f32[-4..4], arg31:f32[-4..4], arg32:f32[-4..4], "
    "arg33:ptr[0x10]:{0:i32[-2000..500], 4:i32[-2000..500], 8:i32[300..3000], 0xc:i32[300..3000]}, arg34:f32{=0.5,1.0,2.0}, arg35:f32[-4..4], "
    "arg36:i32{=0,1,2}) -> (); pop=148; "
    "gfields={0x00a53288:f32{=1.0,2.0}, 0x00a532bc:u32{=100,1000}, 0x00a532c0:u32{=480,1200}, 0x00a64e98:u8{=0,1}, "
    "0x00a64f20:u32{=0,1,3}, 0x0064b358*550/4:f32{=0.0,0.5,1.0}, "
    "0x0064bbf0:f32{=0.0,0.5,1.0}, 0x0064bbf4:f32{=0.0,0.5,1.0}}")
