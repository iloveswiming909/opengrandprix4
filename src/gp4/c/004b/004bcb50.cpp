#include <gp4/gp4.h>
#include <string.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct TrackFileVertex_004bcb50 {   // vertex record of a file with 9 dwords per vertex
    int Words00[7];
    int PairKind1c;                 // 0.5f: triangle pair spans 2 segments, 0.75f: spans 4
    int Colour20;                   // 0xffffff on an open track surface
};
#pragma pack(pop)

#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int, 0x0065e428)
#define trackIndex GP4_GLOBAL(int, 0x007ad894)
#define DAT_00a67654 GP4_GLOBAL(int, 0x00a67654)       // vertices in the file's triangle lists
#define DAT_00a676a4 GP4_GLOBAL(int, 0x00a676a4)       // group count

// Reads the current track's "<track>_track.bin" (see 0x004ba5f0) and marks the track segments whose
// surface vertices are darkened (six in a row, the vertices of one triangle pair) as covered, so that they
// stay dry in the rain. Only files with a colour per vertex and more than one group say anything about it.
// FUNCTION: GP4 0x004bcb50
void __cdecl FUN_004bcb50() {
    char path[128] = "maps\\";
    int coveredVertices = 0;
    strcat(path, GP4_ARRAY(const char, 0x00a539c4));
    strcat(path, GP4_ARRAY(const char, 0x00645720) + trackIndex * 0x18);
    strcat(path, "\\");
    strcat(path, GP4_ARRAY(const char, 0x00645720) + trackIndex * 0x18);
    strcat(path, "_track.bin");

    const int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(reinterpret_cast<int>(path)),
                                                    GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** Track file not found in D3D_DESIGNATE_DRY_TRACK_AREAS()");
        return;
    }

    int size;
    if (GP4_GLOBAL(int, 0x00a05c28) != 0) {
        size = gp4::stdcall_<0x0046b740, int>(path);
    } else {
        size = gp4::stdcall_<0x0046b3c0, int>(gp4::stdcall_<0x0046b3b0, int>(file));
    }
    size++;
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    int* data = static_cast<int*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 0, size));
    gp4::stdcall_<0x0046b390, int>(data, 1, size, file);

    const TrackFileVertex_004bcb50* vertices = reinterpret_cast<TrackFileVertex_004bcb50*>(data + 1);
    const int* groupData = reinterpret_cast<const int*>(&vertices[data[0]]);
    DAT_00a676a4 = *groupData;
    if (vertices[0].Colour20 == 0xffffff && DAT_00a676a4 != 1) {
        // Count the vertices of all groups.
        const int* cursor = groupData + 1;
        DAT_00a67654 = 0;
        for (int g = DAT_00a676a4; g > 0; g--) {
            const int triangles = cursor[1];
            DAT_00a67654 += triangles * 3;
            cursor += triangles * 3 + 2;
        }

        cursor = groupData;
        DAT_00a676a4 = *cursor++;
        int outBase = 0;
        for (int base = 0; base < DAT_00a67654;) {
            const int count = cursor[1] * 3;
            cursor += 2;
            int segment = 0;
            int vertexInPair = 0;   // vertices left of the current run of one, two or four segments
            for (int i = 0; i < count; i++) {
                const TrackFileVertex_004bcb50& vertex = vertices[*cursor];
                if (vertexInPair == 0) {
                    if (vertex.PairKind1c == 0x3f000000) {
                        vertexInPair = 12;
                        segment++;
                    } else if (vertex.PairKind1c == 0x3f400000) {
                        vertexInPair = 24;
                        segment++;
                    } else if ((base + i) % 6 == 0) {
                        coveredVertices = 0;
                        vertexInPair = 6;
                        segment++;
                    }
                }
                if (vertex.Colour20 != 0xffffff) {
                    if (++coveredVertices >= 6) {
                        gp4::stdcall_<0x00510b48, void>(outBase / 6 + segment);
                        coveredVertices = 0;
                    }
                } else {
                    coveredVertices = 0;
                }
                cursor++;
                if (--vertexInPair < 0) {
                    vertexInPair = 0;
                }
            }
            base += count;
            outBase += g_nTrackRender_SegsPerGroup * 6;
        }
    }
    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, data);
    gp4::stdcall_<0x0046b280, int>(file);
}
// The file image holds 256 vertices of 9 dwords and up to three groups from 0x2404. Vertices 64..79 carry
// the 0.5f/0.75f marks, 160..255 mix the colours. When the first group is empty, the second one starts at
// 0x2410 and the third at 0x24a8; when it has 15 triangles (an odd half pair), at 0x24c4 and 0x2550. The archive index is 0x004ba5f0's: the four paths the spec can build
// (tracks 0 and 5, with and without the folder A). An empty open mode at 0x0063ea60 makes the open fail.
GP4_IMPL(0x004bcb50, FUN_004bcb50,
    "cdecl() -> void; "
    "gfields={0x0065e428:u32{=1,5,10}, 0x00894410*80/0x160:u8[0..255], "
    "0x007ad894:u32{=0,5}, 0x00a539c4:u8{=0,0x41}, 0x00a539c5:u32{=0x5c}, "
    "0x0063ea60:u8{=0x72,0x72,0x72,0x72,0x72,0x72,0x72,0}, "
    "0x00a05c28:u32{=0,1}, 0x00a05c30:u32{=1}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}, 0x00a03612:u8{=0x78}, "
    "0x00a03a1c:u32{=4}, 0x00a05c3c:u32{=0,1,2,3}, 0x00a03a20:ptr[0x220]:{0*4/0x88:u32{=0x7370616d}, "
    "0x84*4/0x88:u32{=0x26c0}, "
    "0x04:u32{=0x6c654d5c}, 0x08:u32{=0x6e726f62}, 0x0c:u32{=0x30303265}, 0x10:u32{=0x654d5c31}, 0x14:u32{=0x726f626c}, "
    "0x18:u32{=0x3032656e}, 0x1c:u32{=0x745f3130}, 0x20:u32{=0x6b636172}, 0x24:u32{=0x6e69622e}, "
    "0x8c:u32{=0x5231415c}, 0x90:u32{=0x32676e69}, 0x94:u32{=0x5c313030}, 0x98:u32{=0x69523141}, 0x9c:u32{=0x3032676e}, "
    "0xa0:u32{=0x745f3130}, 0xa4:u32{=0x6b636172}, 0xa8:u32{=0x6e69622e}, "
    "0x114:u32{=0x4d5c415c}, 0x118:u32{=0x6f626c65}, 0x11c:u32{=0x32656e72}, 0x120:u32{=0x5c313030}, "
    "0x124:u32{=0x626c654d}, 0x128:u32{=0x656e726f}, 0x12c:u32{=0x31303032}, 0x130:u32{=0x6172745f}, "
    "0x134:u32{=0x622e6b63}, 0x138:u32{=0x6e69}, "
    "0x19c:u32{=0x415c415c}, 0x1a0:u32{=0x6e695231}, 0x1a4:u32{=0x30303267}, 0x1a8:u32{=0x31415c31}, "
    "0x1ac:u32{=0x676e6952}, 0x1b0:u32{=0x31303032}, 0x1b4:u32{=0x6172745f}, 0x1b8:u32{=0x622e6b63}, 0x1bc:u32{=0x6e69}}}; "
    "files={*!:buf[0x26c0]:{4*2304/4:f32[-100..100], 0:u32{=256}, 0x24:u32{=0xffffff,0xffffff,0xffffff,0x3f800000}, "
    "0x920*8/0x24:u32{=0x3f000000}, 0xa40*8/0x24:u32{=0x3f400000}, "
    "0x16a4*96/0x24:u32{=0xffffff,0,0x3f800000}, "
    "0x2404:u32{=2,3,2,3,0,1}, 0x2408:u32[0..99], 0x240c:u32{=16,16,15,0}, "
    "0x2410*172/4:u32[80..255], 0x2410*48/4:u32{=65,73,80,81,82,83,84,85,86,87,88,89,90,161,192,193,194}, "
    "0x24d8*36/4:u32{=66,74,80,81,82,83,84,85,86,87,88,89,90,161,192,193,194}, "
    "0x25d0*6/4:u32{=67,75,80,81,82,83,84,85,86,87,88,89,90,161,192,193,194}, "
    "0x2414:u32{=12}, 0x24ac:u32{=10}, 0x24c8:u32{=11}, 0x2554:u32{=9}, 0x24d4:u32{=20}, 0x25cc:u32{=0,8,12,14}}}; maxinsn=20000000; wall=1500")
