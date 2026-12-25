#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00483cb0 {
    uint8_t Unknown00[0x6c];
    int32_t TileHeight6C;
    int32_t TileWidth70;
    int32_t TilesAcross74;
    int32_t TilesPerColumnDivisor78;
    uint8_t Unknown7C[4];
    int32_t Width80;
    int32_t Height84;
};
#pragma pack(pop)

// Fills one tile of a locked texture level 0: tile `index` is placed at column index % +0x74 and
// row index / +0x78. A8R8G8B8 textures take the 32-bit colour from 0x00482df0 (with the map
// coordinates advanced by `step`), other formats the 16-bit value from 0x00482fa0.
// FUNCTION: GP4 0x00483cb0
int32_t __fastcall FUN_00483cb0(Unknown_00483cb0* self, void* /*edx*/, IDirect3DTexture8* texture,
                                int index, int mapX, int mapY, int destX, int destY, int step) {
    int x0 = (index % self->TilesAcross74) * self->TileHeight6C;
    int y0 = (index / self->TilesPerColumnDivisor78) * self->TileWidth70;
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT locked;
    texture->GetLevelDesc(0, &desc);
    texture->LockRect(0, &locked, nullptr, 0);
    if (desc.Format == 0x15) {
        uint32_t* bits = (uint32_t*)locked.pBits;
        int yAcc = y0;
        for (int y = y0; y < self->TileHeight6C + y0; y += step) {
            uint32_t* dst = bits + ((destY - y0 + y) * (locked.Pitch / 4) + destX);
            yAcc += step;
            int v = yAcc / 40 + mapY;
            int xAcc = x0;
            for (int x = x0; x < self->TileWidth70 + x0; x += step) {
                xAcc += step;
                int col = (destX + x) % self->Width80;
                int row = (y + destY) % self->Height84;
                *dst = gp4::thiscall_<0x00482df0, uint32_t>(self, xAcc / 40 + mapX, v, col, row);
                dst += step;
            }
        }
    } else {
        uint16_t* bits = (uint16_t*)locked.pBits;
        int line = 0;
        for (int y = y0; y < self->TileHeight6C + y0; y++, line++) {
            uint16_t* dst = bits + (locked.Pitch / 2) * line;
            for (int x = x0; x < self->TileWidth70 + x0; x++) {
                int col = x % self->Width80;
                int row = y % self->Height84;
                *dst = (uint16_t)gp4::thiscall_<0x00482fa0, int>(self, mapX, mapY, col, row);
                dst++;
            }
        }
    }
    texture->UnlockRect(0);
    return 1;
}
GP4_IMPL(0x00483cb0, FUN_00483cb0, "thiscall(ptr[0x404c0]:{0x6c:i32[0..4], 0x70:i32[0..4], 0x74:i32[1..4], 0x78:i32[1..4], 0x7c:i32[1..16], 0x80:i32[1..8], 0x84:i32[1..8], 0:ptr[0x1100]:bytes, 0x40494:ptr[0x2100]:bytes, 0x404a4:i32}, ptr[16]:com=IDirect3DTexture8, i32[0..15], i32[0..31], i32[0..15], i32[0..3], i32[0..3], i32{=1,4}) -> i32; comfail=off; gfields={0x00643998:u8{=0,1}, 0x00643999:u8{=0,1}, 0x00a4bfd8*256/4:u32}")
