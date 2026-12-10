#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

#pragma pack(push, 1)
struct Node_005be620 {
    uint8_t Unknown00[0x14];
    uint32_t Value14;
    uint32_t Value18;
    uint8_t Unknown1c[4];
    Node_005be620* Next20;
};
#pragma pack(pop)

// Stores value into slot `index` of the table at +0x74 (and of the table at +0x54 when `both` is set), then reacts:
// index 0 passes it to 0x005cf600 on the member at +0xf4 and refreshes the list at +0x170 with 0x005cf650;
// index 1 only refreshes the list; index 3 passes it to 0x005ce020 on the object at +0x154 when that is set.
// FUNCTION: GP4 0x005be620
void __fastcall FUN_005be620(Class_005fa138* self, void* /*edx*/, int32_t index, uint32_t value, char both) {
    uint32_t* table74 = reinterpret_cast<uint32_t*>(&self->field_74[0]);
    if (both != 0) {
        self->field_54[index] = value;
    }
    table74[index] = value;
    if (index == 0) {
        gp4::thiscall_<0x005cf600, int>(&self->member_0f4, value);
        Node_005be620* node = GP4_FIELD(Node_005be620*, self, 0x170);
        while (node != nullptr) {
            gp4::thiscall_<0x005cf650, int>(&self->member_0f4, node->Value14, node->Value18, table74[1], GP4_FIELD(uint32_t, self, 0x138));
            node = node->Next20;
        }
    } else if (index == 1) {
        Node_005be620* node = GP4_FIELD(Node_005be620*, self, 0x170);
        while (node != nullptr) {
            gp4::thiscall_<0x005cf650, int>(&self->member_0f4, node->Value14, node->Value18, table74[1], GP4_FIELD(uint32_t, self, 0x138));
            node = node->Next20;
        }
    } else if (index == 3 && self->field_154 != nullptr) {
        gp4::thiscall_<0x005ce020, int>(self->field_154, value);
    }
}
GP4_IMPL(0x005be620, FUN_005be620, "thiscall(ptr[0x200]:{0xfc:u32{=0}, 0x154:nptr[0x40]:{0:u32{=0}}, 0x170:nptr[0x40]:{0x20:nptr[0x40]:{0x20:nptr[0x40]:{0x20:u32{=0}}}}}, i32[0..4], u32, u8) -> void")
