#include <gp4/gp4.h>

enum { kMakes = 3, kMakesWithTreads = 2, kWheels = 3, kTreads = 4, kNameSize = 0x10, kAnySize = 0x7fffffff, kForceLoad = 0x8ec };
#define g_keepFlag GP4_GLOBAL(uint32_t, 0x009fa950)
#define g_fullSize GP4_GLOBAL(uint32_t, 0x009fa954)

// Texture numbers of one make: the wheel without tread, and four treads for each.
struct TyreTextures { int32_t wheel[kWheels]; };

static __declspec(noinline) int32_t LoadTexture(void* engine, const char* name, int32_t width, int32_t height)
{
    return gp4::thiscall_<0x00450710, int32_t>(engine, name, 2, kAnySize, kAnySize, 0, width, height);  // GetTextureIndex
}

// Loads the textures of the tyres from cars\\tyres, for the three makes.
// FUNCTION: GP4 0x00484050
void __cdecl FUN_00484050(uint8_t* engine)
{
    char file[0x200];
    gp4::thiscall_<0x0044f5c0, void>(engine);  // BackupTextureBasePath
    gp4::thiscall_<0x0044f4f0, void>(engine, 0x00644c38);  // SetTextureBasePath, "cars\\tyres\\"
    uint8_t saved = 0;
    if (g_keepFlag == 0) {
        saved = engine[kForceLoad];
        engine[kForceLoad] = 1;
    }
    for (uint32_t make = 0; make < kMakes; ++make) {
        const uint32_t name = 0x00643af0 + make * kNameSize;  // "michelin", ...
        for (uint32_t wheel = 0; wheel < kWheels; ++wheel) {
            gp4::cdecl_<0x005db088, int>(file, 0x00644c28, name, wheel);  // sprintf, "wheel_%s_%d.tga"
            GP4_ARRAY(TyreTextures, 0x00643b20)[make].wheel[wheel] = LoadTexture(engine, file, 0, 0);
            if (make >= kMakesWithTreads) continue;
            int32_t* texture = &GP4_ARRAY(int32_t, 0x00643b48)[make * kTreads * kWheels + wheel];
            for (uint32_t tread = 0; tread < kTreads; ++tread) {
                gp4::cdecl_<0x005db088, int>(file, 0x00644c0c, name, tread, wheel);  // "%s_tread_%d_right_%d.tga"
                *texture = g_fullSize != 0 ? LoadTexture(engine, file, 0, 0) : LoadTexture(engine, file, 0x80, 0x40);
                texture += kWheels;
            }
        }
    }
    if (g_keepFlag == 0) engine[kForceLoad] = saved;
    gp4::thiscall_<0x0044f5e0, void>(engine);  // RestoreTextureBasePath
}
GP4_IMPL(0x00484050, FUN_00484050, "cdecl(ptr[0x900]:{*bytes, 0x8ec:u8{=0,1}}) -> void; gfields={0x009fa950:u32{=0,1}, 0x009fa954:u32{=0,1}}; cases=64; maxinsn=40000000; model=0x44f5c0+0x44f4f0+0x450710+0x44f5e0")
