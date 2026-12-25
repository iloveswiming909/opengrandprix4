#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)
#define STR_HwReflections GP4_ARRAY(const char, 0x0064c250)  // "HW_REFLECTIONS.CPP"

// The D3DX render-to-surface object (library object, called through its vtable).
struct RenderToSurface {
    void** vtbl;
};
typedef long(__stdcall* BeginScene_t)(RenderToSurface*, IDirect3DSurface8*, const void*);
typedef long(__stdcall* EndScene_t)(RenderToSurface*);

#pragma pack(push, 1)
struct ReflectionEngine {
    uint8_t Unknown00[4];
    void* Tracker04;
    IDirect3DDevice8* Device08;
};
struct ReflectedScene {
    uint32_t Vtable00;
    ReflectionEngine* Engine04;
    uint8_t HasAlpha08;
    uint8_t Unknown09[3];
    RenderToSurface* Target0c;
    IDirect3DTexture8* Texture10;
    IDirect3DSurface8* Surface14;
    int32_t ViewX18;
    int32_t ViewY1c;
    uint32_t ViewWidth20;
    uint32_t ViewHeight24;
    int32_t ViewMinZ28;
    uint32_t ViewMaxZ2c;
    RenderToSurface* Target30;
    IDirect3DTexture8* Texture34;
    IDirect3DSurface8* Surface38;
    int32_t ViewX3c;
    int32_t ViewY40;
    uint32_t ViewWidth44;
    uint32_t ViewHeight48;
    int32_t ViewMinZ4c;
    uint32_t ViewMaxZ50;
    uint8_t Levels54;
    uint8_t Unknown55[3];
    void* VertexBuffer58;
    uint32_t Width5c;
    uint32_t Height60;
    int32_t Type64;
    uint32_t Value68;
    uint8_t Unknown6c[0xf0 - 0x6c];
    void* GridBufferF0;
    uint32_t GridColumnsF4;
    uint32_t GridRowsF8;
    uint8_t GridReadyFc;
    uint8_t Unknownfd[3];
    void* Pixels100;
    uint32_t Zero104[6];
    uint32_t Zero11c[7];
};
#pragma pack(pop)

static __forceinline int CreateTexture(ReflectedScene* self, uint32_t width, uint32_t height, uint32_t levels,
                                       int renderTarget, int format, int flag, IDirect3DTexture8** out) {
    return gp4::cdecl_<0x00464b20, int>(self->Engine04->Device08, width, height, levels, renderTarget, format,
                                        flag, out);
}

// FUNCTION: GP4 0x004af130
ReflectedScene* __fastcall CReflectedScene_Constructor(ReflectedScene* self, void* /*edx*/,
                                                       ReflectionEngine* engine, int type, int levelsArg,
                                                       int format, int depthFormat) {
    self->Vtable00 = 0x005f0b48;
    self->Pixels100 = 0;
    self->GridReadyFc = 0;
    for (int i = 0; i < 6; i++) {
        self->Zero104[i] = 0;
    }
    self->Engine04 = engine;
    self->Type64 = type;
    for (int j = 0; j < 7; j++) {
        self->Zero11c[j] = 0;
    }
    self->HasAlpha08 = 0;
    self->Target0c = 0;
    self->Surface14 = 0;
    self->Texture10 = 0;
    self->GridBufferF0 = 0;
    self->Target30 = 0;
    self->Surface38 = 0;
    self->Texture34 = 0;
    self->VertexBuffer58 = 0;
    if (format == 0x14 || format == 0x15 || format == 0x16) {
        self->HasAlpha08 = 1;
    }
    if (type == 0 || type == 5) {
        return self;
    }
    self->Width5c = DAT_00ae6620;
    uint32_t size = self->Width5c >> 3;
    self->Height60 = DAT_00ae6624;
    self->Value68 = 0x80005;
    int flag = 0;
    int levels;
    if (type == 4) {
        flag = 1;
        levels = 1;
        size = (int)size / 2;
    } else if (type == 1) {
        levels = 2;
        flag = 1;
    } else {
        levels = 1;
    }

    if (CreateTexture(self, size, size, levels, 1, format, flag, &self->Texture10) < 0) {
        if (CreateTexture(self, size, size, levels, 0, format, flag, &self->Texture10) < 0) {
            self->Target0c = 0;
            return self;
        }
    }
    if (self->Type64 == 1) {
        self->Texture10->SetLOD(levels - 1);
    }
    self->Texture10->GetSurfaceLevel(0, &self->Surface14);
    uint32_t desc[8];
    self->Surface14->GetDesc((D3DSURFACE_DESC*)desc);
    uint32_t width = desc[6];
    uint32_t height = desc[7];
    self->ViewX18 = 0;
    self->ViewY1c = 0;
    self->ViewMinZ28 = 0;
    self->ViewWidth20 = width;
    self->ViewHeight24 = height;
    self->ViewMaxZ2c = 0x3f800000;
    if (self->Type64 == 4) {
        self->Pixels100 = gp4::cdecl_<0x005dbeed, void*>(height * width * 8);
    }
    if (gp4::stdcall_<0x005608f2, int>(self->Engine04->Device08, width, height, desc[0], 1, depthFormat,
                                       &self->Target0c) >= 0) {
        RenderToSurface* target = self->Target0c;
        if (((BeginScene_t)target->vtbl[5])(target, self->Surface14, 0) >= 0) {
            gp4::thiscall_<0x0044c970, void>(self->Engine04);
            if ((uint8_t)gp4::thiscall_<0x0044ad60, int>(self->Engine04, 0)) {
                gp4::thiscall_<0x0044cb20, int>(self->Engine04, 0, 0, 3, 0xff, 1.0f, 0);
                gp4::thiscall_<0x0044c4c0, int>(self->Engine04, 1);
            }
            gp4::thiscall_<0x0044c980, void>(self->Engine04);
            target = self->Target0c;
            ((EndScene_t)target->vtbl[6])(target);
        }
    }

    if (self->Type64 == 2 || self->Type64 == 3) {
        uint8_t ok = 1;
        if (self->Type64 == 2) {
            self->Levels54 = (uint8_t)levelsArg;
            if (CreateTexture(self, width, height, 1, 1, 0x16, flag, &self->Texture34) >= 0 ||
                CreateTexture(self, width, height, 1, 1, 0x14, flag, &self->Texture34) >= 0 ||
                CreateTexture(self, width, height, 1, 1, 0x15, flag, &self->Texture34) >= 0 ||
                CreateTexture(self, width, height, 1, 1, format, flag, &self->Texture34) >= 0 ||
                CreateTexture(self, width, height, 1, 0, format, flag, &self->Texture34) >= 0) {
                self->Texture34->GetSurfaceLevel(0, &self->Surface38);
                self->Surface38->GetDesc((D3DSURFACE_DESC*)desc);
                if (desc[0] != 0x14 && desc[0] != 0x15 && desc[0] != 0x16) {
                    self->Levels54 = self->Levels54 > 4 ? 4 : self->Levels54;
                }
                self->Surface38->Release();
            } else {
                ok = 0;
            }
        }
        if (self->Type64 == 3) {
            self->Levels54 = 1;
            if (CreateTexture(self, width, height, 1, 1, 0x16, flag, &self->Texture34) < 0 &&
                CreateTexture(self, width, height, 1, 1, 0x14, flag, &self->Texture34) < 0 &&
                CreateTexture(self, width, height, 1, 1, 0x15, flag, &self->Texture34) < 0 &&
                CreateTexture(self, width, height, 1, 1, format, flag, &self->Texture34) < 0 &&
                CreateTexture(self, width, height, 1, 0, format, flag, &self->Texture34) < 0) {
                ok = 0;
            }
        }
        if (!ok) {
            self->Type64 = 1;
        } else {
            self->Texture34->GetSurfaceLevel(0, &self->Surface38);
            self->Surface38->GetDesc((D3DSURFACE_DESC*)desc);
            if (desc[0] == 0x14 || desc[0] == 0x15 || desc[0] == 0x16) {
                self->HasAlpha08 = 1;
            } else {
                self->HasAlpha08 = 0;
            }
            uint32_t width2 = desc[6];
            uint32_t height2 = desc[7];
            self->ViewX3c = 0;
            self->ViewY40 = 0;
            self->ViewMinZ4c = 0;
            self->ViewWidth44 = width2;
            self->ViewHeight48 = height2;
            self->ViewMaxZ50 = 0x3f800000;
            if (gp4::stdcall_<0x005608f2, int>(self->Engine04->Device08, width2, height2, desc[0], 0,
                                               depthFormat, &self->Target30) >= 0) {
                RenderToSurface* target = self->Target30;
                if (((BeginScene_t)target->vtbl[5])(target, self->Surface38, 0) >= 0) {
                    gp4::thiscall_<0x0044c970, void>(self->Engine04);
                    if ((uint8_t)gp4::thiscall_<0x0044ad60, int>(self->Engine04, 0)) {
                        gp4::thiscall_<0x0044cb20, int>(self->Engine04, 0, 0, 1, 0xff, 1.0f, 0);
                        gp4::thiscall_<0x0044c4c0, int>(self->Engine04, 1);
                    }
                    gp4::thiscall_<0x0044c980, void>(self->Engine04);
                    target = self->Target30;
                    ((EndScene_t)target->vtbl[6])(target);
                }
            }
            gp4::thiscall_<0x0044f0a0, int>(self->Engine04->Tracker04, self->Levels54 * 168, 8, 0x144, 0,
                                            &self->VertexBuffer58, STR_HwReflections);
            gp4::thiscall_<0x004afbd0, int>(self);
        }
    }

    self->GridColumnsF4 = 1;
    self->GridRowsF8 = 1;
    gp4::thiscall_<0x0044f0a0, int>(self->Engine04->Tracker04, 0xa8, 0x208, 0x144, 0, &self->GridBufferF0,
                                    STR_HwReflections);
    uint32_t viewport[6];
    self->GridReadyFc = 1;
    gp4::thiscall_<0x0044cb00, int>(engine, viewport);
    gp4::thiscall_<0x004af720, void>(self, viewport);
    return self;
}
GP4_IMPL(0x004af130, CReflectedScene_Constructor,
         "thiscall(ptr[0x140]:bytes, ptr[0x3000]:{4:ptr[0xc00]:{4:ptr[0x20]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb90:ptr[0x40]:u32{=0}, 0xb98:u32{=0xffffffff}}, 8:ptr[16]:com=IDirect3DDevice8}, i32{=0,1,2,2,3,3,4,5}, i32{=1,2,3,4,5}, u32{20,21,22,23}, u32{75,80}) -> u32; gfields={0x00ae6620:u32{=0x40,0x80}, 0x00ae6624:u32{=0x40,0x80}}; comfail=off:IDirect3DTexture8::GetSurfaceLevel+IDirect3DSurface8::GetDesc+IDirect3DDevice8::CreateVertexBuffer+IDirect3DVertexBuffer8::Lock+IDirect3DDevice8::GetDisplayMode+IDirect3DDevice8::GetCreationParameters+IDirect3DDevice8::GetDirect3D+IDirect3DDevice8::GetDeviceCaps; cases=2000; wall=1800")
