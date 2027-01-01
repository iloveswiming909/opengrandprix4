#include <gp4/gp4.h>

#define g_mirrorPassSettings GP4_ARRAY(uint8_t, 0x00a66440)
#define DAT_00645a78 GP4_GLOBAL(uint32_t, 0x00645a78)
#define DAT_00a562f0 GP4_GLOBAL(uint8_t, 0x00a562f0)  // 1 while the mirror pass runs

// Draws the cars for a mirror (pass 2 of ProcessCarRenderPass).
// FUNCTION: GP4 0x00499f80
void __cdecl RenderCarMirrorPass_Guarded(const float* view, const float* projection, int car, uint32_t option) {
    DAT_00645a78 = option;
    DAT_00a562f0 = 1;
    gp4::cdecl_<0x0049a1a0, void>(2, g_mirrorPassSettings, view, projection, car, 1);
    DAT_00a562f0 = 0;
}

// The state is that of ProcessCarRenderPass (0x0049a1a0).
// Input state, one macro per object of the frame.
#define SPEC_ENGINE \
    "0xa4dc28:ptr[0x2ba0]:{0:u32{=0x5f04b8},4:ptr[0xbb0]:{36:ptr[0x4c0]:{24*16/76:u32{=64,128,256}," \
    "28*16/76:u32{=64,128,256},0x38*16/76:u32{=0,0x40,0x80},0x40*16/76:ptr[16]:com=IDirect3DSurface8," \
    "72*16/76:i32{=-1}},0xb80:u32{=2},0xb90:ptr[0x18]:{8:u32{=0,1},20:u32{=0,1}}@heap,0xb98:i32[-1..1]}," \
    "8:ptr[16]:com=IDirect3DDevice8,28*2/4:u32{=0,8},36:u32{=640,1024}," \
    "40:u32{=480,768},48:f32{=1.0},0x34*256/4:u32{=0,1,2},0x434*256/1:u8{=0,0x80},0x534*8/4:u32{=0,1}," \
    "0x554:u32{=3},0x559:u8{=2,4},0x574*256/1:u8{=0xff},0xe78*256/4:u32{=0,1,2},0x1278*256/1:u8{=0,0x80}," \
    "0x1378*256/4:i32{=-1},0x1f7c*8/4:u32{=0,0x40},0x1f9c*8/1:u8{=0,1,0x80},0x1fa4:u8{=0,1}," \
    "0x1fa8:ptr[0x50]:bytes,0x1fac:u8{=0,1,0x80},0x1fd8*48/4:f32[-2..2],0x20d8:u8{=0,1},0x20e0*26/4:f32[-2..2]," \
    "0x24ac:u32{=64},0x24b0:ptr[0x1600]:u32{=0},0x24b4:ptr[256]:u32{=0}},"
#define SPEC_WEATHER \
    "0xa53348:ptr[0x140]:{4:ptr[16]:bytes,8*16/4:f32{=0,0.25,0.5,1},24:f32[0..1]," \
    "0x1c:f32{=0,0,0.05,0.25,0.75,1},32:f32{=0,0,0.1,0.5},0x48:u32,0x4c*7/4:f32{=0,0.5},0x68*26/4:f32[-2..2],0xd0:f32{=0,0.5}},"
#define SPEC_TRACK \
    "0xa512b4:ptr[0x298]:{0:u32{=0x5f0548},0x1ac:ptr[16]:bytes,0x1dc:u32{=0,0,0,1,4}," \
    "0x1e0:ptr[0x1b0]:{8*5/84:u32[0..0x44],0xc*5/84:u32[0..2],16*5/84:u32[0..2]," \
    "20*5/84:f32{=0.5,2,1e30},24*5/84:f32{=0,0.5,2},28*5/84:f32{=0,0.5,2}}},"
#define SPEC_CARS \
    "0xa53a94:u32{=0,1,3,3,3,3},0xa51fd4*5/4:ptr[0x5000]:{24:ptr[16]:bytes,32:u8{=0,1},36:u8{=0,1}," \
    "0x168*25/672:u32{=25},0x16c*25/672:u32{=25},0x170*25/672:u32{=25}," \
    "0x174*25/672:u8{=0,1},0x178*25/672:ptr[0xc0]:u32[0..3],0x1b4*12/4:f32[-1..1]," \
    "0x2d4*25/672:u8{=0,1},0x334*15/4:f32[-1..1],0x374*15/4:f32[-1..1],0x370*2/64:f32{=1},0xd0:i32{=-1,0,1}," \
    "0x4a30:ptr[64]:{48:u32{=0,0x7f,0xff}},0x4a54:u8[0..5],0x4a58:u32[0..100]}," \
    "0xa51fe8*18/4:ptr[0x5000]:u32{=0},0xa5110c*4/4:i32{=0,1,2,3,-1}," \
    "0xa4f55c:ptr[0x4800]:{0x3c38:u8{=0xff},0x3c44:u32[0..3],0x3c48:u32[0..3],0x3c4c*4/120:u32[0..2]," \
    "0x3c50*4/120:f32[-20..99],0x3cb4*4/120:f32[0..1],0x3cb9*4/120:u8{=0,1},0x3cba*4/120:u8{=0,1}," \
    "0x3cbb*4/120:u8{=0,1},0x3cc1*4/120:u8{=0,1},0x469c:ptr[256]:u32[0..100],0x46a0:u8{=0,1}},"
#define SPEC_QUAD \
    ":nptr[0xb0]:{0:ptr[16]:bytes,4:i32[0..3],8:u32[0..2],0xc:nptr[16]:com=IDirect3DVertexBuffer8," \
    "16*4/4:i32[0..800],32:i32{=-1,-1593835521},36*4/1:u8{=0,1},40*12/4:f32[-8..8]}"
#define SPEC_STATE \
    ",0xa4d5e8:u8{=0,1},0xa58ad8:u32,0xa6633c:u32{=0,1},0xa66378:u32{=0,1,2,4,5,5,4,64,128,192}," \
    "0xa6637c:u32{=0,1},0xa66388:u32{=0,1,2},0xa663a8*2/4:u32{=0,1,1,1},0xa663b0:u32[0..9],0xa663cc:u32{=0,1,1}," \
    "0xa663d0:u32{=0,63,47,43,55,13,27,47},0xa663d4:u32[0..4],0xa539cc:u8{=0,1,1,1}," \
    "0xa532f0*22/4:u32[0..21],0x7ad898:u32{=0,4,4},0x7c2a1c*22/1:u8{=0,1,2,0x16},0xb1b8ee*22/28:u8{=0,1}," \
    "0xb1b8dc*22/28:u32{=0,0x5f2d2141,0x206142},0x9fa970:u32{=0,1}," \
    "0xa539d0*22/4:u32[0..9],0xa717cc:nptr[16]:u32{=0},0xa53a4c:u32{=0,1},0xa53a50" SPEC_QUAD ",0xa53a74*2/4" SPEC_QUAD "," \
    "0xa4b860:u8{=1},0xa502c8:ptr[256]:bytes,0x7c2e6c:u8{=1},0xae6620:u32{=640,2048},0xae6624:u32{=480,768}," \
    "0xa502e4:ptr[12]:{0*3/4:ptr[0xb30]:{36*2/4:f32{=1},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[16]:bytes}}," \
    "0xa51198:ptr[0x1f00]:{0*2/4:ptr[16]:bytes,60:ptr[16]:com=IDirect3DVertexBuffer8,92:u32{=0},0x1cc0:u32{=16},0x1cd0:u32{=0,1},0x1ee8:u32{=0,1}}," \
    "0x7c2a48*22/1:u8{=0,1,64,65,129},0x645a90:f32{=1,200,9e9,9e9},0xa664b4:u32{=0,1,1},0xa664e0:u32{=0,1}," \
    "0xa66478:u32{=0,1},0xa6c0f8:u32[0..8],0xa519e8:ptr[0x140]:{4:ptr[16]:bytes},0xa53a7c:nptr[0x58]:{4:ptr[16]:bytes,16:u8{=0}," \
    "20*3/4:ptr[0x48]:{8:u32,16*3/4:f32[-10..10],64:u8{=0,1},0x44:u32{=0}},0x54:u8[0..3]}," \
    "0xa6e21c:u8{=0,0,128,160,192,64},0x6458fc:i32{=-1,-1,0,1},0x64594c:u32{=1,1,2},0x645950:u32{=1,2,2}," \
    "0x645a7c*3/1:u8[0..5],0x679bd8:u32{=0,5,0x20,0x25},0x679bdc:i32{=0,1,4,5,6,9},0x7ad88e:u8{=0,1}," \
    "0x9fa9ec:u32{=0,1},0xa4dc30*8/4:i32{=-1,0,1,2},0xa53ac8:u32[0..4],0xa502cc:f32{=0,0.5,1}," \
    "0xa4f560*16/4:f32[-2..2],0xa53294*3/4:f32[-1..1],0xa53a54:u8{=0,1,2},0xa53a70:f32{=0,0.5,1}," \
    "0xa53ad0:u32{=0,1},0xa562ef*29/1:u8{=0,1},0xa53aac*4/1:u8{=0,1},0x66d870:u16{=0,1},0xa51168*8/4:u32[0..3]," \
    "0x6458cc*8/1:u8[0..3],0xa51f58*16/4:f32[-2..2],0xa50ac8*16/4:f32[-2..2],0xa51fb4:f32[-2..2]," \
    "0xa53288:f32{=1,2},0xa532d0:f32{=1,1.5},0x6459d4*4/4:f32{=0.5,1,2},0xa4fbc0:u32,0xa532a0:u32," \
    "0xa533f8:u32,0xa53290:u32,0x6450a4:f32{=0,0.5,1},0x6450a8*2/1:u8{=0,1},0x6450b0:u8{=0,1}," \
    "0xa64e74:f32{=0,1,2.5},0xa64e6c:f32[-16..16]," \
    "0xa512b8:nptr[64]:{0:ptr[32]:{16:u32{=0x4d4c70}}},0xa53a58:ptr[0x30]:{0:ptr[0x60]:bytes,8:u8{=0,1}," \
    "9:u8{=0,1,2},0xa:u8{=0},0xc:ptr[16]:bytes,16:ptr[64]:{0:ptr[32]:{16:u32{=0x4d4c70}}}}," \
    "0x645954:u32{=0},0xa4f558:ptr[0x60]:{0x55:u8{=1}},0x679d30:ptr[0x41c]:bytes," \
    "0xa53a84*4/4:u32{=0xa57000},0x6458e0*6/4:u32[0..3],0xa57004:ptr[16]:bytes,0xa57008:u32[0..4]," \
    "0xa5700c:ptr[0x1c0]:{4*4/112:i32[1..20],8*4/112:u32[0..10],0xc*4/112:u32[0..9],16*4/112:f32{=0,1,100}," \
    "20*4/112:i32{=-1,0,1,2}},0xa57014:f32{=0.0,0.5,1.5},0xa57018:i32{=-1,0},0xa56598:u32{=0xa57000}," \
    "0xa56534:ptr[16]:com=IDirect3DVertexBuffer8,0xa6c0fc:ptr[16]:com=IDirect3DDevice8,0x9fb3e4:ptr[16]:bytes"
#define SPEC_CREWS \
    "0xa539bc:ptr[0x660]:{0:u8{=0,1},20:ptr[16]:i32[0..2],24:ptr[16]:u32{=0},48:i32{=0},52:u32{=0},0xe8:ptr[16]:bytes," \
    "0x184:u8{=0,1},0x188:ptr[0xf0]:u32{=0},0x224:u32{=0,1},0x650:ptr[256]:u32{=0}}," \
    "0xaa0820:ptr[64]:f32,"
// One flat ground triangle pair around the origin, so the camera can touch the ground.
#define SPEC_GROUND \
    ",0x9fb0bc:ptr[48]:{0*2/24:u16{=0},2*2/24:u16{=1},4*2/24:u16{=2},6*2/24:u16{=2,4,8,16},8*2/24:f32[-1..1]," \
    "12*2/24:f32[0.5..1],16*2/24:f32[-1..1],20*2/24:f32[-3..3]}"
#define SPEC_OBJECTS \
    "0xa51f9c:ptr[256]:{4:ptr[16]:bytes,0xc:ptr[256]:{0*8/28:u32[0..640],4*8/28:u32[0..480]," \
    "0xc*8/28:u32{=0x4b,0x4d},16*8/28:i32{=-1},24*8/28:u32[0..3]},20:ptr[64]:u32[0..3]," \
    "24:u32[0..3],64:i32{=-1}}," \
    "0xa4fcc8:ptr[0xd90]:{0:u32{=0,1},0x48" SPEC_QUAD ",76:ptr[16]:bytes,0x98*294/4:u32{=0,1}," \
    "0x530*294/4:i32{=-1,0,1,2,3},0x9c8*294/1:u8{=0,1}," \
    "0xd88*2/4:ptr[0x210]:{0:ptr[32]:{16:u32{=0x4d4c70,0x4d4c90}},0x1b0:i32[0..4],0x1b4:ptr[0xd8]:" \
    "{8*4/52:ptr[32]:{0:ptr[256]:bytes},0xc*4/52:i32[0..5]}}}," \
    "0xa53358:ptr[0x240]:{0:ptr[0x2a0]:{0x1b0:u32{=0,1},0x1c0:ptr[0x200]+0x100:{0*128/4:f32{=0,1,2.5,-3}}," \
    "0x1c4:ptr[64]:{0*4/12:i32{=-1}},0x1d0:ptr[0x440]:u8{0x4c,0x43,0x44,0}}," \
    "8:ptr[16]:{0*3/4:ptr[0xb30]:{0x468:i32{=-1},0x470:ptr[16]:com=IDirect3DVertexBuffer8," \
    "0x474:ptr[0x2060]:{8:ptr[16]:com=IDirect3DDevice8}}}}," \
    "0xa513c8:ptr[0x99c0]:{0xc:ptr[16]:bytes,20:ptr[16]:bytes,24:ptr[16]:bytes,0x4a0:i32{=-1}," \
    "0x4d8:u32{=36},0x9948:ptr[0x4000]:bytes,0x994c:u32[0..3],0x15f4:ptr[16]:{0:ptr[256]:bytes}," \
    "0x15f8:u32{=0xa51fd8},0x8b2c*2/4:u32,0x8b34:ptr[16]:com=IDirect3DVertexBuffer8}," \
    "0x9fb3f8*20/4:ptr[256]:bytes," \
    "0xa53a80:ptr[256]:{4:ptr[16]:bytes,8:u32{=0xa51fd8},28*22/8:u8{=0,1}," \
    "0x20*22/8:ptr[256]:{4:u32[0..3],16*3/4:f32[-9..9],52:f32[0..10]},0xcc:u8{=0,1}}," SPEC_CREWS \
    "0xa4f5a0:ptr[16]:layout=didev_004ad3d0,0xa53980:ptr[256]:u32{=0}"
// Every object of the frame holds the one engine (0x00a4dc28), LOD manager and render target manager.
#define SPEC_CORR \
    "0xa4dc28*+4*+4:copy_always[0xa4dc28],0xa53348*+4:copy_always[0xa4dc28],0xa51f9c*+4:copy_always[0xa4dc28]," \
    "0xa513c8*+0xc:copy_always[0xa4dc28],0xa513c8*+20:copy_always[0xa4f55c]," \
    "0xa513c8*+24:copy_always[0xa51f9c],0xa51fd4#5/4*+24:copy_always[0xa4dc28]," \
    "0xa4fcc8*+76:copy_always[0xa4dc28],0xa4fcc8*+72*+0:copy_always[0xa4dc28]," \
    "0xa53a74#2/4*+0:copy_always[0xa4dc28],0xa53a58*+0xc:copy_always[0xa4dc28]," \
    "0xa53a50*+0:copy_always[0xa4dc28],0xa57004:copy_always[0xa4dc28],0xa53a80*+4:copy_always[0xa4dc28]," \
    "0xa53a80*+0x20#22/8*+0:copy_always[0xa53a80],0xa519e8*+4:copy_always[0xa4dc28]," \
    "0xa539bc*+0xe8:copy_always[0xa4dc28],0xa53a7c*+4:copy_always[0xa4dc28],0x9fb3e4:copy_always[0xa4dc28]," \
    "0xa502e4*+0#3/4*+0x474:copy_always[0xa4dc28],0xa51198*+0:copy_always[0xa4dc28],0xa51198*+4:copy_always[0xa502e4]"
GP4_IMPL(0x00499f80, RenderCarMirrorPass_Guarded,
    "cdecl(ptr[64]:{0*14/4:f32[-1..1],56:f32[2..9],60:f32[1..2]}, ptr[64]:{0*2/20:f32[0.2..1],40*2/4:f32[0.5..1],56:f32[-1..0]}, i32{=-1,-1,-1,-1,0,1,2}, u32{=0,1}) -> void; "
    "globals=layout=mesh_00453330; gfields={" SPEC_ENGINE SPEC_WEATHER SPEC_TRACK SPEC_CARS SPEC_OBJECTS SPEC_STATE SPEC_GROUND ", "
         "0x00a66440*3/4:u32{=1,2,3}, 0x00a6644c:u32[0..20], 0x00a66450:u32[0..1000], 0x00a66454:u32[0..200],"
         " 0x00a66458*2/4:u32[0..1000], 0x00a66468:u32{=0,1,3,3}, 0x00a6646c:u32{=0,1}, 0x00a66470:i32[0..3],"
         " 0x00a66478:u32{=0,1}, 0x00a6648c:u32, 0x00a66490:u8{=0,1,2}, 0x00a66494*36/4:u32{=0,1},"
         " 0x00a66530:u32[0..99999], 0x00a66534:u32{=50,100,200}, 0x00a66538:u32{=0,1}"
    "}; corr={" SPEC_CORR "}; comfail=off:IDirect3DVertexBuffer8::Lock; maxinsn=40000000; wall=3600")
