#include <gp4/gp4.h>

#define g_pTrackModel GP4_GLOBAL(uint8_t*, 0x00a512b4)

#pragma pack(push, 1)
struct Table_00494e60 { uint8_t Unknown00[0x18]; char* Text18; };
struct Entry_00494e60 {
    uint8_t Unknown00[8];
    Table_00494e60* Table08;
    int32_t Row0c;
    uint8_t Unknown10[0x24];
};
struct Owner_00494e60 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Entry_00494e60* Entries1b4;
};
#pragma pack(pop)

// Returns the 0x88-byte text row of entry `index` (entry 0 when the index is out of range) advanced to its first digit.
static const char* RowDigits(const Owner_00494e60* owner, const uint32_t* index) {
    const Entry_00494e60* entry = nullptr;
    if (*index < owner->Count1b0) entry = &owner->Entries1b4[*index];
    const char* p = entry->Table08->Text18 + entry->Row0c * 0x88;
    while (*p < '0' || *p > '9') p++;
    return p;
}

// Three-way compare (-1, 0, 1) of the numbers embedded in the text rows of two entries of the table at
// g_pTrackModel (+0x1b4, 0x34 bytes per entry), each parsed from its first digit.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_pTrackModel.
// FUNCTION: GP4 0x00494e60
int __cdecl FUN_00494e60(const uint32_t* a, const uint32_t* b) {
    const Owner_00494e60* owner = reinterpret_cast<const Owner_00494e60*>(g_pTrackModel);
    const char* pa = RowDigits(owner, a);
    const char* pb = RowDigits(owner, b);
    uint32_t va = gp4::cdecl_<0x005dc0b2, uint32_t>(pa);
    uint32_t vb = gp4::cdecl_<0x005dc0b2, uint32_t>(pb);
    if (vb < va) return 1;
    return -(int)(va < vb);
}
GP4_IMPL(0x00494e60, FUN_00494e60, "cdecl(ptr[8]:u32[0..3], ptr[8]:u32[0..3]) -> i32; gfields={0x00a512b4:ptr[0x1c0]:{0x1b0:u32{=4}, 0x1b4:ptr[0x100]:{0x8*4/0x34:ptr[0x40]:{0x18:ptr[0x400]:u8{0x31,0x32,0x33,0x34,0x20,0x41,0x35}}, 0xc*4/0x34:u32[0..3]}}}")
