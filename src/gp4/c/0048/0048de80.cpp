#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct FindData_0048de80 {   // the C runtime's _finddata_t
    uint32_t Attributes;
    uint32_t TimeCreate;
    uint32_t TimeAccess;
    uint32_t TimeWrite;
    uint32_t Size;
    char Name[260];
};
struct MeshPath_0048de80 {
    uint32_t Words[4];       // "cars\cc_mesh.cm"
};
struct MeshPoint_0048de80 {
    int Words[4];
};
#pragma pack(pop)

#define DAT_00a4d5e0 GP4_GLOBAL(MeshPoint_0048de80*, 0x00a4d5e0)   // the mesh's points
#define DAT_00a4d5e4 GP4_GLOBAL(int*, 0x00a4d5e4)                  // one flag word per point
#define g_dwBridgeVar_878 GP4_GLOBAL(int, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int*, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(MeshPoint_0048de80*, 0x00a69880)

// Loads the car's collision mesh "cars\cc_mesh.cm" (point count, 16-byte points, one flag word per point) and
// hands it to the collision code through the bridge variables.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0048de80
void __cdecl CarColl_CreateCarCollisionData() {
    char path[64] = {};
    *reinterpret_cast<MeshPath_0048de80*>(path) = GP4_GLOBAL(MeshPath_0048de80, 0x0064508c);

    FindData_0048de80 found;
    const int search =
        gp4::cdecl_<0x005dcd83, int>(gp4::stdcall_<0x0046b070, int>(reinterpret_cast<int>(path)), &found);
    if (search == -1) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** collision file not found in CreateCarCollisionData()");
        return;
    }
    const uint32_t size = found.Size + 1;
    gp4::cdecl_<0x005dce50, int>(search);

    const int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(reinterpret_cast<int>(path)),
                                                    GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        return;
    }
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    int* data = static_cast<int*>(heapAlloc(getHeap(), 0, size));
    gp4::cdecl_<0x005dc726, int>(data, 1, size, file);

    const int count = data[0];
    const int* source = data + 1;
    DAT_00a4d5e0 = static_cast<MeshPoint_0048de80*>(heapAlloc(getHeap(), 0, count * 16));
    DAT_00a4d5e4 = static_cast<int*>(heapAlloc(getHeap(), 0, count * 4));
    for (int i = 0; i < count; i++) {
        for (int w = 0; w < 4; w++) {
            DAT_00a4d5e0[i].Words[w] = *source++;
        }
    }
    for (int i = 0; i < count; i++) {
        DAT_00a4d5e4[i] = *source++;
    }
    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, data);

    g_dwBridgeVar_878 = count;
    g_dwBridgeVar_87C = DAT_00a4d5e4;
    g_dwBridgeVar_880 = DAT_00a4d5e0;
    gp4::Regs bridge = {};
    gp4::call_regs(0x00551a4f, bridge);
    gp4::call_regs(0x00551a68, bridge);
    gp4::stdcall_<0x0046b280, int>(file);
}
// The file's name varies in its first letter (the string is writable data): "cc_mesh.cm" always exists and
// holds 1..16 points; the search for "*c_mesh.cm" also finds nothing now and then, and that file holds one
// point. An empty open mode at 0x0063ea60 makes the open fail. A file without
// points is left out: the do-while in 0x00444917 would run past the flag list until it faults. The globals are those of the
// precalculation behind 0x00551a68.
GP4_IMPL(0x0048de80, CarColl_CreateCarCollisionData,
    "cdecl() -> void; "
    "globals=layout=state_0042458b+state_0042257b+state_004225c0+list_0062a048+count_0062a04c+parts_0062a5ac; "
    "gfields={0x00608318:u32[2..5], 0x00645091:u8{=0x63,0x63,0x63,0x2a}, 0x0063ea60:u8{=0x72,0x72,0x72,0x72,0x72,0x72,0x72,0}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}}; "
    "files={cc_mesh.cm!:buf[0x144]:{4*80/4:u32, 0:i32[1..16]}, ?c_mesh.cm!:buf[0x18]:{4*5/4:u32, 0:i32{=1}}}; "
    "maxinsn=20000000; wall=2400")
