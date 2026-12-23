#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct TexContainer_004614c0 {
    uint8_t Unknown00[0x34];
    uint8_t AlphaBits34;
    uint8_t Unknown35[3];
    IDirect3DTexture8* Texture38;
};
struct TexLevelEntry_004614c0 {
    int32_t offset;
    int32_t size;
};
struct TexHeader_004614c0 {
    uint32_t width;
    uint32_t height;
    int32_t alphaClass;
    int32_t levelCount;
    TexLevelEntry_004614c0 tables[5][8];  // A8R8G8B8-like, alpha, A8R3G3B2-like, DXT1, DXT5
};
#pragma pack(pop)

static int ScaleSize_004614c0(uint32_t size, float scale) {
    gp4::x87::Ext product = gp4::x87::ext_i64(static_cast<int64_t>(size)) * gp4::x87::ext_f32(scale);
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, product);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int>(c.eax);
}

static __declspec(noinline) uint32_t Load_004614c0(TexContainer_004614c0* self, IDirect3DDevice8** pDevice,
                                                   const char** pName, int32_t* pWidth, int32_t* pHeight,
                                                   float* pScale, int32_t* pMips, int32_t* pUsage, int32_t* pFormat,
                                                   int32_t* pPool, int32_t* pAlphaPref, int32_t* pCompressed,
                                                   uint8_t** pAlphaBits, int32_t* pOneBit) {
    int32_t width = *pWidth;
    uint8_t ok = 0;
    if (width != -1 && *pHeight != -1) {
        *pScale = 1.0f;
    } else {
        width = -1;
        *pHeight = -1;
    }

    IDirect3DTexture8** slot = &self->Texture38;
    if (*slot != nullptr) {
        (*slot)->Release();
        *slot = nullptr;
    }

    int file = gp4::stdcall_<0x0046b1a0, int>(*pName, GP4_ARRAY(const char, 0x0063ea60));
    uint8_t* alphaBits = *pAlphaBits;
    if (file != 0) {
        uint32_t magic;
        TexHeader_004614c0 header;
        if (gp4::stdcall_<0x0046b390, int>(&magic, 4, 1, file) == 1 && magic == 0x54455800 &&
            gp4::stdcall_<0x0046b390, int>(&header, 0x150, 1, file) == 1) {
            if (width == -1 || *pHeight == -1) {
                width = ScaleSize_004614c0(header.width, *pScale);
                *pHeight = ScaleSize_004614c0(header.height, *pScale);
            }
            uint8_t compressed = static_cast<uint8_t>(*pCompressed);
            if (compressed != 0 && header.tables[3][0].offset == -1 && header.tables[4][0].offset == -1) {
                compressed = 0;
            }
            uint32_t format = *pFormat;
            if (format == 0) {
                uint8_t alphaPref = static_cast<uint8_t>(*pAlphaPref);
                uint32_t cls = header.alphaClass;
                if (compressed != 0) {
                    if (alphaPref != 0) {
                        uint8_t bits = *alphaBits;
                        if (bits == 8 && cls >= 1) {
                            format = 0x35545844;
                        } else if (cls == 0) {
                            format = 0x31545844;
                        } else if (cls == 1) {
                            format = (static_cast<uint8_t>(*pOneBit) != 0 ? 0x4000000u : 0u) + 0x31545844;
                        } else {
                            format = static_cast<int32_t>(cls) > 7 - static_cast<int32_t>(bits) ? 0x35545844
                                                                                                : 0x31545844;
                        }
                    } else {
                        uint8_t bits = *alphaBits;
                        if (bits == 8 && cls >= 1) {
                            format = 0x33545844;
                        } else if (cls == 0) {
                            format = 0x31545844;
                        } else if (cls == 1) {
                            format = (static_cast<uint8_t>(*pOneBit) != 0 ? 0x2000000u : 0u) + 0x31545844;
                        } else {
                            format = static_cast<int32_t>(cls) > 7 - static_cast<int32_t>(bits) ? 0x33545844
                                                                                                : 0x31545844;
                        }
                    }
                } else {
                    if (alphaPref != 0) {
                        uint8_t bits = *alphaBits;
                        if (bits == 8 && cls >= 1) {
                            format = 0x15;
                        } else if (cls == 0) {
                            format = 0x16;
                        } else if (cls == 1 || static_cast<int32_t>(cls) <= 7 - static_cast<int32_t>(bits)) {
                            format = 0x19;
                        } else {
                            format = 0x15;
                        }
                    } else {
                        uint8_t bits = *alphaBits;
                        if (bits == 8 && cls >= 1) {
                            format = 0x1a;
                        } else if (cls == 0) {
                            format = 0x17;
                        } else if (cls == 1 || static_cast<int32_t>(cls) <= 7 - static_cast<int32_t>(bits)) {
                            format = 0x19;
                        } else {
                            format = 0x1a;
                        }
                    }
                }
            }

            if (gp4::cdecl_<0x00464b20, int>(*pDevice, width, *pHeight, *pMips, *pUsage, format, *pPool,
                                             slot) >= 0) {
                D3DSURFACE_DESC desc;
                (*slot)->GetLevelDesc(0, &desc);
                TexLevelEntry_004614c0* table = nullptr;
                uint8_t hasAlpha = 0;
                switch (static_cast<uint32_t>(desc.Format)) {
                case 0x35545844:
                    table = header.tables[4];
                    break;
                case 0x31545844:
                    table = header.tables[3];
                    break;
                case 0x32545844:
                case 0x33545844:
                case 0x34545844:
                    hasAlpha = 1;
                    table = header.tables[1];
                    break;
                case 0x16:
                case 0x14:
                case 0x17:
                case 0x18:
                    table = header.tables[0];
                    if (desc.Format == 0x17 || desc.Format == 0x18) {
                        hasAlpha = 1;
                    }
                    break;
                case 0x15:
                case 0x1a:
                    table = header.tables[1];
                    if (desc.Format == 0x1a) {
                        hasAlpha = 1;
                    }
                    break;
                case 0x19:
                    table = header.tables[2];
                    break;
                }
                if (table->offset == -1) {
                    if (header.tables[1][0].offset != -1) {
                        table = header.tables[1];
                    } else if (header.tables[0][0].offset != -1) {
                        table = header.tables[0];
                    } else if (header.tables[2][0].offset != -1) {
                        table = header.tables[2];
                    } else if (header.tables[4][0].offset != -1) {
                        table = header.tables[4];
                    } else if (header.tables[3][0].offset != -1) {
                        table = header.tables[3];
                    }
                }
                int levels = static_cast<int>((*slot)->GetLevelCount());
                void* buffer = nullptr;
                ok = 1;
                if (table->offset == -1) {
                    ok = 0;
                } else {
                    for (int level = 0; level < levels; ++level) {
                        (*slot)->GetLevelDesc(level, &desc);
                        int count = header.levelCount;
                        int w = header.width;
                        int h = header.height;
                        int mip = 0;
                        for (; mip < count; ++mip) {
                            if (w == static_cast<int>(desc.Width) && h == static_cast<int>(desc.Height)) {
                                break;
                            }
                            if (w < static_cast<int>(desc.Width) || h < static_cast<int>(desc.Height)) {
                                if (mip != 0) {
                                    --mip;
                                }
                                break;
                            }
                            w >>= 1;
                            h >>= 1;
                        }
                        if (mip >= count) {
                            mip = count - 1;
                        }
                        int size = table[mip].size;
                        int offset = table[mip].offset;
                        buffer = gp4::cdecl_<0x005dc1fd, void*>(buffer, size);
                        if (gp4::stdcall_<0x0046b3d0, int>(file, offset, 0) != 0 ||
                            gp4::stdcall_<0x0046b390, int>(buffer, size, 1, file) != 1) {
                            ok = 0;
                            break;
                        }
                        IDirect3DSurface8* surface;
                        if ((*slot)->GetSurfaceLevel(level, &surface) < 0) {
                            ok = 0;
                            break;
                        }
                        uint32_t mw = header.width;
                        uint32_t mh = header.height;
                        for (int n = mip; n != 0; --n) {
                            mw >>= 1;
                            mh >>= 1;
                        }
                        uint32_t filter = 1;
                        if (mw != desc.Width || ((mh != desc.Height ? 1u : 0u) | hasAlpha) != 0) {
                            filter = 4;
                            if (hasAlpha != 0) {
                                filter = 0x80004;
                            }
                        }
                        if (gp4::stdcall_<0x0055fbdc, int>(surface, 0, 0, buffer, size, 0, filter, 0, 0) < 0) {
                            surface->Release();
                            ok = 0;
                            break;
                        }
                        surface->Release();
                    }
                    if (levels > 0 && buffer != nullptr) {
                        gp4::cdecl_<0x005dc114, void>(buffer);
                    }
                }
                int32_t cls = header.alphaClass;
                if (cls == 0) {
                    *alphaBits = 0;
                } else if (cls == 1) {
                    *alphaBits = *alphaBits == 8 ? 8 : 1;
                } else {
                    *alphaBits = cls > 7 - static_cast<int32_t>(*alphaBits) ? 8 : 1;
                }
            }
        }
        int closed = gp4::stdcall_<0x0046b280, int>(file);
        self->AlphaBits34 = *alphaBits;
        if (ok != 0) {
            return (static_cast<uint32_t>(closed) & 0xffffff00u) | ok;
        }
    } else {
        self->AlphaBits34 = *alphaBits;
    }

    if (*slot != nullptr) {
        uint32_t released = (*slot)->Release();
        *slot = nullptr;
        return released & 0xffffff00u;
    }
    return 0;
}

// Loads a "TEX\0" texture container (from disk or the WAD) into self->Texture38: creates the texture,
// picks the level table matching its format and loads every mip level. Returns true on success.
// FUNCTION: GP4 0x004614c0
uint32_t __fastcall TexFile_LoadTexContainer_RetBool(TexContainer_004614c0* self, void* /*edx*/,
                                                     IDirect3DDevice8* device, const char* name, int32_t width,
                                                     int32_t height, float scale, int32_t mips, int32_t usage,
                                                     int32_t format, int32_t pool, int32_t alphaPref,
                                                     int32_t compressed, uint8_t* alphaBits, int32_t oneBit) {
    return Load_004614c0(self, &device, &name, &width, &height, &scale, &mips, &usage, &format, &pool, &alphaPref,
                         &compressed, &alphaBits, &oneBit);
}
GP4_IMPL(0x004614c0, TexFile_LoadTexContainer_RetBool,
         "thiscall(ptr[0x44]:{0x38:nptr[16]:com=IDirect3DTexture8}, ptr[16]:com=IDirect3DDevice8, "
         "ptr[0x10]:{0:u8{=0x61,0x62}}, i32{=0xffffffff,4,8}, i32{=0xffffffff,4,8}, f32{=1.0,2.0}, "
         "u32{=0,1,2}, u32{=0}, u32{=0,0,0,0,0x15,0x16,0x17,0x19,0x1a,0x31545844,0x33545844,0x35545844}, "
         "u32{=0,1}, u32{=0,1,1}, u32{=1,0,1,0}, ptr[8]:{0:u8{=0,1,4,6,8,8}}, u32{=0,1,2}) -> i32; "
         "gfields={0x00a05c28:u32{=0,1,1,1,1,1}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, "
         "0x00a05c3c:u32{=0}, 0x00a03608:u32{=2}, 0x00a03a1c:u32{=0,1,1,1,1,1,1}, "
         "0x00a03a20:ptr[0x88]:{0x80:u32{=0}}, "
         "0x00a03a18:ptr[0x40]:{0:ptr[0x400]:{0:u32{=0x54455800,0x54455800,0x54455800,0x54455800,0x54455801}, "
         "4:u32{=4,8}, 8:u32{=4,8}, 0xc:u32{=0,1,2,3,8}, 0x10:u32{=0,1,1,2,3}, "
         "0x14:u32{=0,0xffffffff}, 0x18:u32{=0x20}, 0x20:u32{=0x20}, 0x28:u32{=0x20}, "
         "0x54:u32{=0,0xffffffff}, 0x58:u32{=0x20}, 0x60:u32{=0x20}, 0x68:u32{=0x20}, "
         "0x94:u32{=0,0xffffffff}, 0x98:u32{=0x20}, 0xa0:u32{=0x20}, 0xa8:u32{=0x20}, "
         "0xd4:u32{=0,0xffffffff}, 0xd8:u32{=0x20}, 0xe0:u32{=0x20}, 0xe8:u32{=0x20}, "
         "0x114:u32{=0,0xffffffff}, 0x118:u32{=0x20}, 0x120:u32{=0x20}, 0x128:u32{=0x20}, "
         "0x154:u32{=0x00020000}, 0x160:u32{=0x00020002}, 0x164:u16{=0x18}, "
         "0x174:u32{=0x00020000}, 0x180:u32{=0x00020002}, 0x184:u16{=0x18}, "
         "0x194:u32{=0x00020000}, 0x1a0:u32{=0x00020002}, 0x1a4:u16{=0x18}, "
         "0x1b4:u32{=0x00020000}, 0x1c0:u32{=0x00020002}, 0x1c4:u16{=0x18}}, "
         "4:u32{=0x400,0x400,0x400,0x400,8}, 0xc:u32{=0x108}, 0x10:u32{=9}, 0x18:u32{=0x1000}}}; "
         "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode+IDirect3D8::GetAdapterDisplayMode; "
         "maxinsn=64000000; wall=900")