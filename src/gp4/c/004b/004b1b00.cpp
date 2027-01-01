#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void* (__stdcall *HeapReAlloc_t)(void*, uint32_t, void*, uint32_t);

#pragma pack(push, 1)
struct Unknown_004b1b00_Owner { uint8_t Unknown00[8]; IDirect3DDevice8* Device; };
struct Unknown_004b1b00 {
    uint8_t Unknown00[4];
    Unknown_004b1b00_Owner* Owner;
    uint8_t Unknown08[0x11c - 8];
    uint32_t Count;
    RECT_* Rects;
    POINT_* Points;
    int32_t* Lengths;
    int32_t* Lefts;
    float* Phases;
    float* Shifts;
};
// The six-dword block 0x00499f50 copies out.
struct Unknown_004b1b00_Mode { uint32_t Unknown00[2]; int32_t Width; int32_t Height; uint32_t Unknown10[2]; };
#pragma pack(pop)

static __forceinline void* Resize(void* block, uint32_t bytes) {
    if (block == 0) {
        return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), (uint32_t)block, bytes);
    }
    return GP4_IAT(HeapReAlloc_t, 0x005f029c)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, block, bytes);
}

static __forceinline int32_t Ftol(gp4::x87::Ext value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

static __forceinline int32_t Rand() { return gp4::cdecl_<0x005db0e7, int>(); }

// Rebuilds the random streak rectangles when needed and copies them within the render target.
// FUNCTION: GP4 0x004b1b00
bool __fastcall FUN_004b1b00(Unknown_004b1b00* self, void* /*edx*/) {
    using namespace gp4::x87;
    Unknown_004b1b00_Mode mode;
    gp4::cdecl_<0x00499f50, void>(&mode);
    IDirect3DDevice8* device = self->Owner->Device;
    IDirect3DSurface8* surface;
    if (device->GetRenderTarget(&surface) < 0) {
        return true;
    }
    uint32_t wanted = GP4_GLOBAL(uint32_t, 0x00a66394);
    bool fill = true;
    if (self->Count < wanted) {
        self->Lengths = (int32_t*)Resize(self->Lengths, wanted * 4);
        self->Lefts = (int32_t*)Resize(self->Lefts, wanted * 4);
        self->Phases = (float*)Resize(self->Phases, wanted * 4);
        self->Shifts = (float*)Resize(self->Shifts, wanted * 4);
        self->Rects = (RECT_*)Resize(self->Rects, wanted << 4);
        self->Points = (POINT_*)Resize(self->Points, wanted * 8);
        self->Count = wanted;
    } else if (GP4_GLOBAL(uint8_t, 0x00a66274) != 0) {
        fill = false;
    }
    if (fill) {
        GP4_GLOBAL(uint8_t, 0x00a66274) = 1;
        gp4::cdecl_<0x005db0da, void>(gp4::cdecl_<0x005dd54f, int>(0));
        for (uint32_t i = 0; i < self->Count; i++) {
            int32_t r = Rand();
            self->Lengths[i] = 10 - Ftol(ext_i32(r) * ext_i32(mode.Width) * ext_f32(GP4_GLOBAL(float, 0x005f0b60)));
            r = Rand();
            self->Phases[i] = narrow_f32(ext_i32(r) * ext_f32(GP4_GLOBAL(float, 0x005f04e0)));
            r = Rand();
            self->Lefts[i] = Ftol(ext_i32(r) * (ext_i64((uint32_t)mode.Width) - ext_i32(self->Lengths[i])) *
                                  ext_f32(GP4_GLOBAL(float, 0x005f04e0)));
            r = Rand();
            self->Shifts[i] = narrow_f32(
                (ext_i32(r) * ext_f32(GP4_GLOBAL(float, 0x005f04e0)) - ext_f32(GP4_GLOBAL(float, 0x005f0424))) *
                (ext_i64((uint32_t)mode.Width) * ext_f32(GP4_GLOBAL(float, 0x005f04d8))));
        }
    }

    float yBase;
    float yScale;
    float shiftScale;
    {
        Ext a = fabs(ext_f32(GP4_GLOBAL(float, 0x00a53298)));
        Ext b = ext_f32(GP4_GLOBAL(float, 0x005f0424)) * a + ext_f32(GP4_GLOBAL(float, 0x005f0424));
        Ext h = ext_i64((uint32_t)(mode.Height - 2));
        yBase = narrow_f32((ext_f32(GP4_GLOBAL(float, 0x005f0428)) - b) * h);
        yScale = narrow_f32(h * b);
        shiftScale = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) - a);
    }

    POINT_* point = self->Points;
    RECT_* rect = self->Rects;
    for (uint32_t i = 0; i < self->Count; i++) {
        int32_t length = self->Lengths[i];
        float* phase = &self->Phases[i];
        int32_t y = Ftol(ext_f32(yScale) * ext_f32(*phase) + ext_f32(yBase));
        int32_t left = self->Lefts[i];
        int32_t shift = Ftol((ext_f32(GP4_GLOBAL(float, 0x005f0428)) - ext_f32(shiftScale) * ext_f32(*phase)) *
                             ext_f32(self->Shifts[i]));
        if (shift + left < 0) {
            shift = -left;
        } else if (shift + left + length >= mode.Width) {
            shift = mode.Width - left - length - 1;
        }
        rect->right = length + left + 1;
        rect->top = y;
        rect->left = left;
        rect->bottom = y + 1;
        point->x = shift + left;
        point->y = y + 1;
        point++;
        rect++;
    }
    device->CopyRects(surface, self->Rects, self->Count, surface, self->Points);
    surface->Release();
    return true;
}
GP4_IMPL(0x004b1b00, FUN_004b1b00, "thiscall(ptr[0x140]:{4:ptr[0x10]:{8:ptr[4]:com=IDirect3DDevice8}, 0x11c:u32{=0,0,1,2,3,4,5,6}, 0x120:ptr[0x80]:bytes@heap, 0x124:ptr[0x40]:bytes@heap, 0x128:ptr[0x20]:i32[0..200]@heap, 0x12c:ptr[0x20]:i32[-50..500]@heap, 0x130:ptr[0x20]:f32{=0.0,0.25,0.5,1.0}@heap, 0x134:ptr[0x20]:f32{=-200.0,-3.5,0.0,7.25,300.0}@heap}) -> u8; globals=fuzz:i32; corr={arg0+0x120:const_if_zero[arg0+0x11c,0], arg0+0x124:const_if_zero[arg0+0x11c,0], arg0+0x128:const_if_zero[arg0+0x11c,0], arg0+0x12c:const_if_zero[arg0+0x11c,0], arg0+0x130:const_if_zero[arg0+0x11c,0], arg0+0x134:const_if_zero[arg0+0x11c,0]}; gfields={0x00a66394:u32[0..6], 0x00a66274:u8{=0,1}, 0x00a532bc:u32[2..600], 0x00a532c0:u32[2..600], 0x00a53298:f32{=0.0,0.3,-0.7,1.0}}")
