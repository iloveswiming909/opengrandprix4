#include <gp4/gp4.h>
#include <gp4/types/Class_005f0524.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

// Records a 24-byte triangle descriptor when record_points is set: three vertex numbers shifted by
// first_call[index], plus the extra 16-bit value; then computes the triangle plane via FUN_004531d0.
// FUNCTION: GP4 0x004525b0
void __cdecl FUN_004525b0(gp4::Regs* r) {
    Class_005f0524* self = reinterpret_cast<Class_005f0524*>(r->ecx);
    int32_t index = static_cast<int32_t>(GP4_REGS_ARG(0, uint32_t));
    const int32_t* p = reinterpret_cast<const int32_t*>(GP4_REGS_ARG(3, uint32_t));
    int32_t extra = static_cast<int32_t>(GP4_REGS_ARG(4, uint32_t));
    if (self->record_points == 0) {
        r->eax &= ~0xffu;
        return;
    }
    uint8_t*& points = GP4_GLOBAL(uint8_t*, 0x009fb0bc);
    uint32_t& count = GP4_GLOBAL(uint32_t, 0x009fb0c4);
    if (points == nullptr) {
        points = static_cast<uint8_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 4800000));
    }
    if (count >= 200000u) {
        r->eax = reinterpret_cast<uint32_t>(points);
        return;
    }
    int16_t* rec = reinterpret_cast<int16_t*>(points + count * 24);
    int16_t offset = static_cast<int16_t>(self->first_call[index]);
    rec[0] = static_cast<int16_t>(p[0] + offset);
    rec[1] = static_cast<int16_t>(p[1] + offset);
    rec[2] = static_cast<int16_t>(p[2] + offset);
    rec[3] = static_cast<int16_t>(extra);
    gp4::cdecl_<0x004531d0, void>(rec, reinterpret_cast<float*>(rec + 4),
                                  reinterpret_cast<float*>(rec + 6),
                                  reinterpret_cast<float*>(rec + 8),
                                  reinterpret_cast<float*>(rec + 10));
    r->eax = ++count;
}
GP4_IMPL(0x004525b0, FUN_004525b0, "regs(ecx:ptr[0x354]:layout=type_Class_005f0524, eax:u32, arg0:i32{=0,1,2,31}, arg1:i32, arg2:i32, arg3:ptr[0xc]:bytes, arg4:i32) -> (eax); pop=20; gfields={0x009fb0bc:u32{=0,0,0x00a80000}, 0x009fb0c4:u32{=0,1,0x1234,200000,0xffffffff}}; model=0x4531d0")
