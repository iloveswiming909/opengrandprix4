#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ListNode_004fd3f0 { uint32_t Next; uint8_t Unknown04[8]; uint8_t Code; };
struct ModeEntry_004fd3f0 { uint32_t Key; uint32_t Unknown04; uint32_t Table; };
struct CodePair_004fd3f0 { int32_t Value; uint32_t Code; };
#pragma pack(pop)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fd3f0
void __stdcall MenuBridge_DisableGuiControlsByMask64(uint32_t key, uint32_t mask, uint32_t carry) {
    if (key == 0) return;
    const ModeEntry_004fd3f0* table = GP4_ARRAY(ModeEntry_004fd3f0, 0x006698e8);
    uint32_t i = 0;
    while (key != table[i].Key) {
        if (++i >= 0x570 / 0xc) return;
    }
    const CodePair_004fd3f0* pairs = (const CodePair_004fd3f0*)table[i].Table;
    const ListNode_004fd3f0* node = *(const ListNode_004fd3f0* const*)key;
    while (node) {
        int32_t value = 0;
        if (pairs && node->Code != 0 && pairs->Value != 0) {
            for (const CodePair_004fd3f0* p = pairs; p->Value != 0; ++p) {
                if (node->Code == p->Code) { value = p->Value; break; }
            }
            if (value > 0 && (mask & 1) != 0) {
                gp4::cdecl_<0x005b4da0, int>(value, 0);
            }
        }
        mask >>= 1;
        if (carry & 1) mask |= 0x80000000u;
        carry >>= 1;
        node = (const ListNode_004fd3f0*)node->Next;
    }
}
GP4_IMPL(0x004fd3f0, MenuBridge_DisableGuiControlsByMask64, "stdcall(u32{0,5,0x84f066,0x85008f,0x85158e,0x84d8ec}, u32, u32) -> void; gfields={0x84f066:nptr[0x20]:{0:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0},0xc:u8[0..255]},0xc:u8[0..255]},0xc:u8[0..255]}}")
