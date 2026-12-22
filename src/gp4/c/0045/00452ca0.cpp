#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00452ca0_Record {
    uint16_t Index00;
    uint16_t Index01;
    uint16_t Index02;
    uint8_t Pad06[0x12];
};
struct Unknown_00452ca0_FloatCell {
    float Pad00;
    float Value04;
    float Pad08;
};
#pragma pack(pop)

static float LowestOfThree(const Unknown_00452ca0_Record* record,
                           const Unknown_00452ca0_FloatCell* values) {
    float value0 = values[record->Index00].Value04;
    float value1 = values[record->Index01].Value04;
    float value2 = values[record->Index02].Value04;
    // x87 compare picks value2 when value2 < value1, equal, or unordered.
    float min12 = !(value1 < value2) ? value2 : value1;
    return (value0 < min12) ? value0 : min12;
}

// FUNCTION: GP4 0x00452ca0
int __cdecl FUN_00452ca0(uint16_t* first, uint16_t* second) {
    Unknown_00452ca0_Record* records = GP4_GLOBAL(Unknown_00452ca0_Record*, 0x009fb098);
    Unknown_00452ca0_FloatCell* values = GP4_GLOBAL(Unknown_00452ca0_FloatCell*, 0x009fb06c);
    float left = LowestOfThree(&records[*first], values);
    float right = LowestOfThree(&records[*second], values);
    if (left < right) {
        return 1;
    }
    if (right < left) {
        return -1;
    }
    return 0;
}
GP4_IMPL(0x00452ca0, FUN_00452ca0, "cdecl(ptr[2]:u16{=0,1,2,3}, ptr[2]:u16{=0,1,2,3}) -> i32; gfields={0x009fb06c:ptr[0xc0]:f32{=0.0,1.0,-1.0,2.5,-2.5,0.5},0x009fb098:ptr[0x60]:u16{=0,1,2,3}}")
