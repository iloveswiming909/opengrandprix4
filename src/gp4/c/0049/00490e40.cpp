#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Cursor_00490e40 {
    uint8_t Unknown00[0x10];
    uint32_t Link10;
    uint8_t Unknown14[0x20];
};
struct Node_00490e40 {
    uint8_t Unknown00[4];
    uint8_t* Entries04;
};
struct Link_00490e40 {
    uint8_t Unknown00[8];
    Node_00490e40* Node08;
    int32_t Index0c;
    uint8_t Unknown10[4];
    int32_t HasOffset14;
    uint8_t Unknown18[0x1c];
};
struct Grid_00490e40 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Link_00490e40* Links1b4;
};
struct Centre_00490e40 {
    uint8_t Unknown00[0x364];
    float Pos364[3];
};
#pragma pack(pop)

// Walks the run-length cursor of the cell that slot `slot` maps to, collecting the links whose bounding
// sphere (centre, radius; offset in y) is near that cell's centre: returns 1 at the first hit when
// firstOnly, else stores up to 256 link numbers at 0x00a4d738 and returns (and stores) their count.
// FUNCTION: GP4 0x00490e40
uint32_t __fastcall FUN_00490e40(uint8_t* self, void* /*edx*/, void* table, int32_t slot, int32_t firstOnly) {
    uint32_t count = 0;
    Grid_00490e40* grid = **reinterpret_cast<Grid_00490e40***>(self + 0x15f4);
    *reinterpret_cast<Grid_00490e40**>(self + 0x15f0) = grid;
    const uint8_t* owner = *reinterpret_cast<uint8_t**>(self + 0x14);
    const int32_t cell = *reinterpret_cast<const int32_t*>(owner + slot * 0x78 + 0x3c4c);
    const Centre_00490e40* centre = (*reinterpret_cast<Centre_00490e40***>(self + 0x15f8))[cell];
    const float cx = centre->Pos364[0];
    const float cy = centre->Pos364[1];
    const float cz = centre->Pos364[2];
    float range;
    if (GP4_GLOBAL(int32_t, 0x007ad894) == 0x10) {
        range = GP4_GLOBAL(float, 0x005f06dc);
    } else {
        range = GP4_GLOBAL(float, 0x005f0958);
    }
    const float high = gp4::x87::narrow_f32(gp4::x87::ext_f32(cy) + gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    const float low = gp4::x87::narrow_f32(gp4::x87::ext_f32(cy) - gp4::x87::ext_f32(range));
    Cursor_00490e40* cursor = reinterpret_cast<Cursor_00490e40*>(self + 0x1c + cell * 0x34);
    float offset[3];
    for (;;) {
        Grid_00490e40* g = *reinterpret_cast<Grid_00490e40**>(self + 0x15f0);
        Link_00490e40* link;
        if (cursor->Link10 < g->Count1b0) {
            link = &g->Links1b4[cursor->Link10];
        } else {
            link = 0;
        }
        float pos[3];
        float radius;
        gp4::thiscall_<0x0045b260, int>(link, pos, &radius);
        if (link->HasOffset14 != 0) {
            const uint32_t* src = reinterpret_cast<const uint32_t*>(link->Node08->Entries04 + link->Index0c * 0x3c + 0x14);
            reinterpret_cast<uint32_t*>(offset)[0] = src[0];
            reinterpret_cast<uint32_t*>(offset)[1] = src[1];
            reinterpret_cast<uint32_t*>(offset)[2] = src[2];
        }
        const gp4::x87::Ext y = gp4::x87::ext_f32(pos[1]) + gp4::x87::ext_f32(offset[1]);
        pos[1] = gp4::x87::narrow_f32(y);
        if ((gp4::x87::fcom(y, gp4::x87::ext_f32(low)) & 0x4100) == 0 && pos[1] < high) {
            const gp4::x87::Ext dz = gp4::x87::ext_f32(pos[2]) - gp4::x87::ext_f32(cz);
            const gp4::x87::Ext dx = gp4::x87::ext_f32(pos[0]) - gp4::x87::ext_f32(cx);
            const gp4::x87::Ext r = gp4::x87::ext_f32(radius) + gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f09e0));
            const gp4::x87::Ext dist = dx * dx + dz * dz;
            if ((gp4::x87::fcom(r * r, dist) & 0x4100) == 0) {
                if (count >= 0x100) break;
                if (static_cast<uint8_t>(firstOnly) != 0) return 1;
                GP4_ARRAY(uint32_t, 0x00a4d738)[count] = cursor->Link10;
                count++;
            }
        }
        if (static_cast<uint8_t>(gp4::cdecl_<0x004b3a10, uint32_t>(table, cursor)) == 0) break;
    }
    GP4_GLOBAL(uint32_t, 0x00a4dbe4) = count;
    return count;
}
GP4_IMPL(0x00490e40, FUN_00490e40, "thiscall(ptr[0x1600]:{0x14:ptr[0x3e00]:{0x3c4c*4/0x78:i32[0..1]}, 0x2c*2/0x34:u32[0..3], 0x30:u32{=0,1}, 0x34:u32{=4}, 0x38:u32[0..3], 0x3c:u32{=3}, 0x40:u32[0..3], 0x44:u32[0..2], 0x48:ptr[0x40]:u16[0..3], 0x4c:u32[0..3], 0x64:u32{=0,1}, 0x68:u32{=4}, 0x6c:u32[0..3], 0x70:u32{=3}, 0x74:u32[0..3], 0x78:u32[0..2], 0x7c:ptr[0x40]:u16[0..3], 0x80:u32[0..3], 0x15f4:ptr[0x10]:{0:ptr[0x1b8]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{0x4*4/0x34:u32{=0}, 0x8*4/0x34:ptr[0x10]:{4:ptr[0x100]:{*bytes, 0*4/0x3c:f32{=0.5,2.0,10.0}, 0x14*4/0x3c:f32{=0.0,1.0,-1.0}, 0x18*4/0x3c:f32{=0.0,1.0,-1.0,20.0}, 0x1c*4/0x3c:f32{=0.0,1.0,-1.0}, 0x2c*4/0x3c:f32{=0.0,1.0,-2.0,8.0}, 0x30*4/0x3c:f32{=0.0,1.0,-2.0,8.0,-200.0}, 0x34*4/0x3c:f32{=0.0,1.0,-2.0,8.0}, 0x38*4/0x3c:u8{=1}}}, 0xc*4/0x34:i32[0..3], 0x14*4/0x34:u32{=1}}}}, 0x15f8:ptr[0x10]:{0*2/4:ptr[0x370]:{0x364*3/4:f32{=0.0,1.0,-2.0,8.0}}}}, ptr[0x400]:{*bytes, 4:ptr[0x40]:u16[0..3], 8*132/2:u16[0..7]}, i32[0..1], i32{=0,1}) -> i32; gfields={0x007ad894:u32{=0x10,1}}")
