#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ca440 {
    uint8_t Unknown00[0x78];
    uint32_t DefaultValue78;
    uint8_t Unknown7c[0x164 - 0x7c];
    int32_t Count164;
    uint8_t Unknown168[0x3d4 - 0x168];
    uint32_t* Values3d4;
};
#pragma pack(pop)

// Grows the dword array at +0x3d4 to `newCount` entries (when larger than the count at +0x164): new entries
// take the default value at +0x78, old entries are kept.
// FUNCTION: GP4 0x005ca440
void __fastcall Gadget_GrowValues(Unknown_005ca440* self, void* /*edx*/, int32_t newCount) {
    uint32_t* old = nullptr;
    if (newCount > self->Count164) {
        if (self->Values3d4 != nullptr) {
            old = reinterpret_cast<uint32_t*>(gp4::cdecl_<0x00446a40, uint32_t>(newCount * 4));
            for (int32_t i = 0; i < self->Count164; i++) {
                old[i] = self->Values3d4[i];
            }
            for (int32_t i = self->Count164; i < newCount; i++) {
                old[i] = 0;
            }
            gp4::cdecl_<0x00446a60, int>(self->Values3d4);
            self->Values3d4 = nullptr;
        }
        self->Values3d4 = reinterpret_cast<uint32_t*>(gp4::cdecl_<0x00446a40, uint32_t>(newCount * 4));
        for (int32_t i = 0; i < newCount; i++) {
            self->Values3d4[i] = self->DefaultValue78;
        }
        if (old != nullptr) {
            for (int32_t i = 0; i < self->Count164; i++) {
                self->Values3d4[i] = old[i];
            }
            gp4::cdecl_<0x00446a60, int>(old);
        }
        self->Count164 = newCount;
    }
}
GP4_IMPL(0x005ca440, Gadget_GrowValues, "thiscall(ptr[0x3e0]:{0x164:i32[0..6], 0x3d4:nptr[0x40]:bytes}, i32[0..8]) -> void")
