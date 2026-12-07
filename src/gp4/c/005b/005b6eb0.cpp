#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6eb0 {
    uint8_t Unknown00[0x2698];
    uint8_t Flag2698;
};
#pragma pack(pop)

// NO MATCH v2: coverage - 0x005bb390 reads the pointer at +8 of the list record (not +0xc); the spec now
// gives it, keeps +0x648 clear and the item (index into the table 0x00b35afc) in 0..2.
// Asks the list at 0x00b36aa0 (0x005bb390) for an item and, when there is one, hands it to 0x005b6c00
// (1, 0); then sets the flag at +0x2698.
// FUNCTION: GP4 0x005b6eb0
void __fastcall FUN_005b6eb0(Unknown_005b6eb0* self, void* /*edx*/) {
    int32_t item = gp4::thiscall_<0x005bb390, int32_t>(reinterpret_cast<void*>(0x00b36aa0));
    if (item != 0) {
        gp4::thiscall_<0x005b6c00, int32_t>(self, item, 1, 0);
    }
    self->Flag2698 = 1;
}
GP4_IMPL(0x005b6eb0, FUN_005b6eb0, "thiscall(ptr[0x2700]:{0x648:u8{=0}}) -> void; gfields={0x00b36aa4:nptr[0x40]:{8:nptr[0x10]:{0:i32{=0,1,2}}}}")
