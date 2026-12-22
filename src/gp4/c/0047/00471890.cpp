#include <gp4/gp4.h>

#define DAT_00a05c28 GP4_GLOBAL(int32_t, 0x00a05c28)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Stream_00471890 { uint8_t Unknown00[0xc]; uint8_t Flags0c; };
struct Unknown_00471890 { uint8_t Unknown00[8]; Stream_00471890* Stream08; };
#pragma pack(pop)

// Reads one line (up to 0x200 chars) from the stream at +8 into the UTF-16 buffer, turning '|' into a
// newline (10) and stopping at the line's own newline. Returns 0 when there is no stream or nothing was read.
// FUNCTION: GP4 0x00471890
uint8_t __fastcall Stream_ReadLineWide(Unknown_00471890* self, void* /*edx*/, uint16_t* out) {
    if (self->Stream08 == nullptr) return 0;
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    int32_t* line = static_cast<int32_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 0, 0x400));
    int r = gp4::cdecl_<0x005dd377, int>(line, 0x200, self->Stream08);
    if (r == 0 && (self->Stream08->Flags0c & 0x10) == 0) {
        *out = 0;
        GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, line);
        return 0;
    }
    int i = 0;
    do {
        int32_t c = line[i];
        if (c == 10) {
            out[i] = 0;
            break;
        }
        if (c == 0x7c) out[i] = 10;
        else out[i] = static_cast<uint16_t>(c);
        ++i;
    } while (i < 0x100);
    if (i == 0x100) out[0x100] = 0;
    GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, line);
    if (DAT_00a05c28 == 0 && (self->Stream08->Flags0c & 0x10) != 0) return 0;
    return 1;
}
GP4_IMPL(0x00471890, Stream_ReadLineWide, "thiscall(ptr[0x10]:{8:nptr[0x60]:{0:ptr[0x40]:u8{0x7c,0x41,0x0a,0x20,0}, 4:i32{=0,2,8}, 8:ptr[0x40]:u8{0x7c,0x41,0x0a,0x20,0}, 0xc:u32{=1,9,0x11,0x19,0x10}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}}, ptr[0x210]:bytes) -> u8; globals=fuzz:i32; gfields={0x00a05c28:u32{=0,1}}")
