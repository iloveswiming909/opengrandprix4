#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <string.h>

#define g_pTrackModel GP4_GLOBAL(uint8_t*, 0x00a512b4)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_006458f4 GP4_GLOBAL(float, 0x006458f4)
#define DAT_006458f8 GP4_GLOBAL(float, 0x006458f8)
#define DAT_00a53a98 GP4_GLOBAL(int32_t, 0x00a53a98)
#define DAT_00a53a9c GP4_GLOBAL(int32_t, 0x00a53a9c)
#define DAT_00a53ac8 GP4_GLOBAL(uint32_t, 0x00a53ac8)
#define DAT_00a66390 GP4_GLOBAL(int32_t, 0x00a66390)
#define DAT_00a6647c GP4_GLOBAL(uint32_t, 0x00a6647c)

#pragma pack(push, 1)
struct Table_00494f10 { uint8_t Unknown00[0x18]; char* Text18; };
struct Entry_00494f10 {
    uint8_t Unknown00[8];
    Table_00494f10* Table08;
    int32_t Row0c;
    uint8_t Unknown10[0x24];
};
struct Model_00494f10 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Entry_00494f10* Entries1b4;
};
#pragma pack(pop)

static __forceinline char* RowText(uint32_t index) {
    const Model_00494f10* model = reinterpret_cast<const Model_00494f10*>(g_pTrackModel);
    const Entry_00494f10* entry = nullptr;
    if (index < model->Count1b0) entry = &model->Entries1b4[index];
    return entry->Table08->Text18 + entry->Row0c * 0x88;
}

// Sorts the objects of the track model by the name in their text row: hides the "bestline" objects (listed at
// 0x00a4dc30), gives the "shadow" objects shader 5, and collects, hides and sorts by number the objects of the
// three track name groups (names 0x10 bytes apart from "track") into the list at 0x00a502e8.
// FUNCTION: GP4 0x00494f10
void __cdecl FUN_00494f10() {
    DAT_00a53a98 = gp4::cdecl_<0x004b3180, int32_t>(g_pTrackModel, 0, 0.0f, "shadow");
    uint32_t n = DAT_00a6647c;
    if (n != 0) {
        int32_t mode = DAT_00a66390;
        if (mode > 0 && mode <= 4) {
            DAT_006458f4 = 1.0f;
            DAT_006458f8 = gp4::x87::narrow_f32(gp4::x87::ext_i64(n));
        } else {
            DAT_006458f4 = 0.5f;
            DAT_006458f8 = gp4::x87::narrow_f32(gp4::x87::ext_i64(n) * gp4::x87::ext_f32(DAT_005f0424));
        }
        DAT_00a53a9c = gp4::cdecl_<0x004b3180, int32_t>(g_pTrackModel, 1, DAT_006458f8 + DAT_006458f8, 0);
    }

    DAT_00a53ac8 = 0;
    const uint32_t* count = &reinterpret_cast<Model_00494f10*>(g_pTrackModel)->Count1b0;
    for (uint32_t i = 0; i < *count;) {
        uint32_t index = i++;
        if (index == 0xffffffffu) break;
        if (gp4::cdecl_<0x005eb150, int>(RowText(index), "bestline", 8) == 0 && DAT_00a53ac8 < 200) {
            GP4_ARRAY(uint32_t, 0x00a4dc30)[DAT_00a53ac8] = index;
            gp4::thiscall_<0x00457660, void>(g_pTrackModel, 0, index);
            DAT_00a53ac8++;
        }
    }

    count = &reinterpret_cast<Model_00494f10*>(g_pTrackModel)->Count1b0;
    for (uint32_t j = 0; j < *count;) {
        uint32_t index = j++;
        if (index == 0xffffffffu) break;
        if (gp4::cdecl_<0x005eb150, int>(RowText(index), "shadow", 6) == 0) {
            uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(5);
            gp4::thiscall_<0x00457260, void>(g_pTrackModel, shader, index, 1);
            gp4::thiscall_<0x00457580, void>(g_pTrackModel, 1.0f, index);
        }
    }

    uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(5);
    gp4::thiscall_<0x0045fb20, void>(reinterpret_cast<void*>(shader), 0.5f, 0x3f000000);

    uint32_t total = 0;
    const char* name = GP4_ARRAY(const char, 0x0064591c);
    for (int k = 0; k < 3; k++, name += 0x10) {
        size_t length = strlen(name);
        GP4_ARRAY(uint32_t, 0x00a53ab0)[k] = total;
        GP4_ARRAY(uint32_t, 0x00a53abc)[k] = 0;
        GP4_ARRAY(int32_t, 0x00645910)[k] = -1;
        count = &reinterpret_cast<Model_00494f10*>(g_pTrackModel)->Count1b0;
        for (uint32_t i = 0; i < *count;) {
            uint32_t index = i++;
            if (index == 0xffffffffu) break;
            const char* text = RowText(index);
            if (gp4::cdecl_<0x005eb150, int>(text, name, length) != 0) continue;
            if (strlen(text) != length) {
                signed char c = text[length];
                if (c != ' ' && (c < '0' || c > '9')) continue;
            }
            if (GP4_ARRAY(int32_t, 0x00645910)[k] == -1) {
                GP4_ARRAY(int32_t, 0x00645910)[k] = gp4::thiscall_<0x004594d0, int32_t>(g_pTrackModel, index);
            }
            if (total < 500) {
                GP4_ARRAY(uint32_t, 0x00a502e8)[total] = index;
                gp4::thiscall_<0x00457660, void>(g_pTrackModel, 0, index);
                uint32_t trackShader = gp4::cdecl_<0x0045ee70, uint32_t>(7);
                gp4::thiscall_<0x00457260, void>(g_pTrackModel, trackShader,
                                                 GP4_ARRAY(uint32_t, 0x00a502e8)[total], 1);
                total++;
                GP4_ARRAY(uint32_t, 0x00a53abc)[k]++;
            }
        }
        gp4::cdecl_<0x005daeba, void>(&GP4_ARRAY(uint32_t, 0x00a502e8)[GP4_ARRAY(uint32_t, 0x00a53ab0)[k]],
                                      GP4_ARRAY(uint32_t, 0x00a53abc)[k], 4, 0x00494e60);
    }
}
GP4_IMPL(0x00494f10, FUN_00494f10, "cdecl() -> void; wall=2400; gfields={0x009fb40c:ptr[0x70]:bytes, 0x009fb414:ptr[0x70]:bytes,0x00a6647c:u32[0..50], 0x00a66390:i32[-1..6], 0x00a512b4:ptr[0x200]:{0x1b0:u32[0..6], 0x1b4:ptr[0x140]:{8*6/0x34:ptr[0x20]:{0:ptr[0x100]:f32, 4:ptr[0x180]:{0x38*6/0x3c:u8{=1}, 0x2c*6/0x3c:f32{=1.0,-2.0,3.5}, 0x30*6/0x3c:f32{=0.0,5.0}, 0x34*6/0x3c:f32{=1.0,-7.0}, 0*6/0x3c:f32{=0.5,2.0}},0x10:ptr[0x80]:{0*6/0x10:u32{=0xffffffff}, 4*6/0x10:u32{=0xffffffff}}, 0x14:ptr[0x100]:bytes, 0x18:ptr[0x400]:{0:u32{=0x63617274}, 4:u32{=0x316b}, 0x88:u32{=0x64616873}, 0x8c:u32{=0x776f}, 0x110:u32{=0x74736562}, 0x114:u32{=0x656e696c}, 0x198:u32{=0x63617274}, 0x19c:u32{=0x6b}, 0x220:u32{=0x63617274}, 0x224:u32{=0x786b}, 0x2a8:u32{=0x63617274}, 0x2ac:u32{=0x35206b}, 0x330:u32{=0x63617274}, 0x334:u32{=0x2d6b}, 0x338:u32{=0x37}}}, 0xc*6/0x34:u32[0..6]},0x1b8:ptr[0x100]:bytes, 0x1cc:ptr[0x120]:{0:u32{=0}},0x1ec:u32{=0,1}, 0x1f0:ptr[0x600]:{0x168:ptr[0x10]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}},0x170:u32{=0,1,2}, 0x174:ptr[0xc0]:{0*2/0x40:i32[-1..3], 0x24*2/0x40:i32[0..5]}}}}")
