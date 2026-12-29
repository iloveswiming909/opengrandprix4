#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TvTexture {
    uint8_t Unknown00[0x38];
    int32_t Handle38;
    uint8_t Unknown3c[0x10];
};
struct TvRenderer {
    uint8_t Unknown00[0x24];
    TvTexture* Textures24;
    uint8_t Unknown28[0x8ec - 0x28];
    uint8_t Flag8ec;
};
struct TvOwner {
    uint8_t Unknown00[4];
    TvRenderer* Renderer04;
};
struct TvOverlay {
    TvOwner* Owner00;
    uint8_t Unknown04[0x20];
    int32_t Texture24;
    int32_t Texture28;
    int32_t Texture2c;
    int32_t Index30;
    int32_t Index34;
    int32_t Index38;
    int32_t Buffer3c;
    int32_t Buffer40;
    int32_t Texture44;
    int32_t Texture48;
    int32_t Texture4c;
    int32_t Index50;
    int32_t Index54;
    int32_t Index58;
    int32_t Buffer5c;
    int32_t Buffer60;
};
#pragma pack(pop)

static_assert(sizeof(TvTexture) == 0x4c, "TvTexture");
static_assert(offsetof(TvOverlay, Buffer60) == 0x60, "Buffer60");

typedef void (__stdcall *DebugString_t)(const char*);

// The vertex-buffer tracker keeps this pointer, so it must be the original string.
#define SOURCE_FILE GP4_ARRAY(const char, 0x0065eebc)  // "HW_TVOVERLAY.CPP"
#define STR_HIGH_RES_PREFIX GP4_ARRAY(const char, 0x0065ee28)  // "hi_"
#define TRACK_NAMES GP4_ARRAY(const char, 0x00645720)  // 0x18 bytes per track, "Melborne2001" first
#define trackIndex GP4_GLOBAL(int32_t, 0x007ad894)
#define DAT_009fa970 GP4_GLOBAL(int32_t, 0x009fa970)
#define DAT_009fb2d4 GP4_GLOBAL(char, 0x009fb2d4)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)

static __forceinline int32_t LoadTexture(TvOverlay* self, const char* name) {
    return gp4::thiscall_<0x00450710, int>(self->Owner00->Renderer04, name, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
}

static __forceinline int32_t TextureHandle(TvOverlay* self, int32_t index) {
    if (index == -1) return 0;
    return self->Owner00->Renderer04->Textures24[index].Handle38;
}

// Creates the TV overlay's vertex and index buffers and loads its textures: the overlay sheet and the two
// dials from maps\resources, then the current track's map, its mask and the buttons from
// maps\resources\trackmaps (the "hi_" version of the map at high resolutions).
// FUNCTION: GP4 0x004be680
uint8_t __fastcall CGP4TVOverlay_CreateResources(TvOverlay* self) {
    self->Texture24 = 0;
    self->Texture28 = 0;
    self->Texture2c = 0;
    self->Index30 = -1;
    self->Index34 = -1;
    self->Index38 = -1;
    self->Buffer3c = 0;
    self->Buffer40 = 0;
    if (gp4::thiscall_<0x0044f0a0, int>(self->Owner00->Renderer04, 0x2a00, 0x208, 0x144, 0, &self->Buffer3c, SOURCE_FILE) < 0) {
        GP4_IAT(DebugString_t, 0x005f0290)("CGP4TVOverlay::CreateResources() - didn't create vertex buffer\r\n");
        return 0;
    }
    if (gp4::thiscall_<0x0044f0a0, int>(self->Owner00->Renderer04, 0xa8, 0x208, 0x144, 0, &self->Buffer40, SOURCE_FILE) < 0) {
        GP4_IAT(DebugString_t, 0x005f0290)("CGP4TVOverlay::CreateResources() - didn't create vertex buffer\r\n");
        return 0;
    }

    uint8_t oldFlag;
    gp4::thiscall_<0x0044f5c0, void>(self->Owner00->Renderer04);
    gp4::thiscall_<0x0044f4f0, void>(self->Owner00->Renderer04, "maps\\resources\\");
    oldFlag = self->Owner00->Renderer04->Flag8ec;
    self->Owner00->Renderer04->Flag8ec = 1;
    self->Index30 = LoadTexture(self, "tvoverlay.tga");
    self->Texture24 = TextureHandle(self, self->Index30);
    self->Index34 = LoadTexture(self, "dial.tga");
    self->Texture28 = TextureHandle(self, self->Index34);
    self->Index38 = LoadTexture(self, "inner_dial.tga");
    self->Texture2c = TextureHandle(self, self->Index38);
    self->Owner00->Renderer04->Flag8ec = oldFlag;
    gp4::thiscall_<0x0044f5e0, void>(self->Owner00->Renderer04);

    self->Texture44 = 0;
    self->Texture48 = 0;
    self->Texture4c = 0;
    self->Index58 = -1;
    self->Index50 = -1;
    self->Index54 = -1;
    self->Buffer5c = 0;
    self->Buffer60 = 0;

    gp4::thiscall_<0x0044f5c0, void>(self->Owner00->Renderer04);
    gp4::thiscall_<0x0044f4f0, void>(self->Owner00->Renderer04, "maps\\resources\\trackmaps\\");
    oldFlag = self->Owner00->Renderer04->Flag8ec;
    self->Owner00->Renderer04->Flag8ec = 1;

    char prefix[4];
    char path[200];
    prefix[0] = DAT_009fb2d4;
    prefix[1] = 0;
    prefix[2] = 0;
    prefix[3] = 0;
    if (DAT_00ae6620 > 0x400 || (DAT_00ae6620 > 0x280 && DAT_009fa970 != 0)) {
        int i = 0;
        char c;
        do {
            c = STR_HIGH_RES_PREFIX[i];
            prefix[i] = c;
            ++i;
        } while (c != 0);
    }
    gp4::cdecl_<0x005db088, int>(path, "%s%s.tga", prefix, TRACK_NAMES + trackIndex * 0x18);

    self->Index50 = LoadTexture(self, path);
    self->Texture44 = TextureHandle(self, self->Index50);
    self->Index54 = LoadTexture(self, "trackmapmask.tga");
    self->Texture48 = TextureHandle(self, self->Index54);
    self->Index58 = LoadTexture(self, "trackmapbuttons.tga");
    self->Texture4c = TextureHandle(self, self->Index58);
    self->Owner00->Renderer04->Flag8ec = oldFlag;
    gp4::thiscall_<0x0044f5e0, void>(self->Owner00->Renderer04);

    if (gp4::thiscall_<0x0044f0a0, int>(self->Owner00->Renderer04, 0xcf0, 0x208, 0x244, 0, &self->Buffer5c, SOURCE_FILE) >= 0) {
        gp4::thiscall_<0x0044f220, int>(self->Owner00->Renderer04, 0x114, 0x208, 0x65, 0, &self->Buffer60, SOURCE_FILE);
    }
    gp4::cdecl_<0x004c5030, void>();
    return 1;
}
GP4_IMPL(0x004be680, CGP4TVOverlay_CreateResources,
    "thiscall(ptr[0x6c]:{*bytes, "
    "0:ptr[8]:{4:ptr[0xbb0]:{4:ptr[0x2ba0]:layout=renderqueue_005f04b8, 8:u32{=0,1,2}, 0x24:ptr[0x4c0]:{0:u32{=0}}@heap, "
    "0x30:u32{=0xffffffff,0}, 0x3c:u32{=16,3}, 0x8ec:u8, 0xb80:u32{=16,1,2}, 0xb84:u32{=2}, 0xb90:ptr[0x200]:{0:u32{=0}}@heap, "
    "0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:u32{=0xffffffff}, 0xb9c:i32{=-1,0,1}}}}) -> u8; "
    "gfields={0x00ae6620:u32{=0x280,0x281,0x320,0x400,0x401}, 0x009fa970:u32{=0,1}, 0x007ad894:u32[0..16], "
    "0x009fb2d4:u8{=0,0x78}, 0x00a678fc:u8{=0,1}}; "
    "files={trackmaps.dat!:text[90..96]{#,#|#.5,-#|-#.25,#}}; wall=2400")
