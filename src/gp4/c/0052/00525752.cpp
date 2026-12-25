#include <gp4/gp4.h>

#define g_nSim_TimeStepCopy GP4_GLOBAL(int32_t, 0x006f2e90)
#define g_nTrackCam_Zp_ApproachMaxZoom GP4_GLOBAL(int32_t, 0x006f3988)
#define g_nTrackCam_Zp_ApproachSize GP4_GLOBAL(int32_t, 0x006f398c)
#define g_nTrackCam_Zp_BaseZoom GP4_GLOBAL(int32_t, 0x006f3994)
#define g_nTrackCam_Zp_NearZoom GP4_GLOBAL(int32_t, 0x006f3998)
#define g_nTrackCam_Zp_DepartMaxZoom GP4_GLOBAL(int32_t, 0x006f39a0)
#define g_nTrackCam_ZoomTarget_NoReader GP4_GLOBAL(int32_t, 0x006f39a4)
#define g_nTrackCam_ZoomPhase GP4_GLOBAL(int32_t, 0x006f39a8)
#define g_nTrackCam_ZoomVariant GP4_GLOBAL(int32_t, 0x006f39ac)
#define g_nTrackCam_NearEntryZoom GP4_GLOBAL(int32_t, 0x006f3ac0)
#define g_nTrackCam_DepartEntryZoom GP4_GLOBAL(int32_t, 0x006f3ac4)
#define g_nTrackCam_NearEntrySize GP4_GLOBAL(int32_t, 0x006f3ac8)
#define g_nTrackCam_DepartEntrySize GP4_GLOBAL(int32_t, 0x006f3acc)
#define g_nTrackCam_TargetSegOffsetSigned GP4_GLOBAL(int32_t, 0x006f3ae0)
#define g_nTrackCam_DistToLookTarget GP4_GLOBAL(int32_t, 0x006f3b0c)
#define g_bView_CutThisFrame GP4_GLOBAL(uint8_t, 0x006f3b7a)
#define g_nTrackCam_ZoomGlideRate GP4_GLOBAL(int32_t, 0x006f3bec)
#define g_bTrackCam_HoldActive GP4_GLOBAL(uint8_t, 0x006f3c00)
#define g_nView_ZoomFactor GP4_GLOBAL(int32_t, 0x00875278)
#define g_nTrackCam_ZoomOverride_NeverSet GP4_GLOBAL(int32_t, 0x00933940)
#define g_nTrackCam_AutoZoomResult GP4_GLOBAL(int32_t, 0x009e1754)

// distance * 140h / divisor (64-bit product, 32-bit quotient).
static int32_t ZoomRatio(int32_t divisor) {
    int32_t rem;
    return gp4::idiv64(static_cast<int64_t>(g_nTrackCam_DistToLookTarget) * 0x140, divisor, &rem);
}

static int32_t NonZero(int32_t v) { return v != 0 ? v : 1; }

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00525752
// Returns with ebp = 10h << 9 (the original does not restore it).
void __cdecl TrackCam_UpdateZoom(gp4::Regs* regs) {
    int32_t zoom;
    bool approach = g_nTrackCam_ZoomPhase == 1 && g_bTrackCam_HoldActive == 0xff;
    bool targetFar = true;
    if (!approach) {
        gp4::Regs r = {};
        gp4::call_regs(0x0052566e, r);
        targetFar = (r.eflags & 1u) != 0;
        if (targetFar && g_nTrackCam_TargetSegOffsetSigned < 0) approach = true;
    }

    if (approach) {
        g_nTrackCam_ZoomPhase = 1;
        zoom = ZoomRatio(NonZero(g_nTrackCam_Zp_ApproachSize) << 9);
        if (zoom > g_nTrackCam_Zp_ApproachMaxZoom) zoom = g_nTrackCam_Zp_ApproachMaxZoom;
    } else if (!targetFar) {
        if (g_nTrackCam_ZoomPhase != 2) {
            const int32_t entry = g_nView_ZoomFactor;
            g_nTrackCam_NearEntryZoom = entry;
            const int32_t size = ZoomRatio(NonZero(entry)) >> 9;
            g_nTrackCam_NearEntrySize = size;
            gp4::Regs r = {};
            r.eax = size;
            gp4::call_regs(0x0052572e, r);
            gp4::call_regs(0x005259ce, r);
            if (g_nTrackCam_ZoomPhase != 1) {
                r.eax &= 1;
                gp4::call_regs(0x00525a19, r);
            }
            g_nTrackCam_ZoomVariant = r.eax;
            g_nTrackCam_ZoomPhase = 2;
        }
        g_nTrackCam_ZoomVariant = 1;
        zoom = g_nTrackCam_Zp_NearZoom;
    } else {
        if (g_nTrackCam_ZoomPhase != 3) {
            int32_t variant = 2;
            if (g_nTrackCam_ZoomPhase == 2) {
                const int32_t entry = g_nView_ZoomFactor;
                g_nTrackCam_DepartEntryZoom = entry;
                const int32_t size = ZoomRatio(NonZero(entry)) >> 9;
                g_nTrackCam_DepartEntrySize = size;
                gp4::Regs r = {};
                r.eax = size;
                gp4::call_regs(0x004015dc, r);
                r.eax &= 1;
                gp4::call_regs(0x00525a3e, r);
                variant = r.eax;
            }
            g_nTrackCam_ZoomVariant = variant;
            g_nTrackCam_ZoomPhase = 3;
        }
        if (g_nTrackCam_ZoomVariant == 2) {
            zoom = g_nTrackCam_Zp_BaseZoom;
        } else if (g_nTrackCam_ZoomVariant == 0) {
            zoom = g_nTrackCam_DepartEntryZoom;
        } else {
            zoom = ZoomRatio(NonZero(g_nTrackCam_DepartEntrySize) << 9);
        }
        if (zoom > g_nTrackCam_Zp_DepartMaxZoom) zoom = g_nTrackCam_Zp_DepartMaxZoom;
    }

    int32_t limit = g_nTrackCam_AutoZoomResult;
    if (limit < g_nTrackCam_Zp_BaseZoom) limit = g_nTrackCam_Zp_BaseZoom;
    if (zoom > limit) zoom = limit;
    g_nTrackCam_ZoomTarget_NoReader = zoom;

    if (g_bView_CutThisFrame != 0xff) {
        const int32_t step = static_cast<int32_t>(
            (static_cast<int64_t>(zoom - g_nView_ZoomFactor) * g_nTrackCam_ZoomGlideRate) >> 10);
        zoom = static_cast<int32_t>((static_cast<int64_t>(step) * g_nSim_TimeStepCopy) >> 20);
        zoom += g_nView_ZoomFactor;
    }
    if (g_nTrackCam_ZoomOverride_NeverSet != 0) zoom = g_nTrackCam_ZoomOverride_NeverSet;

    const int32_t maxZoom = ZoomRatio(0x10 << 9);
    if (zoom > maxZoom) zoom = maxZoom;

    gp4::Regs r = {};
    r.eax = zoom;
    gp4::call_regs(0x00526393, r);
    regs->ebp = 0x10 << 9;
}
GP4_IMPL(0x00525752, TrackCam_UpdateZoom, "regs() -> (ebp);globals=fuzz:i32+layout=state_0062d1b4; gfields={0x006f3ae4:i32{=0,4,8,12,20,30}, 0x006f3990:i32{=0,4,8,12,20}, 0x006f399c:i32{=0,4,8,12,20,30}, 0x006f3b90:i32{=0,3,8,15,40}, 0x006f3c01:u8{=0,0xff,0xff}, 0x006f3c03:u8{=0,0xff}, 0x00679b5c:u16{=0,1,0xffff,2}, 0x006f3bfc:u16{=0,1,3,4,0x100,0x200}, 0x00679d30:ptr[0x40]:{0x1c:ptr[8]:{0:u16{=0x8000,0x8003,0x7ffd,0x8100,0}}},0x006f39a8:u32{=0,1,2,3}, 0x006f39ac:u32{=0,1,2}, 0x006f3c00:u8{0xff,0}, 0x006f3b7a:u8{0xff,0}, 0x006f3b0c:i32[0..0x100000], 0x00875278:i32[0..0x2000], 0x006f398c:i32[0..64], 0x006f3acc:i32[0..64], 0x006f3ae0:i32{=-5,-1,0,1,7},0x00933940:u32{=0,0,0,0x100}, 0x006f3988:i32[0..0x2000], 0x006f3994:i32[0..0x2000], 0x006f3998:i32[0..0x2000], 0x006f39a0:i32[0..0x2000], 0x009e1754:i32[0..0x2000], 0x006f3bec:i32[0..0x2800], 0x006f2e90:i32[0..0x100000]}")
