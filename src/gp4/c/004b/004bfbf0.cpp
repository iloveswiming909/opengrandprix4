#include <gp4/gp4.h>
#include <gp4/x87.h>

#define SCREEN_WIDTH  GP4_GLOBAL(uint32_t, 0x00a532bc)
#define SCREEN_HEIGHT GP4_GLOBAL(uint32_t, 0x00a532c0)

#pragma pack(push, 1)
struct StandingsRow_004bfbf0 {
    uint8_t Unknown00[0x7c];
    int32_t Time7c;
    uint8_t Unknown80[0x10];
    int32_t Gap90;
    wchar_t Name94[2];
};
struct Overlay_004bfbf0 {
    uint8_t Unknown00[4];
    void* FontMgr04;
};
#pragma pack(pop)

static __forceinline uint32_t bits_004bfbf0(float v) { return *reinterpret_cast<uint32_t*>(&v); }

// FUNCTION: GP4 0x004bfbf0
void __fastcall CGP4TVOverlay_DrawStandingsPageText(Overlay_004bfbf0* self, void* /*edx*/, int32_t first, int32_t total) {
    using namespace gp4::x87;
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    const Ext height = ext_i64((int64_t)(uint64_t)SCREEN_HEIGHT);
    const float top = narrow_f32(height - ext_f32(GP4_GLOBAL(float, 0x005f0bc4)) * height);
    const float step = narrow_f32(height * ext_f32(GP4_GLOBAL(float, 0x005f0bb0)));
    const Ext width = ext_i64((int64_t)(uint64_t)SCREEN_WIDTH);
    float nameX = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0bc0)) * width);
    float timeX = narrow_f32(width * ext_f32(GP4_GLOBAL(float, 0x005f09fc)));
    float y = top;

    const uint32_t numerator = GP4_GLOBAL(uint32_t, 0x00ae6620);
    const uint32_t denominator = GP4_GLOBAL(uint32_t, 0x00ae6624);
    float scale = 0.0f;
    if (numerator / denominator >= 2) {
        scale = narrow_f32(ext_i64((int64_t)(uint64_t)numerator) * ext_f32(GP4_GLOBAL(float, 0x005f0928))
                           / ext_i32((int32_t)denominator));
    }
    gp4::thiscall_<0x00477980, void>(self->FontMgr04, 2, 0x40200000, bits_004bfbf0(scale));

    int32_t index = first;
    int32_t n = 4;
    do {
        int32_t entry = *reinterpret_cast<int32_t*>(base + 0xdd8 + index * 4);
        if (entry != 99999) {
            gp4::thiscall_<0x004778a0, void>(self->FontMgr04, 2, 0xffffff);
            StandingsRow_004bfbf0* row = reinterpret_cast<StandingsRow_004bfbf0*>(base + entry * 0x98);
            gp4::thiscall_<0x00477950, int>(self->FontMgr04,
                bits_004bfbf0(narrow_f32(ext_f32(nameX) / ext_i32((int32_t)SCREEN_WIDTH))),
                bits_004bfbf0(narrow_f32(ext_f32(y) / ext_i32((int32_t)SCREEN_HEIGHT))),
                0, 2, row->Name94, 1);
            gp4::thiscall_<0x004778a0, void>(self->FontMgr04, 2, 0xffff00);
            if (index == 0) {
                wchar_t text[64];
                float textWidth;
                float textHeight;
                gp4::cdecl_<0x005dd478, int>(text, GP4_ARRAY(const wchar_t, 0x006438d4),
                    *reinterpret_cast<int32_t*>(base + 0x1b20), row->Gap90);
                gp4::thiscall_<0x00477a60, void>(self->FontMgr04, text, 2, &textWidth, &textHeight);
                float x = narrow_f32(ext_f32(timeX) / ext_i64((int64_t)(uint64_t)SCREEN_WIDTH) - ext_f32(textWidth));
                float screenY = narrow_f32(ext_f32(y) / ext_i64((int64_t)(uint64_t)SCREEN_HEIGHT));
                gp4::thiscall_<0x00477950, int>(self->FontMgr04,
                    bits_004bfbf0(x), bits_004bfbf0(screenY), 0, 2, text, 1);
            } else if (row->Time7c != 0x20000000) {
                gp4::thiscall_<0x004bfa40, int>(self, bits_004bfbf0(timeX), bits_004bfbf0(y), row->Time7c, 0, 0);
            }
        }
        y = narrow_f32(ext_f32(y) + ext_f32(step));
        ++index;
    } while (--n != 0);

    const Ext width2 = ext_i64((int64_t)(uint64_t)SCREEN_WIDTH);
    y = top;
    nameX = narrow_f32(width2 - ext_f32(GP4_GLOBAL(float, 0x005f0bbc)) * width2);
    timeX = narrow_f32(width2 * ext_f32(GP4_GLOBAL(float, 0x005f06b4)) * ext_f32(GP4_GLOBAL(float, 0x005f0bb8)));

    int32_t rest = total - 4;
    if (rest != 0) {
        int32_t* entries = reinterpret_cast<int32_t*>(base + 0xdd8 + index * 4);
        do {
            int32_t entry = *entries;
            if (entry != 99999) {
                gp4::thiscall_<0x004778a0, void>(self->FontMgr04, 2, 0xffffff);
                StandingsRow_004bfbf0* row = reinterpret_cast<StandingsRow_004bfbf0*>(base + entry * 0x98);
                gp4::thiscall_<0x00477950, int>(self->FontMgr04,
                    bits_004bfbf0(narrow_f32(ext_f32(nameX) / ext_i32((int32_t)SCREEN_WIDTH))),
                    bits_004bfbf0(narrow_f32(ext_f32(y) / ext_i32((int32_t)SCREEN_HEIGHT))),
                    0, 2, row->Name94, 1);
                if (row->Time7c != 0x20000000) {
                    gp4::thiscall_<0x004bfa40, int>(self, bits_004bfbf0(timeX), bits_004bfbf0(y), row->Time7c, 0, 0);
                }
            }
            y = narrow_f32(ext_f32(y) + ext_f32(step));
            ++entries;
        } while (--rest != 0);
    }
}
GP4_IMPL(0x004bfbf0, CGP4TVOverlay_DrawStandingsPageText, "thiscall(ptr[0x1b28]:{4:ptr[0x40]:{0*3/4:ptr[0x480]:{0x24:f32{=1.0,3.0,640.0,0.3}, 0x28:f32{=1.0,7.0,480.0,0.1}, 0x68*0x101/4:nptr[0x20]:f32[-100..100], 0x468:u32{=2,3,7}, 0x474:u32{=0}}}, 0x7c*22/0x98:u32{0x20000000,0x20000000,0,1000,83456}, 0x90*22/0x98:u32[0..99], 0x94*22/0x98:u16[0..0x100], 0xdd8*24/4:u32{=0,1,2,3,7,21,99999}, 0x1b20:ptr[0x10]:{0:u16{=0x41,0x42,0}}}, i32{=0,8,16}, i32{=4,6,8}) -> void; gfields={0x00a532bc:u32{=640,800,1024,1600}, 0x00a532c0:u32{=480,600,768,1200}, 0x00ae6620:u32{=1,2,6,100,1000}, 0x00ae6624:u32{=1,2,3,7}}")
