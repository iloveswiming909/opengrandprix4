#include <gp4/gp4.h>
#include <gp4/x87.h>

#define lodManagerPointer GP4_GLOBAL(uint8_t*, 0x00a4f55c)
#define g_pD3DEngine GP4_GLOBAL(void*, 0x00a4dc28)
#define DAT_00a58b30 GP4_GLOBAL(int32_t, 0x00a58b30)
#define DAT_00a58b34 GP4_GLOBAL(uint32_t, 0x00a58b34)
#define DAT_00a6648c GP4_GLOBAL(uint32_t, 0x00a6648c)
#define DAT_00a58455 GP4_GLOBAL(uint8_t, 0x00a58455)
#define DAT_00a58b1c GP4_GLOBAL(int32_t, 0x00a58b1c)
#define DAT_00a58b24 GP4_GLOBAL(uint32_t, 0x00a58b24)
#define DAT_005f0a74 GP4_GLOBAL(float, 0x005f0a74)
#define arrCars GP4_ARRAY(uint8_t*, 0x00a51fd8)
#define DAT_0064aa28 GP4_ARRAY(uint8_t, 0x0064aa28)
#define DAT_0064a978 GP4_ARRAY(uint8_t, 0x0064a978)
#define DAT_0064a97c GP4_ARRAY(int8_t, 0x0064a97c)
#define DAT_0064a97d GP4_ARRAY(uint8_t, 0x0064a97d)
#define DAT_0064a97e GP4_ARRAY(uint8_t, 0x0064a97e)
#define DAT_00a58380 GP4_ARRAY(uint32_t, 0x00a58380)
#define DAT_00a57fc0 GP4_ARRAY(uint8_t, 0x00a57fc0)
#define DAT_00a58ad4 GP4_ARRAY(uint8_t, 0x00a58ad4)

#define SLOT_PTR(i) (*(uint8_t**)&DAT_0064a978[(i) * 8])

struct Vec3Bits { uint32_t x, y, z; };
struct Viewport { uint32_t d[6]; };
// Third argument; its low byte is reused as the slot counter after the level compare.
union LevelArg { int value; uint8_t taken; };

// The store into the argument slot is visible to the caller's stack, so it must not be elided.
static __declspec(noinline) void StoreCounter(uint8_t* slot, uint8_t value) { *slot = value; }

// Assigns the visible cars to the reflection cube map slots (at most param_1 of them), then renders the cube
// map of every slot in use with FUN_004a3300. A car close to the last assigned one shares its slot; once the
// slots are used up, a car takes the slot of the nearest car with the same map set. param_2 is the range of the
// scene nodes drawn, level the scene (its grid is rebuilt when it changes), param_4 a car served first or -1.
// FUNCTION: GP4 0x004a4220
void __cdecl FUN_004a4220(uint8_t param_1, int param_2, LevelArg level, int param_4) {
    Vec3Bits pos;
    Vec3Bits last;

    if (DAT_00a58b30 != level.value) {
        DAT_00a58b30 = level.value;
        DAT_00a58b34 = DAT_00a6648c;
        if (DAT_00a58455 != 0) {
            DAT_00a58b1c = gp4::cdecl_<0x004b3180, int>(level.value, 2, 0x447a0000, 0);
        }
    }
    const uint32_t count = *(uint32_t*)(lodManagerPointer + 0x3c48);
    const uint8_t* list = lodManagerPointer + 0x3c4c;
    {
        const uint32_t n = DAT_00a58455;
        for (uint32_t i = 0; i < n; ++i) DAT_0064a97e[i * 8] = 0;
    }
    // The original keeps the slot counter in param_3's stack slot.
    uint8_t& taken = level.taken;
    StoreCounter(&taken, 0);
    int8_t lastSlot = -1;
    uint32_t k = 0;
    while (k < count) {
        int car;
        if (k == 0 && param_4 != -1) {
            car = param_4;
            param_4 = -1;
        } else {
            car = *(const int*)(list + k * 0x78);
            ++k;
        }
        uint8_t* rec = arrCars[car];
        if (rec != 0 && *(rec + 0x4a54) != 0) {
            const uint32_t ranges = DAT_00a58b24;
            const uint32_t key = *(uint32_t*)(rec + 0x4a58);
            uint8_t* lod = DAT_00a58ad4;
            for (uint32_t i = 0; i < ranges; ++i) {
                if (key >= DAT_00a58380[i * 3] && key <= DAT_00a58380[i * 3 + 1]) {
                    lod = DAT_00a57fc0 + DAT_00a58380[i * 3 + 2] * 0x3c;
                    break;
                }
            }
            uint8_t n;
            if (param_1 != 0 && (n = DAT_00a58455) != 0) {
                pos.x = *(uint32_t*)(rec + 0x364);
                pos.y = *(uint32_t*)(rec + 0x368);
                pos.z = *(uint32_t*)(rec + 0x36c);
                bool reuse = false;
                if (lastSlot != -1 && SLOT_PTR(lastSlot) == lod) {
                    using namespace gp4::x87;
                    Ext dz = ext_f32(*(float*)&pos.z) - ext_f32(*(float*)&last.z);
                    Ext dy = ext_f32(*(float*)&pos.y) - ext_f32(*(float*)&last.y);
                    Ext dx = ext_f32(*(float*)&pos.x) - ext_f32(*(float*)&last.x);
                    Ext d = dx * dx + dy * dy + dz * dz;
                    reuse = (fcom(d, ext_f32(DAT_005f0a74)) & 0x500) == 0x100;
                }
                if (reuse) {
                    DAT_0064aa28[car] = lastSlot;
                } else if (taken < param_1) {
                    int8_t freeSlot = -1;
                    int slot = 0;
                    for (; slot < n; ++slot) {
                        if (DAT_0064a97e[slot * 8] == 0) {
                            if (freeSlot == -1) freeSlot = (int8_t)slot;
                            if (SLOT_PTR(slot) == lod) break;
                        }
                    }
                    if (slot == n) slot = freeSlot;
                    DAT_0064a97c[slot * 8] = (int8_t)car;
                    DAT_0064a97e[slot * 8] = 1;
                    SLOT_PTR(slot) = lod;
                    DAT_0064aa28[car] = (uint8_t)slot;
                    lastSlot = (int8_t)slot;
                    last = pos;
                    StoreCounter(&taken, static_cast<uint8_t>(taken + 1));
                } else {
                    float best = 3.402823466e+38f;
                    int8_t bestSlot = -1;
                    const uint32_t total = DAT_00a58455;
                    for (uint32_t i = 0; i < total; ++i) {
                        if (SLOT_PTR(i) == lod && DAT_0064a97e[i * 8] != 0) {
                            using namespace gp4::x87;
                            const uint8_t* other = arrCars[DAT_0064a97c[i * 8]];
                            const float dz = narrow_f32(ext_f32(*(float*)&pos.z) -
                                                        ext_f32(*(const float*)(other + 0x36c)));
                            Ext dy = ext_f32(*(float*)&pos.y) - ext_f32(*(const float*)(other + 0x368));
                            Ext dx = ext_f32(*(float*)&pos.x) - ext_f32(*(const float*)(other + 0x364));
                            Ext d = dx * dx + dy * dy + ext_f32(dz) * ext_f32(dz);
                            if ((fcom(d, ext_f32(best)) & 0x500) == 0x100) {
                                best = narrow_f32(d);
                                bestSlot = (int8_t)i;
                            }
                        }
                    }
                    if (bestSlot != -1) {
                        DAT_0064aa28[car] = bestSlot;
                    } else {
                        DAT_0064aa28[car] = 0xff;
                    }
                }
            } else {
                DAT_0064aa28[car] = 0xff;
            }
            const uint8_t assigned = DAT_0064aa28[car];
            *(uint8_t**)(rec + 0x4a30) = lod;
            *(rec + 0x4a34) = assigned;
        }
    }

    if (param_1 != 0 && DAT_00a58455 != 0) {
        Viewport viewport;
        uint8_t drawn = 0;
        for (uint32_t i = 0; i < DAT_00a58455; ++i) {
            if (DAT_0064a97e[i * 8] != 0) {
                const int car = DAT_0064a97c[i * 8];
                if (drawn == 0) {
                    gp4::thiscall_<0x0044cb00, int>(g_pD3DEngine, &viewport);
                }
                Vec3Bits v;
                v.x = 0;
                v.y = 0x3e800000;
                v.z = 0x3f000000;
                gp4::stdcall_<0x0055bdef, void>(&v, &v, arrCars[car] + 0x334);
                DAT_0064a97d[i * 8] = 0xff;
                gp4::cdecl_<0x004a3300, void>(i, SLOT_PTR(i), v, car, param_2, -1);
                uint8_t frame = DAT_0064a97d[i * 8];
                ++frame;
                DAT_0064a97d[i * 8] = frame;
                if (frame == 6) DAT_0064a97d[i * 8] = 0;
                ++drawn;
            }
        }
        if (drawn != 0) {
            gp4::thiscall_<0x0044cad0, int>(g_pD3DEngine, &viewport);
        }
    }
}
// The scene is a fixed block at 0x00b1c010 so that DAT_00a58b30 sometimes equals the argument.
GP4_IMPL(0x004a4220, FUN_004a4220,
         "cdecl(u8{=0,1,2,3}, u32{=0,5,40,60,200}, i32{=0x00b1c010}, i32{=0xffffffff,0,1,2,3}) -> void; "
         "gfields={0x00a4f55c:ptr[0x3e30]:{0x3c48:u32{=0,1,2,4}, 0x3c4c*4/120:i32[0..3]}, "
         "0x00a51fd8*4/4:nptr[0x4a60]:{0x334*16/4:f32{=0.0,1.0,2.0,-1.0,30.0}, 0x340*3/0x10:f32{=0.0}, 0x370:f32{=1.0}, 0x4a54:u8{=0,1,1,1}, 0x4a58:u32[0..10]}, "
         "0x00a58b30:u32{=0x00b1c010,0x00b1c010,0x00b1c400,0}, 0x00a6648c:u32, 0x00a58455:u8{=0,1,2,3}, 0x00a58b24:u32{=0,1,2}, "
         "0x00a58380*2/12:u32[0..5], 0x00a58384*2/12:u32[3..10], 0x00a58388*2/12:u32{=0,1}, "
         "0x0064a978*4/8:u32{=0x00a58ad4,0x00a57fc0,0x00a57ffc}, 0x0064a97c*4/8:u8[0..3], 0x0064a97d*4/8:u8{=0,4,5}, 0x0064a97e*4/8:u8{=0,1}, "
         "0x00a57fcc*6/4:i32{=0xffffffff,0,1,2}, 0x00a58008*6/4:i32{=0xffffffff,0,1,2}, 0x00a58ae0*6/4:i32{=0xffffffff,0,1,2}, "
         "0x00a58454:u8{=0,1,1}, 0x00a58b10*3/4:f32{=0.0,-0.25,0.5}, 0x0064a908*4/4:u32[0..3], "
         "0x00a4dc28:ptr[0x2ba0]:{0:u32{=0x005f04b8}, "
         "4:ptr[0x940]:{0x24:ptr[0x260]:{8*8/0x4c:u8{=0,1}, 0x28*8/0x4c:u32{=0x100}, 0x38*8/0x4c:u32{=0,0x1000,0x2000}, 0x40*8/0x4c:ptr[16]:com=IDirect3DSurface8, 0x44*8/0x4c:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005b73b0}, 0x24:u32{=0x005b73b0}, 0x28:u32{=0x005a82b0}}}, 0x48*8/0x4c:u32{=0xffffffff}}}, "
         "8:ptr[16]:com=IDirect3DDevice8, 0x1c*6/4:u32[0..640], 0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x534*8/4:u32{=0,1}, 0x554:u32{=2,3}, 0x559:u8{=0,1,2,8}, 0x55c*4/4:u32[0..4], 0x570:u32{=0xffffffff,0,1}, "
         "0x574*256/1:u8{=0xff,0xff,0xff,0,1,2}, 0x674*256/8:u32{=0,1,2}, 0x678*256/8:u8[0..255], 0xe74:u8[0..6], "
         "0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0x80}, 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1,2}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], "
         "0x1f7c*8/4:u32{=0,0x1000}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x14}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}, "
         "0x1fd8*16/4:f32{=0.0,1.0,-1.0,0.5}, 0x2018*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, "
         "0x2058:f32{=1.0,0.5}, 0x205c*4/4:f32{=0.0,0.25}, 0x206c:f32{=1.0,2.0}, 0x2070*4/4:f32{=0.0,0.25}, 0x2080:f32{=1.0,-1.0}, 0x2084:f32{=0.0}, 0x2088*3/4:f32{=0.0,3.0,-7.5}, 0x2094:f32{=1.0}, "
         "0x2098*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, 0x20d8:u8{=1,2}, 0x20e0*26/4:f32{=0.25,1.0,-2.0,3.5}, 0x24a0:u32, 0x24a4:u8{=0}, 0x24a8:u32{=0}, 0x24ac:u32{=0x400}, 0x24b0:ptr[0x1800]:bytes, 0x24b4:ptr[0x100]:bytes, "
         "0x24b8:u8{=0,1}, 0x24b9:u8{=1,1,0}, 0x24ba:u8{=0,1}, 0x24bc:u32{=0,1}, 0x24c0:u32{=0}}, "
         "0x00a53348:ptr[0x100]:{0x18:f32{=0.0,0.3,0.9,2.0,5.0}, 0x20:f32{=0.0,0.25,0.75}, 0x3c:f32{=0.0,0.3,1.0}, 0x41:u8, 0x51:u8}, "
         "0x0064b2a4:f32{=0.4,1.0,1.5}, 0x0064a968:f32{=0.35,1.0,1.75}, 0x0064a96c:f32{=0.5,0.8,1.0}, 0x0064a970:f32{=0.6,1.0,1.4}, 0x0064a974:f32{=0.2,0.5,0.9}, "
         "0x009fb424:ptr[0x70]:bytes, "
         "0x00a57f30:f32{=1.0,2.0}, 0x00a57f34*2/4:f32{=0.0}, 0x00a57f3c*3/4:f32{=0.0}, 0x00a57f40:f32{=1.0,0.5}, "
         "0x00a57f48:f32{=-1.0,-2.0}, 0x00a57f4c*2/4:f32{=0.0}, 0x00a57f54*3/4:f32{=0.0}, 0x00a57f58:f32{=1.0,0.5}, "
         "0x00a57f60*3/4:f32{=0.0}, 0x00a57f64:f32{=1.0,2.0}, 0x00a57f6c*3/4:f32{=0.0}, 0x00a57f74:f32{=-1.0,-0.5}, "
         "0x00a57f78*3/4:f32{=0.0}, 0x00a57f7c:f32{=-1.0,-2.0}, 0x00a57f84*3/4:f32{=0.0}, 0x00a57f8c:f32{=1.0,0.5}, "
         "0x00a57f90*3/4:f32{=0.0}, 0x00a57f98:f32{=1.0,2.0}, 0x00a57f9c*3/4:f32{=0.0}, 0x00a57fa0:f32{=1.0,0.5}, "
         "0x00a57fa8*3/4:f32{=0.0}, 0x00a57fb0:f32{=-1.0,-2.0}, 0x00a57fb4*3/4:f32{=0.0}, 0x00a57fb8:f32{=1.0,0.5}, "
         "0x00a58b1c:ptr[0x2018]:{4:ptr[0x40]:{0:u16{=5,3,0,5}, 2:u16{=0}, 4*8/2:u16{=0,1,2,3,3,0x4001,0x8002,9}}, 0x2008:f32{=-100.0}, 0x200c:f32{=100.0}, 0x2010:f32{=-100.0}, 0x2014:f32{=100.0}}, "
         "0x00a51978:u8[0..3], 0x00a4fbc8*4/4:i32{=0,1,2,3,0xffffffff}, "
         "0x00a58b2c:u32{=0,0x1000,0x1000}, 0x00a58440:i32{=0xffffffff,0,1,2,3}, 0x00a56db0*96/4:f32{=0.0,1.0,-2.5,7.25}, 0x0064a960*2/4:f32{=0.0,1.0,2.5}, "
         "0x00a53980:ptr[0x100]:{0x28:u32{=0,1,1}, 0x2c:ptr[0x24b0]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:u32{=0,1}, 0x8c:u32{=0,1,2,3}, 0x434*0x100/1:i8, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*0x100/1:u8{=0xff,0,1,2}, 0x674*0x100/8:u32{=0,1}, 0xe74:u8{=0,1,2}, "
         "0xe78*0x100/4:u32{=0,1,2}, 0x1278*0x100/1:i8, 0x1378*0x100/4:u32{=0xffffffff,0,1,2}, 0x1778*0x100/8:u32{=0,1}, 0x177c*0x100/8:u8{=0,1,2}, 0x177d*0x100/8:u8{=0,1,2,3}, 0x1f78:u8{=0,1,2}, 0x1f7c*8/4:u32{=0,1,0x1234}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:u32{=0x00a49a80}, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0x1111,0x2222}, 0x1fc0:u32{=0x18,0x20}, 0x2018*16/4:f32{=0.0,1.0,-1.0}}, 0x30*16/4:u32{=0,1,0x1234}}, "
         "0x009fa980:u32{=0,1}, 0x00a49ad4:u32{=0x1111,0x2222}, 0x00a49ad8:u32{=0,2,4,8}, 0x00a49adc:u32{=0x1111,0x2222}, 0x00a49ae0:u32{=0,2,4}, 0x00a49470*48/4:f32[-50.0..50.0], 0x00a49778*48/4:f32[-50.0..50.0], "
         "0x00b1c010:u32{=0x005f0548}, "
         "0x00b1c1bc:ptr[0x2000]:{4:u32{=0}, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x574*256/1:u8{=0xff,0xff,0,1,2}, 0xe74:u8[0..6]}, "
         "0x00b1c1c0:u32{=4}, "
         "0x00b1c1c4:ptr[0xd0]:{"
         "8:ptr[0x20]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0x108,9,0x10c,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-30.0..30.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}, 0x10:ptr[0x40]:{0*4/0x10:u32{=0xffffffff}, 4*4/0x10:u32{=0xffffffff}}, 0x18:ptr[0x220]:{0*4/0x88:u8{=0x61,0x62}}}, 0xc:u32[0..3], 0x10:u32[0..1], 0x14:u32{=1}, "
         "0x3c:ptr[0x20]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0,9,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-30.0..30.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}, 0x10:ptr[0x40]:{0*4/0x10:u32{=0xffffffff}, 4*4/0x10:u32{=0xffffffff}}, 0x18:ptr[0x220]:{0*4/0x88:u8{=0x61,0x62}}}, 0x40:u32[0..3], 0x44:u32[0..1], 0x48:u32{=0,1}, "
         "0x70:ptr[0x20]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0x108,9,0x10c,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-60.0..60.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}, 0x10:ptr[0x40]:{0*4/0x10:u32{=0xffffffff}, 4*4/0x10:u32{=0xffffffff}}, 0x18:ptr[0x220]:{0*4/0x88:u8{=0x61,0x62}}}, 0x74:u32[0..3], 0x78:u32[0..1], 0x7c:u32{=1}, "
         "0xa4:ptr[0x20]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0,8,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-60.0..60.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}, 0x10:ptr[0x40]:{0*4/0x10:u32{=0xffffffff}, 4*4/0x10:u32{=0xffffffff}}, 0x18:ptr[0x220]:{0*4/0x88:u8{=0x61,0x62}}}, 0xa8:u32[0..3], 0xac:u32[0..1], 0xb0:u32{=0,1}}, "
         "0x00b1c1cc:ptr[0xf0]:{0*60/4:f32[-30.0..30.0]}, 0x00b1c1d0:ptr[0x260]:{0*0x98/4:f32{=0.0,1.0,-1.0,2.5}, 0x90*4/0x94:u8{=0,1}}, 0x00b1c1f4:ptr[0x40]:bytes, 0x00b1c1f8:u32[0..4], 0x00b1c1fc:u32[0..2], "
         "0x00b1c200:ptr[0x398]:{4*2/0x1cc:ptr[0x298]:{0x23c:u8{=0,1}, 0x240:u32, 0x244*3/4:f32, 0x250:u32}, 0x170*2/0x1cc:u32{=0}, 0x1a0*9/4:f32, 0x36c*9/4:f32}, "
         "0x00b1c208:u8{=0,1}, 0x00b1c20c:u32[0..3], 0x00b1c24c:u8{=0,1}, 0x00b1c250*5/4:u32, 0x00b1c2a4:u8{=0}}; "
         "comfail=off:IDirect3DSurface8::GetDesc; maxinsn=8000000; wall=3600")
