#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004715c0_File { uint8_t Unknown00[0xc]; uint8_t Flags0c; };
struct Unknown_004715c0 { uint8_t Unknown00[8]; Unknown_004715c0_File* File08; };
#pragma pack(pop)

// Reads one line from the CRT FILE at +8 (0x005dd315) into out, strips the newline; returns bit 0 of ~flags>>4.
// FUNCTION: GP4 0x004715c0
uint8_t __fastcall FUN_004715c0(Unknown_004715c0* self, void* /*edx*/, char* out) {
    char line[0x100];
    if (self->File08 == nullptr) {
        return 0;
    }
    int r = gp4::cdecl_<0x005dd315, int>(line, 0x100, self->File08);
    if (r == 0 && (self->File08->Flags0c & 0x10) == 0) {
        out[0] = 0;
        return 0;
    }
    int i = 0;
    do {
        if (line[i] == '\n') {
            line[i] = 0;
        }
        out[i] = line[i];
        if (line[i] == 0) {
            break;
        }
        i++;
    } while (i < 0x100);
    if (i == 0x100) {
        line[0xff] = 0;
    }
    return (uint8_t)(((uint8_t)~self->File08->Flags0c >> 4) & 1);
}
GP4_IMPL(0x004715c0, FUN_004715c0, "thiscall(ptr[0x100]:{8:nptr[0x20]:{0:ptr[0x200]:bytes, 4:i32[-2..0x100], 0xc:u32{=0x40,0x41,0x42,0x49}}}, ptr[0x110]:bytes) -> u8")
