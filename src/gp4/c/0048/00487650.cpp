#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00487650_Rec {  // 0x2a0 bytes
    uint8_t Unknown000[0x168];
    int32_t Parent168;
    int32_t FirstChild16c;
    int32_t NextSibling170;
    uint8_t Unknown174[0x2a0 - 0x174];
};

struct Unknown_00487650 {
    Unknown_00487650_Rec Recs[0x19];
    uint8_t Unknown41a0[0x4a07 - 0x19 * 0x2a0];
    uint8_t Dirty4a07;
};
#pragma pack(pop)

// Moves record `item` under the parent `newParent` (0x19 = none) in the intrusive parent / first-child /
// next-sibling lists, then sets the dirty flag at +0x4a07.
// FUNCTION: GP4 0x00487650
void __fastcall SceneNode_Reparent(Unknown_00487650* self, void* /*edx*/, int item, int newParent) {
    Unknown_00487650_Rec* rec = &self->Recs[item];
    int oldParent = rec->Parent168;
    if (oldParent == newParent) {
        return;
    }
    if (oldParent != 0x19) {
        Unknown_00487650_Rec* parent = &self->Recs[oldParent];
        int cur = parent->FirstChild16c;
        if (cur == item) {
            parent->FirstChild16c = rec->NextSibling170;
        } else {
            int next = self->Recs[cur].NextSibling170;
            while (next != item) {
                cur = next;
                next = self->Recs[cur].NextSibling170;
            }
            self->Recs[cur].NextSibling170 = rec->NextSibling170;
        }
    }
    rec->Parent168 = newParent;
    if (newParent == 0x19) {
        rec->NextSibling170 = newParent;
        self->Dirty4a07 = 1;
        return;
    }
    Unknown_00487650_Rec* np = &self->Recs[newParent];
    rec->NextSibling170 = np->FirstChild16c;
    np->FirstChild16c = item;
    self->Dirty4a07 = 1;
}
GP4_IMPL(0x00487650, SceneNode_Reparent,
         "thiscall(ptr[0x4e00]:{0x168*25/0x2a0:u32{=0,1,2,0x19}, 0x16c*25/0x2a0:u32{=0,1,2}, 0x170:u32{=1}, 0x410:u32{=2}, 0x6b0:u32{=0}}, i32[0..2], i32{=0,1,2,0x19}) -> void; maxinsn=3000")
