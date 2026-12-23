#include <gp4/gp4.h>

// Shared renderer parameter area (also consumed by the caller 0x00467e20).
#define DAT_0063f324 GP4_GLOBAL(uint8_t,  0x0063f324)
#define DAT_009fb348 GP4_GLOBAL(uint32_t, 0x009fb348)
#define DAT_009fb34c GP4_GLOBAL(uint8_t,  0x009fb34c)
#define DAT_009fb350 GP4_GLOBAL(void*,    0x009fb350)
#define DAT_009fb354 GP4_GLOBAL(uint32_t, 0x009fb354)
#define DAT_009fb358 GP4_GLOBAL(uint32_t, 0x009fb358)
#define DAT_009fb398 GP4_GLOBAL(uint32_t, 0x009fb398)
#define DAT_009fb3e0 GP4_GLOBAL(uint8_t,  0x009fb3e0)
#define DAT_009fb3e4 GP4_GLOBAL(void*,    0x009fb3e4)
#define DAT_009fb3e8 GP4_GLOBAL(uint32_t, 0x009fb3e8)
#define DAT_009fb3f0 GP4_GLOBAL(int32_t,  0x009fb3f0)
#define DAT_009fb3f4 GP4_GLOBAL(uint32_t, 0x009fb3f4)
#define DAT_009fb448 GP4_GLOBAL(void*,    0x009fb448)

// FUNCTION: GP4 0x0045ec10
int __cdecl FUN_0045ec10(void* param_1) {
    // Virtual calls on the Direct3D 8 device held at [renderer + 8]: the object is pushed as the
    // first stack argument and the callee pops (__stdcall), same convention as the D3DX mesh
    // calls in 0x00466410. Slot +0x14c takes (stream, data, offset) like SetStreamSource.
    typedef int (__stdcall * Slot14c_t)(void* self, uint32_t a, uint32_t b, uint32_t c);
    typedef int (__stdcall * Slot154_t)(void* self, uint32_t a, uint32_t b);
    typedef int (__stdcall * Slot2_t)(void* self, uint32_t a); // slots +0x130 and +0x160

    DAT_009fb350 = param_1;
    void* p1 = *(void**)((char*)param_1 + 4);
    DAT_009fb448 = p1;
    void* p2 = *(void**)((char*)p1 + 0x1ac);
    DAT_009fb3e4 = p2;
    DAT_009fb348 = *(uint32_t*)((char*)p2 + 4);
    DAT_009fb34c = 0;
    DAT_0063f324 = 1;
    DAT_009fb3f0 = -1;
    gp4::thiscall_<0x00466410, void>(param_1, &DAT_009fb3f4, &DAT_009fb3e8, &DAT_009fb354, &DAT_009fb3f0);

    p2 = DAT_009fb3e4;
    uint32_t vb = DAT_009fb3f4;
    uint32_t offset = *(uint32_t*)((char*)param_1 + 0x24);
    DAT_009fb398 = offset;
    if (vb != *(uint32_t*)((char*)p2 + 0x1fb0) || offset != *(uint32_t*)((char*)p2 + 0x1fc0)) {
        *(uint32_t*)((char*)p2 + 0x1fb0) = vb;
        *(uint32_t*)((char*)p2 + 0x1fc0) = offset;
        void* dev = *(void**)((char*)p2 + 8);
        Slot14c_t slot = (*reinterpret_cast<Slot14c_t**>(dev))[0x14c / 4];
        slot(dev, 0, vb, offset);
    }

    p2 = DAT_009fb3e4;
    uint32_t ib = DAT_009fb3e8;
    if (*(uint32_t*)((char*)p2 + 0x1fd0) != ib || *(uint32_t*)((char*)p2 + 0x1fd4) != 0) {
        *(uint32_t*)((char*)p2 + 0x1fd0) = ib;
        *(uint32_t*)((char*)p2 + 0x1fd4) = 0;
        void* dev = *(void**)((char*)p2 + 8);
        Slot154_t slot = (*reinterpret_cast<Slot154_t**>(dev))[0x154 / 4];
        slot(dev, ib, 0);
    }

    p2 = DAT_009fb3e4;
    DAT_009fb3e0 = 0;
    void* dev = *(void**)((char*)p2 + 8);
    if (DAT_009fb3f0 == -1) {
        Slot2_t slot_a = (*reinterpret_cast<Slot2_t**>(dev))[0x130 / 4];
        slot_a(dev, DAT_009fb354);
    } else {
        Slot2_t slot_b = (*reinterpret_cast<Slot2_t**>(dev))[0x130 / 4];
        slot_b(dev, (uint32_t)DAT_009fb3f0);
        void* p4 = *(void**)((char*)param_1 + 0x28);
        uint32_t x = *(uint32_t*)((char*)p4 + 0x80);
        uint32_t y = *(uint32_t*)((char*)p4 + 0x84);
        uint32_t z = *(uint32_t*)((char*)p4 + 0x88);
        if (x != 0x3f800000 || y != 0x3f800000 || z != 0x3f800000) {
            gp4::stdcall_<0x0055ccbb, void>(&DAT_009fb358, x, y, z);
            DAT_009fb3e0 = 1;
        }
    }

    p2 = DAT_009fb3e4;
    void* dev4 = *(void**)((char*)p2 + 8);
    Slot2_t slot_c = (*reinterpret_cast<Slot2_t**>(dev4))[0x160 / 4];
    return slot_c(dev4, 0);
}
GP4_IMPL(0x0045ec10, FUN_0045ec10, "cdecl(ptr[0x150]:{*bytes, 4:ptr[0x1b4]:{0x1ac:ptr[0x1fdc]:{4:u32, 8:ptr[16]:com=IDirect3DDevice8, 0x1fb0:u32{=0,1}, 0x1fc0:u32{=0,1}, 0x1fd0:u32{=0,1}, 0x1fd4:u32{=0,1}}}, 0xc:u32{=0}, 0x24:u32{=0,1}, 0x28:ptr[0x90]:{0x80:f32{=1.0,2.0}, 0x84:f32{=1.0,2.0}, 0x88:f32{=1.0,2.0}}, 0x130:nptr[0x20]:{0:ptr[0x40]:{0x18:u32{=0x0046b3b0}, 0x30:u32{=0x005a8580}, 0x34:u32{=0x005a8580}}, 0x10:i32}, 0x13c:u32{=0}, 0x140:u32{=0}, 0x144:u32{=0,0xffffffff}}) -> i32; gfields={0x009fb3f4:u32{=0}, 0x009fb3e8:u32{=0}}")
