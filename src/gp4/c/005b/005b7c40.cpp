#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Record_005b7c40 {
    uint32_t Value00;
    uint8_t  Count04;
    uint8_t  Value05;
    uint8_t  Pad06[2];
    uint32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
    uint32_t List14;
    uint32_t List18;
    uint32_t Value1c;
    uint32_t Value20;
    uint32_t Value24;
    uint8_t  Flag28;
};
#pragma pack(pop)

// Reads a record header from stream `handle` into the record, allocates a table of
// (Count04 + 1) 0x10-byte entries and fills it from the stream; List14 and List18 both point at it.
// FUNCTION: GP4 0x005b7c40
void __stdcall FUN_005b7c40(Record_005b7c40* rec, int32_t handle) {
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value00, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Count04, 1, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value05, 1, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value08, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value0c, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value10, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value1c, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value20, 4, 1, handle);
    gp4::cdecl_<0x005c2890, uint32_t>(&rec->Value24, 4, 1, handle);

    uint32_t table = gp4::cdecl_<0x00446a40, uint32_t>((static_cast<uint32_t>(rec->Count04) + 1) * 0x10);
    rec->List14 = table;
    rec->List18 = table;
    rec->Flag28 = 0;

    uint32_t* dst = reinterpret_cast<uint32_t*>(table);
    for (int32_t i = 0; i <= static_cast<int32_t>(rec->Count04); ++i) {
        uint32_t words[4];
        gp4::cdecl_<0x005c2890, uint32_t>(&words[0], 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(&words[1], 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(&words[2], 4, 1, handle);
        gp4::cdecl_<0x005c2890, uint32_t>(&words[3], 4, 1, handle);
        dst[0] = words[0];
        dst[1] = words[1];
        dst[2] = words[2];
        dst[3] = words[3];
        dst += 4;
    }
}
GP4_IMPL(0x005b7c40, FUN_005b7c40, "stdcall(ptr[0x100]:bytes, i32[0..3]) -> void; gfields={0x00b4771b*4/1:u8{=0}, 0x00b476b0*4/4:i32{=0x2000}, 0x00b476d0*4/4:i32{=0}, 0x00b47670*4/4:ptr[0x2000]:bytes}")
