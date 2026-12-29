#include <gp4/gp4.h>
#include <string.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct TrackVertex_004ba5f0 {   // 0x28 bytes
    int Words00[7];             // copied from the file record
    int PairKind1c;             // 0.5f: triangle pair spans 2 segments, 0.75f: spans 4
    int Unknown20[2];           // not written here
};
#pragma pack(pop)

#define DAT_0065e424 GP4_GLOBAL(int, 0x0065e424)       // dwords per vertex record in the file (8 or 9)
#define g_nTrackRender_SegsPerGroup GP4_GLOBAL(int, 0x0065e428)
#define trackIndex GP4_GLOBAL(int, 0x007ad894)
#define DAT_00a6764c GP4_GLOBAL(int, 0x00a6764c)       // vertices in the vertex buffer
#define DAT_00a67654 GP4_GLOBAL(int, 0x00a67654)       // vertices in the file's triangle lists
#define DAT_00a6766c GP4_GLOBAL(TrackVertex_004ba5f0*, 0x00a6766c)  // every triangle vertex
#define DAT_00a67670 GP4_GLOBAL(TrackVertex_004ba5f0*, 0x00a67670)  // simplified copy, fixed size per group
#define DAT_00a6767c GP4_GLOBAL(void*, 0x00a6767c)
#define DAT_00a67680 GP4_GLOBAL(void*, 0x00a67680)
#define DAT_00a67684 GP4_GLOBAL(void*, 0x00a67684)
#define DAT_00a67698 GP4_GLOBAL(int*, 0x00a67698)      // triangle pairs per group
#define DAT_00a676a4 GP4_GLOBAL(int, 0x00a676a4)       // group count
#define DAT_00a676b0 GP4_GLOBAL(uint8_t*, 0x00a676b0)  // per-triangle-pair kind

// Loads the current track's "<track>_track.bin" and builds the track surface vertex data: the full
// triangle list, the kind of every triangle pair (1,2 = half detail, 3..6 = quarter detail) and a
// simplified list in which a half or quarter detail run becomes one pair.
// The file: vertex count, vertex records, group count, then per group a texture, a triangle count
// and the triangles' vertex indices.
// FUNCTION: GP4 0x004ba5f0
void __cdecl FUN_004ba5f0(uint8_t* renderer) {
    char path[128] = "maps\\";
    strcat(path, GP4_ARRAY(const char, 0x00a539c4));
    strcat(path, GP4_ARRAY(const char, 0x00645720) + trackIndex * 0x18);
    strcat(path, "\\");
    strcat(path, GP4_ARRAY(const char, 0x00645720) + trackIndex * 0x18);
    strcat(path, "_track.bin");

    const int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(reinterpret_cast<int>(path)),
                                                    GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** Track file not found in D3D_InitTrack()");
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
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    int* data = static_cast<int*>(heapAlloc(getHeap(), 0, size));
    gp4::stdcall_<0x0046b390, int>(data, 1, size, file);

    // Count the vertices of all groups.
    const int fileVertices = data[0];
    DAT_0065e424 = (data[9] == 0xffffff) + 8;
    const int* cursor = &data[DAT_0065e424 * fileVertices + 1];
    int groups = *cursor++;
    DAT_00a676a4 = groups;
    int triangles = cursor[1];
    int total = 0;
    DAT_00a67654 = total;
    for (int g = 0; g < groups; g++) {
        triangles = cursor[1];
        total += triangles * 3;
        DAT_00a67654 = total;
        cursor += triangles * 3 + 2;
    }
    if (groups > 1) {
        if (trackIndex == 5) {
            total += 3000;
        } else {
            total = total / 2 + 1400;
        }
    }
    DAT_00a6764c = total;
    gp4::thiscall_<0x0044f0a0, int>(*reinterpret_cast<void**>(renderer + 4), total * 0x28, 0x208, 0x212, 0,
                                    0x00a67660, GP4_ARRAY(const char, 0x0065ea4c));

    DAT_00a6766c = static_cast<TrackVertex_004ba5f0*>(heapAlloc(getHeap(), 0, DAT_00a67654 * 0x28 + 1));
    DAT_00a6767c = heapAlloc(getHeap(), 0, DAT_00a67654 / 6 * 4 + 1);
    DAT_00a67684 = heapAlloc(getHeap(), 0, DAT_00a67654 / 6 * 4 + 1);
    DAT_00a67680 = heapAlloc(getHeap(), 0, DAT_00a67654 / 6 * 4 + 1);
    DAT_00a676b0 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, DAT_00a67654 / 6 + 1));
    for (int p = 0; p < DAT_00a67654 / 6 + 1; p++) {
        DAT_00a676b0[p] = 0;
    }

    cursor = &data[DAT_0065e424 * fileVertices + 1];
    DAT_00a676a4 = *cursor++;
    g_nTrackRender_SegsPerGroup = DAT_00a676a4 == 1 ? triangles / 2 : 10;
    DAT_00a67670 = static_cast<TrackVertex_004ba5f0*>(
        heapAlloc(getHeap(), 0, g_nTrackRender_SegsPerGroup * DAT_00a676a4 * 6 * 0x28 + 1));
    DAT_00a67698 = static_cast<int*>(heapAlloc(getHeap(), 0, DAT_00a676a4 * 4));

    int group = 0;
    int outBase = 0;
    for (int base = 0; base < DAT_00a67654;) {
        const int groupTriangles = cursor[1];
        cursor += 2;
        DAT_00a67698[group++] = groupTriangles / 2;
        const int count = groupTriangles * 3;

        // Expand the indexed triangles and mark the reduced-detail pairs.
        for (int i = 0; i < count; i++) {
            const int* record = &data[*cursor * DAT_0065e424 + 1];
            for (int w = 0; w < 8; w++) {
                DAT_00a6766c[base + i].Words00[w] = record[w];
            }
            const int pair = (i + base) / 6;
            if (DAT_00a676b0[pair] == 0) {
                if (DAT_00a6766c[base + i].PairKind1c == 0x3f000000) {
                    DAT_00a676b0[pair] = 1;
                    DAT_00a676b0[pair + 1] = 2;
                } else if (DAT_00a6766c[base + i].PairKind1c == 0x3f400000) {
                    DAT_00a676b0[pair] = 3;
                    DAT_00a676b0[pair + 1] = 4;
                    DAT_00a676b0[pair + 2] = 5;
                    DAT_00a676b0[pair + 3] = 6;
                }
            }
            cursor++;
        }

        // Build the simplified list.
        int out = outBase;
        for (int j = 0; j < count; j++) {
            const int first = base + j;
            const uint8_t kind = DAT_00a676b0[first / 6];
            if (kind == 0) {
                for (int v = 0; v < 6; v++) {
                    DAT_00a67670[out++] = DAT_00a6766c[first + v];
                }
                j += 5;
            } else if (kind == 1) {
                DAT_00a67670[out++] = DAT_00a6766c[first];
                DAT_00a67670[out++] = DAT_00a6766c[first + 1];
                DAT_00a67670[out++] = DAT_00a6766c[first + 11];
                DAT_00a67670[out++] = DAT_00a6766c[first + 9];
                DAT_00a67670[out++] = DAT_00a6766c[first];
                DAT_00a67670[out++] = DAT_00a6766c[first + 11];
                j += 11;
            } else if (kind == 3) {
                DAT_00a67670[out++] = DAT_00a6766c[first];
                DAT_00a67670[out++] = DAT_00a6766c[first + 1];
                DAT_00a67670[out++] = DAT_00a6766c[first + 23];
                DAT_00a67670[out++] = DAT_00a6766c[first + 21];
                DAT_00a67670[out++] = DAT_00a6766c[first];
                DAT_00a67670[out++] = DAT_00a6766c[first + 23];
                j += 23;
            }
        }
        base += count;
        outBase += g_nTrackRender_SegsPerGroup * 6;
    }

    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, data);
    gp4::stdcall_<0x0046b280, int>(file);
}
// The file image holds 256 vertices and the group lists for both record sizes (dword 9 picks one): from
// 0x2004 for 8 dwords, from 0x2404 for 9. Vertices 0..15 (8 dwords) and 64..79 (9 dwords) carry the
// 0.5f/0.75f marks. The archive index lists the four paths the spec can build (tracks 0 and 5, with and
// without the folder A), so with the archive flag 0x00a05c28 set the size comes from it. An empty
// open mode at 0x0063ea60 makes the open fail, for the "not found" path.
GP4_IMPL(0x004ba5f0, FUN_004ba5f0,
    "cdecl(ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=2,3}, "
    "0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222,0x4444}}@heap, "
    "0xb98:u32{=0xffffffff,0}}}) -> void; "
    "gfields={0x00a67660:u32{=0,0x1111}, 0x007ad894:u32{=0,5}, 0x00a539c4:u8{=0,0x41}, 0x00a539c5:u32{=0x5c}, "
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
    "files={*!:buf[0x26c0]:{4*2304/4:f32[-100..100], 0:u32{=256}, 0x24:u32{=0xffffff,0x3f800000}, "
    "0x20*8/0x20:u32{=0x3f000000}, 0x120*8/0x20:u32{=0x3f400000}, "
    "0x920*8/0x24:u32{=0x3f000000}, 0xa40*8/0x24:u32{=0x3f400000}, "
    "0x2010*166/4:u32[16..63], 0x2010*18/4:u32{=1,9,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30}, "
    "0x20d8*30/4:u32{=2,10,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30}, "
    "0x21b8*6/4:u32{=3,11,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30}, "
    "0x2004:u32{=1,1,2,3}, 0x2008:u32[16..63], 0x200c:u32{=12,16}, 0x20a4:u32{=20}, 0x20d4:u32{=18}, "
    "0x219c:u32{=16,18,20}, 0x21b4:u32{=0,16,18,20}, "
    "0x2404:u32{=2,3,2,3,0}, 0x2408:u32[0..99], 0x240c:u32{=16}, "
    "0x2410*172/4:u32[80..255], 0x2410*48/4:u32{=65,73,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94}, "
    "0x24d8*36/4:u32{=66,74,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94}, "
    "0x25d0*6/4:u32{=67,75,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94}, "
    "0x24d4:u32{=20}, 0x25cc:u32{=0,8,12,14}}}; maxinsn=20000000; wall=1500")
