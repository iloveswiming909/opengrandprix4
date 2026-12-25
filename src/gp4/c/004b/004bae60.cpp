#include <gp4/gp4.h>
#include <string.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#define DAT_0065e424 GP4_GLOBAL(int, 0x0065e424)   // dwords per vertex record (8 or 9)
#define DAT_00a67650 GP4_GLOBAL(int, 0x00a67650)
#define DAT_00a67658 GP4_GLOBAL(int, 0x00a67658)   // vertex count
#define DAT_00a67674 GP4_GLOBAL(uint8_t*, 0x00a67674)  // 0x28-byte output vertices
#define DAT_00a67688 GP4_GLOBAL(void*, 0x00a67688)
#define DAT_00a6768c GP4_GLOBAL(void*, 0x00a6768c)
#define DAT_00a6769c GP4_GLOBAL(int*, 0x00a6769c)  // per-section counts
#define DAT_00a676a8 GP4_GLOBAL(int, 0x00a676a8)   // section count
#define DAT_00a676b4 GP4_GLOBAL(uint8_t*, 0x00a676b4)  // per-triangle-pair flags

// Loads the current track's "<track>_pitlane.bin" and builds the pit lane vertex data.
// FUNCTION: GP4 0x004bae60
void __cdecl FUN_004bae60(uint8_t* renderer) {
    char path[128] = "maps\\";
    strcat(path, GP4_ARRAY(const char, 0x00a539c4));
    strcat(path, GP4_ARRAY(const char, 0x00645720) + GP4_GLOBAL(int, 0x007ad894) * 0x18);
    strcat(path, "\\");
    strcat(path, GP4_ARRAY(const char, 0x00645720) + GP4_GLOBAL(int, 0x007ad894) * 0x18);
    strcat(path, "_pitlane.bin");

    const int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(reinterpret_cast<int>(path)),
                                                    GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("*** Pits file not found in D3D_InitTrack()");
        return;
    }

    int size;
    if (GP4_GLOBAL(int, 0x00a05c28) != 0) {
        size = gp4::stdcall_<0x0046b740, int>(path);
    } else {
        size = gp4::stdcall_<0x0046b3c0, int>(gp4::stdcall_<0x0046b3b0, int>(file));
    }
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    int* data = static_cast<int*>(heapAlloc(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size + 1));
    gp4::cdecl_<0x005dc726, int>(data, 1, size + 1, file);

    const int vertices = data[0];
    DAT_0065e424 = (data[9] == 0xffffff) + 8;
    int* cursor = &data[DAT_0065e424 * vertices + 1];
    int sections = *cursor++;
    DAT_00a676a8 = sections;
    int total = DAT_00a67658;
    for (int i = 0; i < sections; i++) {
        const int n = cursor[1];
        cursor += 2;
        if (i == 0) {
            total += n * 3 - 0x18;
        } else {
            total += n * 3;
        }
        DAT_00a67658 = total;
        cursor += n * 3;
    }
    total -= 0x18;
    DAT_00a67658 = total;
    DAT_00a67650 = total + 0x18;

    gp4::thiscall_<0x0044f0a0, int>(*reinterpret_cast<void**>(renderer + 4), DAT_00a67650 * 0x28, 0x208, 0x212, 0,
                                    0x00a67664, GP4_ARRAY(const char, 0x0065ea4c));

    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    DAT_00a67674 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, (DAT_00a67658 * 5 + 0xf0) * 8));
    DAT_00a67688 = heapAlloc(getHeap(), 0, DAT_00a67658 / 6 * 4 + 0x20);
    DAT_00a676b4 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, DAT_00a67658 / 6 + 0x20));
    DAT_00a6768c = heapAlloc(getHeap(), 0, DAT_00a67658 / 6 * 4 + 0x20);
    for (int f = 0; f < DAT_00a67658 / 6; f++) {
        DAT_00a676b4[f] = 0;
    }

    cursor = &data[DAT_0065e424 * vertices + 1];
    DAT_00a676a8 = *cursor++;
    DAT_00a6769c = static_cast<int*>(heapAlloc(getHeap(), 0, DAT_00a676a8 * 4));

    int section = 0;
    for (int k = 0; k < DAT_00a67658;) {
        int n = cursor[1];
        cursor += 2;
        if (k == 0) {
            n -= 8;
            cursor += 24;
        }
        const int m = n - 8;
        const int end = k + m * 3;
        if (end > DAT_00a67658) {
            n = m;
        }
        int count;
        if (end == DAT_00a67658) {
            count = n / 2 - 4;
        } else {
            count = n / 2;
        }
        DAT_00a6769c[section] = count;
        section++;

        int limit = n * 3;
        for (int j = 0; j < limit; j++) {
            const int at = j + k;
            if (at > DAT_00a67658 - 1) {
                continue;
            }
            const int out = (k + j) * 0x28;
            for (int w = 0; w < 8; w++) {
                *reinterpret_cast<int*>(DAT_00a67674 + out + w * 4) = data[*cursor * DAT_0065e424 + 1 + w];
            }
            const int pair = at / 6;
            if (DAT_00a676b4[pair] == 0) {
                if (*reinterpret_cast<int*>(DAT_00a67674 + out + 0x1c) == 0x3f000000) {
                    DAT_00a676b4[pair] = 1;
                    DAT_00a676b4[pair + 1] = 2;
                    if (j >= limit - 6) {
                        limit += 6;
                        n += 2;
                        DAT_00a6769c[section - 1]++;
                        DAT_00a67658 += 6;
                    }
                } else if (*reinterpret_cast<int*>(DAT_00a67674 + out + 0x1c) == 0x3f400000) {
                    DAT_00a676b4[pair] = 3;
                    DAT_00a676b4[pair + 1] = 4;
                    DAT_00a676b4[pair + 2] = 5;
                    DAT_00a676b4[pair + 3] = 6;
                }
            }
            cursor++;
        }
        k += n * 3;
    }

    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, data);
    gp4::stdcall_<0x0046b280, int>(file);
}
GP4_IMPL(0x004bae60, FUN_004bae60, "cdecl(ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=0}, 0xb90:u32{=0}, 0xb98:u32{=0xffffffff}}}) -> void; gfields={0x00a67664:u32{=0}, 0x007ad894:u32{=0}, 0x00a539c4:u8{=0}, 0x00a67658:u32{=0x30}, 0x00a05c28:u32{=1}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a03608:u32{=3}, 0x00a03612:u8{=120}, 0x00a03a1c:u32{=1}, 0x00a05c3c:u32{=0}, 0x00a03a18:u32{=0x9edc80}, 0x009edc84:u32{=0x10000}, 0x009edc8c:u32{=8}, 0x009edc90:u32{=0xffffffff}, 0x009edc80:ptr[0x1400]:{0:u32{=4}, 0x20:u32{=0x3f400000,0},0x24:u32{=0xffffff,0}, 0x40:u32{=0x3f000000,0x3f400000,0}, 0x44:u32{=0x3f000000,0x3f400000,0}, 0x60:u32{=0x3f400000,0}, 0x68:u32{=0x3f400000,0}, 0xf0*452/4:u32{=1,2,3,4,5},0x84:u32{=2}, 0x94:u32{=2}, 0x8c:u32{=20}, 0x9c:u32{=20}, 0x184:u32{=10}, 0x194:u32{=10}, 0x204:u32{=12,16,30}, 0x214:u32{=12,16,30}}, 0x00a03a20:ptr[0x100]:{0:u8{=109},1:u8{=97},2:u8{=112},3:u8{=115},4:u8{=92},5:u8{=77},6:u8{=101},7:u8{=108},8:u8{=98},9:u8{=111},10:u8{=114},11:u8{=110},12:u8{=101},13:u8{=50},14:u8{=48},15:u8{=48},16:u8{=49},17:u8{=92},18:u8{=77},19:u8{=101},20:u8{=108},21:u8{=98},22:u8{=111},23:u8{=114},24:u8{=110},25:u8{=101},26:u8{=50},27:u8{=48},28:u8{=48},29:u8{=49},30:u8{=95},31:u8{=112},32:u8{=105},33:u8{=116},34:u8{=108},35:u8{=97},36:u8{=110},37:u8{=101},38:u8{=46},39:u8{=98},40:u8{=105},41:u8{=110},0x84:u32{=0x800}}}")
