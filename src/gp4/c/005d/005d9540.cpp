#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct TextureRecord { uint8_t unknown00[0x4c]; };
struct TextureManager {
    uint8_t unknown00[0x24];
    TextureRecord* records;
};
struct Owner_00b2e810 {
    uint32_t unknown00;
    TextureManager* textures;
};
struct Unknown_005d9540 {
    uint8_t unknown00[0x10];
    int32_t texture;
    uint8_t unknown14[4];
    int32_t overlay;
    uint8_t unknown1c[0x24];
    float specular[4];
    float diffuse[4];
    float ambient[4];
    uint8_t unknown70[0x34];
    uint8_t shader[1];
};
#pragma pack(pop)
#define g_owner GP4_GLOBAL(Owner_00b2e810*, 0x00b2e810)
enum { kNone = -1 };

static __declspec(noinline) uint32_t ToByte(const float& part)
{
    gp4::Regs regs = {};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0, gp4::x87::ext_f32(part) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa110)));  // 255
    gp4::call_regs(0x005daabc, regs);  // _ftol
    return regs.eax;
}

// Opaque colour from red, green and blue of 0 to 1.
static __declspec(noinline) uint32_t PackColour(const float* colour)
{
    uint32_t packed = (ToByte(colour[0]) | 0xffffff00u) << 8;
    packed = (packed | ToByte(colour[1])) << 8;
    return packed | ToByte(colour[2]);
}

// Gives the colours and the two textures of the material to its shader.
// FUNCTION: GP4 0x005d9540
void __fastcall FUN_005d9540(Unknown_005d9540* self, void* /*edx*/)
{
    const uint32_t diffuse = PackColour(self->diffuse);
    const uint32_t specular = PackColour(self->specular);
    const uint32_t ambient = PackColour(self->ambient);
    Owner_00b2e810* const owner = g_owner;
    TextureManager* const textures = owner->textures;
    TextureRecord* record = self->texture == kNone ? 0 : &textures->records[self->texture];
    gp4::thiscall_<0x00461af0, void>(record, self->shader, diffuse, GP4_GLOBAL(uint32_t, 0x009edb60),
                                     GP4_GLOBAL(uint32_t, 0x009edb64), owner);
    record = self->overlay == kNone ? 0 : &textures->records[self->overlay];
    gp4::thiscall_<0x00462360, void>(record, self->shader, specular, ambient, g_owner);
}
GP4_IMPL(0x005d9540, FUN_005d9540, "thiscall(ptr[0x100]:{*bytes, 0x10:i32{=-1,0,3,7}, 0x18:i32{=-1,0,2,9}, 0x40*3/4:f32[0..1], 0x50*3/4:f32[0..1], 0x60*3/4:f32[0..1]}) -> void; gfields={0x00b2e810:ptr[0x40]:{*bytes, 4:ptr[0x40]:{*bytes, 0x24:u32{=0x00a10000,0x00a20000}}}}; model=0x461af0+0x462360")
