#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f08fc GP4_GLOBAL(float, 0x005f08fc)
#define DAT_005f0bcc GP4_GLOBAL(float, 0x005f0bcc)
#define DAT_0066d860 GP4_GLOBAL(int32_t, 0x0066d860)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define DAT_00a6987c GP4_GLOBAL(int32_t, 0x00a6987c)

#pragma pack(push, 1)
struct SpriteUv_004c0100 { float Uv[8]; };
struct Unknown_004c0100 {
    uint8_t Unknown00[0x68];
    float Scale68;
    uint8_t Unknown6c[0x1630 - 0x6c];
    SpriteUv_004c0100 Digits[11];      // 0x1630
    uint8_t Unknown1790[0x18f0 - 0x1790];
    SpriteUv_004c0100 Colon;           // 0x18f0
};
#pragma pack(pop)

// Draws the view car's running lap time (BCD) as four glyphs, the third one being the colon.
// Name: provisional, from gp4-decomp by deoka31 (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x004c0100
void __fastcall CGP4TVOverlay_AddRunningLapClock(Unknown_004c0100* self, void* /*edx*/) {
    using namespace gp4::x87;
    float x = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532bc))) * ext_f32(DAT_005f0424));
    const float y = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532c0))) * ext_f32(DAT_005f0bcc));
    gp4::cdecl_<0x00516502, void>();
    if (DAT_00a6987c != 0) {
        const Ext step = ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532bc))) * ext_f32(DAT_005f08fc) * ext_f32(self->Scale68);
        int32_t bcd = DAT_0066d860 >> 0xc;
        x = narrow_f32(step + step + ext_f32(x));
        for (uint32_t i = 0; i < 4; ++i) {
            if (i == 2) {
                x = gp4::thiscall_<0x004bf160, float>(self, 9, x, y, &self->Colon, 0);
            } else {
                int32_t digit = bcd & 0xf;
                if (digit > 10) {
                    digit = 0;
                }
                x = gp4::thiscall_<0x004bf160, float>(self, 9, x, y, &self->Digits[digit], 0);
                if (bcd != 0) {
                    bcd >>= 4;
                }
            }
        }
    }
}
GP4_IMPL(0x004c0100, CGP4TVOverlay_AddRunningLapClock,
         "thiscall(ptr[0x1ad8]:{0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f9c:u8{=0,1,0x80}}, 0x24:i32{=0,1,2}, 0x28:i32{=0,1,2}, 0x64:ptr[0x100]:bytes, 0x68:f32{=1.0,0.7,1.25,0.1}, 0xe40:u32, 0xe44:u32, 0xe48:u32, 0x1630*296/4:f32{=0.0,1.0,0.5,0.25,0.1}}) -> void; globals=fuzz:i32+layout=order_00418f8f+state_0044334d; gfields={0x00679d30:ptr[0x200]:{*bytes, 0xc0:u32[0..3000000]}, 0x0066d814:u32[0..3000000]}")
