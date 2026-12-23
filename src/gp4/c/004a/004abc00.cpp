#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

static bool SameGuid16_004abc00(const GUID_* value, const uint32_t* expected) {
    const uint32_t* words = reinterpret_cast<const uint32_t*>(value);
    for (int i = 0; i < 4; i++) {
        if (words[i] != expected[i]) return false;
    }
    return true;
}

// FUNCTION: GP4 0x004abc00
void __cdecl D3D_SetDeviceSpecificFeatures() {
    IDirect3D8* d3d = GP4_GLOBAL(IDirect3D8*, 0x00a6c100);

    GP4_GLOBAL(uint32_t, 0x00a64f28) = 0;
    GP4_GLOBAL(uint32_t, 0x00a64f2c) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709e0) = 0;
    GP4_GLOBAL(uint8_t, 0x00a70998) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709a8) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709ac) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709a0) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709a4) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709b0) = 0;
    GP4_GLOBAL(uint32_t, 0x00a70a14) = 0;
    GP4_GLOBAL(uint32_t, 0x0065f04c) = 1;
    GP4_GLOBAL(uint32_t, 0x0065f040) = 1;
    GP4_GLOBAL(uint32_t, 0x0065f044) = 1;
    GP4_GLOBAL(uint32_t, 0x00a709b4) = 0;
    GP4_GLOBAL(uint32_t, 0x00a7099c) = 0;
    GP4_GLOBAL(uint32_t, 0x0065f048) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709b8) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709bc) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709c0) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709c8) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709cc) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709c4) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709d0) = 0;
    GP4_GLOBAL(uint32_t, 0x00a709d4) = 0;
    GP4_GLOBAL(uint32_t, 0x0065f050) = 1;
    GP4_GLOBAL(uint32_t, 0x00a709dc) = 0;
    GP4_GLOBAL(uint32_t, 0x0065f038) = 1;

    if (d3d == nullptr) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064bbf8));
        return;
    }

    D3DADAPTER_IDENTIFIER8 identifier;
    if (d3d->GetAdapterIdentifier(0, 0, &identifier) != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064bcb8));
        return;
    }

    const int32_t d3dVersion = GP4_GLOBAL(int32_t, 0x00a6c0f8);
    GP4_GLOBAL(uint32_t, 0x00a69538) = (d3dVersion >= 5 || d3dVersion < 0) ? 1 : 0;

    const uint32_t vendor = identifier.VendorId;
    const uint32_t device = identifier.DeviceId;
    GP4_GLOBAL(uint32_t, 0x00a64f28) = vendor;
    GP4_GLOBAL(uint32_t, 0x00a64f2c) = device;

    bool clearFeature4c = false;
    if (vendor == 0x1002) {
        if (device == 0x4742) {
            GP4_GLOBAL(uint32_t, 0x00a69538) = 0;
            clearFeature4c = true;
        }
        else if (device > 0x5244 && device <= 0x5246 &&
                 SameGuid16_004abc00(&identifier.DeviceIdentifier, GP4_ARRAY(uint32_t, 0x005f0b28))) {
            GP4_GLOBAL(uint32_t, 0x0065f03c) = 0;
        }
    }
    else if (vendor == 0x102b) {
        if (device == 0x0525) {
            if (SameGuid16_004abc00(&identifier.DeviceIdentifier, GP4_ARRAY(uint32_t, 0x005f0b08)) ||
                SameGuid16_004abc00(&identifier.DeviceIdentifier, GP4_ARRAY(uint32_t, 0x005f0b18))) {
                GP4_GLOBAL(uint32_t, 0x0065f04c) = 0;
            }
            GP4_GLOBAL(uint32_t, 0x0065f048) = 1;
        }
        else if (device > 0x0fff && device <= 0x1001) {
            GP4_GLOBAL(uint32_t, 0x00a69538) = 0;
        }
    }
    else if (vendor == 0x1033) {
        if (device == 0x0067) {
            GP4_GLOBAL(uint32_t, 0x00a709a8) = 1;
            GP4_GLOBAL(uint32_t, 0x00a69538) = 0;
            GP4_GLOBAL(uint32_t, 0x0065f03c) = 0;
        }
    }
    else if (vendor == 0x104c) {
        if (device == 0x3d07) {
            GP4_GLOBAL(uint32_t, 0x00a709b0) = 1;
            GP4_GLOBAL(uint32_t, 0x00a69538) = 0;
            GP4_GLOBAL(uint32_t, 0x00a709b4) = 1;
            GP4_GLOBAL(uint32_t, 0x00a7099c) = 1;
            clearFeature4c = true;
        }
    }
    else if (vendor == 0x10de || vendor == 0x12d2) {
        if (device > 0x29) {
            if (device == 0x100) {
                GP4_GLOBAL(uint32_t, 0x0065f050) = 0;
                GP4_GLOBAL(uint32_t, 0x00a709d4) = 1;
                GP4_GLOBAL(uint32_t, 0x00a709c8) = 1;
            }
            else if (device == 0x150) {
                GP4_GLOBAL(uint32_t, 0x0065f050) = 0;
                GP4_GLOBAL(uint32_t, 0x00a709c8) = 1;
            }
        }
        else if (device >= 0x28) {
            GP4_GLOBAL(uint32_t, 0x00a709c8) = 1;
        }
        else if (device >= 0x18) {
            if (device <= 0x19) {
                GP4_GLOBAL(uint32_t, 0x00a709b0) = 1;
            }
            else if (device == 0x20) {
                GP4_GLOBAL(uint32_t, 0x00a709c8) = 1;
            }
        }
    }
    else if (vendor == 0x121a) {
        switch (device) {
        case 1:
        case 2:
            GP4_GLOBAL(uint32_t, 0x00a70a14) = 1;
            GP4_GLOBAL(uint32_t, 0x0065f040) = 0;
            GP4_GLOBAL(uint32_t, 0x00a709a0) = 1;
            GP4_GLOBAL(uint32_t, 0x00a709a8) = 1;
            GP4_GLOBAL(uint32_t, 0x00a709ac) = 1;
            break;
        case 3:
            GP4_GLOBAL(uint32_t, 0x0065f040) = 0;
            GP4_GLOBAL(uint32_t, 0x00a709bc) = 1;
            GP4_GLOBAL(uint32_t, 0x00a69538) = 0;
            break;
        case 5:
            GP4_GLOBAL(uint32_t, 0x00a70a14) = 1;
            GP4_GLOBAL(uint32_t, 0x00a709a4) = 1;
            break;
        }
    }
    else if (vendor == 0x3d3d) {
        if (device == 7 || device == 9) {
            GP4_GLOBAL(uint32_t, 0x00a709b0) = 1;
            GP4_GLOBAL(uint32_t, 0x00a69538) = 0;
            GP4_GLOBAL(uint32_t, 0x00a709b4) = 1;
            GP4_GLOBAL(uint32_t, 0x00a7099c) = 1;
            clearFeature4c = true;
        }
        else if (device == 10) {
            GP4_GLOBAL(uint32_t, 0x0065f040) = 0;
            GP4_GLOBAL(uint32_t, 0x00a709b0) = 1;
        }
    }
    else if (vendor == 0x5333) {
        if (device == 0x8a20) {
            GP4_GLOBAL(uint32_t, 0x00a709d0) = 1;
            clearFeature4c = true;
        }
        else if (device == 0x8a22) {
            GP4_GLOBAL(uint32_t, 0x0065f040) = 0;
            GP4_GLOBAL(uint32_t, 0x00a709c0) = 1;
            GP4_GLOBAL(uint32_t, 0x00a709cc) = 1;
        }
        else if (device == 0x9102) {
            GP4_GLOBAL(uint32_t, 0x00a709c4) = 1;
            GP4_GLOBAL(uint32_t, 0x00a709cc) = 1;
            GP4_GLOBAL(uint32_t, 0x00a709d0) = 1;
        }
    }
    if (clearFeature4c) {
        GP4_GLOBAL(uint32_t, 0x0065f04c) = 0;
    }

    IDirect3DSurface8* backBuffer = GP4_GLOBAL(IDirect3DSurface8*, 0x00a6e204);
    IDirect3DDevice8* d3dDevice = GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc);
    D3DSURFACE_DESC surfaceDesc;
    D3DCAPS8 caps;
    backBuffer->GetDesc(&surfaceDesc);
    d3dDevice->GetDeviceCaps(&caps);

    GP4_GLOBAL(uint16_t, 0x00a64f24) = 0;
    GP4_GLOBAL(uint8_t, 0x00a64f26) = 0;

    HRESULT_ hr = d3d->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, surfaceDesc.Format, 0, 3, 0x15);
    GP4_GLOBAL(uint8_t, 0x00a64f24) = hr >= 0 ? 1 : 0;
    hr = d3d->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, surfaceDesc.Format, 0, 3, 0x1d);
    GP4_GLOBAL(uint8_t, 0x00a64f25) = hr >= 0 ? 1 : 0;
    hr = d3d->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, surfaceDesc.Format, 0, 3, 0x1e);
    GP4_GLOBAL(uint8_t, 0x00a64f26) = hr >= 0 ? 1 : 0;

    if (d3dVersion >= 0 && d3dVersion < 5) {
        d3dDevice->SetRenderState(0x1c, 0);
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064bc88));
    }
    else {
        d3dDevice->SetRenderState(0x1c, 1);
        d3dDevice->SetRenderState(0x22, GP4_GLOBAL(uint32_t, 0x00922500));
    }
    d3dDevice->SetRenderState(0x1a, 1);

    if (GP4_GLOBAL(uint32_t, 0x00a69538) == 0) {
        d3dDevice->SetRenderState(0x1c, 0);
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064bc50));
    }
}
GP4_IMPL(0x004abc00, D3D_SetDeviceSpecificFeatures, "cdecl() -> void; gfields={0x00922500:u32, 0x00a6c0f8:i32[-1..6], 0x00a6c100:ptr[4]:com=IDirect3D8, 0x00a6c0fc:ptr[4]:com=IDirect3DDevice8, 0x00a6e204:ptr[4]:com=IDirect3DSurface8}; comfail=off")

// Lane A2 retry after the x86 adapter-identifier size fix.

// COM failure injection is outside this function's checked input domain.

// The jump table dispatches vendor 0x1033 (not 0x1039) to the 0x0067 branch.

// Only the ATI 0x4742, vendor-0x104c/0x3d3d device 7-or-9, and 0x5333:0x8a20 paths clear 0x65f04c; the NVIDIA and Matrox fallback paths do not.
