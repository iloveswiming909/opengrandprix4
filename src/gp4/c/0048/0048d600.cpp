#include <gp4/gp4.h>

#pragma pack(push, 1)
// Owner global: its +4 is the resource/texture manager passed to every callee.
struct ResMgrOwner_0048d600 {
    uint8_t Unknown00[4];
    uint8_t* Manager04;
};

// Per-car load descriptor built on the stack, one per grid slot, 0x48 bytes.
struct CarLoadRec_0048d600 {
    uint8_t  Number00;          // entry number (13 is skipped)
    char     TyreMaker01[0x20]; // "michelin"
    char     Folder21[0x23];    // copied from DAT_00642c20
    uint32_t ResId44;           // resource id, shared by car pairs
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_0048d600)(void);
typedef void* (__stdcall* HeapAlloc_0048d600)(void* heap, uint32_t flags, uint32_t bytes);

// Kept noinline so the imports stay `call dword ptr [slot]` like the original.
static __declspec(noinline) void* CallGetProcessHeap_0048d600(void) {
    return GP4_IAT(GetProcessHeap_0048d600, 0x5f02a4)();
}
static __declspec(noinline) void* CallHeapAlloc_0048d600(void* heap, uint32_t flags, uint32_t bytes) {
    return GP4_IAT(HeapAlloc_0048d600, 0x5f02a8)(heap, flags, bytes);
}

// Copies a 0-terminated string (terminator included).
static void CopyStr_0048d600(char* dst, const char* src) {
    do {
        *dst++ = *src;
    } while (*src++ != 0);
}

// Creates the 22 car model objects in arrCars (0x00a51fd8). Each record pairs a resource id
// with the tyre maker and folder strings; quickLapsMode remaps slots through quickLapsCarTeams.
// A non-empty second argument stops after the first car and skips the steering-wheel setup.
// FUNCTION: GP4 0x0048d600
int __cdecl CarModels_CreateAll22(uint8_t drawProgress, const char* onlyFirst) {
    CarLoadRec_0048d600 recs[0x16];
    uint32_t resIds[11];

    ResMgrOwner_0048d600* owner = GP4_GLOBAL(ResMgrOwner_0048d600*, 0x00a4dc28);
    uint8_t* mgr = owner->Manager04;
    gp4::thiscall_<0x0044f450, void>(mgr);
    CopyStr_0048d600((char*)mgr + 0x457, GP4_ARRAY(const char, 0x009fb2d4));
    CopyStr_0048d600((char*)mgr + 0x4d7, GP4_ARRAY(const char, 0x00644d70));
    GP4_GLOBAL(int32_t, 0x00644374) = -1;
    GP4_GLOBAL(int32_t, 0x00a53a94) = 0;
    GP4_GLOBAL(uint8_t, 0x00644378) = 0xff;
    gp4::cdecl_<0x00484050, int>((int)owner->Manager04);

    resIds[0] = 0x363026; resIds[1] = 0xc9cdb9; resIds[2] = 0xc7d1cf;
    resIds[3] = 0x212024; resIds[4] = 1;        resIds[5] = 0xf0b09;
    resIds[6] = 0x201c1a; resIds[7] = 0xe3dccf;
    resIds[8] = (uint32_t)&GP4_GLOBAL(uint8_t, 0x007b6129);
    resIds[9] = 0xa0a0a;  resIds[10] = 0xe9e9e1;

    for (int i = 0; i < 0x16; i++) {
        CarLoadRec_0048d600* r = &recs[i];
        uint8_t n = (uint8_t)i + 1;
        r->Number00 = n;
        if (n > 0xc) r->Number00 = (uint8_t)i + 2;
        CopyStr_0048d600(r->TyreMaker01, GP4_ARRAY(const char, 0x00644f80));
        CopyStr_0048d600(r->Folder21, GP4_ARRAY(const char, 0x00642c20));
        r->ResId44 = resIds[(uint32_t)i >> 1];
    }

    int i = 0;
    while (true) {
        GP4_GLOBAL(int32_t, 0x00a53a94) = GP4_GLOBAL(int32_t, 0x00a53a94) + 1;
        int sel = i;
        if (GP4_GLOBAL(uint8_t, 0x007c2e75) != 0)
            sel = (i & 1) + GP4_ARRAY(uint8_t, 0x007c2b24)[i] * 2;
        int rem = sel % 2;
        int half = sel / 2;
        void* mem = CallHeapAlloc_0048d600(CallGetProcessHeap_0048d600(), 0, 0x4bb4);
        int car = 0;
        if (mem != nullptr) {
            CarLoadRec_0048d600* r = &recs[sel];
            car = gp4::thiscall_<0x00485c50, int>(
                mem, (int)owner,
                (int)(((uint32_t)(sel * 0x48) & 0xffffff00u) | r->Number00),
                (int)r->TyreMaker01, (int)r->Folder21, (int)r->ResId44,
                i, half, rem);
        }
        GP4_ARRAY(int, 0x00a51fd8)[i] = car;
        if (drawProgress != 0) gp4::cdecl_<0x004aa2c0, int>();
        if (*onlyFirst != 0) return 0;
        i++;
        if (i >= 0x16) {
            gp4::cdecl_<0x0048b2c0, int>((int)GP4_GLOBAL(void*, 0x00a4dc28));
            gp4::cdecl_<0x0048cb30, int>((int)GP4_GLOBAL(void*, 0x00a4dc28));
            break;
        }
    }

    if (GP4_GLOBAL(uint32_t, 0x009fa964) == 0 || GP4_GLOBAL(uint32_t, 0x009fa978) == 0) {
        ResMgrOwner_0048d600* o = GP4_GLOBAL(ResMgrOwner_0048d600*, 0x00a4dc28);
        int idx = gp4::thiscall_<0x004513b0, int>(o->Manager04,
                                                (int)GP4_ARRAY(const char, 0x00644f6c));
        gp4::thiscall_<0x0044f5c0, void>(
            GP4_GLOBAL(ResMgrOwner_0048d600*, 0x00a4dc28)->Manager04);
        gp4::thiscall_<0x0044f4f0, int>(
            GP4_GLOBAL(ResMgrOwner_0048d600*, 0x00a4dc28)->Manager04,
            (int)GP4_ARRAY(const char, 0x00644eb0));
        if (idx != -1)
            gp4::thiscall_<0x004512b0, int>(
                GP4_GLOBAL(ResMgrOwner_0048d600*, 0x00a4dc28)->Manager04,
                idx, (int)GP4_ARRAY(const char, 0x00644f54));
        gp4::thiscall_<0x0044f5e0, void>(
            GP4_GLOBAL(ResMgrOwner_0048d600*, 0x00a4dc28)->Manager04);
    }
    gp4::thiscall_<0x0044f4a0, void>(
        GP4_GLOBAL(ResMgrOwner_0048d600*, 0x00a4dc28)->Manager04);
    return 0;
}

GP4_IMPL(0x0048d600, CarModels_CreateAll22,
    "cdecl(u8{=0,1}, ptr[4]:{0:u8{=0,0x41}}) -> void; emu=skip:win32 GetFullPathNameA; gfields={0x00a4dc28:ptr[8]:{4:ptr[0x910]:{*bytes, 8:u32[0..8], 0x24:ptr[0x260]:{0*8/0x4c:u32{=0,1}, 4*8/0x4c:nptr[0x20]:u8{=0x41,0x42,0x5c,0x2e,0}, 4:u32{=0x00644f6c,0x00642c20}}, 0x14b*260/1:u8{0x41,0x42,0x5c,0x2e,0,0x3a}, 0x457*128/1:u8{=0x41,0x42,0}, 0x4d7*16/1:u8{=0x43,0}, 0x4e7*1024/1:u8{=0,0x41,0x42}, 0x8e8:u32[0..4]}}, 0x007c2e75:u8{=0,1}, 0x007c2b24*22/1:u8[0..10], 0x009fa964:u32{=0,1}, 0x009fa978:u32{=0,1}}")
