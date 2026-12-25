#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <string.h>

#define g_artPath GP4_ARRAY(char, 0x00a60678)
#define g_bmpPath GP4_ARRAY(char, 0x00a606c8)

static inline char* FindChar(char* s, char c) {
    while (*s != c && *s != '\0') {
        s++;
    }
    return s;
}

// Tries to load g_artPath with the back buffer's format and releases it again: true if it loads.
static inline bool CanLoad(int32_t format) {
    IDirect3DTexture8* texture;
    if (gp4::cdecl_<0x0050a2f0, int>(GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc), g_artPath, &texture, format) >= 0) {
        texture->Release();
        return true;
    }
    return false;
}

// Picks the replacement bitmap for a .jam texture: "<name>_art.bmp", else "<name>.bmp", under
// gp3jamsh\Techjam and then (for gp3jams paths) under gp3bmp\. Returns the path that loads, else null.
// FUNCTION: GP4 0x004a9b90
char* __cdecl FUN_004a9b90(const char* path) {
    char name[128];
    D3DSURFACE_DESC desc;
    strcpy(name, path);
    gp4::cdecl_<0x0046f430, void>(name);
    if (gp4::cdecl_<0x005db400, const char*>(path, "gamejams") != nullptr) {
        strcpy(g_artPath, "Don't want this in hardware");
        return nullptr;
    }
    strcpy(g_artPath, "gp3jamsh\\Techjam");
    strcpy(g_bmpPath, g_artPath);

    char* p = FindChar(name, '.');
    p[1] = 'b';
    p[2] = 'm';
    p[3] = 'p';
    while (*p != '\\' && p != name) {
        p--;
    }
    strcat(g_bmpPath, p);
    strcat(g_artPath, p);
    *FindChar(g_artPath, '.') = '\0';
    strcat(g_artPath, "_art.bmp");

    GP4_GLOBAL(IDirect3DSurface8*, 0x00a6e204)->GetDesc(&desc);
    if (CanLoad(desc.Format)) {
        return g_artPath;
    }
    strcpy(g_artPath, g_bmpPath);
    if (CanLoad(desc.Format)) {
        return g_artPath;
    }

    if (gp4::cdecl_<0x005db400, const char*>(path, "gp3jams") != nullptr) {
        strcpy(g_artPath, "gp3bmp\\");
        char* rest = FindChar(name, '\\') + 1;
        if (gp4::cdecl_<0x005db400, const char*>(path, "main") == nullptr &&
            gp4::cdecl_<0x005db400, const char*>(path, "liveries") == nullptr) {
            char* dir = FindChar(rest, '\\') - 3;
            dir[0] = 'p';
            dir[1] = 'i';
            dir[2] = 'c';
        }
        strcat(g_artPath, rest);
        strcpy(g_bmpPath, g_artPath);
        char* dot = FindChar(g_bmpPath, '.');
        dot[1] = 'b';
        dot[2] = 'm';
        dot[3] = 'p';
        *FindChar(g_artPath, '.') = '\0';
        strcat(g_artPath, "_art.bmp");
        if (CanLoad(desc.Format)) {
            return g_artPath;
        }
        strcpy(g_artPath, g_bmpPath);
        if (CanLoad(desc.Format)) {
            return g_artPath;
        }
    }
    strcpy(g_artPath, "None");
    return nullptr;
}
GP4_IMPL(0x004a9b90, FUN_004a9b90, "cdecl(ptr[0x40]:{0:u32{=0x6a337067,0x6a337067,0x6a337067,0x656d6167,0x61615c61},4:u32{=0x5c736d61,0x5c736d61,0x736d616a,0x5c415341},8:u32{=0x6e69616d,0x6576696c,0x5c62615c,0x5c434241,0x64636261},12:u32{=0x73656972,0x64636261,0x5c6b6364,0x615c6261},16:u32{=0x6d616a2e,0x4d414a2e,0x6362612e},20:u32{=0}}) -> u32; gfields={0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, 0x00a6e204:ptr[16]:com=IDirect3DSurface8}")
