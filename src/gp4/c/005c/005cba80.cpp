#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cba80 {
    uint8_t Unknown00[0x18];
    int32_t Count18;
    uint8_t Unknown1c[4];
    int32_t Last20;
    uint8_t Unknown24[4];
    int32_t* Slots28;
    uint8_t Unknown2c[4];
    uint8_t Dirty30;
};
#pragma pack(pop)

// Stores `value` into slot `index` of the dword table at +0x28 (index -1 means one past the end) and marks the
// object dirty (+0x30). An existing slot first has its old content released through 0x005b8cf0 on the global
// at 0x00b36ac0. Otherwise the table grows to index + 1 entries: new zeroed table, old entries copied, old
// table freed, +0x20 remembers the index.
// FUNCTION: GP4 0x005cba80
void __fastcall FUN_005cba80(Unknown_005cba80* self, void* /*edx*/, int32_t index, int32_t value) {
    int32_t* oldTable = nullptr;
    int32_t oldCount = 0;
    self->Dirty30 = 1;
    if (index == -1) {
        index = self->Count18;
    }
    int32_t* table = self->Slots28;
    if (index <= self->Count18 - 1) {
        gp4::thiscall_<0x005b8cf0, void>(reinterpret_cast<void*>(0x00b36ac0), table[index]);
        self->Slots28[index] = value;
        return;
    }
    if (table != nullptr) {
        oldTable = table;
        oldCount = self->Count18;
    }
    self->Count18 = index + 1;
    int32_t* fresh = gp4::cdecl_<0x00446a40, int32_t*>(static_cast<uint32_t>((index + 1) * 4));
    self->Slots28 = fresh;
    for (uint32_t n = static_cast<uint32_t>(self->Count18) & 0x3fffffffu; n != 0; --n) {
        *fresh++ = 0;
    }
    if (oldTable != nullptr) {
        const int32_t* from = oldTable;
        int32_t* to = self->Slots28;
        for (int32_t n = oldCount; n != 0; --n) {
            *to++ = *from++;
        }
        gp4::cdecl_<0x00446a60, int>(oldTable);
    }
    self->Last20 = index;
    self->Slots28[index] = value;
}
GP4_IMPL(0x005cba80, FUN_005cba80, "thiscall(ptr[0x40]:{0x18:i32[0..5], 0x20:i32, 0x28:nptr[0x40]:i32[0..31], 0x30:u8}, i32[-1..8], i32) -> void; gfields={0x00b36b0c*0x80/0x4c:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3ab10:i32[0..40]}")
