#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ListNode_004fd310 { uint32_t Next; uint8_t Unknown04[8]; uint8_t Code; };
struct ModeEntry_004fd310 { uint32_t Key; uint32_t Unknown04; uint32_t Table; };
struct CodePair_004fd310 { int32_t Value; uint32_t Code; };
#pragma pack(pop)

// The mask and the last carry word are shifted in their own argument slots.
static __declspec(noinline) void SetEnabled_004fd310(uint32_t key, uint32_t* mask, uint32_t carry, uint32_t* carry2) {
    if (key == 0) return;
    const ModeEntry_004fd310* table = GP4_ARRAY(ModeEntry_004fd310, 0x006698e8);
    uint32_t i = 0;
    while (key != table[i].Key) {
        if (++i >= 0x570 / 0xc) return;
    }
    const CodePair_004fd310* pairs = (const CodePair_004fd310*)table[i].Table;
    const ListNode_004fd310* node = *(const ListNode_004fd310* const*)key;
    while (node) {
        int32_t value = 0;
        if (pairs && node->Code != 0) {
            if (pairs->Value != 0) {
                for (const CodePair_004fd310* p = pairs;;) {
                    if (node->Code == p->Code) { value = p->Value; break; }
                    ++p;
                    if (p->Value == 0) break;
                }
            }
            if (value > 0) {
                gp4::cdecl_<0x005b4da0, int>(value, ~*mask & 1);
            }
        }
        *mask >>= 1;
        if (carry & 1) *mask |= 0x80000000u;
        carry >>= 1;
        if (*carry2 & 1) carry |= 0x80000000u;
        *carry2 >>= 1;
        node = (const ListNode_004fd310*)node->Next;
    }
}

// Enables or disables the GUI controls of a menu definition from a 96-bit lock mask (one bit per list node).
// FUNCTION: GP4 0x004fd310
void __stdcall FUN_004fd310(uint32_t key, uint32_t mask, uint32_t carry, uint32_t carry2) {
    SetEnabled_004fd310(key, &mask, carry, &carry2);
}
GP4_IMPL(0x004fd310, FUN_004fd310, "stdcall(u32{0,5,0x84f066,0x85008f,0x85158e,0x84d8ec}, u32, u32, u32) -> void; gfields={0x84f066:nptr[0x20]:{0:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0},0xc:u8[0..255]},0xc:u8[0..255]},0xc:u8[0..255]}}")
