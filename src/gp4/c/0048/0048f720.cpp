#include <gp4/gp4.h>

#define DAT_009fa984 GP4_GLOBAL(int32_t, 0x009fa984)
#define DAT_00a4d6b8 GP4_ARRAY(int32_t, 0x00a4d6b8)
#define DAT_00a4dbe8 GP4_GLOBAL(int32_t, 0x00a4dbe8)
#define g_pWeatherManager GP4_GLOBAL(void*, 0x00a53348)

#define FIELD(T, off) (*(T*)(self + (off)))

// The spec flags only the first record: a second viewport switch in one call makes a callee
// (0x0045e5e0's GetViewport) read uninitialised stack, so that path is not compared.
// FUNCTION: GP4 0x0048f720
void __fastcall FUN_0048f720(uint8_t* self) {
    if (FIELD(int32_t, 0x4ac) != 2 && FIELD(int32_t, 0x4ac) != 3) {
        return;
    }
    uint8_t* flag = self + 0x73c;
    for (int32_t i = 0; i < FIELD(int32_t, 0x498); i++, flag += 0xa8) {
        FIELD(int32_t, 0x15c4) = 0;
        if (*flag != 1) {
            continue;
        }
        int32_t target = *(int32_t*)(flag - 0xa4);
        *flag = 0;
        if (FIELD(int32_t, 0x4a0) != target) {
            if (FIELD(int32_t, 0x4a0) != -1) {
                gp4::thiscall_<0x0045e740, void>(FIELD(void*, 0x18));
            }
            if ((uint8_t)gp4::thiscall_<0x0045e5e0, int>(FIELD(void*, 0x18), target, 0, 1, -1,
                                                        0x3f800000, 0) != 0) {
                if (DAT_009fa984 == 0) {
                    gp4::thiscall_<0x00493700, void>(self);
                }
                FIELD(int32_t, 0x4a0) = target;
            } else {
                FIELD(int32_t, 0x4a0) = -1;
            }
            gp4::thiscall_<0x0044d290, int>(FIELD(void*, 0xc), 7, 0);
            gp4::thiscall_<0x0044d290, int>(FIELD(void*, 0xc), 0xe, 0);
            gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 0);
        }
        if (FIELD(int32_t, 0x4a0) != -1) {
            DAT_00a4d6b8[DAT_00a4dbe8] = i;
            DAT_00a4dbe8++;
            if (FIELD(int32_t, 0x4ac) == 3) {
                gp4::thiscall_<0x0048ff30, void>(self, i);
            } else if (FIELD(int32_t, 0x4ac) == 2) {
                gp4::thiscall_<0x0048fb30, void>(self, i);
                gp4::thiscall_<0x0048fce0, void>(self, i);
            }
        }
    }
}
GP4_IMPL(0x0048f720, FUN_0048f720, "thiscall(ptr[0x99c0]:{0x498:i32[0..3], 0x4a0:i32{=0xffffffff,0,1}, 0x4ac:u32{=1,2,3}, 0x4d8:i32[-2000..2000], 0x698*3/168:u32{=0}, 0x73c:u8{=0,1}, 0x7e4:u8{=0}, 0x88c:u8{=0}, 0x728*3/168:u32[0..3], 0x738*3/168:u32[0..3], 0xc:ptr[0x2500]:{4:ptr[0x40]:bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x2058*32/4:f32[-3..3], 0x20d8:u8{=1}, 0x20e0*26/4:f32[-3..3]}, 0x15c0:ptr[16]:com=IDirect3DVertexBuffer8, 0x15cc:u32{=0xffffffff}, 0x15f8:ptr[0x10]:{0*4/4:ptr[0x4a58]:{*bytes, 0x174:u8{=0}, 0x334*16/4:f32[-1..1], 0x4a4c:u8{=0,1}, 0x4a04:u8{=0}}}, 0x18:ptr[0x100]:{4:ptr[0x2500]:{4:ptr[0x40]:{0x24:ptr[0x140]:{0x40*4/76:ptr[0x10]:com=IDirect3DSurface8, 0x44*4/76:nptr[0x10]:com=IDirectSound8, 0x48*4/76:u32{=0xffffffff}}}, 8:ptr[0x10]:com=IDirect3DDevice8, 0x24b9:u8{=0}}, 0xc:ptr[0x80]:{0x0c*4/28:u32{=0x4b,0x4d}, 0x10*4/28:u32{=0xffffffff,0,5}, 0*4/28:u32[0..640], 4*4/28:u32[0..480], 0x18*4/28:u32[0..3]}, 0x14:ptr[0x40]:bytes, 0x18:u32[0..3], 0x1c:u32[0..3], 0x40:i32{=0xffffffff,0,1}}, 0x8b24:u32{=0}, 0x99bc:ptr[0x28]:{0:f32[-2..2], 8:f32[-2..2], 0x18*3/4:f32[-3..3]}}) -> void; gfields={0x009fa984:u32{=0,1}, 0x00a4dbe8:u32{=0,1,2}, 0x00a53348:ptr[0x100]:{*bytes, 4:ptr[0x2200]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8}}, 0x00644294*5/4:u32{=0}, 0x009fb42c:ptr[0x68]:bytes, 0x009fb440:ptr[0x68]:bytes, 0x00a4d694:u8{=0}}")
