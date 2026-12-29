#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

const uint32_t kShareByName = 2;           // GetTextureIndex: reuse a loaded texture of the same name
const uint32_t kUseDefault = 0x7fffffff;
const uint32_t kFormatX8R8G8B8 = 0x16;
const uint32_t kUsageDynamicWriteOnly = 0x208;
const uint32_t kLockDiscard = 0x2000;
const int32_t kMaxCars = 22;

#pragma pack(push, 1)
struct RenderEngine_0048e0b0 {
    uint8_t Unknown00[4];
    void* Manager04;                       // textures, materials and vertex buffers
    uint8_t Unknown08[0x550];
    uint8_t BlurTexturesPerPass558;
    uint8_t Unknown559[0x25cb];
    uint32_t ScreenWidth2b24;
    uint32_t ScreenHeight2b28;
};

struct ShadowPage_0048e0b0 {               // one render target shared by several car shadows
    int32_t Texture00;
    int32_t BlurTexture04;
    int32_t Width08;
    int32_t Height0c;
    uint8_t Columns10;
    uint8_t Rows11;
    uint8_t Unknown12[2];
};

struct CarShadow_0048e0b0 {
    int32_t Texture00;
    int32_t BlurTexture04;
    int32_t Width08;
    int32_t Height0c;
    uint8_t Unknown10[4];
    float TextureMatrix14[16];
    int32_t Column54;
    int32_t Row58;
    int32_t Left5c;
    int32_t Top60;
    int32_t Right64;
    int32_t Bottom68;
    uint8_t Unknown6c[8];
    uint8_t Unknown74;
    uint8_t Unknown75[3];
    float Unknown78[3];
    uint8_t Unknown84[0x10];
    uint32_t Unknown94;
    uint32_t Unknown98;
    uint32_t Unknown9c;
    uint32_t Unknowna0;
    uint8_t Unknowna4[4];
};

struct ScreenVertex_0048e0b0 {
    float X, Y, Z, Rhw;
    uint32_t Color;
};

struct CarDynamicTexture_0048e0b0 {
    uint32_t Vtable00;
    uint8_t Unknown04[8];
    RenderEngine_0048e0b0* Engine0c;
    uint32_t Material10;
    uint32_t Unknown14;
    void* RenderTextures18;
    uint8_t Unknown1c[0x478];
    int32_t PageCount494;
    int32_t ShadowCount498;
    uint8_t Unknown49c[4];
    uint32_t Unknown4a0;
    int32_t WantedTextures4a4;
    int32_t CreatedTextures4a8;
    uint8_t Unknown4ac[0x28];
    IDirect3DVertexBuffer8* BlurVertices4d4;
    uint32_t BlurSamples4d8;
    uint32_t WantedPages4dc;
    ShadowPage_0048e0b0 Pages4e0[kMaxCars];
    CarShadow_0048e0b0 Shadows698[kMaxCars];
    int32_t Unknown1508[kMaxCars];
    int32_t Textures1560[kMaxCars];
    uint32_t TextureSize15b8;
    uint32_t ShadowSize15bc;
    IDirect3DVertexBuffer8* ShadowVertices15c0;
    uint8_t Unknown15c4[4];
    int32_t ShadowUnderD15c8;
    int32_t ShadowUnder15cc;
    int32_t ShadowOverD15d0;
    uint8_t Unknown15d4[0x20];
    uint32_t Unknown15f4;
    uint32_t Unknown15f8;
    uint8_t Unknown15fc[0xc18];
    uint32_t Unknown2214;
    uint8_t Unknown2218[0x690c];
    uint32_t RectCount8b24;
    uint8_t Unknown8b28[4];
    int32_t CarShadowTexture8b2c;
    int32_t BlurShadowTexture8b30;
    IDirect3DVertexBuffer8* Vertices8b34;
    uint8_t Unknown8b38[0xe10];
    uint32_t Unknown9948;
    uint8_t Unknown994c[0x74];
    ScreenVertex_0048e0b0* Cursor99c0;
    IDirect3DVertexBuffer8* ScreenQuad99c4;
};

struct MaterialDesc_0048e0b0 {
    uint32_t Unknown00;
    float Zero04[3];
    uint32_t Unknown10;
    float One14[3];
    uint32_t Unknown20;
    float One24[3];
    uint32_t Unknown30;
    float Zero34[3];
    uint32_t Unknown40;
    float Zero44;
    uint32_t Sources48;
    uint32_t Sources4c;
    uint8_t Flag50;
    uint8_t Unknown51[3];
};
#pragma pack(pop)
static_assert(sizeof(ShadowPage_0048e0b0) == 0x14, "page stride");
static_assert(sizeof(CarShadow_0048e0b0) == 0xa8, "shadow stride");
static_assert(sizeof(MaterialDesc_0048e0b0) == 0x54, "material size");
static_assert(sizeof(CarDynamicTexture_0048e0b0) == 0x99c8, "object size");

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f09bc GP4_GLOBAL(float, 0x005f09bc)
#define DAT_005f09c0 GP4_GLOBAL(double, 0x005f09c0)
#define DAT_006450a0 GP4_GLOBAL(float, 0x006450a0)
#define DAT_009fa984 GP4_GLOBAL(uint32_t, 0x009fa984)
#define DAT_00a4db38 GP4_GLOBAL(uint32_t, 0x00a4db38)
#define DAT_00a4db40 GP4_ARRAY(uint32_t, 0x00a4db40)
#define DAT_00a4db84 GP4_GLOBAL(uint32_t, 0x00a4db84)
#define DAT_00a4db88 GP4_GLOBAL(uint32_t, 0x00a4db88)
#define DAT_00a4dbd4 GP4_GLOBAL(uint32_t, 0x00a4dbd4)
#define DAT_00a4dbd8 GP4_GLOBAL(uint32_t, 0x00a4dbd8)
#define DAT_00a4dbdc GP4_GLOBAL(uint32_t, 0x00a4dbdc)
#define DAT_00a4dbe0 GP4_GLOBAL(uint32_t, 0x00a4dbe0)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define DAT_00a66428 GP4_GLOBAL(uint32_t, 0x00a66428)
#define DAT_00a6642c GP4_GLOBAL(uint32_t, 0x00a6642c)
#define DAT_00a66430 GP4_GLOBAL(uint32_t, 0x00a66430)
#define DAT_00a66438 GP4_GLOBAL(uint32_t, 0x00a66438)
#define DAT_00a66468 GP4_GLOBAL(uint32_t, 0x00a66468)
#define DAT_00a6646c GP4_GLOBAL(uint32_t, 0x00a6646c)
#define DAT_00a66564 GP4_GLOBAL(uint32_t, 0x00a66564)
#define DAT_00a66660 GP4_GLOBAL(uint32_t, 0x00a66660)

#define SOURCE_FILE GP4_ARRAY(const char, 0x00645440)      // "HW_CARDYNAMICTEXTURE.CPP"

static int32_t Truncate(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static gp4::x87::Ext Power(const gp4::x87::Ext& base, double exponent) {
    gp4::Regs c = {};
    c.st_in = 2;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext(exponent));
    gp4::x87::set_in_st(c, 1, base);
    c.st_out = 1;
    gp4::call_regs(0x005dbcd0, c);
    return gp4::x87::out_st(c, 0);
}

static gp4::x87::Ext FromUnsigned(uint32_t value) {
    return gp4::x87::ext_i64(static_cast<int64_t>(value));
}

static void DebugString(const char* text) { GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text); }

static int32_t LoadTexture(void* manager, const char* name) {
    return gp4::thiscall_<0x00450710, int32_t>(manager, name, kShareByName, kUseDefault, kUseDefault, 0, 0, 0);
}

static int32_t CreateVertices(CarDynamicTexture_0048e0b0* self, uint32_t bytes, uint32_t usage, uint32_t fvf,
                              IDirect3DVertexBuffer8** out) {
    return gp4::thiscall_<0x0044f0a0, int32_t>(self->Engine0c->Manager04, bytes, usage, fvf, 0, out, SOURCE_FILE);
}

static int32_t CreateRenderTexture(CarDynamicTexture_0048e0b0* self, uint32_t size) {
    return gp4::thiscall_<0x0045e2d0, int32_t>(self->RenderTextures18, size, size, kFormatX8R8G8B8, 0, 0);
}

static void LoadCarShadowTextures(CarDynamicTexture_0048e0b0* self, void* manager, char* name) {
    self->BlurSamples4d8 = DAT_00a6646c;
    self->CarShadowTexture8b2c = -1;
    self->BlurShadowTexture8b30 = -1;
    gp4::thiscall_<0x0044f5c0, void>(manager);
    gp4::thiscall_<0x0044f4f0, void>(manager, GP4_ARRAY(const char, 0x00644ef8));            // ".\cars\"
    self->CarShadowTexture8b2c = LoadTexture(manager, GP4_ARRAY(const char, 0x00645478));
    gp4::thiscall_<0x0044f5e0, void>(manager);

    if (self->BlurShadowTexture8b30 == -1 && self->BlurSamples4d8 != 0) {
        const int32_t samples = static_cast<int32_t>(self->BlurSamples4d8);
        int32_t textureSamples;
        if (samples >= 16) textureSamples = 16;
        else if (samples >= 12) textureSamples = 12;
        else if (samples >= 9) textureSamples = 9;
        else if (samples >= 6) textureSamples = 6;
        else textureSamples = samples >= 4 ? 4 : 2;
        gp4::thiscall_<0x0044f5c0, void>(manager);
        gp4::thiscall_<0x0044f4f0, void>(manager, GP4_ARRAY(const char, 0x00644ef8));
        gp4::cdecl_<0x005db088, int>(name, GP4_ARRAY(const char, 0x0064545c), textureSamples);
        self->BlurShadowTexture8b30 = LoadTexture(manager, name);
        gp4::thiscall_<0x0044f5e0, void>(manager);
    }
}

static uint32_t AddMaterial(void* manager, MaterialDesc_0048e0b0& material) {
    // As in the original, +0x00, +0x10, +0x20, +0x30, +0x40 and +0x51..0x53 are never set; the material bin
    // copies them as they are.
    material.Sources48 = 0x01010101;
    material.Sources4c = 0x01010101;
    material.Flag50 = 0;
    for (int i = 0; i < 3; i++) {
        material.Zero04[i] = 0.0f;
        material.One14[i] = 1.0f;
        material.One24[i] = 1.0f;
        material.Zero34[i] = 0.0f;
    }
    material.Zero44 = 0.0f;
    return gp4::thiscall_<0x00450b20, uint32_t>(manager, &material, 0);
}

// Creates the pages the car shadows are drawn into and gives each shadow its cell of a page.
static void CreateShadowPages(CarDynamicTexture_0048e0b0* self) {
    using namespace gp4::x87;
    uint32_t size;
    if (DAT_00a66438 != 0) {
        const uint32_t width = self->Engine0c->ScreenWidth2b24;
        const uint32_t height = self->Engine0c->ScreenHeight2b28;
        const uint32_t smaller = width < height ? width : height;
        if (smaller >= 0x400) size = 0x400;
        else size = smaller < 0x200 ? 0x100 : 0x200;
    } else {
        size = self->ShadowSize15bc;
    }

    uint32_t shadowsPerPage = static_cast<uint32_t>(
        Truncate(Power(FromUnsigned(size) / ext_i32(static_cast<int32_t>(self->ShadowSize15bc)), DAT_005f09c0)));
    while (self->ShadowCount498 <= static_cast<int32_t>(shadowsPerPage) / 4) {
        shadowsPerPage >>= 2;
        size >>= 1;
    }
    const uint32_t pages = (self->ShadowCount498 + shadowsPerPage - 1) / shadowsPerPage;
    self->PageCount494 = 0;
    self->ShadowCount498 = 0;
    self->WantedPages4dc = pages;

    if (DAT_00a66468 == 3 && self->BlurSamples4d8 != 0) {
        for (uint32_t i = 0; i < pages; i++) {
            const uint32_t blurSize = static_cast<uint32_t>(Truncate(FromUnsigned(size) * ext_f32(DAT_006450a0)));
            const int32_t texture = CreateRenderTexture(self, blurSize);
            self->Pages4e0[i].BlurTexture04 = texture;
            if (texture == -1) {
                DebugString(GP4_ARRAY(const char, 0x006453b0));    // "FAILED TO CREATE RENDERTARGETS FOR BLURRING..."
                self->BlurSamples4d8 = 0;
                size = DAT_00a6642c;
                self->ShadowSize15bc = size;
                break;
            }
            gp4::thiscall_<0x0045e790, void>(self->RenderTextures18, texture, &DAT_00a4db88, &DAT_00a4db84);
        }
    }

    for (uint32_t i = 0; i < pages; i++) {
        ShadowPage_0048e0b0* page = &self->Pages4e0[i];
        const int32_t texture = CreateRenderTexture(self, size);
        page->Texture00 = texture;
        if (texture != -1) {
            gp4::thiscall_<0x0045e790, void>(self->RenderTextures18, texture, &page->Width08, &page->Height0c);
            const uint8_t cells = static_cast<uint8_t>(Truncate(fsqrt(FromUnsigned(shadowsPerPage))));
            page->Rows11 = cells;
            page->Columns10 = cells;
            self->PageCount494++;
            self->ShadowCount498 += static_cast<int32_t>(shadowsPerPage);
        }
    }

    CarShadow_0048e0b0* shadow = self->Shadows698;
    for (int32_t i = 0; i < self->ShadowCount498; i++, shadow++) {
        const uint32_t pageIndex = static_cast<uint32_t>(i) / shadowsPerPage;
        const ShadowPage_0048e0b0* page = &self->Pages4e0[pageIndex];
        // The original subtracts the page number, not the page's first shadow.
        const int32_t cell = i - static_cast<int32_t>(pageIndex);
        shadow->Texture00 = page->Texture00;
        shadow->BlurTexture04 = page->BlurTexture04;
        shadow->Row58 = cell / page->Columns10;
        shadow->Column54 = cell - page->Columns10 * shadow->Row58;
        shadow->Width08 = page->Width08 / page->Columns10;
        shadow->Height0c = page->Height0c / page->Rows11;

        float scaling[16];
        float translation[16];
        const float scaleX = narrow_f32(ext_i32(shadow->Width08) * ext_f32(DAT_005f09bc));
        const float scaleZ = narrow_f32(ext_i32(shadow->Height0c) * ext_f32(DAT_005f09bc));
        gp4::stdcall_<0x0055ccbb, void*>(scaling, scaleX, 1.0f, scaleZ);
        const float centreX = narrow_f32(ext_i32(shadow->Width08) * ext_f32(DAT_005f0424));
        const float centreZ = narrow_f32(ext_i32(shadow->Height0c) * ext_f32(DAT_005f0424));
        gp4::stdcall_<0x0055cd4b, void*>(translation, centreX, 0.0f, centreZ);
        gp4::stdcall_<0x0055c3ee, void*>(shadow->TextureMatrix14, scaling, translation);

        shadow->Left5c = shadow->Column54 * shadow->Width08;
        shadow->Top60 = shadow->Row58 * shadow->Width08;
        shadow->Right64 = shadow->Width08 + shadow->Left5c;
        shadow->Bottom68 = shadow->Height0c + shadow->Top60;
        const float left = narrow_f32(FromUnsigned(static_cast<uint32_t>(shadow->Left5c)));
        const float top = narrow_f32(FromUnsigned(static_cast<uint32_t>(shadow->Top60)));
        gp4::stdcall_<0x0055cd4b, void*>(translation, left, 0.0f, top);
        gp4::stdcall_<0x0055c3ee, void*>(shadow->TextureMatrix14, shadow->TextureMatrix14, translation);

        shadow->Unknown74 = 0;
        shadow->Unknown9c = 0;
        shadow->Unknowna0 = 0xffffffff;
        shadow->Unknown78[0] = 0.0f;
        shadow->Unknown78[1] = 0.0f;
        shadow->Unknown78[2] = 0.0f;
        shadow->Unknown98 = 0;
        shadow->Unknown94 = 0;
    }
}

// Splits the blur samples into passes of at most as many textures as the device takes and builds their vertices.
static void CreateBlurVertices(CarDynamicTexture_0048e0b0* self) {
    uint32_t remaining = self->BlurSamples4d8;
    uint32_t passes = 0;
    uint32_t largestPass = 0;
    DAT_00a4dbd8 = self->Engine0c->BlurTexturesPerPass558;
    while (remaining != 0) {
        uint32_t samples = DAT_00a4dbd8;
        if (remaining < samples) samples = remaining;
        remaining -= samples;
        DAT_00a4db40[passes] = samples;
        if (largestPass <= samples) largestPass = samples;
        passes++;
    }
    DAT_00a4dbdc = passes;
    DAT_00a4dbe0 = largestPass;

    DAT_00a4db38 = (largestPass << 8) | 4;                 // XYZRHW and one texture coordinate per sample
    DAT_00a4dbd4 = gp4::stdcall_<0x00560b5a, uint32_t>(DAT_00a4db38);
    const int32_t hr = CreateVertices(self, DAT_00a4dbd4 * DAT_00a4dbdc * 6, kUsageDynamicWriteOnly, DAT_00a4db38,
                                      &self->BlurVertices4d4);
    if (self->BlurVertices4d4 == nullptr)
        DebugString(gp4::stdcall_<0x005a49c6, const char*>(hr));
    gp4::thiscall_<0x004931c0, int32_t>(self, 1.0f);
}

static void PutScreenVertex(CarDynamicTexture_0048e0b0* self, float x, float y) {
    ScreenVertex_0048e0b0* vertex = self->Cursor99c0;
    vertex->X = x;
    vertex->Y = y;
    vertex->Z = 0.0f;
    vertex->Rhw = 1.0f;
    vertex->Color = 0xffffffff;
    self->Cursor99c0 = vertex + 1;
}

static void CreateScreenQuad(CarDynamicTexture_0048e0b0* self) {
    using namespace gp4::x87;
    if (CreateVertices(self, 6 * sizeof(ScreenVertex_0048e0b0), kUsageDynamicWriteOnly, 0,
                       &self->ScreenQuad99c4) < 0) {
        DebugString(GP4_ARRAY(const char, 0x00645360));    // "CCarDynamicTexture::CreateVertexBuffer() - didn't..."
        self->ScreenQuad99c4 = nullptr;
    }
    self->ScreenQuad99c4->Lock(0, 0, reinterpret_cast<uint8_t**>(&self->Cursor99c0), kLockDiscard);
    const float width = narrow_f32(FromUnsigned(DAT_00a532bc));
    const float height = narrow_f32(FromUnsigned(DAT_00a532c0));
    PutScreenVertex(self, 0.0f, height);
    PutScreenVertex(self, 0.0f, 0.0f);
    PutScreenVertex(self, width, height);
    PutScreenVertex(self, width, 0.0f);
    PutScreenVertex(self, width, height);
    PutScreenVertex(self, 0.0f, 0.0f);
    self->ScreenQuad99c4->Unlock();
}

// Constructor of the dynamic car textures: loads the car shadow textures, creates the shadow render targets with
// one cell per car, the car textures and the vertex buffers used to draw and blur them.
// The spec stores the shadow textures under their full paths, so none is read from a file, and vertex buffer
// creation and locking never fail: the original prints its message and then uses the null buffer.
// FUNCTION: GP4 0x0048e0b0
int32_t __fastcall CCarDynamicTexture_CreateVertexBuffer(
    CarDynamicTexture_0048e0b0* self, void* /*edx*/, RenderEngine_0048e0b0* engine, void* renderTextures,
    uint32_t arg2, uint32_t arg3, uint32_t arg4, int32_t shadowCount, int32_t textureCount) {
    // Both belong to this frame, as in the original: no callee writes over the fields of `material` left unset.
    MaterialDesc_0048e0b0 material;
    char blurTextureName[64];

    uint8_t* corners = reinterpret_cast<uint8_t*>(self) + 0x240c;
    for (int i = 0; i < 20; i++) {
        gp4::stdcall_<0x00446870, void>(corners - 0x1e0, 12, 40, 0x0048ec00);
        gp4::stdcall_<0x00446870, void>(corners, 12, 40, 0x0048ec00);
        corners += 0x540;
    }

    self->Unknown14 = arg2;
    self->RenderTextures18 = renderTextures;
    self->Vtable00 = 0x005f09c8;
    self->Engine0c = engine;
    self->Unknown15f8 = arg3;
    self->Unknown15f4 = arg4;
    void* manager = engine->Manager04;
    LoadCarShadowTextures(self, manager, blurTextureName);

    self->ShadowSize15bc = 0;
    self->TextureSize15b8 = DAT_00a66428;
    if (DAT_00a66468 == 2)
        self->ShadowSize15bc = 0x80;
    else if (DAT_00a66468 == 3)
        self->ShadowSize15bc = self->BlurSamples4d8 != 0 ? DAT_00a66430 : DAT_00a6642c;

    self->Material10 = AddMaterial(self->Engine0c->Manager04, material);
    self->Vertices8b34 = nullptr;
    self->Unknown2214 = 0;
    self->ShadowCount498 = shadowCount;
    self->WantedTextures4a4 = textureCount;
    self->CreatedTextures4a8 = 0;
    CreateVertices(self, 0x14000, kUsageDynamicWriteOnly, 0x102, &self->Vertices8b34);
    self->Unknown9948 = 0;

    gp4::thiscall_<0x0044f5c0, void>(manager);
    gp4::thiscall_<0x0044f4f0, void>(manager, GP4_ARRAY(const char, 0x00644eb0));            // "cars\"
    self->ShadowUnder15cc = LoadTexture(manager, GP4_ARRAY(const char, 0x0064542c));
    self->ShadowUnderD15c8 = LoadTexture(manager, GP4_ARRAY(const char, 0x00645418));
    self->ShadowOverD15d0 = LoadTexture(manager, GP4_ARRAY(const char, 0x00645404));
    self->Unknown4a0 = 0xffffffff;

    if (DAT_00a66468 == 2 || DAT_00a66468 == 3)
        CreateShadowPages(self);
    else
        self->ShadowCount498 = 0;

    self->BlurVertices4d4 = nullptr;
    if (DAT_00a66468 == 3 && self->BlurSamples4d8 != 0)
        CreateBlurVertices(self);
    else
        self->BlurVertices4d4 = nullptr;

    for (int32_t i = 0; i < self->WantedTextures4a4; i++) {
        const int32_t texture = CreateRenderTexture(self, self->TextureSize15b8);
        self->Textures1560[i] = texture;
        if (texture != -1)
            self->CreatedTextures4a8++;
        else
            self->Unknown1508[i] = -1;
    }
    gp4::thiscall_<0x0044f5e0, void>(manager);

    gp4::thiscall_<0x0048ef70, void>(self);
    self->ShadowVertices15c0 = nullptr;
    if (DAT_00a66468 == 2 || DAT_00a66564 == 2 || DAT_00a66660 == 2)
        CreateVertices(self, self->RectCount8b24 * self->ShadowCount498 * 0xa8, kUsageDynamicWriteOnly, 0x144,
                       &self->ShadowVertices15c0);

    self->ScreenQuad99c4 = nullptr;
    if (DAT_009fa984 == 0)
        CreateScreenQuad(self);
    return reinterpret_cast<int32_t>(self);
}
// The names of the texture table: "\cars\", "\GP4\cars\" and "\Games\cars\" (the current directories of the model)
// + carshadowtexture.tga, carshadowtexture_B{16,12,9,6,4,2}.tga, shadow_under.tga, shadow_underD.tga, shadow_overD.tga
GP4_IMPL(0x0048e0b0, CCarDynamicTexture_CreateVertexBuffer,
         "thiscall(ptr[0x9a00]:bytes, "
         "ptr[0x2b40]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 8:u32{=30}, 0xc:u32{=0,1,2}, "
         "0x18:u32{=0,8}, 0x24:ptr[0x1300]:{0*30/0x4c:u32{=1,2,3}, "
         "0x004:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x61635c73}, 8:u32{=0x61687372}, 0xc:u32{=0x74776f64}, 0x10:u32{=0x75747865}, 0x14:u32{=0x742e6572}, 0x18:u32{=0x6167}}, "
         "0x050:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x61635c73}, 8:u32{=0x61687372}, 0xc:u32{=0x74776f64}, 0x10:u32{=0x75747865}, 0x14:u32{=0x425f6572}, 0x18:u32{=0x742e3631}, 0x1c:u32{=0x6167}}, "
         "0x09c:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x61635c73}, 8:u32{=0x61687372}, 0xc:u32{=0x74776f64}, 0x10:u32{=0x75747865}, 0x14:u32{=0x425f6572}, 0x18:u32{=0x742e3231}, 0x1c:u32{=0x6167}}, "
         "0x0e8:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x61635c73}, 8:u32{=0x61687372}, 0xc:u32{=0x74776f64}, 0x10:u32{=0x75747865}, 0x14:u32{=0x425f6572}, 0x18:u32{=0x67742e39}, 0x1c:u32{=0x61}}, "
         "0x134:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x61635c73}, 8:u32{=0x61687372}, 0xc:u32{=0x74776f64}, 0x10:u32{=0x75747865}, 0x14:u32{=0x425f6572}, 0x18:u32{=0x67742e36}, 0x1c:u32{=0x61}}, "
         "0x180:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x61635c73}, 8:u32{=0x61687372}, 0xc:u32{=0x74776f64}, 0x10:u32{=0x75747865}, 0x14:u32{=0x425f6572}, 0x18:u32{=0x67742e34}, 0x1c:u32{=0x61}}, "
         "0x1cc:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x61635c73}, 8:u32{=0x61687372}, 0xc:u32{=0x74776f64}, 0x10:u32{=0x75747865}, 0x14:u32{=0x425f6572}, 0x18:u32{=0x67742e32}, 0x1c:u32{=0x61}}, "
         "0x218:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x68735c73}, 8:u32{=0x776f6461}, 0xc:u32{=0x646e755f}, 0x10:u32{=0x742e7265}, 0x14:u32{=0x6167}}, "
         "0x264:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x68735c73}, 8:u32{=0x776f6461}, 0xc:u32{=0x646e755f}, 0x10:u32{=0x2e447265}, 0x14:u32{=0x616774}}, "
         "0x2b0:ptr[0x30]:{0:u32{=0x7261635c}, 4:u32{=0x68735c73}, 8:u32{=0x776f6461}, 0xc:u32{=0x65766f5f}, 0x10:u32{=0x742e4472}, 0x14:u32{=0x6167}}, "
         "0x2fc:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x61635c73}, 0xc:u32{=0x61687372}, 0x10:u32{=0x74776f64}, 0x14:u32{=0x75747865}, 0x18:u32{=0x742e6572}, 0x1c:u32{=0x6167}}, "
         "0x348:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x61635c73}, 0xc:u32{=0x61687372}, 0x10:u32{=0x74776f64}, 0x14:u32{=0x75747865}, 0x18:u32{=0x425f6572}, 0x1c:u32{=0x742e3631}, 0x20:u32{=0x6167}}, "
         "0x394:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x61635c73}, 0xc:u32{=0x61687372}, 0x10:u32{=0x74776f64}, 0x14:u32{=0x75747865}, 0x18:u32{=0x425f6572}, 0x1c:u32{=0x742e3231}, 0x20:u32{=0x6167}}, "
         "0x3e0:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x61635c73}, 0xc:u32{=0x61687372}, 0x10:u32{=0x74776f64}, 0x14:u32{=0x75747865}, 0x18:u32{=0x425f6572}, 0x1c:u32{=0x67742e39}, 0x20:u32{=0x61}}, "
         "0x42c:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x61635c73}, 0xc:u32{=0x61687372}, 0x10:u32{=0x74776f64}, 0x14:u32{=0x75747865}, 0x18:u32{=0x425f6572}, 0x1c:u32{=0x67742e36}, 0x20:u32{=0x61}}, "
         "0x478:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x61635c73}, 0xc:u32{=0x61687372}, 0x10:u32{=0x74776f64}, 0x14:u32{=0x75747865}, 0x18:u32{=0x425f6572}, 0x1c:u32{=0x67742e34}, 0x20:u32{=0x61}}, "
         "0x4c4:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x61635c73}, 0xc:u32{=0x61687372}, 0x10:u32{=0x74776f64}, 0x14:u32{=0x75747865}, 0x18:u32{=0x425f6572}, 0x1c:u32{=0x67742e32}, 0x20:u32{=0x61}}, "
         "0x510:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x68735c73}, 0xc:u32{=0x776f6461}, 0x10:u32{=0x646e755f}, 0x14:u32{=0x742e7265}, 0x18:u32{=0x6167}}, "
         "0x55c:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x68735c73}, 0xc:u32{=0x776f6461}, 0x10:u32{=0x646e755f}, 0x14:u32{=0x2e447265}, 0x18:u32{=0x616774}}, "
         "0x5a8:ptr[0x30]:{0:u32{=0x3450475c}, 4:u32{=0x7261635c}, 8:u32{=0x68735c73}, 0xc:u32{=0x776f6461}, 0x10:u32{=0x65766f5f}, 0x14:u32{=0x742e4472}, 0x18:u32{=0x6167}}, "
         "0x5f4:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x73726163}, 0x10:u32{=0x6f646168}, 0x14:u32{=0x78657477}, 0x18:u32{=0x65727574}, 0x1c:u32{=0x6167742e}}, "
         "0x640:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x73726163}, 0x10:u32{=0x6f646168}, 0x14:u32{=0x78657477}, 0x18:u32{=0x65727574}, 0x1c:u32{=0x3631425f}, 0x20:u32{=0x6167742e}}, "
         "0x68c:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x73726163}, 0x10:u32{=0x6f646168}, 0x14:u32{=0x78657477}, 0x18:u32{=0x65727574}, 0x1c:u32{=0x3231425f}, 0x20:u32{=0x6167742e}}, "
         "0x6d8:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x73726163}, 0x10:u32{=0x6f646168}, 0x14:u32{=0x78657477}, 0x18:u32{=0x65727574}, 0x1c:u32{=0x2e39425f}, 0x20:u32{=0x616774}}, "
         "0x724:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x73726163}, 0x10:u32{=0x6f646168}, 0x14:u32{=0x78657477}, 0x18:u32{=0x65727574}, 0x1c:u32{=0x2e36425f}, 0x20:u32{=0x616774}}, "
         "0x770:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x73726163}, 0x10:u32{=0x6f646168}, 0x14:u32{=0x78657477}, 0x18:u32{=0x65727574}, 0x1c:u32{=0x2e34425f}, 0x20:u32{=0x616774}}, "
         "0x7bc:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x73726163}, 0x10:u32{=0x6f646168}, 0x14:u32{=0x78657477}, 0x18:u32{=0x65727574}, 0x1c:u32{=0x2e32425f}, 0x20:u32{=0x616774}}, "
         "0x808:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x64616873}, 0x10:u32{=0x755f776f}, 0x14:u32{=0x7265646e}, 0x18:u32{=0x6167742e}}, "
         "0x854:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x64616873}, 0x10:u32{=0x755f776f}, 0x14:u32{=0x7265646e}, 0x18:u32{=0x67742e44}, 0x1c:u32{=0x61}}, "
         "0x8a0:ptr[0x30]:{0:u32{=0x6d61475c}, 4:u32{=0x635c7365}, 8:u32{=0x5c737261}, 0xc:u32{=0x64616873}, 0x10:u32{=0x6f5f776f}, 0x14:u32{=0x44726576}, 0x18:u32{=0x6167742e}}}, "
         "0x28:ptr[0x300]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff,0xffffffff,0}, 0x3c:u32{=64}, 0x40:u32{=2,8}, "
         "0x14b*8/1:u8{=0,0x41,0x42,0x5c,0x2e}, 0x14b:u8{=0,0x41,0x42}, "
         "0xb80:u32{=1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}, "
         "0x558:u8{=2,3,4,8}, 0x2b24:u32{=0x100,0x1ff,0x200,0x280,0x400,0x500}, 0x2b28:u32{=0x180,0x200,0x300,0x400,0x480}}, "
         "ptr[0x118]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x24c8]:{4:ptr[0x30]:{0x24:ptr[0x98]:{0x44:u32{=0}}}, 8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32{=0,1}, 0x20:u8{=0,1}, 0x24:ptr[0x1300]:{0:u32{=1}}@heap, 0x30:u32{=0xffffffff}, 0x3c:u32{=64}, 0x8ec:u8{=0,1}, 0x8f0:u32{=0xffffffff}, 0x8f4:u32{=0xffffffff}}}, "
         "8:u32{=0}, 0xc:u32{=0}, 0x10:u32{=0}, 0x14:u32{=0}, 0x104:u8{=0,1}, 0x108:u32{=32}, 0x10c:u32{=0,4,8,16,32}, 0x110:ptr[0x2000]:{0*32/1:u8{=0,0,0,1}}}, "
         "i32, i32, i32, i32[1..22], i32[0..22]) -> i32; "
         "gfields={0x009fa984:u32{=0,1}, 0x00a532bc:u32{=640,1024,0xffffff81}, 0x00a532c0:u32{=480,768,0x80000001}, "
         "0x00a66428:u32{=0x20,0x40,0x80}, 0x00a6642c:u32{=0x40,0x60,0x80,0x100}, 0x00a66430:u32{=0x40,0x80,0x100}, 0x00a66438:u32{=0,1}, "
         "0x00a66468:u32{=0,1,2,3,3,3}, 0x00a6646c:u32{=0,1,2,4,5,6,9,12,16,20}, 0x00a66564:u32{=0,2}, 0x00a66660:u32{=0,2}}; comfail=off; wall=1500")
