#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct DevState_0048cbf0 {
    uint8_t  Pad00[4];
    uint8_t* List04;               // +4: texture-source list; [+0x24] = texture pointer table
    IDirect3DDevice8* Device;      // +8
    uint8_t  Pad0C[0x528];
    uint32_t LightFlag;            // +0x534
    uint8_t  Pad538[0x1a44];
    uint32_t TexSlot0;             // +0x1f7c cached texture (stage 0)
    uint32_t TexSlot1;             // +0x1f80 cached texture (stage 1)
    uint8_t  Pad1f84[0x18];
    int8_t   TexFlag1f9c;
    int8_t   TexFlag1f9d;
    uint8_t  Pad1f9e[6];
    uint8_t  Dirty1fa4;
    uint8_t  Pad1fa5[3];
    uint32_t MatCache1fa8;         // cached material pointer
    int8_t   MatFlag1fac;
    uint8_t  Pad1fad[3];
    uint32_t VbCached1fb0;
    uint8_t  Pad1fb4[0xc];
    uint32_t Stride1fc0;
    uint8_t  Pad1fc4[0xc];
    uint32_t IbCached1fd0;
    uint32_t IbBase1fd4;
    float    View1fd8[16];
    float    World2018[16];
    uint8_t  Pad2058[0x448];
    uint32_t Owner24a0;
};
struct LodRec_0048cbf0 {           // stride 0x78 records at lodManager + 0x3c4c
    int32_t  CarIndex;             // +0: index into arrCars
    float    Dist;                 // +4
    uint8_t  Pad08[0x6d];
    uint8_t  Flag75;               // +0x75
    uint8_t  Pad76[2];             // stride 0x78
};
struct CarRec_0048cbf0 {
    uint8_t  Pad00[0xd4];
    float    Quat[4];              // +0xd4
    uint8_t  PadE4[0x250];
    float    Mat[16];              // +0x334 (0x354..0x35c = axis row 2, 0x364/0x36c used as angle terms)
    uint8_t  Pad374[0x1060];
    uint8_t  Flag13d4;             // +0x13d4
    uint8_t  Pad13d5[0x35fb];
    uint8_t  Flag49d0;             // +0x49d0
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f0640 GP4_GLOBAL(float, 0x005f0640)
#define DAT_005f065c GP4_GLOBAL(float, 0x005f065c)
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f0948 GP4_GLOBAL(float, 0x005f0948)
#define DAT_005f09b0 GP4_GLOBAL(float, 0x005f09b0)
#define DAT_005f09b4 GP4_GLOBAL(float, 0x005f09b4)

// 'test ah,5; jp' after fnstsw: jumps when C0 and C2 agree (parity even).
static bool Jp_0048cbf0(uint16_t sw) {
    return (((sw >> 8) & 1) == ((sw >> 10) & 1));
}
// CRT float->int helper at 0x005daabc (st0 in, eax out).
static int32_t Ftol_0048cbf0(const gp4::x87::Ext& v) {
    gp4::Regs f = {};
    f.st_in = 1;
    f.st_out = 0;
    gp4::x87::set_in_st(f, 0, v);
    gp4::call_regs(0x005daabc, f);
    return static_cast<int32_t>(f.eax);
}
// CRT helper at 0x005da930: takes st0, leaves a value on st0.
static gp4::x87::Ext Cvt_0048cbf0(const gp4::x87::Ext& v) {
    gp4::Regs f = {};
    f.st_in = 1;
    f.st_out = 1;
    gp4::x87::set_in_st(f, 0, v);
    gp4::call_regs(0x005da930, f);
    return gp4::x87::out_st(f, 0);
}
// Texture-stage-state queueing (regs callee, callee pops 12).
static void Tss_0048cbf0(gp4::Regs& c, DevState_0048cbf0* self, uint32_t g, uint32_t i, uint32_t v) {
    uint32_t a[3] = { g, i, v };
    c.ecx = reinterpret_cast<uint32_t>(self);
    gp4_call_regs_stdcall(0x0044d310, &c, a, 3);
}
static void Copy16_0048cbf0(float* d, const float* s) {
    for (int i = 0; i < 16; ++i) d[i] = s[i];
}

// Draws the per-car billboarded marker sprites into the shared discardable VB/IB pair
// (DAT_00a4d6a4/a8) for every lod-manager record that passes the filters, then issues one
// DrawIndexedPrimitive. 'filter' excludes one car index (-1 = none); 'flag' switches to the
// absolute-dot / quaternion-composed transform path and adds a y-shift on the quad.
// FUNCTION: GP4 0x0048cbf0
void __cdecl FUN_0048cbf0(gp4::Regs* r, DevState_0048cbf0* self, int32_t filter, int32_t flag) {
    using namespace gp4::x87;
    IDirect3DVertexBuffer8* vb = GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a4d6a4);
    if (vb == nullptr) {
        return;                                    // edx left as caller's
    }
    uint8_t* lod = GP4_GLOBAL(uint8_t*, 0x00a4f55c);
    const float cam = *reinterpret_cast<float*>(GP4_GLOBAL(uint8_t*, 0x00a53348) + 0x3c);
    const uint32_t count = *reinterpret_cast<uint32_t*>(lod + 0x3c48);
    GP4_GLOBAL(uint32_t, 0x00a4d6ac) = 0;
    uint8_t* vbData = nullptr;
    uint8_t* ibData = nullptr;
    float matD0[16];
    LodRec_0048cbf0* rec = reinterpret_cast<LodRec_0048cbf0*>(lod + 0x3c4c);
    const float l15c = narrow_f32(
        (ext_f32(DAT_005f0428) - ext_f32(cam)) * ext_f32(DAT_005f09b4) + ext_f32(DAT_005f0948));
    Copy16_0048cbf0(matD0, self->View1fd8);
    r->edx = count;                                // loop-end/exit edx = record count
    if (count == 0) {
        return;
    }
    uint32_t* const cars = GP4_ARRAY(uint32_t, 0x00a51fd8);
    IDirect3DIndexBuffer8* const ib = GP4_GLOBAL(IDirect3DIndexBuffer8*, 0x00a4d6a8);
    uint32_t vbBase = 0;
    uint32_t triCount = 0;
    for (uint32_t i = 0; i < count; ++i, ++rec) {
        if (filter != -1 && filter == rec->CarIndex) continue;
        if (flag != 0 && rec->Flag75 == 0) continue;
        CarRec_0048cbf0* const car = reinterpret_cast<CarRec_0048cbf0*>(cars[rec->CarIndex]);
        if (car->Flag49d0 == 0) continue;
        uint16_t sw = fcom(ext_f32(rec->Dist), ext_f32(l15c));
        if (Jp_0048cbf0(sw)) continue;             // keep only Dist < l15c
        if (car->Flag13d4 == 0) continue;
        Ext dot = ext_f32(matD0[8]) * ext_f32(car->Mat[8]) +
                  (ext_f32(matD0[9]) * ext_f32(car->Mat[9]) + ext_f32(matD0[10]) * ext_f32(car->Mat[10]));
        float dotF = narrow_f32(dot);
        if (flag != 0) {
            dot = fabs(dot);
            dotF = narrow_f32(dot);
        }
        if ((fcom(dot, ext_f32(DAT_005f0420)) & 0x4100) != 0) continue;
        const Ext ratio = (ext_f32(l15c) - ext_f32(rec->Dist)) / ext_f32(l15c);
        const Ext t1 = ext_f32(cam) * ext_f32(DAT_005f0570);
        const Ext sel = (fcom(ext_f32(DAT_005f04dc), t1) & 0x4100) != 0
                            ? t1
                            : ext_f32(DAT_005f04dc);
        float scale = narrow_f32(sel * ratio);
        if (flag != 0) {
            scale = narrow_f32(ext_f32(scale) * ext_f32(DAT_005f065c));
        }
        if (!Jp_0048cbf0(fcom(ext_f32(DAT_005f0640), ext_f32(scale)))) {
            scale = 0.8f;
        }
        if (GP4_GLOBAL(uint32_t, 0x00a4d6ac) == 0) {
            if (static_cast<int32_t>(vb->Lock(0, 0, &vbData, 0x2000)) < 0) {
                r->edx = 0;                         // the modelled COM call clobbers edx on the original's exit path
                break;
            }
            if (static_cast<int32_t>(ib->Lock(0, 0, &ibData, 0x2000)) < 0) {
                vb->Unlock();
                r->edx = 0;                         // as above: Unlock/Lock failure leaves edx zero at 0x48d151
                break;
            }
        }
        float vec[3] = { 0.0f, -0.1f, -2.27f };
        float mat50[16], mat150[16];
        if (flag != 0) {
            float matQ[16];
            float quat[4] = { car->Quat[0], car->Quat[1], car->Quat[2], car->Quat[3] };
            gp4::stdcall_<0x0055d884, int>(matQ, quat);          // quat -> matrix
            Copy16_0048cbf0(mat50, car->Mat);
            gp4::stdcall_<0x0055c3ee, int>(mat50, mat50, matQ);  // mat50 = mat50 * quat
            gp4::stdcall_<0x0055bdef, int>(vec, vec, mat50);     // transform offset vector
        } else {
            gp4::stdcall_<0x0055bdef, int>(vec, vec, car->Mat);
        }
        gp4::stdcall_<0x0055cd4b, int>(mat150, vec[0], vec[1], vec[2]);  // orientation matrix
        gp4::stdcall_<0x0055c3ee, int>(mat150, matD0, mat150);           // mat150 = view * mat150
        const uint32_t color =
            (static_cast<uint32_t>(Ftol_0048cbf0(
                ext_f32(scale) * ext_f32(dotF) * ext_f32(DAT_005f0448))) << 24) | 0xffffffu;
        const Ext ang = Cvt_0048cbf0(ext_f32(dotF)) + ext_i32(rec->CarIndex) +
                        (ext_f32(car->Mat[14]) + ext_f32(car->Mat[12])) * ext_f32(DAT_005f09b0);
        const float angle = narrow_f32(ang);
        const float radius = narrow_f32(ext_f32(cam) + ext_f32(DAT_005f04dc));
        const Ext cE = fcos(ext_f32(angle)) * ext_f32(radius);
        const Ext sE = fsin(ext_f32(angle)) * ext_f32(radius);
        float pos[4][3] = {
            { narrow_f32(cE),       narrow_f32(sE),       -0.05f },
            { narrow_f32(sE),       narrow_f32(fchs(cE)), -0.05f },
            { narrow_f32(fchs(cE)), narrow_f32(fchs(sE)), -0.05f },
            { narrow_f32(fchs(sE)), narrow_f32(cE),       -0.05f },
        };
        if (flag != 0) {
            for (int k = 0; k < 4; ++k) {
                float y = pos[k][1];
                if (!Jp_0048cbf0(fcom(ext_f32(y), ext_f32(DAT_005f0420)))) {
                    y = narrow_f32(ext_f32(y) + ext_f32(y));
                }
                pos[k][1] = narrow_f32(ext_f32(y) + ext_f32(DAT_005f06b4));
            }
        }
        // texture coords on the four corners (stride 0x18: xyz + diffuse + uv)
        *reinterpret_cast<uint32_t*>(vbData + 0x10) = 0x3c23d70a;   // 0.01
        *reinterpret_cast<uint32_t*>(vbData + 0x14) = 0x3c23d70a;
        *reinterpret_cast<uint32_t*>(vbData + 0x28) = 0x3f7d70a4;   // 0.99
        *reinterpret_cast<uint32_t*>(vbData + 0x2c) = 0x3c23d70a;
        *reinterpret_cast<uint32_t*>(vbData + 0x40) = 0x3f7d70a4;
        *reinterpret_cast<uint32_t*>(vbData + 0x44) = 0x3f7d70a4;
        *reinterpret_cast<uint32_t*>(vbData + 0x58) = 0x3c23d70a;
        *reinterpret_cast<uint32_t*>(vbData + 0x5c) = 0x3f7d70a4;
        for (int k = 0; k < 4; ++k) {
            gp4::stdcall_<0x0055bdef, int>(pos[k], pos[k], mat150);
            *reinterpret_cast<float*>(vbData + k * 0x18 + 0x00) = pos[k][0];
            *reinterpret_cast<float*>(vbData + k * 0x18 + 0x04) = pos[k][1];
            *reinterpret_cast<float*>(vbData + k * 0x18 + 0x08) = pos[k][2];
            *reinterpret_cast<uint32_t*>(vbData + k * 0x18 + 0x0c) = color;
        }
        vbData += 0x60;
        uint16_t* idx = reinterpret_cast<uint16_t*>(ibData);
        idx[0] = static_cast<uint16_t>(vbBase + 0);
        idx[1] = static_cast<uint16_t>(vbBase + 1);
        idx[2] = static_cast<uint16_t>(vbBase + 2);
        idx[3] = static_cast<uint16_t>(vbBase + 0);
        idx[4] = static_cast<uint16_t>(vbBase + 2);
        idx[5] = static_cast<uint16_t>(vbBase + 3);
        ibData += 12;
        triCount += 2;
        vbBase += 4;
        GP4_GLOBAL(uint32_t, 0x00a4d6ac) += 1;
    }
    if (GP4_GLOBAL(uint32_t, 0x00a4d6ac) != 0) {
        vb->Unlock();
        ib->Unlock();
        float savedWorld[16], ident[16];
        Copy16_0048cbf0(savedWorld, self->World2018);
        for (int i = 0; i < 16; ++i) ident[i] = 0.0f;
        ident[0] = ident[5] = ident[10] = ident[15] = 1.0f;
        Copy16_0048cbf0(self->World2018, ident);
        IDirect3DDevice8* const dev = self->Device;
        dev->SetTransform(0x100, reinterpret_cast<const D3DMATRIX*>(ident));
        if (static_cast<int32_t>(dev->LightEnable(0, 1)) >= 0) {
            self->LightFlag = 1;
        }
        uint32_t saved0e = 0, saved89 = 0;
        gp4::thiscall_<0x0044d3b0, int>(self, 0xe, &saved0e);
        gp4::thiscall_<0x0044d290, int>(self, 0xe, 0);
        gp4::thiscall_<0x0044d290, int>(self, 7, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x1b, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x13, 5);
        gp4::thiscall_<0x0044d290, int>(self, 0x14, 6);
        gp4::thiscall_<0x0044d290, int>(self, 0xf, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x18, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x19, 7);
        gp4::thiscall_<0x0044d290, int>(self, 0x2f, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x1d, 0);
        gp4::Regs c = {};
        Tss_0048cbf0(c, self, 0, 0xb, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x8d, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x91, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x93, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x92, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x94, 0);
        Tss_0048cbf0(c, self, 0, 3, 0);
        Tss_0048cbf0(c, self, 0, 1, 4);
        Tss_0048cbf0(c, self, 0, 2, 2);
        Tss_0048cbf0(c, self, 0, 5, 2);
        Tss_0048cbf0(c, self, 0, 4, 4);
        Tss_0048cbf0(c, self, 0, 6, 0);
        if (self->TexFlag1f9d < 0 || self->TexSlot1 != 0) {
            self->TexSlot1 = 0;
            self->TexFlag1f9d = 1;
            self->Dirty1fa4 = 1;
        }
        Tss_0048cbf0(c, self, 1, 0xb, 1);
        Tss_0048cbf0(c, self, 1, 1, 1);
        Tss_0048cbf0(c, self, 1, 4, 1);
        self->Owner24a0 = 0;
        if (self->VbCached1fb0 != reinterpret_cast<uint32_t>(vb) || self->Stride1fc0 != 0x18) {
            self->VbCached1fb0 = reinterpret_cast<uint32_t>(vb);
            self->Stride1fc0 = 0x18;
            dev->SetStreamSource(0, vb, 0x18);
        }
        dev->SetVertexShader(0x142);
        dev->SetPixelShader(0);
        if (self->IbCached1fd0 != reinterpret_cast<uint32_t>(ib) || self->IbBase1fd4 != 0) {
            self->IbCached1fd0 = reinterpret_cast<uint32_t>(ib);
            self->IbBase1fd4 = 0;
            dev->SetIndices(ib, 0);
        }
        const int32_t texIdx = GP4_GLOBAL(int32_t, 0x00644c08);
        uint32_t tex = 0;
        if (texIdx != -1) {
            tex = *reinterpret_cast<uint32_t*>(
                *reinterpret_cast<uint32_t*>(self->List04 + 0x24) + texIdx * 0x4c + 0x38);
        }
        if (self->TexFlag1f9c < 0 || self->TexSlot0 != tex) {
            self->TexSlot0 = tex;
            self->TexFlag1f9c = 1;
            self->Dirty1fa4 = 1;
        }
        gp4::thiscall_<0x0044d3b0, int>(self, 0x89, &saved89);
        GP4_GLOBAL(uint32_t, 0x00a4cc00) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc04) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc08) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc0c) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc10) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc14) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc18) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc1c) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc20) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc24) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc28) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc2c) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc30) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc34) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc38) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc3c) = 0x3f800000;
        GP4_GLOBAL(uint32_t, 0x00a4cc40) = 0;
        if (self->MatFlag1fac < 0 || self->MatCache1fa8 != 0x00a4cc00) {
            self->MatCache1fa8 = 0x00a4cc00;
            self->MatFlag1fac = 1;
        }
        gp4::thiscall_<0x0044cb50, int>(self);
        const int32_t q89 = gp4::thiscall_<0x0044d290, int>(self, 0x1d, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x89, 0);
        c.ecx = reinterpret_cast<uint32_t>(self);
        c.eax = static_cast<uint32_t>(q89);
        gp4::call_regs(0x0044d440, c);                          // D3DStateCache_Flush
        dev->DrawIndexedPrimitive(4, 0, vbBase, 0, triCount);
        gp4::thiscall_<0x0044d290, int>(self, 0x89, static_cast<int32_t>(saved89));
        gp4::thiscall_<0x0044d290, int>(self, 0xe, static_cast<int32_t>(saved0e));
        Copy16_0048cbf0(self->World2018, savedWorld);
        const int32_t hr = static_cast<int32_t>(
            dev->SetTransform(0x100, reinterpret_cast<const D3DMATRIX*>(savedWorld)));
        r->eax = static_cast<uint32_t>(hr);
        r->edx = 0;
    }
}
GP4_IMPL(0x0048cbf0, FUN_0048cbf0,
         "regs(arg0:ptr[0x24a8]:{4:ptr[0x28]:{0x24:ptr[0x100]:u8{=0}}, 8:ptr[0x10]:com=IDirect3DDevice8, 0x534:i32, 0x1f7c:u32{=0,1}, 0x1f80:u32{=0,1}, 0x1f9c:i8[-1..1], 0x1f9d:i8[-1..1], 0x1fa4:u8, 0x1fa8:u32{=0,0xa4cc00}, 0x1fac:i8[-1..1], 0x1fb0:u32, 0x1fc0:u32{=0,0x18}, 0x1fd0:u32, 0x1fd4:u32{=0,1}, 0x1fd8*16/4:f32[-10..10], 0x2018*16/4:f32[-10..10], 0x24a0:u32}, arg1:i32{=-1,0,1,2}, arg2:i32{=0,1}) -> (edx); gfields={0x00a4d6a4:nptr[0x10]:com=IDirect3DVertexBuffer8, 0x00a4d6a8:ptr[0x10]:com=IDirect3DIndexBuffer8, 0x00a4f55c:ptr[0x3dc0]:{0x3c48:u32{=0,1,2,3}, 0x3c4c:u32{=0,1,2}, 0x3c50:f32[-100..100], 0x3cc1:u8{=0,1}, 0x3cc4:u32{=0,1,2}, 0x3cc8:f32[-100..100], 0x3d39:u8{=0,1}, 0x3d3c:u32{=0,1,2}, 0x3d40:f32[-100..100], 0x3db1:u8{=0,1}}, 0x00a51fd8:ptr[0x4a00]:{0xd4*4/4:f32, 0x334*16/4:f32, 0x13d4:u8{=0,1}, 0x49d0:u8{=0,1}}, 0x00a51fdc:ptr[0x4a00]:{0xd4*4/4:f32, 0x334*16/4:f32, 0x13d4:u8{=0,1}, 0x49d0:u8{=0,1}}, 0x00a51fe0:ptr[0x4a00]:{0xd4*4/4:f32, 0x334*16/4:f32, 0x13d4:u8{=0,1}, 0x49d0:u8{=0,1}}, 0x00a53348:ptr[0x40]:{0x3c:f32[-100..100]}, 0x00644c08:i32{=-1,0,1}}")
