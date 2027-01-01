#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Bitmap_004839d0 {
    int32_t bmType;
    int32_t bmWidth;
    int32_t bmHeight;
    int32_t bmWidthBytes;
    uint16_t bmPlanes;
    uint16_t bmBitsPixel;
    uint8_t* bmBits;
};
struct CloudMap_004839d0 {
    uint8_t Unknown00[0x68];
    int32_t Field68;
    uint8_t Unknown6c[0x40490 - 0x6c];
    void* Bitmap40490;
    uint8_t* BmpData40494;
    uint8_t Unknown40498[4];
    int32_t Loaded4049c;
};
#pragma pack(pop)

typedef int(__stdcall* DeleteObjectFn)(void*);
typedef void*(__stdcall* LoadImageFn)(void*, const char*, uint32_t, int, int, uint32_t);
typedef int(__stdcall* GetObjectFn)(void*, int, void*);

// Loads an 8-bit 512x512 cloud bitmap, rescales its bytes and smooths it.
// FUNCTION: GP4 0x004839d0
int32_t __fastcall LoadCloudBitmapIntoD3DObject(CloudMap_004839d0* self, void* /*edx*/, const char* path) {
    self->Field68 = 0;
    self->Loaded4049c = 0;
    if (self->Bitmap40490 != nullptr) {
        GP4_IAT(DeleteObjectFn, 0x5f00b0)(self->Bitmap40490);
        self->Bitmap40490 = nullptr;
    }
    void* image = GP4_IAT(LoadImageFn, 0x5f02c0)(nullptr, path, 0, 0, 0, 0x2010);
    self->Bitmap40490 = image;
    if (image != nullptr) {
        Bitmap_004839d0 bm;
        GP4_IAT(GetObjectFn, 0x5f007c)(image, 0x18, &bm);
        if (bm.bmPlanes == 1 && bm.bmBitsPixel == 8 && bm.bmWidth == 0x200) {
            uint8_t* p = bm.bmBits;
            self->Loaded4049c = 1;
            self->BmpData40494 = p;
            int rows = 0x200;
            do {
                int cols = 0x200;
                do {
                    *p = (uint8_t)(0x78 - (char)((*p * 100) / 256));
                    p++;
                } while (--cols != 0);
            } while (--rows != 0);
            gp4::thiscall_<0x00483830, int>(self, self->BmpData40494, 0x200, 0x200);
            return 1;
        }
    }
    return 0;
}
GP4_IMPL(0x004839d0, LoadCloudBitmapIntoD3DObject, "thiscall(ptr[0x404a0]:{0x40490:u32{=0,0x1234}}, ptr[0x20]:{0*8/1:u8{=0x41,0x42,0x2e}, 8:u8{=0}}) -> i32; maxinsn=40000000; model=0x483830")
