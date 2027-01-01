#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define F_009fa948 GP4_GLOBAL(uint32_t, 0x009fa948)
#define F_009fa94c GP4_GLOBAL(uint32_t, 0x009fa94c)
#define F_009fa950 GP4_GLOBAL(uint32_t, 0x009fa950)
#define F_009fa954 GP4_GLOBAL(uint32_t, 0x009fa954)
#define F_009fa958 GP4_GLOBAL(uint32_t, 0x009fa958)
#define F_009fa95c GP4_GLOBAL(uint32_t, 0x009fa95c)
#define F_009fa960 GP4_GLOBAL(uint32_t, 0x009fa960)
#define F_009fa964 GP4_GLOBAL(uint32_t, 0x009fa964)
#define F_009fa968 GP4_GLOBAL(uint32_t, 0x009fa968)
#define F_009fa96c GP4_GLOBAL(uint32_t, 0x009fa96c)
#define F_009fa970 GP4_GLOBAL(uint32_t, 0x009fa970)
#define F_009fa974 GP4_GLOBAL(uint32_t, 0x009fa974)
#define F_009fa978 GP4_GLOBAL(uint32_t, 0x009fa978)
#define F_009fa97c GP4_GLOBAL(uint32_t, 0x009fa97c)
#define F_009fa980 GP4_GLOBAL(uint32_t, 0x009fa980)
#define F_009fa984 GP4_GLOBAL(uint32_t, 0x009fa984)
#define F_009fa988 GP4_GLOBAL(uint32_t, 0x009fa988)
#define F_009fa98c GP4_GLOBAL(uint32_t, 0x009fa98c)
#define F_009fa9e0 GP4_GLOBAL(uint32_t, 0x009fa9e0)
#define F_009fa9e4 GP4_GLOBAL(uint32_t, 0x009fa9e4)
#define F_009fa9e8 GP4_GLOBAL(uint32_t, 0x009fa9e8)
#define F_009fa9ec GP4_GLOBAL(uint32_t, 0x009fa9ec)
#define F_009fa9f0 GP4_GLOBAL(uint32_t, 0x009fa9f0)
#define T_00a4a2a8 GP4_ARRAY(uint32_t, 0x00a4a2a8)

// FUNCTION: GP4 0x004497d0
uint8_t __cdecl D3D_ProbeAdapterCaps(IDirect3D8* d3d) {
    D3DADAPTER_IDENTIFIER8 id;
    D3DCAPS8 caps;
    HRESULT_ hr = d3d->GetAdapterIdentifier(0, 0, &id);
    if (hr < 0) {
        return 0;
    }
    int i = 0;
    char c;
    do {
        c = id.Description[i];
        GP4_ARRAY(char, 0x009fa748)[i] = c;
        i++;
    } while (c != 0);
    i = 0;
    do {
        c = id.Driver[i];
        GP4_ARRAY(char, 0x009fa548)[i] = c;
        i++;
    } while (c != 0);

    d3d->GetDeviceCaps(0, 1, &caps);
    F_009fa948 = (caps.DevCaps >> 0x10) & 1;
    uint32_t vendor = id.VendorId;
    uint32_t dev = id.DeviceId;
    hr = d3d->CheckDeviceFormat(0, 1, 0x16, 0, 3, 0x35545844);
    F_009fa970 = (hr == 0);
    F_009fa9e8 = 1;
    F_009fa988 = (caps.TextureCaps >> 5) & 1;
    F_009fa974 = (caps.TextureCaps >> 0xb) & 1;
    F_009fa964 = (caps.TextureOpCaps >> 0x11) & 1;
    F_009fa9e4 = (caps.TextureOpCaps >> 0x17) & 1;
    if (((caps.SrcBlendCaps & 2) == 0) || ((caps.DestBlendCaps & 0x10) == 0)) {
        F_009fa968 = 0;
    } else {
        F_009fa968 = 1;
    }
    F_009fa980 = (caps.TextureOpCaps >> 0xc) & 1;
    F_009fa96c = (caps.TextureOpCaps >> 4) & 1;
    F_009fa97c = 1;
    F_009fa9ec = 1;
    F_009fa9f0 = 0;
    if (caps.MaxTextureWidth <= 0x100 || caps.MaxTextureHeight <= 0x100) {
        F_009fa9f0 = 1;
    }
    F_009fa978 = 1;
    F_009fa984 = 1;
    F_009fa950 = 1;
    F_009fa954 = 1;
    F_009fa94c = 1;
    F_009fa95c = 1;
    F_009fa958 = 0xffffffff;
    F_009fa98c = 1;
    F_009fa960 = 1;
    F_009fa9e0 = 1;
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x009fa548));
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x0063e31c));
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x009fa748));
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x0063e31c));
    for (i = 0; i < 10; i++) {
        T_00a4a2a8[i] = 0xffffffff;
    }

    int32_t code = -1, ac = -1;
    bool generic = false;

    if (vendor < 0x104d) {
        if (vendor == 0x104c) {
            if (dev == 0x3d07) {
                code = 2;
                ac = 5;
            } else {
                generic = true;
            }
        } else {
            switch (vendor) {
            case 0x1002: {
                bool disable;
                if (dev > 0x514c) {
                    disable = dev == 0x5446 || dev == 0x524c || dev == 0x5245 || dev == 0x5246;
                } else {
                    disable = dev != 0x514c && (dev == 0x4742 || dev == 0x4750 || dev == 0x5046);
                }
                if (disable) {
                    F_009fa9e0 = 0;
                    F_009fa984 = 0;
                    F_009fa978 = 0;
                    F_009fa964 = 0;
                    F_009fa97c = 0;
                    F_009fa9ec = 0;
                    code = 2;
                    ac = 5;
                } else if (dev != 0x514c) {
                    code = 4;
                    ac = 2;
                    T_00a4a2a8[7] = 0;
                    T_00a4a2a8[8] = 1;
                    F_009fa9ec = 0;
                } else {
                    code = 6;
                    ac = 2;
                }
                break;
            }
            case 0x102b:
                F_009fa964 = 0;
                F_009fa978 = 0;
                if (dev == 0x525) {
                    code = 4;
                } else {
                    code = 3;
                }
                ac = 1;
                break;
            case 0x1033:
            case 0x104a:
                if (dev == 0x10) {
                    T_00a4a2a8[9] = 2;
                    code = 4;
                    ac = 1;
                    F_009fa9e8 = 0;
                    F_009fa9ec = 0;
                } else if (dev == 0x67) {
                    code = 3;
                    ac = 5;
                } else {
                    generic = true;
                }
                break;
            case 0x1039:
                if (dev == 0x325) {
                    code = 6;
                    ac = 2;
                } else {
                    generic = true;
                }
                break;
            default:
                generic = true;
                break;
            }
        }
    } else if (vendor < 0x12d3) {
        bool handled = false;
        if (vendor == 0x12d2 || vendor == 0x10de) {
            if (dev > 0x150) {
                if (dev == 0x152 || dev == 0x153 || dev == 0x171 || dev == 0x203) {
                    code = 5;
                    ac = 2;
                    handled = true;
                } else if (dev == 0x200 || dev == 0x201 || dev == 0x202) {
                    code = 6;
                    ac = 2;
                    handled = true;
                }
            } else if (dev != 0x150) {
                if (dev == 0x18 || dev == 0x19) {
                    code = 2;
                    ac = 5;
                    handled = true;
                } else if (dev == 0x20) {
                    code = 3;
                    ac = 5;
                    handled = true;
                } else if (dev == 0x28 || dev == 0x29 || dev == 0x2d) {
                    code = 3;
                    ac = 1;
                    handled = true;
                } else if (dev == 0x100) {
                    code = 4;
                    ac = 1;
                    handled = true;
                } else if (dev == 0x110) {
                    code = 5;
                    ac = 2;
                    handled = true;
                }
            } else {
                code = 5;
                ac = 2;
                handled = true;
            }
        }
        if (!handled && vendor == 0x121a) {
            switch (dev) {
            case 1:
            case 2:
                F_009fa948 = 0;
                code = 2;
                ac = 5;
                handled = true;
                break;
            case 3:
                code = 2;
                ac = 5;
                handled = true;
                break;
            case 5:
                F_009fa948 = 0;
                F_009fa958 = 4;
                F_009fa964 = 0;
                F_009fa968 = 0;
                F_009fa96c = 0;
                F_009fa970 = 0;
                F_009fa978 = 0;
                F_009fa980 = 0;
                F_009fa95c = 0;
                F_009fa9f0 = 1;
                F_009fa9ec = 0;
                code = 3;
                ac = 5;
                handled = true;
                break;
            case 9:
                F_009fa948 = 0;
                F_009fa964 = 0;
                F_009fa970 = 0;
                F_009fa978 = 0;
                F_009fa980 = 0;
                F_009fa9ec = 0;
                code = 3;
                ac = 5;
                handled = true;
                break;
            default:
                break;
            }
        }
        if (!handled) {
            generic = true;
        }
    } else {
        bool handled = false;
        if (vendor == 0x3d3d) {
            if (dev == 7 || dev == 10) {
                code = 2;
                ac = 5;
                handled = true;
            } else if (dev == 9) {
                code = 3;
                ac = 5;
                handled = true;
            }
        } else if (vendor == 0x5333) {
            F_009fa960 = 0;
            F_009fa950 = 0;
            handled = true;
            if (dev == 0x8a20) {
                code = 2;
                ac = 5;
                F_009fa9ec = 0;
            } else if (dev == 0x8a22) {
                code = 2;
                ac = 1;
                F_009fa954 = 0;
                F_009fa94c = 0;
                F_009fa95c = 0;
                F_009fa98c = 0;
                F_009fa970 = 0;
                F_009fa9ec = 0;
            } else {
                F_009fa9ec = 0;
                if (dev == 0x9102) {
                    code = 3;
                    ac = 1;
                } else {
                    code = 2;
                    ac = 5;
                }
            }
        }
        if (!handled) {
            generic = true;
        }
    }

    if (generic) {
        if (F_009fa948 == 1) {
            code = 6;
            ac = 2;
        } else {
            code = 3;
            ac = 1;
        }
        T_00a4a2a8[0] = code;
        T_00a4a2a8[1] = ac;
        uint32_t prev = GP4_GLOBAL(uint32_t, 0x00a662dc) & 0xf;
        GP4_GLOBAL(uint32_t, 0x00a662dc) = (uint32_t)code * 0x100 + prev;
        return 1;
    }
    T_00a4a2a8[0] = code;
    T_00a4a2a8[1] = ac;
    uint32_t prev = GP4_GLOBAL(uint32_t, 0x00a662dc) & 0xf;
    GP4_GLOBAL(uint32_t, 0x00a662dc) = prev + (uint32_t)code * 0x10;
    return 1;
}
GP4_IMPL(0x004497d0, D3D_ProbeAdapterCaps,
         "cdecl(ptr[16]:com=IDirect3D8) -> u8")
