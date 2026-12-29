#include <gp4/gp4.h>
#include <string.h>

#define g_bD3DInitialized GP4_GLOBAL(uint8_t, 0x00a562e8)
#define g_bMenuInitialized GP4_GLOBAL(uint8_t, 0x00a562e9)
#define g_pD3DEngine GP4_GLOBAL(uint8_t*, 0x00a4dc28)
#define g_pFontManager GP4_GLOBAL(void*, 0x00a502e4)
#define g_pD3DDevice GP4_GLOBAL(void*, 0x00a6c0fc)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

static int CompareLanguage(const char* name) {
    return gp4::cdecl_<0x005dc930, int>(GP4_ARRAY(const char, 0x008339b4), name);
}

// Sets up the D3D engine object, the font manager, the status text, the animation buffers and the menu.
// FUNCTION: GP4 0x00498220
int __cdecl D3D_Init() {
    gp4::cdecl_<0x0046b080, int>(GP4_ARRAY(const char, 0x0064a6dc));
    if (g_bD3DInitialized == 1) gp4::cdecl_<0x004985b0, int>();
    g_bD3DInitialized = 1;
    gp4::cdecl_<0x004e5400, int>();

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    void* mem = heapAlloc(getProcessHeap(), 0, 0x2ba0);
    uint8_t* engine =
        mem ? (uint8_t*)gp4::thiscall_<0x0044a310, int>(mem, g_pD3DDevice) : 0;
    g_pD3DEngine = engine;
    gp4::thiscall_<0x0044a280, int>(engine, GP4_GLOBAL(uint32_t, 0x00ae6684),
                                    GP4_GLOBAL(uint32_t, 0x00ae6694), GP4_ARRAY(uint8_t, 0x00ae6620));
    gp4::thiscall_<0x00451b20, int>(*(void**)(g_pD3DEngine + 4));
    gp4::thiscall_<0x00451bb0, int>(*(void**)(g_pD3DEngine + 4));
    gp4::thiscall_<0x00451c90, int>(*(void**)(g_pD3DEngine + 4));

    void* diag = (void*)gp4::thiscall_<0x0044d190, int>(g_pD3DEngine, GP4_ARRAY(const char, 0x0064a6c8), 1);
    uint8_t* engineNow = g_pD3DEngine;
    memcpy(GP4_ARRAY(uint32_t, 0x00a519f0), diag, 0x15a * 4);
    char* names = *(char**)(engineNow + 4);
    strcpy(names + 0x457, GP4_ARRAY(const char, 0x009fb2d4));
    strcpy(names + 0x4d7, GP4_ARRAY(const char, 0x00644d70));

    if (GP4_GLOBAL(uint32_t, 0x00abc0b0) == 0) {
        void* p = heapAlloc(getProcessHeap(), 0, 0x404c0);
        GP4_GLOBAL(int, 0x00a51fd0) = p ? gp4::thiscall_<0x00482c20, int>(p) : 0;
    }

    gp4::cdecl_<0x0046b080, int>(GP4_ARRAY(const char, 0x0064a6bc));
    void* font;
    int cmp = CompareLanguage(GP4_ARRAY(const char, 0x0064a5a0));
    if (cmp == 0) {
        void* p = heapAlloc(getProcessHeap(), cmp, 0x188);
        font = p ? (void*)gp4::thiscall_<0x00475f70, int>(p, g_pD3DEngine, 0, GP4_ARRAY(const char, 0x0064a6b4)) : 0;
    } else if ((cmp = CompareLanguage(GP4_ARRAY(const char, 0x0064a594))) == 0) {
        void* p = heapAlloc(getProcessHeap(), cmp, 0x188);
        font = p ? (void*)gp4::thiscall_<0x00475f70, int>(p, g_pD3DEngine, 1, GP4_ARRAY(const char, 0x0064a6b4)) : 0;
    } else if ((cmp = CompareLanguage(GP4_ARRAY(const char, 0x0064a58c))) == 0) {
        void* p = heapAlloc(getProcessHeap(), cmp, 0x188);
        font = p ? (void*)gp4::thiscall_<0x00475f70, int>(p, g_pD3DEngine, 2, GP4_ARRAY(const char, 0x0064a6b4)) : 0;
    } else if ((cmp = CompareLanguage(GP4_ARRAY(const char, 0x0064a580))) == 0) {
        void* p = heapAlloc(getProcessHeap(), cmp, 0x188);
        font = p ? (void*)gp4::thiscall_<0x00475f70, int>(p, g_pD3DEngine, 5, GP4_ARRAY(const char, 0x0064a6b4)) : 0;
    } else if (CompareLanguage(GP4_ARRAY(const char, 0x0064a578)) == 0) {
        void* p = heapAlloc(getProcessHeap(), 0, 0x188);
        font = p ? (void*)gp4::thiscall_<0x00475f70, int>(p, g_pD3DEngine, 3, GP4_ARRAY(const char, 0x0064a6b4)) : 0;
    } else {
        void* p = heapAlloc(getProcessHeap(), 0, 0x188);
        font = p ? (void*)gp4::thiscall_<0x00475f70, int>(p, g_pD3DEngine, 0, GP4_ARRAY(const char, 0x0064a6b4)) : 0;
    }
    g_pFontManager = font;
    gp4::thiscall_<0x00476580, int>(font, 0x43);
    gp4::cdecl_<0x0046b110, int>();

    gp4::cdecl_<0x0046b080, int>(GP4_ARRAY(const char, 0x0064a6a4));
    gp4::cdecl_<0x004acb50, int>(g_pD3DEngine, g_pD3DDevice, g_pFontManager, GP4_GLOBAL(uint32_t, 0x00ae6620),
                                 GP4_GLOBAL(uint32_t, 0x00ae6624));
    gp4::cdecl_<0x0046b110, int>();

    gp4::cdecl_<0x0046b080, int>(GP4_ARRAY(const char, 0x0064a68c));
    if (GP4_GLOBAL(uint32_t, 0x00abc0b0) == 0) {
        void* a = heapAlloc(getProcessHeap(), 0, 0x66c);
        GP4_GLOBAL(void*, 0x00a539bc) = a;
        gp4::thiscall_<0x004f9680, int>(a);
        void* b = heapAlloc(getProcessHeap(), 0, 0x70);
        GP4_GLOBAL(void*, 0x00a539c0) = b;
        gp4::thiscall_<0x004d8940, int>(b, GP4_GLOBAL(void*, 0x00a539bc), GP4_GLOBAL(int, 0x00aa1b48),
                                        GP4_GLOBAL(int, 0x00aa1b4c));
    }
    gp4::cdecl_<0x0046b110, int>();

    gp4::cdecl_<0x0046b080, int>(GP4_ARRAY(const char, 0x0064a680));
    void* leaving = (void*)gp4::thiscall_<0x0044d190, int>(g_pD3DEngine, GP4_ARRAY(const char, 0x0064a66c), 1);
    const uint8_t menuDone = g_bMenuInitialized;
    memcpy(GP4_ARRAY(uint32_t, 0x00a519f0), leaving, 0x15a * 4);
    if (!menuDone) {
        gp4::cdecl_<0x004ffc90, int>();
        g_bMenuInitialized = 1;
    }
    gp4::cdecl_<0x0046b110, int>();
    return gp4::cdecl_<0x0046b110, int>();
}
GP4_IMPL(0x00498220, D3D_Init,
    "cdecl() -> i32; globals=layout=d3ddev_00a6c0fc; "
    "gfields={0x00a562e8:u16{=0,0x0001,0x0100}, 0x00abc0b0:u32{=0,1}, 0x00a05c34:u32[0..5], 0x00a663b4:u32{=1}, "
    "0x008339b4:u32{=0x6c676e65,0x6e617266,0x74756564,0x6c617469,0x61707365,0x6e616c78}, "
    "0x008339b8:u32{=0x00687369,0x736961e7,0x00686373,0x6f6e6169,0x006c6ff1}, 0x008339bc:u32{=0}, "
    "0x00ae6620:u32{=0x280,0x320,0x400}, 0x00ae6624:u32{=0x1e0,0x258,0x300}, "
    "0x00ae6684:u32, 0x00ae6694:u32, 0x009fb2d4*3/1:u8{=0,0x41,0x42}, 0x009fb2d7:u8{=0}, "
    "0x00b2dd0c:ptr[0x2800]:{0:u32{=0}}, 0x00b471c4:ptr[0x800]:{0:u32{=0}}, "
    "0x0066a6b0:u32{=0}, 0x0066b338:u32{=0}, 0x0066b188:u32{=0}, 0x0066b2f0:u32{=0}, 0x0066b810:u32{=0}, "
    "0x008339ae:u8{=3}, 0x00abc078:u32{=0}}; "
    "comfail=fail:CreateTexture; allocfail=0x404c0#1; maxinsn=60000000; wall=3600")
