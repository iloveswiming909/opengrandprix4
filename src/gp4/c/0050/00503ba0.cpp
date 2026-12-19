#include <gp4/gp4.h>

#pragma pack(push, 1)
// 12-byte table entry whose first dword is the id; each table ends with id 0.
struct Unknown_00503ba0_Entry { uint32_t Id00; uint32_t Unknown04; uint32_t Unknown08; };
#pragma pack(pop)

static void runTable(uint32_t addr) {
    Unknown_00503ba0_Entry* entry = &GP4_GLOBAL(Unknown_00503ba0_Entry, addr);
    while (entry->Id00 != 0) {
        gp4::stdcall_<0x00503f70, int>(entry);
        entry = entry + 1;
    }
}

// FUNCTION: GP4 0x00503ba0
int __cdecl FUN_00503ba0() {
    GP4_GLOBAL(uint8_t, 0x00abc0fd) = 1;
    runTable(0x0066a6b0);
    runTable(0x0066b338);
    runTable(0x0066b188);
    runTable(0x0066b2f0);
    runTable(0x0066b810);
    GP4_GLOBAL(uint8_t, 0x00abc0fd) = 0;
    return 1;
}
GP4_IMPL(0x00503ba0, FUN_00503ba0, "cdecl() -> i32; gfields={0x0066a6b0:u32{=0,1}, 0x0066b338:u32{=0,1}, 0x0066b188:u32{=0,1}, 0x0066b2f0:u32{=0,1}, 0x0066b810:u32{=0,1}, 0x0066a6bc:u32{=0}, 0x0066b344:u32{=0}, 0x0066b194:u32{=0}, 0x0066b2fc:u32{=0}, 0x0066b81c:u32{=0}}")
