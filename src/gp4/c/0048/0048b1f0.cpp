#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0048b1f0_Rec {  // 0x2a0 bytes
    uint8_t Unknown000[0x174];
    uint8_t Flag174;
    uint8_t Unknown175[0x190 - 0x175];
    uint8_t Flag190;
    uint8_t Unknown191[0x334 - 0x191];
    uint32_t Block334[16];  // extends past the 0x2a0 stride: the block belongs to the following slots
};

struct Unknown_0048b1f0 {
    uint8_t Unknown00[0x4368];
    uint32_t Source4368[16];  // 0x40-byte blocks indexed by the record number
};
#pragma pack(pop)

// Resets record `index`: re-parents it through 0x00487650 (parent from the table at 0x006448c0), flags it
// and copies its 0x40-byte source block into the record at +0x334; sets the dirty flag at +0x4a07.
// FUNCTION: GP4 0x0048b1f0
void __fastcall SceneNode_Reset(Unknown_0048b1f0* self, void* /*edx*/, int index) {
    gp4::thiscall_<0x00487650, void>(self, index, (int)GP4_ARRAY(uint32_t, 0x006448c0)[index * 3]);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    Unknown_0048b1f0_Rec* rec = reinterpret_cast<Unknown_0048b1f0_Rec*>(base + index * 0x2a0);
    const uint32_t* src = reinterpret_cast<const uint32_t*>(base + 0x4368 + index * 0x40);
    rec->Flag174 = 1;
    for (int i = 0; i < 16; i++) {
        rec->Block334[i] = src[i];
    }
    base[0x4a07] = 1;
    rec->Flag190 = 1;
}
GP4_IMPL(0x0048b1f0, SceneNode_Reset,
         "thiscall(ptr[0x4e00]:{0x168*25/0x2a0:u32{=0,1,2,0x19}, 0x16c*25/0x2a0:u32{=0,1,2}, 0x170:u32{=1}, 0x410:u32{=2}, 0x6b0:u32{=0}}, i32[0..2]) -> void; maxinsn=3000")
