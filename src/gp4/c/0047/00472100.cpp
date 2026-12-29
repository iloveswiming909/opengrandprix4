#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

typedef uint32_t (__stdcall* GetCurrentDirectoryA_t)(uint32_t, char*);
typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef int (__stdcall* OutputDebugStringA_t)(const char*);
typedef int (__stdcall* CreateScalableFontResourceA_t)(uint32_t, const char*, const char*, const char*);
typedef int (__stdcall* AddFontResourceA_t)(const char*);
typedef void* (__stdcall* CreateFontA_t)(int, int, int, int, int, uint32_t, uint32_t, uint32_t,
                                         uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, const char*);
typedef int (__stdcall* DeleteObject_t)(void*);
typedef int (__stdcall* RemoveFontResourceA_t)(const char*);

#define DAT_005f07d4 GP4_ARRAY(const char, 0x005f07d4)   // fallback (empty) font name
#define DAT_0063e88c GP4_ARRAY(const char, 0x0063e88c)   // font directory string
#define STR_NO_TEXTURE GP4_ARRAY(const char, 0x006429a0) // "CD3DFont::Create() - didn't create font texture"
#define STR_NO_16BIT_TEX GP4_ARRAY(const char, 0x006429d4)
#define STR_RESTORE_DEVICE GP4_ARRAY(const char, 0x00642a10)
#define STR_GP4FONT_CPP GP4_ARRAY(const char, 0x00642a50) // "GP4FONT.CPP"
#define STR_FOT GP4_ARRAY(const char, 0x00642a5c)        // ".fot"
#define STR_TTF GP4_ARRAY(const char, 0x00642a64)        // ".ttf"

#pragma pack(push, 1)
struct StrObj10 {            // refcounted-string object (0x00471df0 layout)
    uint32_t Flags00;
    uint8_t* Data04;         // just past a one-byte reference count
    uint32_t Unknown08;
    uint32_t Unknown0c;
};
struct FontCreateLocals {    // the original's stack locals E-0x154..E-0xc; aliasing preserved
    StrObj10 Obj154;         // +0x00
    int32_t Cell144;         // +0x10 (0x100/arg2)^2, read again for GlyphCache_RenderChars
    uint8_t Local140[16];    // +0x14
    uint8_t Local130[16];    // +0x24
    uint8_t Local120[16];    // +0x34
    int32_t This110;         // +0x44 (saved this, dead store)
    uint8_t Buf[0x100];      // +0x48 (GetCurrentDirectoryA buffer)
};
#pragma pack(pop)

static __declspec(noinline) void CopyByte(uint8_t* to, const uint8_t* from) { *to = *from; }

// FUNCTION: GP4 0x00472100
// Font builder (GP4FONT.CPP): builds the font path from the current directory, registers a
// scalable font resource, creates the per-size glyph textures and the record buffers.
// SEH prologue: returns this in eax and the entry SEH chain head in ecx (the caller reads both).
void __cdecl FUN_00472100(gp4::Regs* r) {
    uint8_t* self = (uint8_t*)(uintptr_t)r->ecx;
    const uint32_t a1 = GP4_REGS_ARG(0, uint32_t);  // ptr: [a1+4] buffer factory, [a1+8] -> this+0x478
    const int32_t  a2 = GP4_REGS_ARG(1, int32_t);   // font height divisor (0x100/a2), height = a2*8
    const uint32_t a3 = GP4_REGS_ARG(2, uint32_t);  // ptr to a string object (0x00475a60 arg0)
    const uint32_t a4 = GP4_REGS_ARG(3, uint32_t);  // ptr[0x10] (0x00475e20 arg2)
    const uint32_t a5 = GP4_REGS_ARG(4, uint32_t);  // 0x00475850 arg0 and edx at the last call
    const int32_t  a6 = GP4_REGS_ARG(5, int32_t);   // char -> 0x005dd19b -> this+0x64
    const int32_t  a7 = GP4_REGS_ARG(6, int32_t);   // record buffer size (a7/4 on iteration 0)
    const int32_t  a8 = GP4_REGS_ARG(7, int32_t);   // CreateFontA weight (400 or 700)
    const uint32_t a9 = GP4_REGS_ARG(8, uint32_t);  // color -> this+0x480
    const uint32_t seh = gp4::seh_head();           // entry fs:[0]; the original leaves it in ecx

    FontCreateLocals L = {};
    uint8_t unwritten[4];  // the original copies a stack byte it never wrote into each string object

    L.This110 = (int32_t)(uintptr_t)self;
    CopyByte(self + 0x34, unwritten);
    gp4::thiscall_<0x00471df0, int>(self + 0x34, 0);
    CopyByte(self + 0x44, unwritten);
    gp4::thiscall_<0x00471df0, int>(self + 0x44, 0);
    CopyByte(self + 0x54, unwritten);
    gp4::thiscall_<0x00471df0, int>(self + 0x54, 0);

    GP4_FIELD(uint8_t, self, 0x20) = 1;
    GP4_FIELD(uint8_t, self, 0x489) = 0;
    GP4_FIELD(uint8_t, self, 0x47e) = 0;
    GP4_FIELD(uint32_t, self, 0x478) = *(const uint32_t*)(a1 + 8);
    GP4_FIELD(float, self, 0x28) = 1.0f;
    GP4_FIELD(float, self, 0x24) = 1.0f;
    GP4_FIELD(uint32_t, self, 0x480) = a9;
    for (int k = 0; k < 0x100; ++k) *(uint32_t*)(self + 0x68 + 4 * k) = 0;

    const int32_t q = 0x100 / a2;              // idiv; a2 != 0 per spec
    const int32_t cell = q * q;                // imul
    L.Cell144 = cell;
    int32_t count = 0xff / cell + 1;           // idiv; inc
    GP4_FIELD(int32_t, self, 0x468) = count;
    if (count > 4) { count = 4; GP4_FIELD(int32_t, self, 0x468) = 4; }

    GP4_FIELD(uint8_t, self, 0x47d) = 0;
    GP4_FIELD(uint8_t, self, 0x64) = (uint8_t)gp4::cdecl_<0x005dd19b, int>((int)(int8_t)(a6 & 0xff));

    GP4_IAT(GetCurrentDirectoryA_t, 0x5f0298)(0x100, (char*)L.Buf);
    CopyByte(reinterpret_cast<uint8_t*>(&L.Obj154), unwritten);
    gp4::thiscall_<0x00471df0, int>(&L.Obj154, 0);

    uint32_t len = 0; while (L.Buf[len]) ++len;              // repne scasb
    if (gp4::thiscall_<0x00471f00, int>(&L.Obj154, len, 1) & 0xff) {
        uint8_t* dst = L.Obj154.Data04;
        const uint8_t* src = L.Buf;
        for (uint32_t k = len >> 2; k != 0; --k) { *(uint32_t*)dst = *(const uint32_t*)src; dst += 4; src += 4; }
        for (uint32_t k = len & 3; k != 0; --k) { *dst++ = *src++; }
        gp4::thiscall_<0x00471ee0, int>(&L.Obj154, len);
    }
    uint32_t dlen = 0; while (DAT_0063e88c[dlen]) ++dlen;
    gp4::thiscall_<0x00475b40, int>(&L.Obj154, DAT_0063e88c, dlen);
    gp4::thiscall_<0x00475a60, int>(&L.Obj154, a3, 0, 0xffffffffu);

    // string building, round 1 (0x00475cf0 is cdecl and takes no register inputs;
    // its edx output threads into the reg-input callees that follow it)
    gp4::Regs c1{};
    uint32_t args1[3] = {(uint32_t)(uintptr_t)L.Local120, (uint32_t)(uintptr_t)&L.Obj154,
                         (uint32_t)(uintptr_t)DAT_0063e88c};
    gp4::call_regs_cdecl(0x00475cf0, c1, args1);
    uint32_t uVar4 = c1.eax;

    gp4::Regs c2{};
    c2.edx = c1.edx;
    uint32_t args2[3] = {(uint32_t)(uintptr_t)L.Local130, uVar4, a4};
    gp4::call_regs_cdecl(0x00475e20, c2, args2);   // does not pop its arguments
    uVar4 = c2.eax;

    gp4::Regs c3{};
    uint32_t args3[3] = {(uint32_t)(uintptr_t)L.Local140, uVar4, (uint32_t)(uintptr_t)STR_TTF};
    gp4::call_regs_cdecl(0x00475cf0, c3, args3);
    uVar4 = c3.eax;

    gp4::Regs c4{};
    c4.ecx = (uint32_t)(uintptr_t)(self + 0x44);
    c4.edx = c3.edx;
    uint32_t args4[3] = {uVar4, 0, 0xffffffffu};
    gp4::call_regs_stdcall(0x00475850, c4, args4);  // pops its 3 arguments
    uVar4 = c4.eax;

    gp4::thiscall_<0x00471df0, int>(L.Local140, 1);
    gp4::thiscall_<0x00471df0, int>(L.Local130, 1);
    gp4::thiscall_<0x00471df0, int>(L.Local120, 1);

    // string building, round 2
    gp4::Regs c5{};
    uint32_t args5[3] = {(uint32_t)(uintptr_t)L.Local140, (uint32_t)(uintptr_t)&L.Obj154,
                         (uint32_t)(uintptr_t)DAT_0063e88c};
    gp4::call_regs_cdecl(0x00475cf0, c5, args5);
    uVar4 = c5.eax;

    gp4::Regs c6{};
    c6.edx = (uint32_t)(uintptr_t)L.Local130;      // lea edx at 0x00472359
    uint32_t args6[3] = {(uint32_t)(uintptr_t)L.Local130, uVar4, a4};
    gp4::call_regs_cdecl(0x00475e20, c6, args6);
    uVar4 = c6.eax;

    gp4::Regs c7{};
    uint32_t args7[3] = {(uint32_t)(uintptr_t)L.Local120, uVar4, (uint32_t)(uintptr_t)STR_FOT};
    gp4::call_regs_cdecl(0x00475cf0, c7, args7);
    uVar4 = c7.eax;

    gp4::Regs c8{};
    c8.ecx = (uint32_t)(uintptr_t)(self + 0x54);
    c8.edx = c7.edx;
    uint32_t args8[3] = {uVar4, 0, 0xffffffffu};
    gp4::call_regs_stdcall(0x00475850, c8, args8);
    uVar4 = c8.eax;

    gp4::thiscall_<0x00471df0, int>(L.Local120, 1);
    gp4::thiscall_<0x00471df0, int>(L.Local130, 1);
    gp4::thiscall_<0x00471df0, int>(L.Local140, 1);

    // release the string objects' blocks (0x005ddaa4 is the CRT release routine)
    uint8_t* s3data = *(uint8_t**)(self + 0x58);
    gp4::cdecl_<0x005ddaa4, int>(s3data ? (uint32_t)(uintptr_t)s3data : (uint32_t)(uintptr_t)DAT_005f07d4);
    uint8_t* s2data = *(uint8_t**)(self + 0x48);
    const char* s2 = s2data ? (const char*)s2data : DAT_005f07d4;
    const char* s3 = s3data ? (const char*)s3data : DAT_005f07d4;

    GP4_IAT(CreateScalableFontResourceA_t, 0x5f00a4)(0, s3, s2, 0);
    GP4_IAT(AddFontResourceA_t, 0x5f00a8)(s3);

    GP4_FIELD(uint8_t, self, 0x47c) = 0;
    GP4_FIELD(uint32_t, self, 0x474) = a1;
    for (int32_t k = 0; k < count; ++k) *(uint32_t*)(self + 4 * k) = 0;
    GP4_FIELD(uint32_t, self, 0x470) = 0;
    GP4_FIELD(uint32_t, self, 0x30) = 0;

    const uint32_t factory = *(const uint32_t*)(a1 + 4);
    const int32_t tvb = gp4::thiscall_<0x0044f0a0, int>((void*)factory, 0x15180, 0x208, 0, 0,
                                                        self + 0x470, STR_GP4FONT_CPP);
    if (tvb < 0) GP4_IAT(OutputDebugStringA_t, 0x5f0290)(STR_RESTORE_DEVICE);

    gp4::Regs c9{};
    c9.ecx = (uint32_t)(uintptr_t)(self + 0x34);
    c9.edx = a5;                                   // mov edx at 0x0047249a
    uint32_t args9[3] = {a5, 0, 0xffffffffu};
    gp4::call_regs_stdcall(0x00475850, c9, args9);

    uint8_t* s1data = *(uint8_t**)(self + 0x38);
    const char* str1 = s1data ? (const char*)s1data : DAT_005f07d4;
    void* hfont = GP4_IAT(CreateFontA_t, 0x5f00ac)(a2 * 8, 0, 0, 0, a8, 0, 0, 0, 1, 8, 0, 0, 2, str1);
    if (hfont == 0) goto done;

    for (int32_t i = 0; i < count; ++i) {
        IDirect3DDevice8* dev = GP4_GLOBAL(IDirect3DDevice8*, 0x00a6c0fc);
        IDirect3DTexture8** ppTex = (IDirect3DTexture8**)(self + 4 * i);
        if (GP4_GLOBAL(uint32_t, 0x009fa994) == 0) {
            const int32_t hr = dev->CreateTexture(0x100, 0x100, 1, 0, 0x1a, 1, ppTex);
            if (hr < 0) { GP4_IAT(OutputDebugStringA_t, 0x5f0290)(STR_NO_16BIT_TEX); goto done; }
        } else {
            const uint32_t fmt = (GP4_GLOBAL(uint32_t, 0x009fa9b0) == 1) ? 0x1c : 0x15;
            const int32_t hr = dev->CreateTexture(0x100, 0x100, 1, 0, fmt, 1, ppTex);
            if (hr < 0) { GP4_IAT(OutputDebugStringA_t, 0x5f0290)(STR_NO_TEXTURE); goto done; }
        }
        gp4::thiscall_<0x004727e0, int>(self, hfont, i, cell, 0xff, 0x100, 0x100);
    }

    // per-size record buffers: count+1 iterations (i = 0..count)
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    for (int32_t i = 0; i <= count; ++i) {
        const int32_t esi = (i == 0) ? (a7 / 4) : a7;
        void* heap = GP4_IAT(GetProcessHeap_t, 0x5f02a4)();
        uint8_t* ptr = (uint8_t*)heapAlloc(heap, 0, (uint32_t)esi * 36);
        uint8_t* rec = self + i * 340;
        *(uint32_t*)(rec + 0x5d4) = (uint32_t)(uintptr_t)ptr;
        *(uint32_t*)(rec + 0x5d8) = (uint32_t)(uintptr_t)ptr;
        *(uint32_t*)(rec + 0x5dc) = (uint32_t)(uintptr_t)(ptr + (uint32_t)esi * 1296);
    }

    GP4_IAT(DeleteObject_t, 0x5f00b0)(hfont);
    GP4_IAT(RemoveFontResourceA_t, 0x5f00b4)(s3);

    // max-accumulate over the (zeroed, hence null) pointer array at this+0x68, then divide
    GP4_FIELD(float, self, 0x2c) = 0.0f;
    uint8_t* p = self + 0x68;
    for (int32_t k = 0x100; k != 0; --k, p += 4) {
        const uint32_t e = *(const uint32_t*)p;
        if (e != 0) {
            const gp4::x87::Ext d = gp4::x87::ext_f32(*(const float*)(e + 0x10))
                                  - gp4::x87::ext_f32(*(const float*)(e + 8));
            const uint16_t sw = gp4::x87::fcom(d, gp4::x87::ext_f32(GP4_FIELD(float, self, 0x2c)));
            if ((sw & 0x4100) == 0) GP4_FIELD(float, self, 0x2c) = gp4::x87::narrow_f32(d);
        }
    }
    GP4_FIELD(float, self, 0x2c) = gp4::x87::narrow_f32(
        gp4::x87::ext_f32(GP4_FIELD(float, self, 0x2c)) / gp4::x87::ext_f32(GP4_FIELD(float, self, 0x24)));

done:
    // release one reference count on the local string's block (same shape as 0x00471df0)
    uint8_t* dp = L.Obj154.Data04;
    if (dp != 0) {
        uint8_t* block = dp - 1;
        const uint8_t cl = block[0];
        if (cl == 0 || cl == 0xff) {
            GP4_IAT(HeapFree_t, 0x5f02a0)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, block);
        } else {
            block[0] = (uint8_t)(cl - 1);
        }
    }
    r->eax = (uint32_t)(uintptr_t)self;
    r->ecx = seh;
    r->edx = 0;
}
GP4_IMPL(0x00472100, FUN_00472100,
    "regs(ecx:ptr[0xb30]:bytes, "
    "arg0:ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=1,2,3}, "
    "0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222}}@heap, "
    "0xb98:u32{=0xffffffff,0xffffffff,0}}, 8:u32[0..0xff]}, "
    "arg1:i32{=1,1,1,2}, "  // the callers pass 16 and 19; the time to draw the glyphs grows with the square
    "arg2:ptr[0x10]:{0:u8{=0,1}, 4:ptr[0x40]+1:{0*1/1:u8{=0x66}, 1:u32{=0x73746e6f}}, 8:u32{=5}, 0xc:u32{=0x1f}}, "
    "arg3:ptr[0x10]:{0:u8{=0,1}, 4:ptr[0x40]+1:{0:u32{=0x00756476}}, 8:u32{=0,2,3}, 0xc:u32{=0x1f}}, "
    "arg4:ptr[0x10]:{0:u8{=0,1}, 4:ptr[0x40]+1:{0:u32{=0x69726141}, 4:u8{=0x6c}}, 8:u32{=0,3,5,5}, 0xc:u32{=0x1f}}, "
    "arg5:i32[0..0xff], "
    "arg6:i32{=100,0x2bc,0x7d0}, "
    "arg7:i32{=0x190,0x2bc}, "
    "arg8:i32{=0xff000000,0xffffae00,0xffffffff}) -> (eax, ecx); pop=36; "
    "gfields={0x00a6c0fc:ptr[4]:com=IDirect3DDevice8, 0x009fa994:u32{=0,1}, 0x009fa9b0:u32{=0,1}, "
    // the separator and the two extensions, sometimes empty: the path then shares the directory string's block
    "0x0063e88c:u8{=0x5c,0}, 0x00642a5c:u8{=0x2e,0}, 0x00642a64:u8{=0x2e,0}}; "
    "comfail=off:LockRect,off:GetLevelDesc; maxinsn=200000000; wall=1800")
