#include <gp4/gp4.h>
#include <string.h>

// Constructor of the GUI manager object: constructs members, copies the path strings, records the
// parent directory name of the first path, enumerates fonts and clears the GUI tables.
// FUNCTION: GP4 0x005b57d0
uint8_t* __fastcall FUN_005b57d0(uint8_t* self, void* /*edx*/, const char* path, const char* text,
                                 const char* location) {
    gp4::thiscall_<0x005c0250, void>(self + 0x14);
    gp4::thiscall_<0x005b5600, void>(self + 0x18);
    gp4::thiscall_<0x005bd350, void>(self + 0x54);
    gp4::thiscall_<0x005bd090, void>(self + 0x26d0);

    memset(GP4_ARRAY(uint32_t, 0x00b3d32c), 0, 0x80 * 4);
    self[0] = 0;
    GP4_GLOBAL(uint8_t, 0x00b47634) = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 0x26c8) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 0xc) = 0;
    self[0x68e] = 1;
    *(uint32_t*)(self + 0x26cc) = 0;
    GP4_GLOBAL(char*, 0x00b471c0) = (char*)(self + 0x26a4);

    strcpy(GP4_GLOBAL(char*, 0x009ed5d0), path);
    strcpy(GP4_GLOBAL(char*, 0x009ed5d4), path);
    strcpy(GP4_GLOBAL(char*, 0x009ed5d8), path);
    if (location == 0) {
        location = GP4_ARRAY(const char, 0x009ed5e0);
    }
    strcpy(GP4_GLOBAL(char*, 0x009ed5dc), location);

    const char* p = path;
    while (*p != '\0') {
        ++p;
    }
    while (*p != '\\') {
        --p;
    }
    do {
        --p;
    } while (*p != '\\');
    strcpy(GP4_GLOBAL(char*, 0x00b471c0), p);
    ++p;
    char* out = GP4_GLOBAL(char*, 0x00b471c0);
    while (*p != '\\') {
        *out++ = *p++;
    }
    *out = '\0';

    gp4::thiscall_<0x005b96c0, void>(GP4_ARRAY(uint8_t, 0x00b2ec28));

    *(uint32_t*)(self + 0x640) = 0;
    *(uint32_t*)(self + 0x65c) = 1;
    *(char**)(self + 0x660) = (char*)(self + 0x664);
    strcpy((char*)(self + 0x664), text);

    memset(GP4_ARRAY(uint32_t, 0x00b3d52c), 0, 0x2710 * 4);
    memset(GP4_ARRAY(uint32_t, 0x00b35afc), 0, 0x3e8 * 4);
    memset(GP4_ARRAY(uint32_t, 0x00b2f494), 0, 0x400 * 4);
    memset(GP4_ARRAY(uint32_t, 0x00b4716c), 0, 6 * 4);
    memset(GP4_ARRAY(uint32_t, 0x00b3d314), 0, 6 * 4);

    GP4_GLOBAL(uint8_t*, 0x00b47644) = self;
    *(uint32_t*)(self + 0x26a0) = 0;
    self[0x68d] = 0;
    self[0x68f] = 1;
    self[0x2694] = 0;
    self[0x2695] = 0;
    self[0x2696] = 0;
    self[0x2697] = 0;
    self[0x2698] = 0;
    self[0x26c4] = 0;
    self[0x2699] = 0;
    *(uint32_t*)(self + 0x269c) = 0;
    self[1] = 0;
    self[0x648] = 0;
    self[0x26c5] = 0;
    return self;
}
GP4_IMPL(0x005b57d0, FUN_005b57d0, "thiscall(ptr[0x2800]:bytes, ptr[0x20]:{0:u8{=0x5c}, 1*3/1:u8{=0x41,0x42,0x5c}, 4:u8{=0x5c}, 5*4/1:u8{=0x41,0x5c,0}, 9:u8{=0}}, ptr[0x20]:{0*8/1:u8{=0x41,0x42,0}, 8:u8{=0}}, nptr[0x20]:{0*8/1:u8{=0x41,0x42,0}, 8:u8{=0}}) -> u32; gfields={0x009ed5d0:ptr[0x40]:bytes, 0x009ed5d4:ptr[0x40]:bytes, 0x009ed5d8:ptr[0x40]:bytes, 0x009ed5dc:ptr[0x40]:bytes, 0x00b2e80c:ptr[16]:com=IDirectInput8A, 0x00ae6adc:u32{=0,0x1234}, 0x00b47728:nptr[16]:com=IDirectInputDevice8A, 0x00b2dd10:u32{=0,0x5678}}")
