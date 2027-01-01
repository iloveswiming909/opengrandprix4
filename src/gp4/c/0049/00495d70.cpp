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
// Spec pins: the wad files are empty, so every asset is opened from disk (the wad
// lookup has its own spec at 0x0046b5c0); the setup script names no event files; the
// texture manager is at 0x00a80000 and its one slot's name is its own path buffer, so
// every texture counts as loaded.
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
GP4_IMPL(0x00495d70, D3D_LoadTrackAnimations,
    "cdecl(i32{=0,0,0,0x100,1,0xff}) -> i32; "
    "gfields={0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c34:i32[0..31], 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}, "
    "0x00a03a18:u32{=0}, 0x00a03a1c:u32{=0}, 0x00a03a20:u32{=0}, 0x009fb034:u32, 0x00b1d3dc:u32{=0}, "
    "0x007ad894:u32[0..16], 0x007ad827:u8{=0,1,2,3,4}, 0x007c2ea9:u8{0,1,5,0x80,0xff}, 0x00a6643c:u32{=0,1,2,3}, "
    "0x00a512b4:u32, 0x00a539c0:ptr[0x100]:bytes, "
    "0x00a539bc:ptr[0x700]:{*bytes, 4:i32[0..2], 8:i32[0..2], 0xc:i32[-1..2], 0x17c:i32{=0}}, "
    "0x00a4dc28:ptr[0x20]:{4:u32{=0x00a80000}, 8:ptr[0x10]:com=IDirect3DDevice8}, "
    "0x00a80004:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0x00a80008:u32{=1}, "
    "0x00a80024:ptr[0x4c]:{0:u32{=1,2}, 4:u32{=0x00a80353}}, 0x00a80030:u32{=0xffffffff}, 0x00a8003c:u32{=1}, "
    "0x00a80b80:u32{=2}, 0x00a80b84:u32{=2}, 0x00a80b90:ptr[0x18]:{8:u32{=0,1}}@heap, "
    "0x00a80b94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0x00a80b98:u32{=0xffffffff}, "
    "0x00a80b9c:u32{=0xffffffff}}; "
    // The setup script and its files are those of 0x004fb210: models "5" and "0", texture "2", paths, props, audio,
    // a script and events. Any other file is a vertex shader.
    "files={*.wad!:empty, *.anm:buf[4]:{0:u8{=0x30,0x31}, 1:u8{=0x20}, 2:u8{=0x30}, 3:u8{=0x20}}, "
    "AnimSetup*.set!:buf[0xe8]:{0:u32{=0x20202031}, 4:u32{=0x20202035}, 8:u32{=0x20202031,0x20202031,0x20202031,0x20202032}, "
    "12:u32{=0x20202030}, 16:u32{=0x20202031}, 20:u32{=0x20202032}, "
    "24:u32{=0x20202031}, 28:u32{=0x72702e77}, 32:u32{=0x20202061}, 36:u32{=0x20202031}, 40:u32{=0x72702e75}, 44:u32{=0x2020206c}, "
    "48:u32{=0x20202031}, 52:u32{=0x66722e78}, 56:u32{=0x20202062}, 60:u32{=0x20202032}, 64:u32{=0x72702e77}, "
    "68:u32{=0x20372062}, 72:u32{=0x6c702e75}, 76:u32{=0x20382062}, 80:u32{=0x20202030}, "
    "84:u32{=0x20202032}, 88:u32{=0x75612e64}, 92:u32{=0x20202064}, 96:u32{=0x75612e65}, 100:u32{=0x20202064}, "
    "104:u32{=0x20202031}, 108:u32{=0x77742e73}, 112:u32{=0x20202074}, "
    "116:u32{=0x20202030}, 120*28/4:u32{=0x20202020}}, "
    "0!:buf[0xc]:{0*3/4:i32{=0}}, "
    "5!:buf[0x54a]:{0:i32{=1}, 4:i32{=1}, 8:i32{=12}, 0xc*8/4:f32, 0x2c*3/2:u16{=0}, 0x32*192/4:f32, "
    "0x332:i32{=1}, 0x336:i32{=0}, 0x33a:f32{=0.0,1.0,0.03,0.5}, 0x36a*84/4:f32}, "
    "x.rfb!:buf[0x3c]:{0:i32{=2}, 4:u16{=0x616d}, 6:i32{=1}, 0xa:i32{=1,1,1,1,1,1,2}, 0xe:i32{=1}, "
    "0x12:i32{=1}, 0x16*6/4:f32, 0x2e*3/2:u16{=0}, 0x34*2/4:f32}, "
    "*.p?b!:buf[0x96]:{*bytes, 0:i32{=2}, 4:u16{=0x616d}, 6*16/4:f32, 0x46:i32{=2}, "
    "0x4a:i32[1..5], 0x4e*7/4:f32, 0x6a:i32[6..10], 0x6e*7/4:f32}, "
    "*.pr?!:buf[0xac]:{0:i32{=1,2}, 4:i32{=2}, 8*41/4:f32}, "
    "*.aud!:buf[0x60]:{0*24/4:u32{=0x20202020}, 0:u32{=0x20352031,0x20372031,0x20352030}, "
    "4:u32{=0x69647541}, 8:u32{=0x4d44496f}, 12:u32{=0x5f6e6961}, 16:u32{=0x656e6f4e}, "
    "24:u32{=0x69647541}, 28:u32{=0x5344496f}, 32:u32{=0x4e5f6275}, 36:u32{=0x20656e6f}, "
    "40:u32{=0x69647541}, 44:u32{=0x6174536f}, 48:u32{=0x5f737574}, 52:u32{=0x656e6f4e}}, "
    "s.twt!:anim_script, "
    "*!:buf[8]:{0:u32{=0xfffe0101}, 4:u32{=0x0000ffff}}}; "
    "comfail=off; maxinsn=20000000; wall=1800")
