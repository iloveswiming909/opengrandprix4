#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0048b250_Rec {  // 0x2a0 bytes
    uint8_t Unknown000[0x174];
    uint8_t Flag174;
    uint8_t Unknown175[0x190 - 0x175];
    uint8_t Flag190;
    uint8_t Unknown191[0x334 - 0x191];
    uint32_t Block334[16];
    uint32_t Block374[16];
};
#pragma pack(pop)

// Re-parents record `index` under node 0x19, keeping its 0x40-byte block at +0x374 (saved before the
// call, written to +0x334), clears its two flags and sets the dirty flag at +0x4a07.
// FUNCTION: GP4 0x0048b250
void __fastcall FUN_0048b250(uint8_t* self, void* /*edx*/, int index) {
    Unknown_0048b250_Rec* rec = reinterpret_cast<Unknown_0048b250_Rec*>(self + index * 0x2a0);
    uint32_t saved[16];
    for (int i = 0; i < 16; i++) {
        saved[i] = rec->Block374[i];
    }
    gp4::thiscall_<0x00487650, void>(self, index, 0x19);
    for (int j = 0; j < 16; j++) {
        rec->Block334[j] = saved[j];
    }
    rec->Flag174 = 0;
    rec->Flag190 = 0;
    self[0x4a07] = 1;
}
GP4_IMPL(0x0048b250, FUN_0048b250,
         "thiscall(ptr[0x5000]:layout=scenegraph_00487750, i32[0..24]) -> void; globals=layout=sceneparents_0048b1f0; maxinsn=3000")
