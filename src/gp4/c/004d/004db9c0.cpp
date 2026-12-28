#include <gp4/gp4.h>

typedef void (__stdcall *OutputDebugStringA_t)(const char* text);
typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Unknown_004db9c0 {
    uint8_t Unknown00[8];
    int32_t Count08;
    uint8_t Unknown0c[4];
    char Name10[0x20];
    void* Scenes30;
};
#pragma pack(pop)

// The original's three buffers sit token(80) < message(120) < path(256) in one
// stack block: a long %s token spills into message/path, not into the saved
// registers or any pointer local. Keep that layout in one packed struct, and
// reload the OutputDebugStringA IAT slot at each call (the original keeps it
// in edi across the fscanf calls) so nothing stack-resident is called through.
#pragma pack(push, 1)
struct Locals_004db9c0 {
    char Token[80];
    char Message[120];
    char Path[256];
};
#pragma pack(pop)

static int token_compare(const uint8_t* a, const uint8_t* b) {
    while (*a == *b) {
        if (*a == 0) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a < *b) ? -1 : 1;
}

// FUNCTION: GP4 0x004db9c0 (diagnose archived v2 emu case 13, oc2710)
int __fastcall FUN_004db9c0(Unknown_004db9c0* self, void* /*edx*/, char* prefix, char* filename) {
    Locals_004db9c0 locals;

    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00661894));
    gp4::cdecl_<0x005db088, int>((int)locals.Path, (int)GP4_ARRAY(const char, 0x006604ac), (int)prefix, (int)filename);
    const int openPath = gp4::stdcall_<0x0046b070, int>((int)locals.Path);
    const int file = gp4::stdcall_<0x0046b1a0, int>(openPath, (int)GP4_ARRAY(const char, 0x00642dd0));
    if (file == 0) {
        gp4::cdecl_<0x005db088, int>((int)locals.Message, (int)GP4_ARRAY(const char, 0x0066186c), (int)locals.Path);
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(locals.Message);
        return static_cast<int>(0x80004005);
    }

    const int scanned = gp4::cdecl_<0x005dd16e, int>((int)file, (int)GP4_ARRAY(const char, 0x0063e910), (int)locals.Token);
    if (scanned != 0 && scanned != -1) {
        int index = 0;
        const char* entry = GP4_ARRAY(const char, 0x00660a58);
        bool sceneToken = false;
        for (;;) {
            if (token_compare(reinterpret_cast<const uint8_t*>(locals.Token), reinterpret_cast<const uint8_t*>(entry)) == 0) {
                sceneToken = (index == 0);
                break;
            }
            entry += 0x1e;
            index++;
            if (entry >= GP4_ARRAY(const char, 0x00660ab2)) {
                break;
            }
        }

        if (sceneToken) {
            gp4::cdecl_<0x005dd16e, int>((int)file, (int)GP4_ARRAY(const char, 0x00642988),
                                         (int)self->Name10, (int)&self->Count08);
            const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
            const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
            self->Scenes30 = heapAlloc(getProcessHeap(), 0, static_cast<uint32_t>(self->Count08 * 0x2c));
            int scene = 0;
            while (scene < self->Count08) {
                if (gp4::thiscall_<0x004dbb70, int>(self, file, scene) != 0) {
                    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00661810));
                    return static_cast<int>(0x80004005);
                }
                scene++;
            }
            gp4::stdcall_<0x0046b280, int>(file);
            return 0;
        }
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00661850));
    }

    gp4::stdcall_<0x0046b280, int>(file);
    return static_cast<int>(0x80004005);
}
GP4_IMPL(0x004db9c0, FUN_004db9c0, "thiscall(ptr[0x100]:bytes, ptr[0x20]:{0:u8{=0}}, ptr[0x20]:{0:u8{=0x58}, 1:u8{=0x73}, 2:u8{=0x63}, 3:u8{=0x65}, 4:u8{=0x6e}, 5:u8{=0x65}, 6:u8{=0}}) -> i32; gfields={0x00a05c28:u32{=1}, 0x00a05c30:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c3c:u32{=0}, 0x00a03608:u32{=2}, 0x00a03612:u8{=0x53,0x58}, 0x00a03613:u8{=0x43}, 0x00a03614:u8{=0x45}, 0x00a03615:u8{=0x4e}, 0x00a03616:u8{=0x45}, 0x00a03617:u8{=0x20}, 0x00a03618:u8{=0x58}, 0x00a03619:u8{=0x20}, 0x00a0361a:u8{=0x30,0x33}, 0x00a0361b:u8{=0x20}, 0x00a0361c:u8{=0}, 0x00a03a18:u32{=0x009edce0}, 0x00a03a1c:u32{=1}, 0x00a03a20:ptr[0x88]:{0:u8{=0x73,0x74}, 1:u8{=0x63}, 2:u8{=0x65}, 3:u8{=0x6e}, 4:u8{=0x65}, 5:u8{=0}, 0x80:u32{=0xffffffff}}, 0x009edce0:u32{=0x00a03612}, 0x009edce4:u32{=0xb,0}, 0x009edce8:u32{=0x00a03612}, 0x009edcec:u32{=0x101}, 0x009edcf0:u32{=0xffffffff}, 0x009edcf8:u32{=0x100}}")
