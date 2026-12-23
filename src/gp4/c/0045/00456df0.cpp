#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00456df0_Box {
    uint8_t Unknown00[0x34];
};
struct Unknown_00456df0 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Unknown_00456df0_Box* Boxes1b4;
};
#pragma pack(pop)

// Flattens the two lists, recomputes the centre and radius of every box, then runs the clearing and
// visibility pass over all entries.
// FUNCTION: GP4 0x00456df0
void __fastcall FUN_00456df0(Unknown_00456df0* self, void* /*edx*/) {
    gp4::thiscall_<0x00456fb0, void>(self);
    gp4::thiscall_<0x00456ea0, void>(self);
    for (uint32_t i = 0; i < self->Count1b0; i++) {
        gp4::thiscall_<0x0045b660, void>(&self->Boxes1b4[i]);
    }
    gp4::thiscall_<0x00458360, int>(self, -1);
}
GP4_IMPL(0x00456df0, FUN_00456df0, "thiscall(ptr[0x240]:{*bytes, 0x1ac:ptr[0x10]:bytes, 0x1b0:u32{=1,2,3,4,5}, 0x1b4:ptr[0x120]:{8*5/0x34:ptr[0x10]:{4:ptr[0x100]:{0*60/4:f32{=-7.5,-2.0,0.0,0.5,1.0,3.0,7.25,100.125,1073741824.0,0.0009765625}, 0x14*4/0x3c:u32{=0x7f7fffff,0x3f800000,0xc0400000,0x42c80000,0x3f000001,0x4e800000,0}}}, 0xc*5/0x34:i32[0..3]}, 0x1b8:ptr[0xa0]:bytes, 0x1cc:ptr[0x120]:{0*8/0x24:nptr[0x10]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}}}, 0x1ec:u32[0..3], 0x1f0:ptr[0x740]:{*bytes, 0x168*4/0x1cc:nptr[0x10]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}}, 0x170*4/0x1cc:u32{=0,1,2,3}, 0x174*4/0x1cc:ptr[0x100]:{*bytes, 0x24*4/0x40:u32{=0,1,2,3,4,5,6,7}}}, 0x204:u32{=0}, 0x20c:u32{=0}, 0x210:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:u32{=0}}}}, 0x214:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:nptr[16]:{0:u32[0..9], 4:u32{=0}}}}}) -> void")
