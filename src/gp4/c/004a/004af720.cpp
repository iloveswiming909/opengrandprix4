#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004af720 {
    uint8_t Unknown00[0xf0];
    IDirect3DVertexBuffer8* VertexBuffer;
    uint32_t Width;
    uint32_t Height;
    uint8_t Unknownfc[4];
};
#pragma pack(pop)

using gp4::x87::Ext;

static inline Ext ext_u32(uint32_t x) {
    return gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(x)));
}

static inline bool compare_testah44_odd(uint16_t status) {
    const uint32_t masked = (status >> 8) & 0x44;
    return ((masked & 0x40) != 0) != ((masked & 0x04) != 0);
}

static inline void store_f32(uint8_t* p, float v) {
    *reinterpret_cast<float*>(p) = v;
}

static inline void store_u32(uint8_t* p, uint32_t v) {
    *reinterpret_cast<uint32_t*>(p) = v;
}

// Builds the two triangles of one grid cell into the locked vertex buffer.
// FUNCTION: GP4 0x004af720
void __fastcall VertexGrid_WriteCell(Unknown_004af720* self, void* /*edx*/, uint32_t* rectInput) {
    uint32_t rect[6];
    if (self->VertexBuffer == nullptr) {
        return;
    }
    if (rectInput != nullptr) {
        for (int i = 0; i < 6; ++i) {
            rect[i] = rectInput[i];
        }
    } else {
        gp4::cdecl_<0x00499f50, void>(rect);
    }

    IDirect3DVertexBuffer8* vertexBuffer = self->VertexBuffer;
    uint8_t* vertices = nullptr;
    const int lockResult = vertexBuffer->Lock(0, 0, &vertices, 0x2000);

    float angleScaleCount = 32.0f;
    float edgeWaveScale = 0.0052083335f;
    float noiseScale = 0.0026041667f;
    const uint16_t widthCompare = gp4::x87::fcom(ext_u32(self->Width), gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428)));
    bool resetDimensions = compare_testah44_odd(widthCompare);
    if (!resetDimensions) {
        const uint16_t heightCompare = gp4::x87::fcom(ext_u32(self->Height), gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428)));
        resetDimensions = compare_testah44_odd(heightCompare);
    }
    if (resetDimensions) {
        angleScaleCount = 1.0f;
        self->Height = 1;
        self->Width = 1;
        edgeWaveScale = 0.0f;
        noiseScale = 0.0f;
    }
    if (lockResult < 0) {
        return;
    }

    uint8_t* out = vertices;
    uint32_t row = 0;
    uint32_t height = self->Height;
    if (height != 0) {
        while (true) {
            const uint32_t rowCount = height;
            uint32_t width = self->Width;
            const float verticalSpan = gp4::x87::narrow_f32(ext_u32(rect[3]));
            const float verticalBase = gp4::x87::narrow_f32(ext_u32(rect[1]));

            const Ext rowCountExt = ext_u32(rowCount);
            const Ext rowExt = ext_u32(row);
            const uint32_t nextRow = row + 1;
            const Ext nextRowExt = ext_u32(nextRow);

            float y0 = gp4::x87::narrow_f32(
                ((gp4::x87::ext_f32(verticalSpan) * rowExt) / rowCountExt) + gp4::x87::ext_f32(verticalBase));
            float y1 = gp4::x87::narrow_f32(
                ((gp4::x87::ext_f32(verticalSpan) * nextRowExt) / rowCountExt) + gp4::x87::ext_f32(verticalBase));
            const float v0 = gp4::x87::narrow_f32(rowExt / rowCountExt);
            const float v1 = gp4::x87::narrow_f32(nextRowExt / rowCountExt);

            const Ext angle0 = ((rowExt * gp4::x87::ext_f32(angleScaleCount)) *
                                gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f084c))) / rowCountExt;
            const float wave0 = gp4::x87::narrow_f32(gp4::x87::fsin(angle0) * gp4::x87::ext_f32(edgeWaveScale));
            const Ext angle1 = ((nextRowExt * gp4::x87::ext_f32(angleScaleCount)) *
                                gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f084c))) / rowCountExt;
            const float wave1 = gp4::x87::narrow_f32(gp4::x87::fsin(angle1) * gp4::x87::ext_f32(edgeWaveScale));
            float wave0Copy = wave0;
            float wave1Copy = wave1;

            if (width != 0) {
                uint32_t column = 0;
                while (true) {
                    const float horizontalSpan = gp4::x87::narrow_f32(ext_u32(rect[2]));
                    const float horizontalBase = gp4::x87::narrow_f32(ext_u32(rect[0]));
                    const Ext widthExt = ext_u32(width);
                    const Ext columnExt = ext_u32(column);
                    const uint32_t nextColumn = column + 1;
                    const Ext nextColumnExt = ext_u32(nextColumn);
                    const Ext centre = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424));

                    const float x0 = gp4::x87::narrow_f32(
                        (((columnExt * gp4::x87::ext_f32(horizontalSpan)) / widthExt) +
                         gp4::x87::ext_f32(horizontalBase)) - centre);
                    const float nextColumnAsFloat = gp4::x87::narrow_f32(nextColumnExt);
                    const float x1 = gp4::x87::narrow_f32(
                        (((nextColumnExt * gp4::x87::ext_f32(horizontalSpan)) / widthExt) +
                         gp4::x87::ext_f32(horizontalBase)) - centre);

                    y0 = gp4::x87::narrow_f32(gp4::x87::ext_f32(y0) - centre);
                    y1 = gp4::x87::narrow_f32(gp4::x87::ext_f32(y1) - centre);

                    const float vertexWave0 = wave0Copy;
                    const float vertexWave1 = wave1Copy;
                    const int randomValue = gp4::cdecl_<0x005db0e7, int>();
                    const Ext noise = (((gp4::x87::ext_i32(randomValue) *
                                         gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04e0))) - centre) *
                                       gp4::x87::ext_f32(noiseScale));
                    const Ext nextU = gp4::x87::ext_f32(nextColumnAsFloat) / widthExt;
                    const Ext nextUWave0 = nextU + gp4::x87::ext_f32(wave0);
                    const Ext nextUWave1 = nextU + gp4::x87::ext_f32(wave1);
                    const float u2 = gp4::x87::narrow_f32(nextUWave1);
                    const float u1 = gp4::x87::narrow_f32(noise + nextUWave0);
                    wave0Copy = u1;
                    wave1Copy = u2;

                    store_f32(out + 0x00, x0);
                    store_f32(out + 0x04, y0);
                    store_f32(out + 0x08, 0.1f);
                    store_f32(out + 0x0c, 1.0f);
                    store_u32(out + 0x10, 0xffffffffu);
                    store_f32(out + 0x14, vertexWave0);
                    store_f32(out + 0x18, v0);

                    store_f32(out + 0x1c, x1);
                    store_f32(out + 0x20, y0);
                    store_f32(out + 0x24, 0.1f);
                    store_f32(out + 0x28, 1.0f);
                    store_u32(out + 0x2c, 0xffffffffu);
                    store_f32(out + 0x30, u1);
                    store_f32(out + 0x34, v0);

                    store_f32(out + 0x38, x1);
                    store_f32(out + 0x3c, y1);
                    store_f32(out + 0x40, 0.1f);
                    store_f32(out + 0x44, 1.0f);
                    store_u32(out + 0x48, 0xffffffffu);
                    store_f32(out + 0x4c, u2);
                    store_f32(out + 0x50, v1);

                    for (uint32_t i = 0; i < 0x1c; ++i) {
                        out[0x54 + i] = out[i];
                    }
                    for (uint32_t i = 0; i < 0x1c; ++i) {
                        out[0x70 + i] = out[0x38 + i];
                    }

                    store_f32(out + 0x8c, x0);
                    store_f32(out + 0x90, y1);
                    store_f32(out + 0x94, 0.1f);
                    store_f32(out + 0x98, 1.0f);
                    store_u32(out + 0x9c, 0xffffffffu);
                    store_f32(out + 0xa0, vertexWave1);
                    store_f32(out + 0xa4, v1);

                    out += 0xa8;
                    width = self->Width;
                    if (nextColumn >= width) {
                        break;
                    }
                    column = nextColumn;
                }
            }
            height = self->Height;
            if (nextRow >= height) {
                break;
            }
            row = nextRow;
        }
    }
    self->VertexBuffer->Unlock();
}
GP4_IMPL(0x004af720, VertexGrid_WriteCell, "thiscall(ptr[0x400]:{0xf0:ptr[16]:com=IDirect3DVertexBuffer8, 0xf4:u32{=1,2}, 0xf8:u32{=1,2}}, nptr[0x20]:u32[0..4]) -> void")
