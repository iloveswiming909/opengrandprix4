#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Destroys and frees each of the self->count (+0x5c) objects held in the pointer array starting at +0xc:
// runs the destructor body 0x0047dcd0 on it, then HeapFree.
// FUNCTION: GP4 0x0047ed50
int32_t __fastcall FUN_0047ed50(uint8_t* self, void* /*edx*/) {
    int32_t count = *(int32_t*)(self + 0x5c);
    for (int32_t i = 0; i < count; i++) {
        void* obj = *(void**)(self + 0xc + i * 4);
        if (obj != nullptr) {
            gp4::thiscall_<0x0047dcd0, uint32_t>(obj);
            GP4_IAT(HeapFree_t, 0x5f02a0)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, obj);
        }
        count = *(int32_t*)(self + 0x5c);
    }
    return *(int32_t*)(self + 0x5c);  // callers read eax: the count, reloaded
}
GP4_IMPL(0x0047ed50, FUN_0047ed50, "thiscall(ptr[0x100]:{0x5c:i32[0..4], 0xc*4/4:nptr[0xb0]:{0xa4:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}, 8:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}}}) -> i32")
