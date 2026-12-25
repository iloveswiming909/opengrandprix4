#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c6460_Node {
    uint8_t Unknown00[0x3c];
    Unknown_005c6460_Node* Next3c;
};
struct Unknown_005c6460 {
    uint8_t Unknown00[0x104];
    Unknown_005c6460_Node* List104;
};
#pragma pack(pop)

// Runs 0x005c6580, 0x005c69b0 (with 0 then 1) and 0x005c53d0 on the object, then 0x005c4760 on every node of
// the list at +0x104 (next link at +0x3c).
// FUNCTION: GP4 0x005c6460
void __fastcall FUN_005c6460(Unknown_005c6460* self, void* /*edx*/) {
    gp4::thiscall_<0x005c6580, void>(self);
    gp4::thiscall_<0x005c69b0, void>(self, 0);
    gp4::thiscall_<0x005c69b0, void>(self, 1);
    gp4::thiscall_<0x005c53d0, void>(self);
    for (Unknown_005c6460_Node* node = self->List104; node != nullptr; node = node->Next3c) {
        gp4::thiscall_<0x005c4760, void>(node, self);
    }
}
#define F_ "f32{=0.0,0.25,0.5,1.0,-1.0,2.0,3.0}"
#define L_ "i32[-1..3]"
#define Q_ "0:nptr[0x48]:{*bytes, 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100], 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100], 8:ptr[16]:{0:f32[-100..100], 4:f32[-100..100]}}}, 0xc:u32{=0}, 0x30:nptr[16]:com=IDirect3DVertexBuffer8, 0x3c:i32[-1..2]}, 4:i32, 8:i32, 0xc:f32{=0.0}, 0x10:f32{=0.0}, 0x1c:f32{=0.0}, 0x20:f32{=0.0}, 0x30:ptr[16]:{*bytes, 15:u8{=0}}, 0x34:u32{=0}"
#define S_ "nptr[0x5e0]:{0:u32{=0x005fa138}}"
GP4_IMPL(0x005c6460, FUN_005c6460, "thiscall(ptr[0x3c8]:{*bytes, 0x7c:u32{=0}, 0x84:f32{=1.0,2.0}, 0x88:f32{=1.0,2.0}, 0x8c:f32[-1000..1000], 0x90:f32{=640.0}, 0xf8:u32{=1,2}, 0x104:nptr[0x44]:{" Q_ ", 0x3c:nptr[0x44]:{" Q_ ", 0x3c:u32{=0}}}, 0x168:nptr[16]:com=IDirect3DVertexBuffer8, 0x170:f32[-100..100], 0x174:f32[-100..100], 0x178:i32{=0,1,2}, 0x17c:i32{=0,1,2}, 0x180:u32{0,0xff000000,0xffffffff}, 0x184:nptr[0x10]:f32, 0x188:f32{=0.25,0.5,1.0}, 0x18c:f32{=0.25,0.5,1.0}, 0x190:u32{=0,64,128,512}, 0x1a8:" L_ ", 0x1bc:f32{=0.0,1.0,3.0,-7.0}, 0x1c0:f32{=0.0,1.0,3.0,-7.0}, 0x1c8:ptr[16]:com=IDirect3DVertexBuffer8, 0x1d4:" L_ ", 0x1e8:f32{=0.0,1.0,3.0,-7.0}, 0x1ec:f32{=0.0,1.0,3.0,-7.0}, 0x1f4:ptr[16]:com=IDirect3DVertexBuffer8, 0x200:" L_ ", 0x214:f32{=0.0,1.0,3.0,-7.0}, 0x218:f32{=0.0,1.0,3.0,-7.0}, 0x220:ptr[16]:com=IDirect3DVertexBuffer8, 0x22c:" L_ ", 0x240:f32{=0.0,1.0,3.0,-7.0}, 0x244:f32{=0.0,1.0,3.0,-7.0}, 0x24c:ptr[16]:com=IDirect3DVertexBuffer8, 0x28c:u32{=0}, 0x290:u32{=0}, 0x388:u32{=0}, 0x38c:u32{=0}, 0x2ac:" F_ ",0x2b0:" F_ ", 0x2b4:" F_ ", 0x2b8:f32{=1.0}, 0x2bc:" F_ ", 0x2c0:f32{=640.0}, 0x2c4:" F_ ", 0x2c8:" F_ ", 0x2cc:" F_ ", 0x2d0:" F_ ", 0x2d4:" F_ ", 0x2d8:" F_ ", 0x2dc:" F_ ", 0x2e0:" F_ ", 0x2e4*9/0xc:" S_ ", 0x2e8*9/0xc:" S_ ", 0x2ec*9/0xc:u32{=0,1}, 0x384:u32{=0,1}, 0x3c4:i32{=0,1,2}}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20+fontmgr_00b2ec28+fontstyles_00b36ab8; gfields={0x00b2e7c0:ptr[0x300]+0x80:{0x5c:i32[2..9], 0x60:i32[2..9], 0x88:i32[2..9], 0x8c:i32[2..9], 0xb4:i32[2..9], 0xb8:i32[2..9], 0x94:ptr[0x60]:bytes, 0xc0:ptr[0x60]:bytes}, 0x009ed5b8:i32{=1,2,4}, 0x009ed5bc:i32{=1,2,4}, 0x00b3d530:ptr[0x200]:{0x110:u8{=0}}, 0x00b3d534:ptr[0x200]:{0x110:u8{=0}}}; comfail=off")
