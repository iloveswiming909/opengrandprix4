#include <gp4/gp4.h>

#define g_wCam_YawAngle GP4_GLOBAL(uint16_t, 0x00679b5c)
#define g_wCam_PitchAngle GP4_GLOBAL(uint16_t, 0x00679b5e)
#define g_nCam_RideCarSpeed GP4_GLOBAL(int32_t, 0x00679b6c)
#define g_nCam_StateMarker70_NoReader GP4_GLOBAL(int32_t, 0x00679b70)
#define g_nCam_StateMarker74_NoReader GP4_GLOBAL(int32_t, 0x00679b74)
#define g_dwCam_SegPtr GP4_GLOBAL(const int16_t*, 0x00679b78)
#define g_wCam_MatrixYawAngle GP4_GLOBAL(uint16_t, 0x00679b90)
#define g_nTrackCam_CurrentIndex GP4_GLOBAL(int32_t, 0x00679bd8)
#define g_dwView_CockpitCarPtr GP4_GLOBAL(uint32_t, 0x00679d2c)
#define g_apTrackCam_PosSegPtr_32 GP4_ARRAY(const int16_t*, 0x006f2f6c)
#define g_anTrackCam_LateralOffset_32 GP4_ARRAY(int32_t, 0x006f30ec)
#define g_anTrackCam_Height_32 GP4_ARRAY(int32_t, 0x006f316c)
#define g_anTrackCam_AltHeight_32 GP4_ARRAY(int32_t, 0x006f376c)
#define g_nTrackCam_MaxHeight_OldFormat GP4_GLOBAL(int32_t, 0x006f39c0)
#define g_dwTrackCam_ModeFlags GP4_GLOBAL(uint32_t, 0x006f3adc)
#define g_nTrackCam_LookTargetX GP4_GLOBAL(int32_t, 0x006f3b00)
#define g_nTrackCam_LookTargetY GP4_GLOBAL(int32_t, 0x006f3b04)
#define g_nTrackCam_LookTargetZ GP4_GLOBAL(int32_t, 0x006f3b08)
#define g_nTrackCam_DistToLookTarget GP4_GLOBAL(int32_t, 0x006f3b0c)
#define g_nCam_PosX GP4_GLOBAL(int32_t, 0x007a8dd4)
#define g_nCam_PosY GP4_GLOBAL(int32_t, 0x007a8dd8)
#define g_nCam_PosZ GP4_GLOBAL(int32_t, 0x007a8ddc)
#define g_wTrackHdr_FlagsWord0E GP4_GLOBAL(uint16_t, 0x0086855c)
#define g_wCam_PitchOffset GP4_GLOBAL(uint16_t, 0x00875208)
#define g_wCam_RollAngle GP4_GLOBAL(uint16_t, 0x00891510)
#define g_nCam_LookVecX GP4_GLOBAL(int32_t, 0x009630b4)
#define g_nCam_LookVecY GP4_GLOBAL(int32_t, 0x009630b8)
#define g_nCam_LookVecZ GP4_GLOBAL(int32_t, 0x009630bc)
#define DAT_009e1778 GP4_GLOBAL(uint8_t, 0x009e1778)

// Cosine table entry for a 16-bit angle (the table is indexed by |angle| >> 3).
static int32_t TableCos(uint16_t angle) {
    if (static_cast<int16_t>(angle) < 0) angle = static_cast<uint16_t>(0u - angle);
    return *reinterpret_cast<const int16_t*>(0x007c5c5c + ((angle >> 2) & 0xfffe));
}

// (a * b) >> 14 on the 64-bit product.
static int32_t MulShr14(int32_t a, int32_t b) {
    return static_cast<int32_t>(static_cast<uint64_t>(static_cast<int64_t>(a) * b) >> 14);
}

// Track (TV) camera view: position from the camera's segment, look at the target, build the view
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00526da3
// Register routine: ebx, esi, edi and ebp leave as the camera index, the segment pointer and the callees
// left them.
void __cdecl TrackCam_SetupViewFromCurrentCamera(gp4::Regs* regs) {
    const int32_t cam = g_nTrackCam_CurrentIndex;
    const int16_t* seg = g_apTrackCam_PosSegPtr_32[cam];
    g_dwCam_SegPtr = seg;
    g_nCam_RideCarSpeed = 0;

    int32_t height = g_anTrackCam_Height_32[cam];
    if ((g_wTrackHdr_FlagsWord0E & 0x80) == 0) {
        if (height > g_nTrackCam_MaxHeight_OldFormat) height = g_nTrackCam_MaxHeight_OldFormat;
    } else if (g_dwTrackCam_ModeFlags & 8) {
        height = g_anTrackCam_AltHeight_32[cam];
    }
    g_nCam_PosY = (height + seg[3]) << 3;

    g_nCam_PosX = MulShr14(g_anTrackCam_LateralOffset_32[cam] << 3, TableCos(static_cast<uint16_t>(seg[0]))) +
                  (seg[2] << 6);
    g_nCam_PosZ = MulShr14(-(g_anTrackCam_LateralOffset_32[cam] << 3),
                           TableCos(static_cast<uint16_t>(0x4000 - static_cast<uint16_t>(seg[0])))) +
                  (seg[4] << 6);

    g_nCam_LookVecX = g_nTrackCam_LookTargetX - g_nCam_PosX;
    g_nCam_LookVecY = g_nTrackCam_LookTargetY - g_nCam_PosY;
    g_nCam_LookVecZ = g_nTrackCam_LookTargetZ - g_nCam_PosZ;

    gp4::Regs r = *regs;
    r.ebx = static_cast<uint32_t>(cam);
    r.edi = reinterpret_cast<uint32_t>(seg);
    gp4::call_regs(0x0050ab86, r);
    g_wCam_MatrixYawAngle = static_cast<uint16_t>(r.eax);
    g_wCam_YawAngle = static_cast<uint16_t>(r.eax);
    DAT_009e1778 = 0xff;
    g_wCam_PitchAngle = static_cast<uint16_t>(r.edx + g_wCam_PitchOffset);
    g_wCam_RollAngle = 0;
    gp4::call_regs(0x005271a7, r);
    gp4::call_regs(0x0050abfe, r);
    g_nTrackCam_DistToLookTarget = r.eax;
    gp4::call_regs(0x00525752, r);
    gp4::call_regs(0x0051e5b2, r);
    g_dwView_CockpitCarPtr = 0;
    g_nCam_StateMarker74_NoReader = 2;
    g_nCam_StateMarker70_NoReader = 2;
    regs->ebx = r.ebx;
    regs->esi = r.esi;
    regs->edi = r.edi;
    regs->ebp = r.ebp;
}
GP4_IMPL(0x00526da3, TrackCam_SetupViewFromCurrentCamera, "regs() -> (ebx, esi, edi, ebp);globals=fuzz:i32+layout=state_0062d1b4; gfields={0x00679bd8:i32[0..31], 0x006f2f6c*32/4:ptr[0x10]:bytes,0x006f30ec*32/4:i32[-0x4000..0x4000], 0x006f316c*32/4:i32[-0x1000..0x1000], 0x006f376c*32/4:i32[-0x1000..0x1000], 0x006f39c0:i32[-0x1000..0x1000], 0x0086855c:u16{=0,0x80}, 0x006f3adc:u32{=0,8}, 0x006f3ae4:i32{=0,4,8,12,20,30}, 0x006f3990:i32{=0,4,8,12,20}, 0x006f399c:i32{=0,4,8,12,20,30}, 0x006f3b90:i32{=0,3,8,15,40}, 0x006f3c01:u8{=0,0xff,0xff}, 0x006f3c03:u8{=0,0xff}, 0x006f3bfc:u16{=0,1,3,4,0x100,0x200}, 0x00679d30:ptr[0x40]:{0x1c:ptr[8]:{0:u16{=0x8000,0x8003,0x7ffd,0x8100,0}}}, 0x006f39a8:u32{=0,1,2,3}, 0x006f39ac:u32{=0,1,2}, 0x006f3c00:u8{0xff,0}, 0x006f3b7a:u8{0xff,0}, 0x00875278:i32[0..0x2000], 0x006f398c:i32[0..64], 0x006f3acc:i32[0..64], 0x006f3ae0:i32{=-5,-1,0,1,7}, 0x00933940:u32{=0,0,0,0x100}, 0x006f3988:i32[0..0x2000], 0x006f3994:i32[0..0x2000], 0x006f3998:i32[0..0x2000], 0x006f39a0:i32[0..0x2000], 0x009e1754:i32[0..0x2000], 0x006f3bec:i32[0..0x2800], 0x006f2e90:i32[0..0x100000], 0x006f3b00*3/4:i32[-0x100000..0x100000], 0x006f3ac4:i32[0..0x2000], 0x00874f44:i32[0..0x2000], 0x008751f8*2/4:i32[0..0x10000], 0x00875270*1/4:i32[0..0x2000], 0x00875274:i32[0..0x2000]}")
