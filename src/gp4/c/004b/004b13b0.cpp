#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0b44.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void*, unsigned long, void*);

static int ftol_low(gp4::x87::Ext v)
{
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);  // __ftol
    return (int)c.eax;
}

// FUNCTION: GP4 0x004b13b0
void __fastcall FUN_004b13b0(uint8_t* self, void* /*edx*/, int mesh, int arg2, float scale, int index,
                             int arg5, int height, int quat)
{
    uint32_t colour;
    gp4::thiscall_<0x0044d3b0, int>(*(void**)(self + 4), 0x8b, &colour);  // DeviceGetRenderState
    const gp4::x87::Ext red = gp4::x87::ext_i32((colour >> 16) & 0xff) * gp4::x87::ext_f32(scale);
    const float green = gp4::x87::narrow_f32(gp4::x87::ext_i32((colour >> 8) & 0xff) * gp4::x87::ext_f32(scale));
    const float blue = gp4::x87::narrow_f32(gp4::x87::ext_i32(colour & 0xff) * gp4::x87::ext_f32(scale));
    int packed = ftol_low(red) << 8;
    packed |= ftol_low(gp4::x87::ext_f32(green));
    packed <<= 8;
    packed |= ftol_low(gp4::x87::ext_f32(blue));
    gp4::thiscall_<0x0044d290, int>(*(void**)(self + 4), 0x8b, packed);  // DeviceQueueRenderState

    uint32_t object[11];  // Class_005f0b44 on the stack
    gp4::thiscall_<0x004ae740, void*>(&object[0], mesh, arg2, 1, index, arg5, height, quat);
    gp4::thiscall_<0x004aed60, int>(&object[0], self + 0x70, *(int*)(self + 0x6c));
    gp4::thiscall_<0x004aee80, void>(&object[0]);
    gp4::thiscall_<0x0044d290, int>(*(void**)(self + 4), 0x8b, colour);

    object[0] = 0x005f0b44;
    if (object[4] != 0) {
        const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
        const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
        heapFree(getHeap(), 0, (void*)object[7]);
        heapFree(getHeap(), 0, (void*)object[6]);
        heapFree(getHeap(), 0, (void*)object[8]);
        heapFree(getHeap(), 0, (void*)object[9]);
    }
}
GP4_IMPL(0x004b13b0, FUN_004b13b0, "thiscall(ptr[0x100]:{*bytes, 4:ptr[0xe80]:{*bytes, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0xe74:u8}, 0x6c:u32[0..3], 0x70*16/4:i32[0..2]}, ptr[0x2a0]:{0:ptr[0x18]:{0x10:u32{=0x005a8350}}, 0x1b0:u32[0..3], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes, 4:ptr[0x400]:bytes, 8:ptr[0x400]:bytes, 0x14:ptr[0x100]:bytes, 0x18:ptr[0x400]:bytes}, 0xc*4/0x34:i32[0..2]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2], 0x294:u8{=0}}, i32, f32{=0.0,0.25,0.5,1.0,0.7}, i32{=-1,0,1,2}, i32, ptr[8]:f32, nptr[0x10]:f32) -> void")
