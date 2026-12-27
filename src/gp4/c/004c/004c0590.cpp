#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f04b8.h>

#define SCREEN_WIDTH GP4_GLOBAL(uint32_t, 0x00a532bc)
#define SCREEN_HEIGHT GP4_GLOBAL(uint32_t, 0x00a532c0)
#define TEXT_RATIO_NUM GP4_GLOBAL(uint32_t, 0x00ae6620)
#define TEXT_RATIO_DEN GP4_GLOBAL(uint32_t, 0x00ae6624)
#define DAT_00a678ac GP4_GLOBAL(float, 0x00a678ac)
// A layout constant (fraction of the screen) loaded onto the x87 stack.
#define FRACTION(address) gp4::x87::ext_f32(GP4_GLOBAL(float, address))

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

const int32_t kNoCar = 99999;
const int32_t kNoTime = 0x20000000;
const int32_t kVertexStride = 0x1c;
const uint32_t kWhite = 0xffffff;
const uint32_t kYellow = 0xffff00;
const uint32_t kTeamColour = 0xaf0e0;

#pragma pack(push, 1)
struct CarModel_004c0590 {
    uint8_t Unknown00[0x28];
    const char* Name28;
};
struct SpriteUv_004c0590 {
    float Uv[8];
};
// One car's overlay data, 0x98 bytes.
struct Entry_004c0590 {
    int32_t Time00;
    int32_t Gap04;
    uint8_t Unknown08[8];
    int32_t Gap10;
    int32_t Position;      // +0x14, 0-based
    int32_t CarNumber;     // +0x18, 1-based
    int32_t TyreType;      // +0x1c
    int32_t Count20;
    wchar_t DriverName[14];  // +0x24
    wchar_t TeamName[14];    // +0x40
    int32_t Time5c;
    uint8_t Unknown60[8];
    double Speed;          // +0x68
    uint8_t Unknown70[8];
    int32_t Time78;
    int32_t Time7c;
    uint8_t Unknown80[4];
    int32_t Time84;
    uint8_t Unknown88[4];
    int32_t Time8c;
    uint8_t Unknown90[8];
};
struct Overlay_004c0590 {
    Class_005f04b8* Engine;
    void* FontMgr;
    int32_t Page;                          // +0x08
    int32_t Car;                           // +0x0c
    uint8_t Unknown10[4];
    int32_t SplitCar;                      // +0x14
    int32_t SplitTimes[2];                 // +0x18
    uint8_t Unknown20[0x1c];
    IDirect3DVertexBuffer8* SpriteBuffer;  // +0x3c
    IDirect3DVertexBuffer8* BackgroundBuffer;
    uint8_t Unknown44[0x20];
    uint8_t* Cursor;                       // +0x64
    float Aspect;                          // +0x68
    uint8_t Unknown6c[4];
    Entry_004c0590 Entries[22];            // +0x70
    int32_t CarAtPosition[22];             // +0xd80
    int32_t StandingsCar[22];              // +0xdd8
    uint8_t Unknowne30[4];
    uint32_t SavedState89;                 // +0xe34
    uint32_t SavedStage11;
    uint32_t SavedStage10;
    uint8_t Unknowne40[8];
    int32_t Triangles;                     // +0xe48
    uint8_t Unknowne4c[4];
    SpriteUv_004c0590 GapUv[2];            // +0xe50
    SpriteUv_004c0590 PositionUv[24];      // +0xe90
    SpriteUv_004c0590 CarNumberUv[24];     // +0x1190
    SpriteUv_004c0590 TyreUv[2];           // +0x1490
    uint8_t Unknown14d0[0x1a10 - 0x14d0];
    SpriteUv_004c0590 Uv1a10;
    uint8_t Unknown1a30[0x1b1c - 0x1a30];
    const wchar_t* Text1b1c;
    uint8_t Unknown1b20[8];
    const wchar_t* SplitCaptions[2];       // +0x1b28
    const wchar_t* Text1b30;
    const wchar_t* Text1b34;
};
#pragma pack(pop)
static_assert(sizeof(Entry_004c0590) == 0x98, "overlay entry size");
static_assert(sizeof(Overlay_004c0590) == 0x1b38, "overlay size");

static __forceinline Ext Width() {
    return ext_i64(static_cast<int64_t>(static_cast<uint64_t>(SCREEN_WIDTH)));
}
static __forceinline Ext Height() {
    return ext_i64(static_cast<int64_t>(static_cast<uint64_t>(SCREEN_HEIGHT)));
}
// Pixel positions at a fraction of the screen, from the left, right or bottom edge.
static __forceinline float FromLeft(const Ext& fraction) {
    return narrow_f32(Width() * fraction);
}
static __forceinline float FromRight(const Ext& fraction) {
    const Ext width = Width();
    return narrow_f32(width - fraction * width);
}
static __forceinline float FromBottom(const Ext& fraction) {
    const Ext height = Height();
    return narrow_f32(height - fraction * height);
}
static __forceinline float HalfWidth() {
    return narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(SCREEN_WIDTH >> 1))));
}
// Text positions are fractions of the screen: these divide pixels by its size.
static __forceinline float TextX(float x) {
    return narrow_f32(ext_f32(x) / Width());
}
static __forceinline float TextY(float y) {
    return narrow_f32(ext_f32(y) / Height());
}
static __forceinline float TextXFromLeft(const Ext& fraction) {
    const Ext width = Width();
    return narrow_f32(fraction * width / width);
}
static __forceinline float TextYFromBottom(const Ext& fraction) {
    const Ext height = Height();
    return narrow_f32((height - fraction * height) / height);
}

// The text ratio globals' quotient times a factor, or zero while the quotient is below 2.
static __forceinline float TextRatio(const Ext& factor) {
    const uint32_t num = TEXT_RATIO_NUM;
    const uint32_t den = TEXT_RATIO_DEN;
    if (num / den < 2)
        return 0.0f;
    return narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(num))) * factor /
                      ext_i32(static_cast<int32_t>(den)));
}

// The overlay draws all its text with font 2.
static __forceinline void SetTextScale(Overlay_004c0590* self, float scale, float ratio) {
    gp4::thiscall_<0x00477980, void>(self->FontMgr, 2, scale, ratio);
}
static __forceinline void SetLargeTextScale(Overlay_004c0590* self) {
    SetTextScale(self, 2.0f, TextRatio(ext_i32(2)));
}
static __forceinline void SetTextColour(Overlay_004c0590* self, uint32_t colour) {
    gp4::thiscall_<0x004778a0, void>(self->FontMgr, 2, colour);
}
static __forceinline void SetTextCentred(Overlay_004c0590* self, int32_t centred) {
    gp4::thiscall_<0x004779a0, void>(self->FontMgr, 2, centred);
}
static __forceinline void DrawText(Overlay_004c0590* self, float x, float y, const wchar_t* text) {
    gp4::thiscall_<0x00477950, int32_t>(self->FontMgr, x, y, 0, 2, text, 1);
}
// Text whose right edge is at x.
static __forceinline void DrawTextRight(Overlay_004c0590* self, float x, float y, const wchar_t* text) {
    float width;
    float height;
    gp4::thiscall_<0x00477a60, int32_t>(self->FontMgr, text, 2, &width, &height);
    DrawText(self, narrow_f32(ext_f32(x) - ext_f32(width)), y, text);
}
// align: 0 left, 1 right, 2 centred (pixel positions).
static __forceinline void DrawTime(Overlay_004c0590* self, float x, float y, int32_t time, int32_t align) {
    gp4::thiscall_<0x004bfb20, void>(self, x, y, time, align);
}
static __forceinline void DrawTimeOptSign(Overlay_004c0590* self, float x, float y, int32_t time, int32_t align,
                                          int32_t sign) {
    gp4::thiscall_<0x004bfa40, void>(self, x, y, time, align, sign);
}
static __forceinline void DrawSpeed(Overlay_004c0590* self, float x, float y, double speed, int32_t align,
                                    int32_t noUnit) {
    gp4::thiscall_<0x004c03a0, void>(self, x, y, speed, align, noUnit);
}

static __forceinline void AddSprite(Overlay_004c0590* self, uint32_t kind, float x, float y,
                                    const SpriteUv_004c0590* uv, int32_t align) {
    gp4::thiscall_<0x004bf160, float>(self, kind, x, y, uv, align);
}
static __forceinline void AddCarNumber(Overlay_004c0590* self, uint32_t index, float x, float y) {
    if (index >= 24)
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0065eed0));
    else
        AddSprite(self, 1, x, y, &self->CarNumberUv[index], 1);
}
static __forceinline void AddTyreType(Overlay_004c0590* self, int32_t type, float x, float y) {
    if (type > 1)
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0065ef08));
    else
        AddSprite(self, 1, x, y, &self->TyreUv[type], 1);
}

static __forceinline void BindBuffer(Overlay_004c0590* self, IDirect3DVertexBuffer8* buffer) {
    Class_005f04b8* engine = self->Engine;
    if (engine->field_1fb0[0] != reinterpret_cast<uint32_t>(buffer) || engine->field_1fc0[0] != kVertexStride) {
        engine->field_1fb0[0] = reinterpret_cast<uint32_t>(buffer);
        engine->field_1fc0[0] = kVertexStride;
        engine->device_008->SetStreamSource(0, buffer, kVertexStride);
    }
}
static __forceinline void DrawTriangles(Overlay_004c0590* self) {
    Class_005f04b8* engine = self->Engine;
    const uint32_t triangles = static_cast<uint32_t>(self->Triangles);
    gp4::thiscall_<0x0044d440, void>(engine);
    engine->device_008->DrawPrimitive(4, 0, triangles);
}
static __forceinline void LockBuffer(Overlay_004c0590* self, IDirect3DVertexBuffer8* buffer) {
    self->Triangles = 0;
    buffer->Lock(0, 0, &self->Cursor, 0x2000);
}

// Position sprites of a standings page: four in the left column, the rest in the right one.
static __forceinline void AddStandingsPositions(Overlay_004c0590* self, uint32_t first, uint32_t count) {
    const Ext height = Height();
    const float top = narrow_f32(height - FRACTION(0x005f0bb4) * height);
    const float step = narrow_f32(height * FRACTION(0x005f0bb0));
    float x = FromLeft(FRACTION(0x005f0628));
    float y = top;
    for (uint32_t i = 0; i < count; ++i) {
        if (self->StandingsCar[first + i] != kNoCar)
            AddSprite(self, 3, x, y, &self->PositionUv[first + i], 1);
        y = narrow_f32(ext_f32(y) + ext_f32(step));
        if (i == 3) {
            y = top;
            x = FromRight(FRACTION(0x005f0424));
        }
    }
}

// The original copies the car model's name to the stack and never uses it.
static __forceinline void CopyModelName(int32_t car) {
    char name[24];
    const char* source = GP4_ARRAY(CarModel_004c0590*, 0x00a51fd8)[car]->Name28;
    char* destination = name;
    while ((*destination++ = *source++) != 0) {
    }
}

// Driver name at the lower left, with the team name below it.
static __forceinline void DrawDriverAndTeam(Overlay_004c0590* self, const Ext& driverY, const Ext& teamY) {
    const float x = FromLeft(FRACTION(0x005f04d8));
    DrawText(self, TextX(x), TextYFromBottom(driverY), self->Entries[self->Car].DriverName);
    const int32_t car = self->Car;
    CopyModelName(car);
    const float teamTextX = TextX(x);
    const float teamTextY = TextYFromBottom(teamY);
    SetTextColour(self, kTeamColour);
    DrawText(self, teamTextX, teamTextY, self->Entries[car].TeamName);
}

static __forceinline int32_t SplitTime(const Entry_004c0590& entry, int32_t split) {
    return split == 0 ? entry.Time7c : entry.Time84;
}

// The car's time at a split on the right, and on the left the best time so far (its own if there is none yet).
static __forceinline void DrawSplitPage(Overlay_004c0590* self, int32_t split) {
    SetLargeTextScale(self);
    const float right = FromRight(FRACTION(0x005f0bd4));
    DrawTextRight(self, TextX(right), TextYFromBottom(FRACTION(0x005f0bf0)), self->Entries[self->Car].DriverName);
    DrawTimeOptSign(self, right, FromBottom(FRACTION(0x005f0be8)), SplitTime(self->Entries[self->Car], split), 0, 0);

    int32_t best = self->SplitTimes[split];
    int32_t bestCar = self->SplitCar;
    bool otherCar = true;
    if (best == kNoTime) {
        bestCar = self->Car;
        best = SplitTime(self->Entries[bestCar], split);
        otherCar = false;
    }
    const float left = FromLeft(FRACTION(0x005f0bd4));
    const float nameY = FromBottom(FRACTION(0x005f0bf0));
    const wchar_t* name = otherCar ? gp4::thiscall_<0x004c2880, const wchar_t*>(self, bestCar)
                                   : self->Entries[bestCar].DriverName;
    DrawText(self, TextX(left), TextY(nameY), name);
    DrawTimeOptSign(self, FromLeft(FRACTION(0x005f0bd4)), FromBottom(FRACTION(0x005f0be8)), best, 1, 0);
    DrawTimeOptSign(self, HalfWidth(), FromBottom(FRACTION(0x005f0be8)),
                    SplitTime(self->Entries[self->Car], split) - best, 2, 1);

    const float speedY = FromBottom(FRACTION(0x005f0bc0));
    DrawSpeed(self, FromRight(FRACTION(0x005f0bd4)), speedY, self->Entries[self->Car].Speed, 0, 0);
    const float captionX = TextXFromLeft(FRACTION(0x005f0424));
    const float captionY = TextY(speedY);
    SetTextCentred(self, 1);
    DrawText(self, captionX, captionY, self->SplitCaptions[split]);
}

// Draws the TV overlay's current page: the background bar, then the page's sprites, then its text. The renderer
// states changed by CGP4TVOverlay_SetupRenderStates are restored at the end.
// Name: provisional, from gp4-decomp by deoka31 (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x004c0590
void __fastcall CGP4TVOverlay_Render(Overlay_004c0590* self, void* /*edx*/) {
    gp4::thiscall_<0x00477a00, void>(self->FontMgr, 2, 1);
    self->Aspect = narrow_f32(Height() / ext_i32(static_cast<int32_t>(SCREEN_WIDTH)));
    DAT_00a678ac = 1.0f;
    const float margin = FromLeft(FRACTION(0x005f0c0c));
    gp4::thiscall_<0x004beb50, void>(self, 1);

    // Background bar.
    LockBuffer(self, self->BackgroundBuffer);
    {
        const Ext height = Height();
        const float barHeight = narrow_f32(FRACTION(0x005f04dc) * height);
        gp4::thiscall_<0x004bee60, void>(self, 0.0f, narrow_f32(height - ext_f32(barHeight)), narrow_f32(Width()),
                                         barHeight);
    }
    self->BackgroundBuffer->Unlock();
    BindBuffer(self, self->BackgroundBuffer);
    DrawTriangles(self);

    // Sprites.
    BindBuffer(self, self->SpriteBuffer);
    LockBuffer(self, self->SpriteBuffer);
    if (self->Page == 1) {
        int32_t position = self->Entries[self->Car].Position;
        const float y = FromBottom(FRACTION(0x005f0c08));
        AddSprite(self, 0, FromLeft(FRACTION(0x005f0628)), y, &self->PositionUv[position], 1);
        AddSprite(self, 2, FromLeft(FRACTION(0x005f0c04)), y, &self->GapUv[0], 1);
        ++position;
        if (static_cast<uint32_t>(position) < 22 && self->CarAtPosition[position] != kNoCar) {
            const float x = FromRight(FRACTION(0x005f0a94));
            AddSprite(self, 0, x, y, &self->PositionUv[position], 1);
            AddSprite(self, 2, narrow_f32(ext_f32(x) - ext_f32(margin)), y, &self->GapUv[1], 0);
        }
    }
    if (self->Page == 0) {
        const float x = FromLeft(FRACTION(0x005f0628));
        AddCarNumber(self, self->Entries[self->Car].CarNumber - 1, x, FromBottom(FRACTION(0x005f0c08)));
        AddTyreType(self, self->Entries[self->Car].TyreType, x, FromBottom(FRACTION(0x005f0a94)));
    }
    if (self->Page == 2) {
        const float x = FromLeft(FRACTION(0x005f0628));
        AddCarNumber(self, self->Entries[self->Car].CarNumber - 1, x, FromBottom(FRACTION(0x005f0c08)));
        AddTyreType(self, self->Entries[self->Car].TyreType, x, FromBottom(FRACTION(0x005f0a94)));
    }
    if (self->Page == 3)
        AddStandingsPositions(self, 0, 8);
    if (self->Page == 4)
        AddStandingsPositions(self, 8, 8);
    if (self->Page == 5)
        AddStandingsPositions(self, 16, 6);
    if (self->Page == 6) {
        const float x = FromLeft(FRACTION(0x005f0628));
        AddCarNumber(self, self->Car, x, FromBottom(FRACTION(0x005f0c08)));
        AddTyreType(self, self->Entries[self->Car].TyreType, x, FromBottom(FRACTION(0x005f0c04)));
        AddSprite(self, 0, narrow_f32(Width() * FRACTION(0x005f06b4) * FRACTION(0x005f0570)),
                  FromBottom(FRACTION(0x005f0c08)), &self->PositionUv[self->Entries[self->Car].Position], 1);
    }
    if (self->Page == 7) {
        const float x = FromLeft(FRACTION(0x005f0628));
        AddCarNumber(self, self->Car, x, FromBottom(FRACTION(0x005f0c00)));
        AddTyreType(self, self->Entries[self->Car].TyreType, x, FromBottom(FRACTION(0x005f0bfc)));
        AddSprite(self, 12, FromLeft(FRACTION(0x005f0bf4)), narrow_f32(Height() * FRACTION(0x005f0bf8)),
                  &self->Uv1a10, 2);
    }
    if (self->Page == 8) {
        AddSprite(self, 0, FromLeft(FRACTION(0x005f06e0)), FromBottom(FRACTION(0x005f0bf0)),
                  &self->PositionUv[self->Entries[self->Car].Position], 1);
    }
    self->SpriteBuffer->Unlock();
    if (self->Page < 9)
        DrawTriangles(self);
    gp4::thiscall_<0x0044cc80, int32_t>(self->Engine);

    // Text.
    SetTextScale(self, 1.8f, TextRatio(FRACTION(0x005f0bec)));
    gp4::thiscall_<0x00477a40, int32_t>(self->FontMgr, 2, 0);
    SetTextColour(self, kWhite);
    SetTextCentred(self, 0);
    if (self->Page == 1) {
        const float x = FromLeft(FRACTION(0x005f0c04));
        const float y = FromBottom(FRACTION(0x005f0be8));
        SetLargeTextScale(self);
        DrawText(self, TextX(x), TextY(y), self->Entries[self->Car].DriverName);
        const uint32_t next = static_cast<uint32_t>(self->Entries[self->Car].Position + 1);
        if (next < 22) {
            const int32_t nextCar = self->CarAtPosition[next];
            if (nextCar != kNoCar) {
                const Ext width = Width();
                const float right =
                    narrow_f32((width - FRACTION(0x005f0a94) * width - ext_f32(margin)) / width);
                DrawTextRight(self, right, TextY(y), self->Entries[nextCar].DriverName);
            }
        }
        DrawTimeOptSign(self, HalfWidth(), FromBottom(FRACTION(0x005f0c08)), self->Entries[self->Car].Gap10, 2, 0);
    }
    if (self->Page == 0) {
        DrawDriverAndTeam(self, FRACTION(0x005f0c08), FRACTION(0x005f0a94));
        gp4::thiscall_<0x004c0010, void>(self, narrow_f32(Width() * FRACTION(0x005f04dc) * FRACTION(0x005f0be4)),
                                         FromBottom(FRACTION(0x005f0c00)));
    }
    if (self->Page == 2)
        DrawDriverAndTeam(self, FRACTION(0x005f0c08), FRACTION(0x005f0a94));
    if (self->Page == 3)
        gp4::thiscall_<0x004bfbf0, void>(self, 0, 8);
    if (self->Page == 4)
        gp4::thiscall_<0x004bfbf0, void>(self, 8, 8);
    if (self->Page == 5)
        gp4::thiscall_<0x004bfbf0, void>(self, 16, 6);
    if (self->Page == 6) {
        const float nameX = FromLeft(FRACTION(0x005f04d8));
        DrawText(self, TextX(nameX), TextYFromBottom(FRACTION(0x005f0c08)), self->Entries[self->Car].DriverName);
        const float teamY = FromBottom(FRACTION(0x005f0c04));
        SetTextColour(self, kYellow);
        const int32_t car = self->Car;
        CopyModelName(car);
        const float teamTextX = TextX(nameX);
        const float teamTextY = TextY(teamY);
        SetTextColour(self, kTeamColour);
        DrawText(self, teamTextX, teamTextY, self->Entries[car].TeamName);

        SetLargeTextScale(self);
        const float timeX = narrow_f32(Width() * FRACTION(0x005f06b4) * FRACTION(0x005f0be0));
        DrawTime(self, timeX, FromBottom(FRACTION(0x005f0c08)), self->Entries[self->Car].Time00, 0);
        const Entry_004c0590& entry = self->Entries[self->Car];
        if (entry.Count20 > 0)
            DrawTimeOptSign(self, timeX, FromBottom(FRACTION(0x005f0bdc)), entry.Gap04, 0, 1);
    }
    if (self->Page == 7) {
        DrawDriverAndTeam(self, FRACTION(0x005f0c00), FRACTION(0x005f0bfc));
        gp4::thiscall_<0x004bff20, void>(self, narrow_f32(Width() * FRACTION(0x005f04dc) * FRACTION(0x005f0be4)),
                                         FromBottom(FRACTION(0x005f0c00)));
        SetLargeTextScale(self);
        DrawTimeOptSign(self, FromLeft(FRACTION(0x005f0628)), FromBottom(FRACTION(0x005f093c)),
                        self->Entries[self->Car].Time5c, 1, 1);
    }
    if (self->Page == 9) {
        const float right = FromRight(FRACTION(0x005f04d8));
        DrawTextRight(self, TextX(right), TextYFromBottom(FRACTION(0x005f0c00)), self->Entries[self->Car].DriverName);
        const float timeY = FromBottom(FRACTION(0x005f0bfc));
        DrawTimeOptSign(self, right, timeY, self->Entries[self->Car].Time78, 0, 0);
        const float captionX = TextXFromLeft(FRACTION(0x005f0424));
        const float captionY = TextY(timeY);
        SetTextColour(self, kYellow);
        SetTextCentred(self, 1);
        DrawText(self, captionX, captionY, self->Text1b1c);
    }
    if (self->Page == 14) {
        const float x = FromRight(FRACTION(0x005f0bd8));
        DrawText(self, TextX(x), TextYFromBottom(FRACTION(0x005f0c00)), self->Entries[self->Car].DriverName);
        const float captionX = TextX(x);
        const float captionY = TextYFromBottom(FRACTION(0x005f0be8));
        SetTextColour(self, kYellow);
        DrawText(self, captionX, captionY, self->Text1b34);
    }
    if (self->Page == 10)
        DrawSplitPage(self, 0);
    if (self->Page == 11)
        DrawSplitPage(self, 1);
    if (self->Page == 8) {
        const float right = FromRight(FRACTION(0x005f04d8));
        const float nameY = FromBottom(FRACTION(0x005f0bf0));
        SetLargeTextScale(self);
        DrawTextRight(self, TextX(right), TextY(nameY), self->Entries[self->Car].DriverName);
        const float timeY = FromBottom(FRACTION(0x005f0bfc));
        DrawTime(self, right, timeY, self->Entries[self->Car].Time8c, 0);
        const float centre = FromLeft(FRACTION(0x005f0424));
        const int32_t gap = self->Entries[self->Car].Gap04;
        if (gap != kNoTime)
            DrawTimeOptSign(self, centre, timeY, gap, 2, 1);
        const float captionX = TextX(centre);
        const float captionY = TextYFromBottom(FRACTION(0x005f0bc0));
        SetTextCentred(self, 1);
        DrawText(self, captionX, captionY, self->Text1b30);
        DrawSpeed(self, FromRight(FRACTION(0x005f04d8)), FromBottom(FRACTION(0x005f0bc0)),
                  self->Entries[self->Car].Speed, 0, 1);
    }

    // Defaults for the next user of the font, and the saved renderer states.
    SetTextScale(self, 1.4f, TextRatio(FRACTION(0x005f08e4)));
    SetTextCentred(self, 1);
    SetTextColour(self, kYellow);
    gp4::thiscall_<0x00477a40, int32_t>(self->FontMgr, 2, 1);
    gp4::thiscall_<0x0044d290, void>(self->Engine, 0x89, self->SavedState89);
    gp4::thiscall_<0x0044d310, void>(self->Engine, 0, 0x11, self->SavedStage11);
    gp4::thiscall_<0x0044d310, void>(self->Engine, 0, 0x10, self->SavedStage10);
    gp4::thiscall_<0x00477a00, void>(self->FontMgr, 2, 0);
}
GP4_IMPL(0x004c0590, CGP4TVOverlay_Render,
         "thiscall(ptr[0x1b40]:{0:ptr[0x2ba0]:layout=renderqueue_005f04b8, "
         "4:ptr[0x190]:{0*2/4:ptr[0x490]:bytes, 8:ptr[0x4a0]:{*bytes, 0*4/4:ptr[16]:com=IDirect3DTexture8, 0x24:f32{=0.25,0.5,1.0,2.0}, 0x28:f32{=0.25,0.5,1.0,2.0}, 0x30:i32[0..0x960], 0x68*0x100/4:ptr[0x14]:{0:u8[0..3], 4:f32[-100..100], 8:f32[-100..100], 0xc:f32[-100..100], 0x10:f32[-100..100]}, 0x468:u32{=0,1,2}, 0x470:ptr[16]:com=IDirect3DVertexBuffer8, 0x474:ptr[0x2ba0]:layout=renderqueue_005f04b8, 0x47c:u8{=0,1}, 0x47d:u8{=0,1}, 0x47e:u8{=0,1}, 0x489:u8{=0,1}}}, "
         "8:i32{=0,1,2,3,4,5,6,7,8,9,10,11,12,14}, 0xc:i32[0..21], 0x14:i32[0..21], 0x18:u32{=0x20000000,30000,61234}, 0x1c:u32{=0x20000000,30000,61234}, "
         "0x24*2/4:ptr[16]:com=IDirect3DTexture8, 0x3c*2/4:ptr[16]:com=IDirect3DVertexBuffer8, "
         "0x70*22/0x98:u32{0,999,60000,83456}, 0x74*22/0x98:u32{0x20000000,0x20000000,999,60000}, 0x7c*22/0x98:u32{0x20000000,1000,83456}, 0x80*22/0x98:u32{0,999,60000,83456}, "
         "0x84*22/0x98:i32[0..21], 0x88*22/0x98:i32[0..25], 0x8c*22/0x98:i32{=0,1,2}, 0x90*22/0x98:i32{=0,1,7,0xffffffff}, "
         "0x94*22/0x98:u16[0x41..0x5a], 0x96*22/0x98:u16[0x41..0x5a], 0x98*22/0x98:u16[0x20..0x5a], 0xb0*22/0x98:u16[0x41..0x5a], 0xb2*22/0x98:u16[0x41..0x5a], "
         "0xcc*22/0x98:u32{0,999,60000,83456}, 0xd8*22/0x98:f64[0..400], 0xe8*22/0x98:u32{0,999,60000,83456}, 0xec*22/0x98:u32{0,999,60000,83456}, 0xf4*22/0x98:u32{0,999,60000,83456}, 0xfc*22/0x98:u32{0,999,60000,83456}, "
         "0xd80*22/4:u32{=0,1,2,3,7,15,21,99999}, 0xdd8*22/4:u32{=0,1,2,3,7,15,21,99999}, 0xe40:u32, 0xe44:u32[0..255], 0xe4c:u8{=0,1}, 0xe50*0x2f8/4:f32{=0.0,1.0,0.5,0.25,0.1}, "
         "0x1b1c:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b20:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b24:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b28:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b2c:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b30:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b34:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}, 0x1b38:ptr[0x20]:{0*7/2:u16[0x41..0x5a]}}) -> void; "
         "globals=fuzz:i32; gfields={0x00a532b4:u32{=0,16}, 0x00a532b8:u32{=0,8}, 0x00a532bc:u32{=640,800,1024,1600}, 0x00a532c0:u32{=480,600,768,1200}, 0x00ae6620:u32{=1,2,6,100,1000}, 0x00ae6624:u32{=1,2,3,7}, "
         "0x00675958:u8[0..22], 0x007ad8ac:u16{=0,1}, 0x009fa994:u32{=0,1}, 0x009fa9e0:u32{=0,1}, 0x00a51fd8*22/4:ptr[0x30]:{0x28:ptr[0x18]:{0*0x17/1:u8{=0x20,0x41,0x61,0x62,0}}}}; comfail=off; maxinsn=40000000; wall=1800")
