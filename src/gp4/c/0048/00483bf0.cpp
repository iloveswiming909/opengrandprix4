#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00483bf0 {
    uint8_t Unknown00[0x80];
    int32_t Width80;
    int32_t Height84;
    uint8_t Unknown88[0x40494 - 0x88];
    uint8_t* BmpData40494;
    uint8_t Unknown40498[0x404b8 - 0x40498];
    uint8_t* Dest404b8;
};
#pragma pack(pop)

typedef void(__stdcall* DebugStringFn)(const char*);

// Copies a 64x64 byte window of the wrapped bitmap (m_bmpData) at offset (x, y) into the light map
// buffer at +0x404b8 (rows of 0x40 bytes).
// FUNCTION: GP4 0x00483bf0
int32_t __fastcall gp_cloud_UpdateTrackLightMap(Unknown_00483bf0* self, void* /*edx*/, int32_t x, int32_t y) {
    if (self->BmpData40494 == nullptr) {
        if (GP4_GLOBAL(uint8_t, 0x0064399a) != 0) {
            GP4_GLOBAL(uint8_t, 0x0064399a) = 0;
        }
        GP4_IAT(DebugStringFn, 0x5f0290)(GP4_ARRAY(const char, 0x00643ab0));
        return 1;
    }
    int row = 0;
    int off = 0;
    do {
        uint8_t* dst = self->Dest404b8 + off;
        int col = 0;
        do {
            int index = ((row + y) % self->Height84) * self->Height84 + (col + x) % self->Width80;
            dst[col] = self->BmpData40494[index];
            col++;
        } while (col < 0x40);
        off += 0x40;
        row++;
    } while (off < 0x1000);
    return 1;
}
GP4_IMPL(0x00483bf0, gp_cloud_UpdateTrackLightMap, "thiscall(ptr[0x404c4]:{0x80:i32[1..16], 0x84:i32[1..16], 0x40494:nptr[0x400]:bytes, 0x404b8:ptr[0x1000]:bytes}, i32[0..100], i32[0..100]) -> i32")
