#include <gp4/gp4.h>
#include <gp4/types/Class_005fa2f8.h>

// Slot 7 of Class_005fa2f8 (shutdown): runs 0x005cd720 on the members at +0xe0 and +0x120 and calls
// virtual slot +0x1c of the embedded object at +0x180, runs 0x005c8ff0 on each of the +0x3c4
// entries (0x28 bytes) of the array at +0x3d8, then destroys and frees that array (element count
// stored in the dword before it) and clears the pointer and the byte at +0x17c.
// FUNCTION: GP4 0x005c9b70
void __fastcall FUN_005c9b70(Class_005fa2f8* self, void* /*edx*/) {
    gp4::thiscall_<0x005cd720, void>(&self->member_0e0);
    typedef void(__fastcall * Slot1c)(void*, void*);
    void* sub = &self->member_180;
    (*reinterpret_cast<Slot1c**>(sub))[0x1c / 4](sub, 0);
    gp4::thiscall_<0x005cd720, void>(&self->member_120);
    uint8_t* table = GP4_FIELD(uint8_t*, self, 0x3d8);
    if (table == nullptr) {
        GP4_FIELD(uint8_t, self, 0x17c) = 0;
        return;
    }
    for (int32_t i = 0; i < self->field_3c4; i++) {
        gp4::thiscall_<0x005c8ff0, void>(table + i * 0x28);
        table = GP4_FIELD(uint8_t*, self, 0x3d8);
    }
    table = GP4_FIELD(uint8_t*, self, 0x3d8);
    if (table != nullptr) {
        uint8_t* block = table - 4;
        gp4::stdcall_<0x005dbbb0, int>(table, 0x28, *reinterpret_cast<int32_t*>(block), 0x005ae990);
        gp4::cdecl_<0x00446a60, int>(block);
    }
    GP4_FIELD(uint32_t, self, 0x3d8) = 0;
    GP4_FIELD(uint8_t, self, 0x17c) = 0;
}
GP4_IMPL(0x005c9b70, FUN_005c9b70, "thiscall(ptr[0x400]:{0xe0:u32{=0}, 0x120:u32{=0}, 0x180*4/4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x3c4:i32[0..3], 0x3d8:nptr[0x100]+4:{0:u32[0..3], 4*3/0x28:u32{=0}}}) -> void; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x00b2e5b4:u32{=0}}")
