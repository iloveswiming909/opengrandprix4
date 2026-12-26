#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef uint32_t (*TimeGetTime_t)();

// Track name table: 0x18-byte records ("Melborne2001", ...), indexed by trackIndex.
#define g_trackNames     GP4_ARRAY(const char, 0x00645720)
#define g_trackIndex     GP4_GLOBAL(uint32_t, 0x007ad894)
#define g_sessionType    GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_pD3DEngine     GP4_GLOBAL(uint32_t, 0x00a4dc28)
#define g_pTrackModel    GP4_GLOBAL(uint32_t, 0x00a512b4)
#define g_pAnimSystem    GP4_GLOBAL(uint32_t, 0x00a539bc)
#define g_pAnimSystem2   GP4_GLOBAL(uint32_t, 0x00a539c0)
#define g_animMode       GP4_GLOBAL(uint32_t, 0x00a6643c)
#define g_msToSeconds    GP4_GLOBAL(float, 0x005f0880)

// Loads (or only unloads) the track animation data: opens anim.wad, formats
// "<track>.anm" and sets up the animation tween system, then formats "<track>.wad"
// and reopens it, leaving the init-step stack.
//
// The original reads its only argument as a byte from the incoming stack
// ([esp+0x450] with its frame up). It is read here through the frame base instead
// of a C parameter: MSVC otherwise reuses the dead parameter slot for a late
// call's stack argument, and the emulator compares the caller-owned stack.
//
// Spec pins (strengthen if the wad/anim paths must be tested): 0x00a05c30 = 1
// skips the wad-index lookup in File_OpenFromWadOrDisk (its records come from the
// seeded fake file and fault); the anim-system fields read as strings
// (0x240, 0x290) are empty.
// FUNCTION: GP4 0x00495d70
int32_t __cdecl D3D_LoadTrackAnimations() {
    const uint32_t loadAnimations = *reinterpret_cast<const uint32_t*>(gp4_frame_base() + 8);
    const TimeGetTime_t timeGetTime = GP4_IAT(TimeGetTime_t, 0x5f036c);
    char anmPath[0x28];
    char wadPath[0x200];
    char message[0x200];

    gp4::cdecl_<0x0046b580, uint32_t>();
    gp4::cdecl_<0x0046b4a0, void>((int)GP4_ARRAY(const char, 0x0064a0f0));
    const uint32_t startTime = timeGetTime();
    gp4::cdecl_<0x0046b080, int32_t>((int)GP4_ARRAY(const char, 0x0064a0e0));

    const char* trackName = g_trackNames + g_trackIndex * 0x18;
    if ((loadAnimations & 0xff) == 0) {
        gp4::cdecl_<0x005db088, int32_t>((int)anmPath, (int)GP4_ARRAY(const char, 0x0064a0d8),
                                        (int)trackName);
        *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(g_pAnimSystem)) = 1;

        uint32_t field430 = 0;
        uint32_t field434 = 1;
        uint32_t field43c = 1;
        uint32_t field438 = 0;
        if (g_animMode == 1) {
            field438 = 1;
        } else if (g_animMode == 2) {
            field430 = 1;
            field434 = 0;
            field43c = 0;
        }

        gp4::thiscall_<0x004fa330, int32_t>(
            (void*)(uintptr_t)g_pAnimSystem,
            (int)anmPath,
            (int)GP4_ARRAY(const char, 0x0064a0c8),
            (int)g_pD3DEngine,
            (int)field430,
            (int)field434,
            (int)field43c,
            (int)field438,
            1,
            (int)g_pTrackModel,
            (int)g_sessionType);
    }

    gp4::thiscall_<0x004d8ab0, int32_t>((void*)(uintptr_t)g_pAnimSystem2,
                                       (int)GP4_ARRAY(const char, 0x0064a0c8),
                                       (int)g_sessionType);

    const uint32_t elapsedMs = timeGetTime() - startTime;
    const double seconds = gp4::x87::narrow(
        gp4::x87::ext_i64(static_cast<int64_t>(elapsedMs)) * gp4::x87::ext_f32(g_msToSeconds));
    gp4::cdecl_<0x005db088, int32_t>((int)message, (int)GP4_ARRAY(const char, 0x0064a094), seconds);

    gp4::cdecl_<0x0046b580, uint32_t>();
    gp4::cdecl_<0x005db088, int32_t>((int)wadPath, (int)GP4_ARRAY(const char, 0x0064a08c),
                                    (int)trackName);
    gp4::cdecl_<0x0046b4a0, void>((int)wadPath);

    gp4::Regs regs{};
    regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(trackName));
    regs.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(wadPath));
    gp4::call_regs(0x0046b110, regs);
    return static_cast<int32_t>(regs.eax);
}
GP4_IMPL(0x00495d70, D3D_LoadTrackAnimations, "cdecl(i32) -> i32; globals=fuzz:i32; gfields={0x00a05c30:u32{=0x1}, 0x007ad894:u32[0..21], 0x007c2ea9:u8{0x0,0x5,0x80,0xff}, 0x00a6643c:u32{=0x0,0x1,0x2}, 0x00a539bc:ptr[0x700]:{0x240:u8{=0}, 0x290:u8{=0}}, 0x00a539c0:ptr[0x100]:bytes, 0x00a512b4:ptr[0x100]:bytes, 0x00a4dc28:ptr[0x20]:{4:ptr[0x300]:bytes}}; emu=skip:win32 GetFullPathNameA")
