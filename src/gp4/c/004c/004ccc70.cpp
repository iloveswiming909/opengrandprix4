#include <gp4/gp4.h>
#include <gp4/types/Class_005f0e00.h>

#pragma pack(push, 1)
struct Record_004ccc70 {
    uint8_t Unknown00[0x10];
    float Pos10;
    float Pos14;
    float Pos18;
    int32_t Dir1c;
    int32_t Dir20;
    int32_t Dir24;
};
struct Owner_004ccc70 {
    uint8_t Unknown00[0x258];
    uint8_t* Records258;
};
#pragma pack(pop)

// Selects record field_094 of the owner's (arg_06c) record table (stride 0xc0, base +0xac), remembers it at +0x68 and
// the table at +0x90, passes its position floats to 0x004d4c70 and its three direction words to 0x004d4c90, then
// runs slot 3 of the base, 0x004d4a60. Does nothing after the leading regs call when field_094 is 0xff. Returns 0.
// FUNCTION: GP4 0x004ccc70
int32_t __fastcall FUN_004ccc70(Class_005f0e00* self, void* /*edx*/) {
    gp4::Regs regs = {};
    gp4::call_regs(0x005ae990, regs);
    if (static_cast<int8_t>(self->field_094) != -1) {
        Owner_004ccc70* owner = reinterpret_cast<Owner_004ccc70*>(self->arg_06c);
        Record_004ccc70* rec = reinterpret_cast<Record_004ccc70*>(
            owner->Records258 + 0xac + static_cast<int32_t>(static_cast<int8_t>(self->field_094)) * 0xc0);
        self->field_068 = reinterpret_cast<uint32_t>(rec);
        self->field_090 = reinterpret_cast<uint32_t>(owner->Records258);
        float x = rec->Pos10;
        float y = rec->Pos14;
        float z = rec->Pos18;
        int32_t a = rec->Dir1c;
        int32_t b = rec->Dir20;
        int32_t c = rec->Dir24;
        gp4::thiscall_<0x004d4c70, int32_t>(self, x, y, z);
        gp4::thiscall_<0x004d4c90, int32_t>(self, a, b, c);
        gp4::thiscall_<0x004d4a60, int32_t>(self);
    }
    return 0;
}
GP4_IMPL(0x004ccc70, FUN_004ccc70, "thiscall(ptr[0xa0]:{0x6c:ptr[0x300]:{0x258:ptr[0x200]:f32}, 0x54:ptr[0x10]:{4:u16{=0}}, 0x94:u8{=0xff,0,1}}) -> i32")
