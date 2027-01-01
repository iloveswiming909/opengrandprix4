#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TexturePaths_0044f4f0 {
    uint8_t Unknown00[0x48];
    char Drive48[3];
    char Dir4b[0x100];
    char Path14b[0x100];
};
#pragma pack(pop)

typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void*(__stdcall* GetProcessHeap_t)();

#define DAT_0063e88c GP4_GLOBAL(uint16_t, 0x0063e88c)

// Copies the texture path argument, strips the file name (everything after the last backslash when
// a dot follows it), splits drive and directory into the object and ensures a trailing backslash.
// FUNCTION: GP4 0x0044f4f0
void __cdecl SetTextureBasePath(gp4::Regs* r, const char* path) {
    TexturePaths_0044f4f0* self = reinterpret_cast<TexturePaths_0044f4f0*>(r->ecx);
    char* tmp = gp4::cdecl_<0x0046aee0, char*>(0, path, 0);
    const char* s = tmp;
    char* d = self->Path14b;
    char c;
    do {
        c = *s++;
        *d++ = c;
    } while (c != 0);
    char* dot = gp4::cdecl_<0x005db3d0, char*>(self->Path14b, 0x2e);
    if (dot != 0) {
        char* bs = gp4::cdecl_<0x005db3d0, char*>(self->Path14b, 0x5c);
        if (bs != 0 && bs < dot) {
            bs[1] = 0;
        }
    }
    gp4::cdecl_<0x005db27f, int>(self->Path14b, self->Drive48, self->Dir4b, 0, 0);
    if (self->Drive48[0] == 0) {
        char drv = gp4::cdecl_<0x005db23c, char>();
        self->Drive48[1] = 0x3a;
        self->Drive48[0] = drv + 0x40;
        self->Drive48[2] = 0;
    }
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    heapFree(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, tmp);
    int len = 0;
    while (self->Dir4b[len] != 0) {
        len++;
    }
    r->eax = 0;
    if (self->Dir4b[len - 1] != 0x5c) {
        *reinterpret_cast<uint16_t*>(&self->Dir4b[len]) = DAT_0063e88c;
        r->ecx = static_cast<uint32_t>(-len - 2);
        r->edx = (r->edx & 0xffff0000u) | DAT_0063e88c;
    } else {
        r->ecx = static_cast<uint32_t>(len);
    }
}
GP4_IMPL(0x0044f4f0, SetTextureBasePath, "regs(ecx:ptr[0x300]:bytes, edx:u32, arg0:ptr[0x20]:{0:u8{=0x41,0x41,0x2e,0x5c}, 1:u8{=0x3a,0x42,0x2e}, 2:u8{=0x5c,0x41,0}, 3*6/2:u8{=0x41,0x42,0x2e,0}, 4*6/2:u8{=0x41,0x5c,0x2e,0}, 15:u8{=0}}) -> (eax, ecx, edx); pop=4; model=0x46aee0")
