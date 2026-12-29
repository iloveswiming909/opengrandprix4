#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct Unknown_004c50e0_Vec3 { float x, y, z; };

// Pre-transformed vertex, FVF 0x244: XYZRHW | DIFFUSE | TEX2.
struct Unknown_004c50e0_Vertex {
    float x, y, z, rhw;
    uint32_t color;
    float u0, v0;
    float u1, v1;
};

// One track's map calibration: two reference points, each a map pixel and a world position.
struct Unknown_004c50e0_MapCalibration {
    float PixelX0, PixelY0;
    float PixelX1, PixelY1;
    float WorldX0, WorldZ0;
    float WorldX1, WorldZ1;
};

struct Unknown_004c50e0_Screen {
    uint32_t Left, Top, Width, Height;
    float Depth;
};

struct Unknown_004c50e0_CarModel {
    uint8_t Unknown000[0x354];
    float ForwardX;                       // 0x354
    uint8_t Unknown358[4];
    float ForwardZ;                       // 0x35c
    uint8_t Unknown360[4];
    Unknown_004c50e0_Vec3 Position;       // 0x364
    uint8_t Unknown370[0x4a54 - 0x370];
    uint8_t Present;                      // 0x4a54
};

struct Unknown_004c50e0_TrackMap {
    Class_005f04b8* Engine;
    uint8_t Unknown04[0x40];
    IDirect3DBaseTexture8* MapTexture;    // 0x44
    IDirect3DBaseTexture8* MaskTexture;   // 0x48
    IDirect3DBaseTexture8* MarkerTexture; // 0x4c
    uint8_t Unknown50[0xc];
    IDirect3DVertexBuffer8* Vertices;     // 0x5c
    IDirect3DIndexBuffer8* Indices;       // 0x60
};
#pragma pack(pop)

typedef Unknown_004c50e0_Vec3 Vec3;
typedef Unknown_004c50e0_CarModel CarModel;

#define trackIndex GP4_GLOBAL(int32_t, 0x007ad894)
#define g_abEntry_CarIdWithFlags GP4_ARRAY(uint8_t, 0x007c2a48)
#define viewCameraCar GP4_ARRAY(uint32_t, 0x00a5110c)
#define arrCars GP4_ARRAY(CarModel*, 0x00a51fd8)
#define DAT_00a4df50 GP4_GLOBAL(uint32_t, 0x00a4df50)
#define DAT_00a532b4 GP4_GLOBAL(uint32_t, 0x00a532b4)
#define DAT_00a532b8 GP4_GLOBAL(uint32_t, 0x00a532b8)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define DAT_00a532c4 GP4_GLOBAL(float, 0x00a532c4)
#define DAT_00a53370 GP4_GLOBAL(int64_t, 0x00a53370)
#define DAT_00a678b0 GP4_GLOBAL(D3DMATERIAL8, 0x00a678b0)
#define DAT_00a678f4 GP4_GLOBAL(float, 0x00a678f4)
#define DAT_0065eb58 GP4_ARRAY(Unknown_004c50e0_MapCalibration, 0x0065eb58)
#define DAT_0065ed78 GP4_GLOBAL(float, 0x0065ed78)
#define DAT_0065ed7c GP4_GLOBAL(uint8_t, 0x0065ed7c)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)
#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)
#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f06dc GP4_GLOBAL(float, 0x005f06dc)
#define DAT_005f06e4 GP4_GLOBAL(float, 0x005f06e4)
#define DAT_005f0780 GP4_GLOBAL(float, 0x005f0780)
#define DAT_005f07c0 GP4_GLOBAL(double, 0x005f07c0)
#define DAT_005f07c8 GP4_GLOBAL(double, 0x005f07c8)
#define DAT_005f0ad0 GP4_GLOBAL(float, 0x005f0ad0)
#define DAT_005f0b6c GP4_GLOBAL(float, 0x005f0b6c)
#define DAT_005f0c8c GP4_GLOBAL(float, 0x005f0c8c)
#define DAT_005f0c90 GP4_GLOBAL(double, 0x005f0c90)
#define DAT_005f0c98 GP4_GLOBAL(double, 0x005f0c98)
#define DAT_005f0ca0 GP4_GLOBAL(double, 0x005f0ca0)

static __forceinline double Floor(double v) { return gp4::cdecl_<0x005db88c, double>(v); }
static __forceinline double Ceil(double v) { return gp4::cdecl_<0x005db95b, double>(v); }

static __forceinline int32_t Ftol(gp4::x87::Ext value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

static __forceinline void MatrixScaling(D3DMATRIX* out, float x, float y, float z) {
    gp4::stdcall_<0x0055ccbb, void>(out, x, y, z);
}
static __forceinline void MatrixTranslation(D3DMATRIX* out, float x, float y, float z) {
    gp4::stdcall_<0x0055cd4b, void>(out, x, y, z);
}
static __forceinline void MatrixRotationY(D3DMATRIX* out, float angle) {
    gp4::stdcall_<0x0055ce65, void>(out, angle);
}
static __forceinline void MatrixMultiply(D3DMATRIX* out, const D3DMATRIX* a, const D3DMATRIX* b) {
    gp4::stdcall_<0x0055c3ee, void>(out, a, b);
}
static __forceinline void TransformCoord(Vec3* v, const D3DMATRIX* m) {
    gp4::stdcall_<0x0055bdef, void>(v, v, m);
}

static __forceinline void SetRenderState(Class_005f04b8* engine, int state, uint32_t value) {
    gp4::thiscall_<0x0044d290, void>(engine, state, value);
}
static __forceinline void SetStageState(Class_005f04b8* engine, int stage, int type, int value) {
    gp4::thiscall_<0x0044d310, void>(engine, stage, type, value);
}
static __forceinline void SetStageTexture(Class_005f04b8* engine, int stage, IDirect3DBaseTexture8* texture) {
    if (engine->textureFlags_1f9c[stage] < 0 || engine->stageTexture_1f7c[stage] != texture) {
        engine->stageTexture_1f7c[stage] = texture;
        engine->textureFlags_1f9c[stage] = 1;
        engine->texturesDirty_1fa4 = 1;
    }
}

static __forceinline void SetIdentity(D3DMATRIX* m) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            m->m[row][col] = row == col ? 1.0f : 0.0f;
        }
    }
}

static __forceinline void PutVertex(Unknown_004c50e0_Vertex* v, float x, float y, float z, float rhw,
                                    uint32_t color, float u, float w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->rhw = rhw;
    v->color = color;
    v->u0 = u;
    v->v0 = w;
}

static __forceinline uint16_t* PutQuad(uint16_t* index, int32_t first) {
    index[0] = (uint16_t)first;
    index[1] = (uint16_t)(first + 1);
    index[2] = (uint16_t)(first + 2);
    index[3] = (uint16_t)first;
    index[4] = (uint16_t)(first + 2);
    index[5] = (uint16_t)(first + 3);
    return index + 6;
}

// Draws the track map overlay: one quad for the map (turned with and zoomed on the camera car when
// DAT_0065ed7c is set), then one marker quad per visible car. The camera car's marker comes last and
// blinks every half second; markers fade out towards the rim of the round map.
// FUNCTION: GP4 0x004c50e0
void __fastcall FUN_004c50e0(Unknown_004c50e0_TrackMap* self, void* /*edx*/, uint8_t atFixedLeft) {
    using namespace gp4::x87;
    if (self->Vertices == nullptr) {
        return;
    }
    Unknown_004c50e0_Vertex* vertex;
    uint16_t* index;
    if (self->Vertices->Lock(0, 0, reinterpret_cast<uint8_t**>(&vertex), 0x2000) < 0) {
        if (self->Vertices != nullptr) {
            self->Vertices->Release();
            self->Vertices = nullptr;
        }
        if (self->Indices != nullptr) {
            self->Indices->Release();
            self->Indices = nullptr;
        }
        return;
    }
    if (self->Indices->Lock(0, 0, reinterpret_cast<uint8_t**>(&index), 0x2000) < 0) {
        self->Vertices->Unlock();
        return;
    }

    // World to map-texture scale and offset from the two calibration points.
    Unknown_004c50e0_MapCalibration* map = &DAT_0065eb58[trackIndex];
    const Ext two256 = ext(DAT_005f0ca0);
    const Ext half = ext(DAT_005f07c8);
    const Ext pixelY1 =
        ext_f32(map->PixelY0) - (ext_f32(map->PixelX0) - ext_f32(map->PixelX1)) /
                                    (ext_f32(map->WorldX0) - ext_f32(map->WorldX1)) *
                                    (ext_f32(map->WorldZ0) - ext_f32(map->WorldZ1));
    map->PixelY1 = narrow_f32(pixelY1);
    const Ext spanX = fabs(ext_f32(map->PixelX0) - ext_f32(map->PixelX1));
    const double scaleX =
        narrow((spanX + spanX) / (fabs(ext_f32(map->WorldX0) - ext_f32(map->WorldX1)) * two256));
    const double scaleZ =
        narrow(fabs(ext_f32(map->PixelY0) - pixelY1) * ext(DAT_005f0c98) /
               (fabs(ext_f32(map->WorldZ0) - ext_f32(map->WorldZ1)) * two256));
    const double offsetX = narrow(
        (ext_f32(map->PixelX0) -
         (ext_f32(map->WorldX0) * ext(scaleX) + ext(DAT_005f07c0)) * half * two256) *
        ext(DAT_005f0c90));
    const uint32_t screenWidth = DAT_00a532bc;
    const double offsetZ = narrow(
        (ext_f32(map->PixelY0) -
         (ext_f32(map->WorldZ0) * ext(scaleZ) + ext(DAT_005f07c0)) * half * two256) *
        ext(DAT_005f0c90));

    // Screen rectangle of the map: a square sized from the screen width.
    float width = narrow_f32(ext_i64(screenWidth) * ext_f32(DAT_005f04dc));
    float height = width;
    float left;
    float top;
    if (atFixedLeft != 0) {
        top = narrow_f32(ext_f32(DAT_00a678f4) - ext_f32(width));
        left = (float)Ceil(DAT_005f0420);
    } else {
        const uint32_t screenLeft = DAT_00a532b4;
        const uint32_t bottom = DAT_00a532c0 + DAT_00a532b8;
        top = narrow_f32(ext_i64(bottom) - ext_f32(width));
        left = (float)Ceil((double)screenLeft);
    }
    if (Floor(top) < DAT_005f0420) {
        top = 0.0f;
    } else {
        top = (float)Floor(top);
    }
    width = (float)Ceil(width);
    height = (float)Ceil(height);
    const float depth = narrow_f32(ext_f32(DAT_00a532c4) + ext_f32(DAT_005f04d8));
    const float rhw = narrow_f32(ext_f32(DAT_005f0428) / ext_f32(depth));

    D3DMATRIX scale;
    D3DMATRIX offset;
    D3DMATRIX centre;
    D3DMATRIX worldToMap;
    D3DMATRIX worldToCentre;
    MatrixScaling(&scale, narrow_f32(ext(scaleX) * half), 0.0f, narrow_f32(ext(scaleZ) * half));
    MatrixTranslation(&offset, narrow_f32(ext(offsetX) + half), 0.0f, narrow_f32(ext(offsetZ) + half));
    MatrixTranslation(&centre, 0.5f, 0.0f, 0.5f);
    MatrixMultiply(&worldToMap, &scale, &offset);
    MatrixMultiply(&worldToCentre, &scale, &centre);

    D3DMATRIX view;
    Vec3 corner[4];   // map texture coordinates (x, z) of the quad's corners
    D3DMATRIX zoomScale;
    if (DAT_0065ed7c != 0) {
        const Ext reach = ext(DAT_005f07c0) / ext_f32(DAT_0065ed78);
        const CarModel* car = arrCars[viewCameraCar[DAT_00a4df50]];
        const float halfX = narrow_f32(reach / ext(scaleX));
        const float halfZ = narrow_f32(ext(narrow(reach)) / ext(scaleZ));
        corner[0].x = -halfX; corner[0].y = 0.0f; corner[0].z = -halfZ;
        corner[1].x = halfX;  corner[1].y = 0.0f; corner[1].z = -halfZ;
        corner[2].x = halfX;  corner[2].y = 0.0f; corner[2].z = halfZ;
        corner[3].x = -halfX; corner[3].y = 0.0f; corner[3].z = halfZ;

        D3DMATRIX rotation;
        D3DMATRIX move;
        const float heading = narrow_f32(fpatan(ext_f32(car->ForwardX), ext_f32(car->ForwardZ)));
        MatrixRotationY(&rotation, heading);
        MatrixTranslation(&move, car->Position.x, 0.0f, car->Position.z);
        MatrixMultiply(&move, &rotation, &move);
        MatrixMultiply(&move, &move, &worldToMap);
        TransformCoord(&corner[0], &move);
        TransformCoord(&corner[1], &move);
        TransformCoord(&corner[2], &move);
        TransformCoord(&corner[3], &move);

        MatrixRotationY(&rotation, -heading);
        MatrixTranslation(&move, -car->Position.x, 0.0f, -car->Position.z);
        MatrixScaling(&zoomScale, DAT_0065ed78, 1.0f, DAT_0065ed78);
        MatrixMultiply(&view, &move, &rotation);
        MatrixMultiply(&view, &view, &zoomScale);

        // The camera car's own place on the map; the result is not used.
        Vec3 own = arrCars[viewCameraCar[DAT_00a4df50]]->Position;
        own.x = car->Position.x;
        own.y = 0.0f;
        own.z = car->Position.z;
        TransformCoord(&own, &view);
        TransformCoord(&own, &worldToCentre);
    } else {
        SetIdentity(&view);
        corner[0].x = 0.0f; corner[0].z = 0.0f;
        corner[1].x = 1.0f; corner[1].z = 0.0f;
        corner[2].x = 1.0f; corner[2].z = 1.0f;
        corner[3].x = 0.0f; corner[3].z = 1.0f;
    }

    const float right = narrow_f32(ext_f32(left) + ext_f32(width));
    const float bottomEdge = narrow_f32(ext_f32(top) + ext_f32(height));
    PutVertex(vertex, left, top, depth, rhw, 0xffffffff, corner[0].x, corner[0].z);
    vertex->u1 = 0.0f; vertex->v1 = 0.0f;
    vertex++;
    PutVertex(vertex, right, top, depth, rhw, 0xffffffff, corner[1].x, corner[1].z);
    vertex->u1 = 1.0f; vertex->v1 = 0.0f;
    vertex++;
    PutVertex(vertex, right, bottomEdge, depth, rhw, 0xffffffff, corner[2].x, corner[2].z);
    vertex->u1 = 1.0f; vertex->v1 = 1.0f;
    vertex++;
    PutVertex(vertex, left, bottomEdge, depth, rhw, 0xffffffff, corner[3].x, corner[3].z);
    vertex->u1 = 0.0f; vertex->v1 = 1.0f;
    vertex++;
    index = PutQuad(index, 0);
    int32_t vertexCount = 4;
    uint32_t quadCount = 1;

    // Marker size follows the zoom within limits.
    double zoom = (double)DAT_0065ed78 * (double)DAT_005f0570;
    if (!(DAT_005f06e4 > zoom) && DAT_005f0b6c < zoom) {
        zoom = DAT_005f0b6c;
    } else if (DAT_005f06e4 > zoom) {
        zoom = DAT_005f06e4;
    }
    const float markerSize = (float)Floor(narrow(
        ext(zoom) * (ext_i64(DAT_00a532bc) * ext_f32(DAT_005f0c8c)) + ext_f32(DAT_005f0424)));

    // Cars 0..21, then the cars put off because of their entry flags, then (blinking) the camera car.
    uint8_t late[0x40];
    uint32_t cameraSlot = 0x16;
    int8_t blink = 0;
    if ((gp4::stdcall_<0x005dd810, int64_t>(DAT_00a53370, (int64_t)500000) & 1) != 0) {
        blink = 1;
    }
    uint32_t slotCount = blink + 0x16;
    for (uint32_t i = 0; i < slotCount; i++) {
        if (i <= 0x15 && arrCars[i]->Present == 0) {
            continue;
        }
        float u0 = 0.0f;
        float v0 = 0.0f;
        float u1 = 0.5f;
        float v1 = 0.5f;
        Vec3 place;
        if (i > 0x15) {
            if (i == cameraSlot) {
                u0 = 0.5f;
                u1 = 1.0f;
                place = arrCars[viewCameraCar[DAT_00a4df50]]->Position;
            } else {
                v0 = 0.5f;
                v1 = 1.0f;
                place = arrCars[late[i]]->Position;
            }
        } else {
            if (viewCameraCar[DAT_00a4df50] == i) {
                continue;
            }
            if ((g_abEntry_CarIdWithFlags[i] & 0xc0) != 0) {
                late[cameraSlot] = (uint8_t)i;
                cameraSlot++;
                slotCount++;
                continue;
            }
            place = arrCars[i]->Position;
        }
        place.y = 0.0f;
        TransformCoord(&place, &view);
        TransformCoord(&place, DAT_0065ed7c != 0 ? &worldToCentre : &worldToMap);

        // Distance from the map's centre: 1.0 at its rim.
        Ext dx = ext_f32(place.x) - ext_f32(DAT_005f0424);
        dx = dx + dx;
        Ext dz = ext_f32(place.z) - ext_f32(DAT_005f0424);
        dz = dz + dz;
        const Ext distance = fsqrt(dz * dz + dx * dx);
        if ((fcom(distance, ext_f32(DAT_005f0ad0)) & 0x4100) == 0) {
            continue;
        }
        const float rim = narrow_f32(distance);
        uint32_t color = 0xffffffff;
        if (rim > DAT_005f0780) {
            Ext fade = (ext_f32(rim) - ext_f32(DAT_005f0780)) * ext_f32(DAT_005f06dc);
            if ((fcom(ext_f32(DAT_005f0428), fade) & 0x500) == 0x100) {
                fade = ext_f32(DAT_005f0428);
            }
            color = ((uint32_t)Ftol((ext_f32(DAT_005f0428) - fade) * ext_f32(DAT_005f0448)) << 24) | 0xffffff;
        }

        const float halfSize = narrow_f32(ext_f32(markerSize) * ext_f32(DAT_005f0424));
        const Ext x = ext_f32(place.x) * ext_f32(width) + ext_f32(left) - ext_f32(halfSize);
        const Ext y = ext_f32(place.z) * ext_f32(height) + ext_f32(top) - ext_f32(halfSize);
        const float x0 = narrow_f32(x);
        const float y0 = narrow_f32(y);
        const float x1 = narrow_f32(x + ext_f32(markerSize));
        const float y1 = narrow_f32(y + ext_f32(markerSize));
        PutVertex(vertex++, x0, y0, depth, rhw, color, u0, v0);
        PutVertex(vertex++, x1, y0, depth, rhw, color, u1, v0);
        PutVertex(vertex++, x1, y1, depth, rhw, color, u1, v1);
        PutVertex(vertex++, x0, y1, depth, rhw, color, u0, v1);
        index = PutQuad(index, vertexCount);
        vertexCount += 4;
        quadCount++;
    }
    self->Indices->Unlock();
    self->Vertices->Unlock();

    // Render states (D3DRENDERSTATETYPE) and stage states (D3DTEXTURESTAGESTATETYPE).
    Class_005f04b8* engine = self->Engine;
    uint32_t savedZEnable;
    gp4::thiscall_<0x0044d3b0, int>(engine, 7, &savedZEnable);
    SetRenderState(engine, 7, 0);
    SetRenderState(engine, 0x2f, 0);
    SetStageState(engine, 0, 0x18, 0);
    SetStageState(engine, 1, 0x18, 0);
    D3DMATRIX identity;
    SetIdentity(&identity);
    engine->device_008->SetTransform(0x10, &identity);
    engine->device_008->SetTransform(0x11, &identity);
    SetRenderState(engine, 0x1b, 1);
    SetRenderState(engine, 0x13, 5);
    SetRenderState(engine, 0x14, 6);
    SetRenderState(engine, 0xf, 1);
    SetRenderState(engine, 0x18, 1);
    SetRenderState(engine, 0x19, 7);
    SetRenderState(engine, 0x8d, 1);
    SetRenderState(engine, 0x91, 1);
    SetRenderState(engine, 0x93, 0);
    SetRenderState(engine, 0x92, 0);
    SetRenderState(engine, 0x94, 0);

    SetStageState(engine, 0, 0xb, 0);
    SetStageState(engine, 0, 2, 2);
    SetStageState(engine, 0, 1, 4);
    SetStageState(engine, 0, 3, 0);
    SetStageState(engine, 0, 5, 2);
    SetStageState(engine, 0, 4, 4);
    SetStageState(engine, 0, 6, 0);
    SetStageState(engine, 0, 0xd, 3);
    SetStageState(engine, 0, 0xe, 3);
    SetStageState(engine, 0, 0xb, 0);
    SetStageTexture(engine, 0, self->MapTexture);

    SetStageState(engine, 1, 2, 2);
    SetStageState(engine, 1, 1, 3);
    SetStageState(engine, 1, 3, 1);
    SetStageState(engine, 1, 5, 2);
    SetStageState(engine, 1, 4, 4);
    SetStageState(engine, 1, 6, 1);
    SetStageState(engine, 1, 0xd, 3);
    SetStageState(engine, 1, 0xe, 3);
    SetStageState(engine, 1, 0x19, 3);
    SetRenderState(engine, 0x80, 0);
    SetRenderState(engine, 0x81, 0);
    SetStageState(engine, 1, 0xb, 1);
    SetStageTexture(engine, 1, self->MaskTexture);

    SetStageState(engine, 2, 1, 1);
    SetStageState(engine, 2, 4, 1);
    SetStageTexture(engine, 2, nullptr);

    engine->field_24a0 = 0;
    IDirect3DVertexBuffer8* vertices = self->Vertices;
    if (reinterpret_cast<uint32_t>(vertices) != engine->field_1fb0[0] || engine->field_1fc0[0] != 0x24) {
        engine->field_1fb0[0] = reinterpret_cast<uint32_t>(vertices);
        engine->field_1fc0[0] = 0x24;
        engine->device_008->SetStreamSource(0, vertices, 0x24);
    }
    engine->device_008->SetVertexShader(0x244);
    engine->device_008->SetPixelShader(0);
    IDirect3DIndexBuffer8* indices = self->Indices;
    if (engine->field_1fd0 != reinterpret_cast<uint32_t>(indices) || engine->field_1fd4 != 0) {
        engine->field_1fd0 = reinterpret_cast<uint32_t>(indices);
        engine->field_1fd4 = 0;
        engine->device_008->SetIndices(indices, 0);
    }

    uint32_t savedLighting;
    gp4::thiscall_<0x0044d3b0, int>(engine, 0x89, &savedLighting);
    SetRenderState(engine, 0x1d, 0);
    SetRenderState(engine, 0x89, 0);
    D3DMATERIAL8& white = DAT_00a678b0;
    white.Diffuse.r = white.Diffuse.g = white.Diffuse.b = white.Diffuse.a = 1.0f;
    white.Ambient.r = white.Ambient.g = white.Ambient.b = white.Ambient.a = 1.0f;
    white.Specular.r = white.Specular.g = white.Specular.b = white.Specular.a = 1.0f;
    white.Emissive.r = white.Emissive.g = white.Emissive.b = white.Emissive.a = 1.0f;
    white.Power = 0.0f;
    if (engine->materialDirty_1fac < 0 || engine->material_1fa8 != &white) {
        engine->material_1fa8 = &white;
        engine->materialDirty_1fac = 1;
    }
    gp4::thiscall_<0x0044cb50, int>(engine);
    gp4::thiscall_<0x0044d440, void>(engine);
    engine->device_008->DrawIndexedPrimitive(4, 0, 4, 0, 2);

    if (quadCount > 1) {
        SetStageState(engine, 1, 1, 1);
        SetStageState(engine, 1, 4, 1);
        SetStageTexture(engine, 1, nullptr);
        SetStageTexture(engine, 0, self->MarkerTexture);
        SetStageState(engine, 0, 0xb, 0);
        gp4::thiscall_<0x0044d440, void>(engine);
        engine->device_008->DrawIndexedPrimitive(4, 4, quadCount * 4 - 4, 6, quadCount * 2 - 2);
    }
    SetRenderState(engine, 0x89, savedLighting);
    SetRenderState(engine, 7, savedZEnable);
}
GP4_IMPL(0x004c50e0, FUN_004c50e0,
         "thiscall(ptr[0x68]:{0:ptr[0x2ba0]:layout=renderqueue_005f04b8, 0x44:nptr[16]:com=IDirect3DTexture8, "
         "0x48:nptr[16]:com=IDirect3DTexture8, 0x4c:nptr[16]:com=IDirect3DTexture8, "
         "0x5c:nptr[16]:com=IDirect3DVertexBuffer8, 0x60:ptr[16]:com=IDirect3DIndexBuffer8}, i32{=0,1}) -> void; "
         "gfields={0x007ad894:i32[0..16], "
         "0x0065eb58*17/0x20:f32{=40.0,56.5}, 0x0065eb5c*17/0x20:f32{=200.0,215.0,45.0}, "
         "0x0065eb60*17/0x20:f32{=200.0,219.5}, 0x0065eb64*17/0x20:f32{=0.0}, "
         "0x0065eb68*17/0x20:f32[-1200.0..-800.0], 0x0065eb6c*17/0x20:f32[-1200.0..-800.0], "
         "0x0065eb70*17/0x20:f32[800.0..1200.0], 0x0065eb74*17/0x20:f32[800.0..1200.0], "
         "0x0065ed78:f32{=0.5,1.0,2.0,3.3,8.0}, 0x0065ed7c:u8{=0,1}, "
         "0x00a4df50:u32{=0,1}, 0x00a5110c*2/4:u32[0..21], "
         "0x00a51fd8*22/4:ptr[0x4a58]:{0x354:f32[-1.0..1.0], 0x35c:f32[-1.0..1.0], 0x364:f32[-1000.0..1000.0], "
         "0x368:f32[-20.0..20.0], 0x36c:f32[-1000.0..1000.0], 0x4a54:u8{=0,1,1,1}}, "
         "0x007c2a48*22/1:u8{=1,2,0x43,0x84,5,6}, "
         "0x00a532b4:u32[0..200], 0x00a532b8:u32[0..200], 0x00a532bc:u32{=640,800,1024,1600}, "
         "0x00a532c0:u32{=10,480,600,768,1200}, 0x00a532c4:f32[0.0..1.0], "
         "0x00a53370:u32, 0x00a53374:u32[0..3], 0x00a678f4:f32{=20.0,300.5,480.0,700.0}}")
