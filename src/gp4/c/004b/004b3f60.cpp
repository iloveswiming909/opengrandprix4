#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_zero;
using gp4::x87::narrow_f32;
using gp4::x87::fchs;
using gp4::x87::fabs;
using gp4::x87::fsqrt;
using gp4::x87::fcom;

#pragma pack(push, 1)
struct DevObj_004b3f60 {
    uint8_t            Unknown00[4];
    uint8_t*           Manager04;
    IDirect3DDevice8*  Device08;
    uint8_t            Unknown0c[0x528];
    uint32_t           LightEnabled534;
    uint8_t            Unknown538[0x1a44];
    uint32_t           TexCache1f7c;
    uint32_t           Cache1f80;
    uint8_t            Unknown1f84[0x18];
    int8_t             Dirty1f9c;
    int8_t             Flag1f9d;
    uint8_t            Unknown1f9e[6];
    uint8_t            Flag1fa4;
    uint8_t            Unknown1fa5[3];
    uint32_t           Cache1fa8;
    int8_t             Dirty1fac;
    uint8_t            Unknown1fad[3];
    uint32_t           StreamBuf1fb0;
    uint8_t            Unknown1fb4[0x0c];
    uint32_t           StreamStride1fc0;
    uint8_t            Unknown1fc4[0x0c];
    uint32_t           IndexBuf1fd0;
    uint32_t           IndexBase1fd4;
    float              Mat1fd8[16];
    float              Mat2018[16];
    uint8_t            Unknown2058[0x448];
    uint32_t           Unknown24a0;
};
#pragma pack(pop)

#define DAT_00a66958 GP4_GLOBAL(uint32_t, 0x00a66958)
#define DAT_00a6695c GP4_GLOBAL(uint32_t, 0x00a6695c)
#define DAT_00a66960 GP4_GLOBAL(uint32_t, 0x00a66960)
#define DAT_0066d88d GP4_GLOBAL(uint8_t, 0x0066d88d)
#define DAT_007ad894 GP4_GLOBAL(int32_t, 0x007ad894)
#define DAT_00a53348 GP4_GLOBAL(uint32_t, 0x00a53348)
#define DAT_0065e370 GP4_GLOBAL(int32_t, 0x0065e370)
#define DAT_00a53294 GP4_GLOBAL(float, 0x00a53294)
#define DAT_00a53298 GP4_GLOBAL(float, 0x00a53298)
#define DAT_00a5329c GP4_GLOBAL(float, 0x00a5329c)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f063c GP4_GLOBAL(float, 0x005f063c)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f0784 GP4_GLOBAL(float, 0x005f0784)
#define DAT_005f0808 GP4_GLOBAL(float, 0x005f0808)
#define DAT_005f0b74 GP4_GLOBAL(float, 0x005f0b74)

static __declspec(noinline) const float* TrackRec0() { return GP4_ARRAY(const float, 0x00a667c0); }
static __declspec(noinline) const float* TrackRec1() { return GP4_ARRAY(const float, 0x00a667cc); }

// FUNCTION: GP4 0x004b3f60
void __cdecl FUN_004b3f60(gp4::Regs* r) {
    DevObj_004b3f60* self = GP4_REGS_ARG(0, DevObj_004b3f60*);
    const uint8_t flag = (uint8_t)GP4_REGS_ARG(1, uint32_t);

    uint32_t edx_out = r->edx;
    IDirect3DVertexBuffer8* vb = (IDirect3DVertexBuffer8*)DAT_00a66958;
    IDirect3DIndexBuffer8* ib = (IDirect3DIndexBuffer8*)DAT_00a6695c;
    if (vb == 0) { r->edx = edx_out; return; }
    uint32_t count = DAT_0066d88d;
    if (count > 5) count = 5;
    if (count == 0) { r->edx = edx_out; return; }
    DAT_00a66960 = 0;
    uint8_t* vbData = 0;
    uint8_t* ibData = 0;
    float f1 = GP4_FIELD(float, DAT_00a53348, 0x3c);
    float camX = DAT_00a53294;
    float camY = DAT_00a53298;
    float camZ = DAT_00a5329c;
    float m1d4[16];
    {
        const uint32_t* s = (const uint32_t*)self->Mat1fd8;
        uint32_t* d = (uint32_t*)m1d4;
        for (int i = 0; i < 16; i++) d[i] = s[i];
    }
    const uint32_t k = (uint32_t)DAT_007ad894 * 6;
    const float* recA = TrackRec0() + k;
    const float* recC = TrackRec1() + k;
    const float Ax = recA[0], Ay = recA[1], Az = recA[2];
    const float Cx = recC[0], Cy = recC[1], Cz = recC[2];
    const float v4c = Ay;
    const float Dx = narrow_f32(ext_f32(Cx) - ext_f32(Ax));
    const float Dy = narrow_f32(ext_f32(Cy) - ext_f32(Ay));
    const float nDz = narrow_f32(ext_f32(Az) - ext_f32(Cz));
    const Ext zeroA = ext_f32(Ax) - ext_f32(Ax);
    const Ext zeroY = ext_f32(Ay) - ext_f32(Ay);
    const float Nx = narrow_f32((ext_zero() * zeroY) - (ext_f32(nDz) * ext_f32(Dy)));
    const float Ny = narrow_f32((ext_f32(Dy) * zeroA) - (zeroY * ext_f32(Dx)));
    const float Nz = narrow_f32((ext_f32(nDz) * ext_f32(Dx)) - (ext_zero() * zeroA));
    const float posY0 = narrow_f32(ext_f32(Az) - (ext_f32(nDz) * ext_f32(DAT_005f0424)));
    float len = narrow_f32(fsqrt(ext_f32(Dx) * ext_f32(Dx) + ext_f32(Dy) * ext_f32(Dy) +
                                 ext_f32(0.0f)) * ext_f32(DAT_005f06b4));
    float s60 = nDz * DAT_005f0808;
    float v78[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
    if (flag) {
        s60 = s60 + s60;
        if (gp4::cdecl_<0x00453330, int>(Ax, 0.0f, Ay, (void*)0) != -1) {
            v78[0] = GP4_GLOBAL(float, 0x009fb084);
            v78[1] = GP4_GLOBAL(float, 0x009fb088);
            v78[2] = GP4_GLOBAL(float, 0x009fb08c);
            v78[3] = GP4_GLOBAL(float, 0x009fb090);
        }
        len = len * DAT_005f063c;
    }
    const float stepX = Dx * DAT_005f06b4;
    const float stepY = 0.0f * DAT_005f06b4;
    const float stepZ = Dy * DAT_005f06b4;
    uint32_t ebx = 0;
    uint32_t primCount = 0;
    for (int pass = 0; pass < 2; pass++) {
        float posX = Ax, posY = posY0, posZ = v4c;
        for (uint32_t i = 0; i < count; i++) {
            edx_out = *reinterpret_cast<const uint32_t*>(&Ny);
            const float s5c = camY * Ny;
            float M[16];
            M[0] = Nz;   M[1] = Ny;    M[2] = -Nx;  M[3] = 0.0f;
            M[4] = 0.0f; M[5] = 1.0f;  M[6] = 0.0f; M[7] = 0.0f;
            M[8] = Nx;   M[9] = Ny;    M[10] = Nz;  M[11] = 0.0f;
            M[13] = posY;             M[15] = 1.0f;
            if (pass) {
                M[12] = narrow_f32(ext_f32(Nx) * ext_f32(DAT_005f0b74) + ext_f32(posX));
                M[14] = narrow_f32(ext_f32(Nz) * ext_f32(DAT_005f0b74) + ext_f32(posZ));
                M[0] = Nz * DAT_005f06b0;
                M[2] = -Nx * DAT_005f06b0;
                M[8] = Nx * DAT_005f06b0;
                M[10] = Nz * DAT_005f06b0;
            } else {
                M[12] = narrow_f32(ext_f32(posX) - ext_f32(Nx) * ext_f32(DAT_005f0784));
                M[14] = narrow_f32(ext_f32(posZ) - ext_f32(Nz) * ext_f32(DAT_005f0784));
            }
            Ext vis = ext_f32(camZ) * ext_f32(M[10]) + ext_f32(camX) * ext_f32(M[8]) + ext_f32(s5c);
            if (flag) vis = fabs(vis);
            if (!(fcom(vis, ext_f32(DAT_005f0420)) & 0x4100)) {
                if (DAT_00a66960 == 0) {
                    if (vb->Lock(0, 0, &vbData, 0x2000) < 0) break;
                    if (ib->Lock(0, 0, &ibData, 0x2000) < 0) { vb->Unlock(); break; }
                }
                float blk[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
                float tail[48];
                float* Mp;
                if (flag) {
                    float m2[16];
                    gp4::stdcall_<0x0055d884, void>(&tail[0], v78);
                    for (int j = 0; j < 16; j++) m2[j] = M[j];
                    gp4::stdcall_<0x0055c3ee, void>(m2, m2, &tail[0]);
                    Mp = m2;
                } else {
                    Mp = M;
                }
                gp4::stdcall_<0x0055bdef, void>(&blk[0], &blk[0], Mp);
                float* vmat = &tail[0x10];
                gp4::stdcall_<0x0055cd4b, void>(vmat, blk[0], blk[1], blk[2]);
                gp4::stdcall_<0x0055c3ee, void>(vmat, m1d4, vmat);
                const float f28 = f1 + DAT_005f0428;
                const Ext tE = ext_f32(len) * ext_f32(DAT_005f0424) * ext_f32(f28);
                const float u = narrow_f32(ext_f32(s60) * ext_f32(DAT_005f0424) * ext_f32(f28));
                const float negT = narrow_f32(fchs(tE));
                const float t = narrow_f32(tE);
                float verts[12];
                verts[0] = negT; verts[1] = u;   verts[2] = -0.05f;
                verts[3] = t;    verts[4] = u;   verts[5] = -0.05f;
                verts[6] = t;    verts[7] = -u;  verts[8] = -0.05f;
                verts[9] = negT; verts[10] = -u; verts[11] = -0.05f;
                if (flag) {
                    verts[1] = verts[1] * DAT_005f063c;
                    verts[4] = verts[4] * DAT_005f063c;
                    verts[7] = verts[7] * DAT_005f063c;
                    verts[10] = verts[10] * DAT_005f063c;
                }
                *(uint32_t*)(vbData + 0x10) = 0x3c23d70a;
                *(uint32_t*)(vbData + 0x14) = 0x3c23d70a;
                *(uint32_t*)(vbData + 0x28) = 0x3f7d70a4;
                *(uint32_t*)(vbData + 0x2c) = 0x3c23d70a;
                *(uint32_t*)(vbData + 0x40) = 0x3f7d70a4;
                *(uint32_t*)(vbData + 0x44) = 0x3f7d70a4;
                *(uint32_t*)(vbData + 0x58) = 0x3c23d70a;
                *(uint32_t*)(vbData + 0x5c) = 0x3f7d70a4;
                for (int v = 0; v < 4; v++) {
                    gp4::stdcall_<0x0055bdef, void>(&verts[v * 3], &verts[v * 3], vmat);
                    float* vp = (float*)vbData;
                    vp[0] = verts[v * 3];
                    vp[1] = verts[v * 3 + 1];
                    vp[2] = verts[v * 3 + 2];
                    ((uint32_t*)vp)[3] = 0xffffffff;
                    vbData += 0x18;
                }
                uint16_t* ip = (uint16_t*)ibData;
                ip[0] = (uint16_t)ebx;
                ip[1] = (uint16_t)(ebx + 1);
                ip[2] = (uint16_t)(ebx + 2);
                ip[3] = (uint16_t)ebx;
                ip[4] = (uint16_t)(ebx + 2);
                ip[5] = (uint16_t)(ebx + 3);
                ibData += 12;
                ebx += 4;
                primCount += 2;
                DAT_00a66960 = DAT_00a66960 + 1;
                edx_out = 2;
            }
            posX = posX + stepX;
            posY = posY + stepY;
            posZ = posZ + stepZ;
        }
    }
    if (DAT_00a66960 != 0) {
        vb->Unlock();
        ib->Unlock();
        float m154[16];
        for (int i = 0; i < 16; i++) m154[i] = self->Mat2018[i];
        float mid[16];
        for (int i = 0; i < 16; i++) mid[i] = (i == 0 || i == 5 || i == 10 || i == 15) ? 1.0f : 0.0f;
        for (int i = 0; i < 16; i++) self->Mat2018[i] = mid[i];
        IDirect3DDevice8* dev = self->Device08;
        dev->SetTransform(0x100, (const D3DMATRIX*)mid);
        if (dev->LightEnable(0, 1) >= 0) self->LightEnabled534 = 1;
        uint32_t saved0e, saved89;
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
        gp4::thiscall_<0x0044d310, int>(self, 0, 0xb, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x8d, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x91, 1);
        gp4::thiscall_<0x0044d290, int>(self, 0x93, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x92, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x94, 0);
        gp4::thiscall_<0x0044d310, int>(self, 0, 3, 0);
        gp4::thiscall_<0x0044d310, int>(self, 0, 1, 4);
        gp4::thiscall_<0x0044d310, int>(self, 0, 2, 2);
        gp4::thiscall_<0x0044d310, int>(self, 0, 6, 0);
        gp4::thiscall_<0x0044d310, int>(self, 0, 4, 4);
        gp4::thiscall_<0x0044d310, int>(self, 0, 5, 2);
        if (self->Flag1f9d < 0 || self->Cache1f80 != 0) {
            self->Cache1f80 = 0;
            self->Flag1f9d = 1;
            self->Flag1fa4 = 1;
        }
        gp4::thiscall_<0x0044d310, int>(self, 1, 0xb, 1);
        gp4::thiscall_<0x0044d310, int>(self, 1, 1, 1);
        gp4::thiscall_<0x0044d310, int>(self, 1, 4, 1);
        self->Unknown24a0 = 0;
        if (DAT_00a66958 != self->StreamBuf1fb0 || self->StreamStride1fc0 != 0x18) {
            self->StreamBuf1fb0 = DAT_00a66958;
            self->StreamStride1fc0 = 0x18;
            dev->SetStreamSource(0, vb, 0x18);
        }
        dev->SetVertexShader(0x142);
        dev->SetPixelShader(0);
        if (DAT_00a6695c != self->IndexBuf1fd0 || self->IndexBase1fd4 != 0) {
            self->IndexBuf1fd0 = DAT_00a6695c;
            self->IndexBase1fd4 = 0;
            dev->SetIndices(ib, 0);
        }
        uint32_t tex;
        if (DAT_0065e370 == -1) {
            tex = 0;
        } else {
            const uint8_t* table = *(uint8_t**)(self->Manager04 + 0x24);
            tex = *(const uint32_t*)(table + (uint32_t)DAT_0065e370 * 0x4c + 0x38);
        }
        if (self->Dirty1f9c < 0 || self->TexCache1f7c != tex) {
            self->TexCache1f7c = tex;
            self->Dirty1f9c = 1;
            self->Flag1fa4 = 1;
        }
        gp4::thiscall_<0x0044d3b0, int>(self, 0x89, &saved89);
        GP4_GLOBAL(float, 0x00a66784) = 1.0f;
        GP4_GLOBAL(float, 0x00a66780) = 1.0f;
        GP4_GLOBAL(float, 0x00a6677c) = 1.0f;
        GP4_GLOBAL(float, 0x00a66778) = 1.0f;
        GP4_GLOBAL(float, 0x00a66794) = 1.0f;
        GP4_GLOBAL(float, 0x00a66790) = 1.0f;
        GP4_GLOBAL(float, 0x00a6678c) = 1.0f;
        GP4_GLOBAL(float, 0x00a66788) = 1.0f;
        GP4_GLOBAL(float, 0x00a667a4) = 1.0f;
        GP4_GLOBAL(float, 0x00a667a0) = 1.0f;
        GP4_GLOBAL(float, 0x00a6679c) = 1.0f;
        GP4_GLOBAL(float, 0x00a66798) = 1.0f;
        GP4_GLOBAL(float, 0x00a667b4) = 1.0f;
        GP4_GLOBAL(float, 0x00a667b0) = 1.0f;
        GP4_GLOBAL(float, 0x00a667ac) = 1.0f;
        GP4_GLOBAL(float, 0x00a667a8) = 1.0f;
        GP4_GLOBAL(float, 0x00a667b8) = 0.0f;
        if (self->Dirty1fac < 0 || self->Cache1fa8 != 0x00a66778) {
            self->Cache1fa8 = 0x00a66778;
            self->Dirty1fac = 1;
        }
        gp4::thiscall_<0x0044cb50, int>(self);
        gp4::thiscall_<0x0044d290, int>(self, 0x1d, 0);
        gp4::thiscall_<0x0044d290, int>(self, 0x89, 0);
        gp4::thiscall_<0x0044d440, int>(self);
        dev->DrawIndexedPrimitive(4, 0, ebx, 0, primCount);
        gp4::thiscall_<0x0044d290, int>(self, 0x89, saved89);
        gp4::thiscall_<0x0044d290, int>(self, 0xe, saved0e);
        for (int i = 0; i < 16; i++) self->Mat2018[i] = m154[i];
        dev->SetTransform(0x100, (const D3DMATRIX*)m154);
        edx_out = 0;
    }
    r->edx = edx_out;
}
GP4_IMPL(0x004b3f60, FUN_004b3f60, "regs(edx:u32, arg0:ptr[0x24a8]:{4:ptr[0x28]:{0x24:ptr[0xe4]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0x1f7c:u32{=0,1,2}, 0x1f80:u32{=0,1}, 0x1f9c:u8, 0x1f9d:u8, 0x1fa4:u8, 0x1fa8:u32{=0x00a66778,0,1}, 0x1fac:u8, 0x1fb0:u32{=0,1,0x00a80100,0x00a80200}, 0x1fc0:u32{=0x18,0,1}, 0x1fd0:u32{=0,1,0x00a80200}, 0x1fd4:u32{=0,1}, 0x1fd8*16/4:f32, 0x2018*16/4:f32}, arg1:u32{=0,1}) -> (edx); gfields={0x00a66958:ptr[0x40]:com=IDirect3DVertexBuffer8, 0x00a6695c:ptr[0x40]:com=IDirect3DIndexBuffer8, 0x00a66960:u32{=0}, 0x0066d88d:u8{=0,1,5,6,200}, 0x007ad894:i32[0..16], 0x00a667c0*0x66/4:f32, 0x00a53348:ptr[0x40]:{0x3c:f32}, 0x00a53294:f32, 0x00a53298:f32, 0x00a5329c:f32, 0x009fb084:f32, 0x009fb088:f32, 0x009fb08c:f32, 0x009fb090:f32, 0x0065e370:i32{=-1,0,1,2}}; comfail=off")

// Retried with deterministic callee-frame residue and current import traces.
// Diagnostic retry after reconstruction-fault import traces.
// Use the matrix helpers' stdcall convention; cdecl stack cleanup corrupts deep loops.
// Correct the 0x1f80 cache-reset condition; it fires when the cache is nonzero.
// Dirty/texture-cache flag bytes are tested with sign branches, so they are int8_t.
// edx follows the loop-residue bits of the signed-zero cross-product component.
