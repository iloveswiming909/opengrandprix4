#include <gp4/gp4.h>

struct LockOut004a61a0 {
    int32_t pitch;
    uint8_t* bits;
    uint32_t rest[2];
};

struct LockRect004a61a0 {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
};

static __declspec(noinline) void* Rend_TexMgr004a61a0() {
    uint8_t* root = reinterpret_cast<uint8_t*>(GP4_GLOBAL(void*, 0x00a4dc28));
    return *reinterpret_cast<void**>(root + 4);
}

static __declspec(noinline) int32_t Rend_UploadPalettedTileBody(int32_t& tileSlot, uintptr_t& sourceSlot) {
    int32_t tile = tileSlot;
    uint8_t* source = reinterpret_cast<uint8_t*>(sourceSlot);
    int32_t width;
    if (tile == 0x313) {
        width = 0x100;
        tileSlot = 0x20;
    } else if (tile <= 0x313 || tile > 0x317) {
        width = 0x40;
        tileSlot = 1;
    } else {
        width = 0x80;
        tileSlot = 4;
    }

    int32_t view;
    if (GP4_GLOBAL(int32_t, 0x00645950) == -1) {
        view = 0;
    } else {
        view = GP4_GLOBAL(int32_t, 0x00645950) - 1;
        if (view > 1) {
            GP4_GLOBAL(int32_t, 0x00645950) = GP4_GLOBAL(int32_t, 0x0064594c);
            view = GP4_GLOBAL(int32_t, 0x0064594c) - 1;
        }
    }

    int32_t tableIndex = view + tile * 2 - 0x626;
    int32_t sourceBase;
    if (GP4_GLOBAL(uint8_t, 0x00a709fa) == 0) {
        sourceBase = GP4_ARRAY(int32_t, 0x00a647a0)[tableIndex];
    } else {
        sourceBase = GP4_ARRAY(int32_t, 0x00a60720)[tableIndex];
    }
    int32_t diff = static_cast<int32_t>(sourceSlot) - sourceBase;
    int32_t top = (diff + ((diff >> 31) & 0xff)) >> 8;
    if (top < 0) {
        top = 0;
    }

    int32_t texA;
    int32_t texB;
    int32_t texIndex = tile - 0x313 + view * 12;
    if (tile == 0x313) {
        if (GP4_GLOBAL(uint8_t, 0x00a709fa) == 0) {
            texA = GP4_ARRAY(int32_t, 0x0065e430)[0];
            texB = GP4_ARRAY(int32_t, 0x0065e500)[0];
        } else {
            texA = GP4_ARRAY(int32_t, 0x0065e498)[0];
            texB = GP4_ARRAY(int32_t, 0x0065e568)[0];
        }
    } else if (GP4_GLOBAL(uint8_t, 0x00a709fa) == 0) {
        texA = GP4_ARRAY(int32_t, 0x0065e430)[texIndex];
        texB = GP4_ARRAY(int32_t, 0x0065e500)[texIndex];
    } else {
        texA = GP4_ARRAY(int32_t, 0x0065e498)[texIndex];
        texB = GP4_ARRAY(int32_t, 0x0065e568)[texIndex];
    }
    sourceSlot = static_cast<uintptr_t>(texA);

    void* manager = Rend_TexMgr004a61a0();
    int32_t mode = gp4::cdecl_<0x004ac290, int32_t>();
    int32_t rows = static_cast<int16_t>(tileSlot);
    int32_t rowWidth = static_cast<int16_t>(width);
    LockOut004a61a0 lockOut;
    LockRect004a61a0 rect;
    rect.left = 0;
    rect.top = top;

    if (mode == 0x15) {
        rect.right = rowWidth - 1;
        rect.bottom = top + rows;
        gp4::thiscall_<0x004514f0, uint8_t>(manager, texA, 0, &lockOut, &rect, 0);
        int32_t pitchDwords = lockOut.pitch / 4;
        uint32_t* outRow = reinterpret_cast<uint32_t*>(lockOut.bits);
        uint8_t* inRow = source;
        tileSlot = rows;
        if (rows > 0) {
            do {
                uint32_t* out = outRow;
                uint8_t* in = inRow;
                if (rowWidth > 0) {
                    int32_t count = rowWidth;
                    do {
                        uint32_t pixel = *in++;
                        uint32_t high = pixel >> 5;
                        uint32_t index = (pixel & 0x1f) + high * 0x20;
                        *out++ = GP4_ARRAY(uint32_t, 0x00a64808)[index] |
                                 GP4_ARRAY(uint32_t, 0x0064acc0)[high];
                        --count;
                    } while (count != 0);
                }
                outRow = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(outRow) + pitchDwords * 4);
                inRow += 0x100;
                --tileSlot;
            } while (tileSlot != 0);
        }
        return gp4::thiscall_<0x00451540, uint8_t>(manager, texA, 0);
    }

    rect.right = rowWidth;
    rect.bottom = top + rows;
    gp4::thiscall_<0x004514f0, uint8_t>(manager, texA, 0, &lockOut, &rect, 0);
    int32_t pitchAWords = lockOut.pitch / 2;
    uint8_t* outA = lockOut.bits;
    gp4::thiscall_<0x004514f0, uint8_t>(manager, texB, 0, &lockOut, &rect, 0);
    int32_t pitchBWords = lockOut.pitch / 2;
    uint8_t* outB = lockOut.bits;

    uint8_t* textureRecord = nullptr;
    if (texB != -1) {
        uint8_t* records = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(manager) + 0x24);
        textureRecord = records + static_cast<uint32_t>(texB) * 0x4c;
    }
    bool useAltPalette = *reinterpret_cast<int32_t*>(textureRecord + 0x14) == 0x1a;
    *reinterpret_cast<uint8_t*>(&tileSlot) = useAltPalette ? 1 : 0;

    if (rows > 0) {
        uint32_t strideB = (static_cast<uint32_t>(pitchBWords) & 0xffff) * 2;
        int32_t rowsLeft = rows;
        do {
            uint8_t* in = source + static_cast<uint32_t>(rows - rowsLeft) * 0x100;
            uint8_t* rowA = outA;
            uint8_t* rowB = outB;
            if (rowWidth > 0) {
                int32_t count = rowWidth;
                do {
                    uint32_t pixel = *in;
                    uint16_t paletteValue;
                    if (useAltPalette) {
                        paletteValue = GP4_ARRAY(uint16_t, 0x0064acf0)[pixel >> 5];
                    } else {
                        paletteValue = GP4_ARRAY(uint16_t, 0x0064ace0)[pixel >> 5];
                    }
                    *reinterpret_cast<uint16_t*>(rowB) = paletteValue;
                    uint32_t sparseIndex = pixel << 8;
                    uint32_t tableIndex2 = GP4_ARRAY(uint8_t, 0x00937e08)[sparseIndex];
                    *reinterpret_cast<uint16_t*>(rowA) = GP4_ARRAY(uint16_t, 0x006e2568)[tableIndex2 * 2];
                    ++in;
                    rowA += 2;
                    rowB += 2;
                    --count;
                } while (count != 0);
            }
            outA += static_cast<uint32_t>(pitchAWords) * 2;
            outB += strideB;
            --rowsLeft;
        } while (rowsLeft != 0);
    }

    gp4::thiscall_<0x00451540, uint8_t>(manager, texA, 0);
    return gp4::thiscall_<0x00451540, uint8_t>(manager, texB, 0);
}

// FUNCTION: GP4 0x004a61a0
int32_t __cdecl Rend_UploadPalettedTile(int32_t arg0, uintptr_t arg1) {
    return Rend_UploadPalettedTileBody(arg0, arg1);
}
GP4_IMPL(0x004a61a0, Rend_UploadPalettedTile, "cdecl(i32{=0x312,0x313,0x315,0x318}, ptr[0x2000]:bytes) -> i32; globals=fuzz:i32; comfail=off; gfields={0x00645950:i32{=0xffffffff,1,2,3}, 0x0064594c:i32[1..2], 0x00a709fa:u8{=0,1}, 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x0065e428*106/4:i32[0..7], 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x2f8]:{0x38*8/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*8/0x4c:u32{=0x1a,0}}}}}")
