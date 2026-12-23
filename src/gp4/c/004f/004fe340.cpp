#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_4fe340 {
    uint8_t Unknown00[7];
    uint8_t Number07;
    uint8_t Unknown08;
    uint8_t Flags09;
    uint8_t Unknown0a[4];
    uint8_t Seconds0e;
    uint8_t Hour0f;
    uint32_t TimeMs10;
    char Text14[8];
};
#pragma pack(pop)

static __forceinline void AddCell(int32_t list, int32_t row, int32_t column, const void* text) {
    gp4::Regs c{};
    const uint32_t args[4] = {(uint32_t)list, (uint32_t)row, (uint32_t)column, (uint32_t)(uintptr_t)text};
    gp4::call_regs_cdecl(0x005b4620, c, args);
}

// FUNCTION: GP4 0x004fe340
void __stdcall FUN_004fe340(int32_t list, const Unknown_4fe340* record, int32_t row) {
    if (GP4_GLOBAL(uint32_t, 0x0066a204) == 1 && (int32_t)(uintptr_t)record != -1 && record != 0) {
        char text[256];
        char shortText[9];
        gp4::cdecl_<0x005db088, int>(text, (const char*)0x0066a0b8, GP4_GLOBAL(const char*, 0x0083658a),
                                     (int)record->Number07);
        AddCell(list, row, 0, text);
        GP4_GLOBAL(uint32_t, 0x00a69878) = record->TimeMs10;
        {
            gp4::Regs c{};
            gp4::call_regs(0x0052ad2a, c);
        }
        gp4::stdcall_<0x004fdd40, void>(GP4_ARRAY(char, 0x00823100), text, 0x100, 0);
        AddCell(list, row, 1, text);
        if (record->Flags09 & 0x20) {
            gp4::cdecl_<0x005dba30, int>(shortText, record->Text14, 8);
            shortText[8] = 0;
            AddCell(list, row, 2, shortText);
        } else {
            int hour = record->Hour0f;
            const int seconds = record->Seconds0e;
            const char* suffix = GP4_GLOBAL(const char*, 0x00835952);
            if (hour >= 12) {
                suffix = GP4_GLOBAL(const char*, 0x00835956);
                hour -= 12;
            }
            gp4::cdecl_<0x005db088, int>(text, (const char*)0x0066a0a8, hour,
                                         (int)GP4_GLOBAL(uint8_t, 0x0082974a), seconds, suffix);
            AddCell(list, row, 2, suffix);
        }
        const uint8_t flags = record->Flags09;
        uint32_t mark;
        if (flags & 0x10) {
            mark = GP4_GLOBAL(uint32_t, 0x00836b7e);
        } else if (flags & 0x40) {
            mark = GP4_GLOBAL(uint32_t, 0x00836b82);
        } else {
            mark = GP4_GLOBAL(uint32_t, 0x00836b86);
        }
        AddCell(list, row, 3, (const void*)(uintptr_t)mark);
    }
}
GP4_IMPL(0x004fe340, FUN_004fe340, "stdcall(i32{=0,1,2}, nptr[0x20]:bytes, i32[-1..8]) -> void; globals=layout=script_0054d798+script_0052ad37; gfields={0x0066a204:u32{=0,1,1,1}, 0x0083658a:u32{=0x0066a0a8,0x0066a0b8}, 0x00835952:u32{=0x0066a0a8}, 0x00835956:u32{=0x0066a0b8}, 0x0082974a:u8, 0x00836b7e:u32{=0x0066a0a8}, 0x00836b82:u32{=0x0066a0b8}, 0x00836b86:u32{=0x0082974a}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*3/4:ptr[0x400]:{0x30:i32{=0xf,0xf,0xf,1}, 0x3c4:i32[0..4], 0x3c8:ptr[0x10]:i32[0..0x38]}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:ptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b3ab10:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")
