#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

typedef void(__stdcall* DebugStringFn)(const char*);

static inline int32_t FloatToInt(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Stores the two loop temporaries in the exact caller-owned argument slots used by the original.
static __declspec(noinline) void LeaveArgSlots(uint32_t frame, uint32_t counter, uint32_t value) {
    *reinterpret_cast<uint32_t*>(frame + 8) = counter;   // arg0 slot
    *reinterpret_cast<uint32_t*>(frame + 12) = value;    // arg1 slot
}

// Fills a 256x256 16-bit texture (level 0) from 0x10000 source bytes scaled by `scale`, replicated into
// every colour channel (0x421 per step, 0x841 for format 0x17). The original keeps its loop temporaries
// in the dead argument slots: the counter (ending at 0) in `tex`'s slot and the current byte in `src`'s.
// FUNCTION: GP4 0x004a92c0
static __declspec(noinline) uint32_t LightmapBody(IDirect3DTexture8* tex, const uint8_t* src, float scale) {
    if (tex == nullptr) {
        return 0xffffffffu;
    }
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT lr;
    tex->GetLevelDesc(0, &desc);
    if (tex->LockRect(0, &lr, nullptr, 0) < 0) {
        GP4_IAT(DebugStringFn, 0x5f0290)(GP4_ARRAY(const char, 0x0064b07c));
        return 0xffffffffu;
    }
    bool wide = desc.Format == 0x17;
    const uint8_t* p = src;
    uint16_t* dst = static_cast<uint16_t*>(lr.pBits);
    uint32_t value = 0;
    for (int i = 0x10000; i != 0; i--) {
        value = *p++;
        int v = FloatToInt(gp4::x87::ext_i32(static_cast<int32_t>(value)) * gp4::x87::ext_f32(scale));
        if (wide) {
            *dst = (uint16_t)(v * 0x841);
        } else {
            *dst = (uint16_t)(v * 0x421);
        }
        dst++;
    }
    tex->UnlockRect(0);
    return value;
}

void __cdecl D3D_FillLightmapTextureFromByteTable(IDirect3DTexture8* tex, const uint8_t* src, float scale) {
    const uint32_t value = LightmapBody(tex, src, scale);
    if (value != 0xffffffffu) {
        // arg0 is the countdown (zero after the full 0x10000-pixel sweep), arg1 the last
        // zero-extended source byte; arg2 (scale) is never overwritten.
        LeaveArgSlots(gp4_frame_base(), 0, value);
    }
}

GP4_IMPL(0x004a92c0, D3D_FillLightmapTextureFromByteTable, "cdecl(nptr[16]:com=IDirect3DTexture8{w=256,h=256,levels=1,fmt=23|24|25|26}, ptr[0x10000]:bytes, f32{=0.0,0.5,1.0,0.25}) -> void; maxinsn=40000000; wall=1800")
