#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void (__stdcall *OutputDebugStringA_t)(const char*);
typedef int (__cdecl *QsortCmp_t)(const void*, const void*);

#define D3D8OBJ   GP4_GLOBAL(IDirect3D8*, 0x00a6c100)
#define RECBASE   GP4_ARRAY(uint8_t, 0x00abc150)

#pragma pack(push, 1)
struct UniqMode_00504da0 { uint32_t w, h, zero, fmt; };
#pragma pack(pop)

// Per-adapter stack block. In the original these arrays are 0x14 dwords wide except
// fmtList (0x20) and the format loops index them to nFormats <= 0x20, so indices
// >= 0x14 of okFmt land on fmtList, of optFlag on depthFmt, of depthFmt on modeBuf.
struct PerAdapter_00504da0 {
    int32_t  okFmt[0x14];
    uint32_t fmtList[0x20];
    uint32_t optFlag[0x14];
    uint32_t depthFmt[0x14];
    char     modeBuf[0x80];
};

// FUNCTION: GP4 0x00504da0
int __cdecl D3D_EnumerateDevice(void)
{
    UniqMode_00504da0 uniq[0x100] = {};
    PerAdapter_00504da0 pa = {};
    D3DDISPLAYMODE mode = {}, disp = {};
    char logBuf[0x220];
    uint32_t nUnique, nFormats, enumCount, adapter, j, k, f, n;
    uint8_t *rec, *d, *mr;
    char *name, *p;
    uint32_t devType;
    HRESULT_ hr;

    GP4_GLOBAL(uint32_t, 0x00abc13c) = 1;
    GP4_GLOBAL(uint32_t, 0x00ae672c) = 0x10;
    GP4_GLOBAL(uint32_t, 0x00ae667c) = 0;
    GP4_GLOBAL(uint32_t, 0x00ae673c) = D3D8OBJ->GetAdapterCount();

    if (D3D8OBJ->GetAdapterCount() == 0)
        goto done;

    name = GP4_ARRAY(char, 0x0066bac0);
    adapter = 0;
    do {
        rec = RECBASE + GP4_GLOBAL(uint32_t, 0x00ae6734) * 0x4394;
        GP4_FIELD(uint32_t, rec, 0x42c) = adapter;
        D3D8OBJ->GetAdapterIdentifier(adapter, 0, (D3DADAPTER_IDENTIFIER8*)rec);
        GP4_FIELD(uint32_t, rec, 0x434) = 0;
        GP4_FIELD(uint32_t, rec, 0x430) = 0;
        gp4::cdecl_<0x005dba30, char*>(name, (char*)(rec + 0x200), 0x200);
        p = gp4::cdecl_<0x005db400, char*>(name, GP4_ARRAY(const char, 0x00642dc8));
        if (p) *p = 0x20;
        p = gp4::cdecl_<0x005db400, char*>(name, GP4_ARRAY(const char, 0x0066c188));
        if (p) *p = 0x20;
        gp4::cdecl_<0x005db088, int>(logBuf, GP4_ARRAY(const char, 0x0066c170), name);
        gp4::cdecl_<0x004ac2d0, void>(logBuf);

        nUnique = 0;
        enumCount = D3D8OBJ->GetAdapterModeCount(adapter);
        D3D8OBJ->GetAdapterDisplayMode(adapter, &disp);
        pa.fmtList[0] = disp.Format;
        nFormats = 1;
        if (enumCount >= 0x100)
            enumCount = 0x100;
        if (enumCount != 0) {
            UniqMode_00504da0* wp = uniq;
            for (uint32_t m = 0; m < enumCount; m++) {
                D3D8OBJ->EnumAdapterModes(adapter, m, &mode);
                for (k = 0; k < nUnique; k++)
                    if (uniq[k].w == mode.Width && uniq[k].h == mode.Height &&
                        uniq[k].fmt == mode.Format)
                        break;
                if (k == nUnique) {
                    nUnique++;
                    wp->w = mode.Width;
                    wp->h = mode.Height;
                    wp->zero = 0;
                    wp->fmt = mode.Format;
                    wp++;
                    for (f = 0; f < nFormats; f++)
                        if (pa.fmtList[f] == mode.Format)
                            break;
                    if (f == nFormats && nFormats < 0x20)
                        pa.fmtList[nFormats++] = mode.Format;
                    if (nUnique >= 0x100)
                        break;
                }
            }
        }
        gp4::cdecl_<0x005daeba, void>(uniq, nUnique, 0x10, (QsortCmp_t)0x00504d50);

        for (uint32_t t = 0; t < GP4_GLOBAL(uint32_t, 0x0066b998); t++) {
            d = rec + 0x438 + GP4_FIELD(uint32_t, rec, 0x434) * 0xcac;
            devType = GP4_ARRAY(uint32_t, 0x0066b9a4)[t];
            *(uint32_t*)d = devType;
            D3D8OBJ->GetDeviceCaps(adapter, devType, (D3DCAPS8*)(d + 4));
            GP4_FIELD(const char*, d, 0xd8) = GP4_ARRAY(const char*, 0x0066b99c)[t];
            GP4_FIELD(uint32_t, d, 0xf0) = 0;
            GP4_FIELD(uint32_t, d, 0xec) = 0;
            GP4_FIELD(uint32_t, d, 0xdc) = 0;
            GP4_FIELD(uint32_t, d, 0xe0) = 0;
            GP4_FIELD(uint32_t, d, 0xe4) = 0;
            GP4_FIELD(uint32_t, d, 0xe8) = 0;
            for (j = 0; j < nFormats; j++) {
                uint32_t fmt = pa.fmtList[j];
                pa.okFmt[j] = 0;
                pa.depthFmt[j] = 0;
                hr = D3D8OBJ->CheckDeviceType(adapter, *(uint32_t*)d, fmt, fmt, 0);
                if (hr < 0)
                    continue;
                if ((GP4_FIELD(uint32_t, d, 0x20) & 0x10000) && GP4_GLOBAL(uint32_t, 0x0066b9ac)) {
                    pa.optFlag[j] = 0x40;
                    pa.okFmt[j] = 1;
                }
                if (pa.okFmt[j] == 0) {
                    pa.okFmt[j] = 1;
                    pa.optFlag[j] = 0x20;
                }
                if (GP4_GLOBAL(uint32_t, 0x00abc13c)) {
                    if (gp4::cdecl_<0x00504840, int>(adapter, *(uint32_t*)d, fmt, &pa.depthFmt[j]) == 0)
                        pa.okFmt[j] = 0;
                }
                if (nUnique) {
                    for (k = 0; k < nUnique; k++) {
                        for (f = 0; f < nFormats; f++) {
                            if (uniq[k].fmt == pa.fmtList[f] && pa.okFmt[f] == 1) {
                                n = GP4_FIELD(uint32_t, d, 0xf0);
                                mr = d + 0xf4 + n * 0x14;
                                *(uint32_t*)(mr + 0x00) = uniq[k].w;
                                *(uint32_t*)(mr + 0x04) = uniq[k].h;
                                *(uint32_t*)(mr + 0x08) = uniq[k].fmt;
                                *(uint32_t*)(mr + 0x0c) = pa.depthFmt[f];
                                *(uint32_t*)(mr + 0x10) = pa.optFlag[f];
                                gp4::cdecl_<0x005db088, int>(pa.modeBuf,
                                    GP4_ARRAY(const char, 0x0066c144),
                                    uniq[k].w, uniq[k].h, uniq[k].fmt);
                                GP4_IAT(OutputDebugStringA_t, 0x5f0290)(pa.modeBuf);
                                GP4_FIELD(uint32_t, d, 0xf0) = n + 1;
                            }
                        }
                    }
                }
            }
            if (pa.okFmt[0] != 0 && (GP4_FIELD(uint32_t, d, 0x10) & 0x80000)) {
                GP4_FIELD(uint32_t, d, 0xdc) = 1;
                GP4_FIELD(uint32_t, d, 0xe0) = 1;
            }
            if (GP4_FIELD(uint32_t, d, 0xf0) > 0)
                GP4_FIELD(uint32_t, rec, 0x434) += 1;
        }
        if (GP4_FIELD(uint32_t, rec, 0x434))
            GP4_GLOBAL(uint32_t, 0x00ae6734) += 1;
        adapter++;
        name += 0x200;
    } while (adapter < D3D8OBJ->GetAdapterCount());
done:
    if (GP4_GLOBAL(uint32_t, 0x00ae6734) == 0)
        return 0x82000003;
    GP4_GLOBAL(uint32_t, 0x00ae6710) = 0;
    return 0;
}
GP4_IMPL(0x00504da0, D3D_EnumerateDevice, "cdecl() -> i32; gfields={0x00a6c100:ptr[4]:com=IDirect3D8, 0x0066b998:u32{=0,1,2,3}, 0x0066b9ac:u32{=0,1}, 0x00ae6734:u32{=0,1}, 0x0066b9a4*3/4:u32{=1,2,3}}")
