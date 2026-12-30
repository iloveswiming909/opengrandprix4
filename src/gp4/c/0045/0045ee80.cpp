#include <gp4/gp4.h>

typedef void(__fastcall* DeletingDtor_t)(void* self, void* edx, int flags);

// Deletes every live object in the twenty-slot shader/object table at 0x009fb3f8 through its
// virtual deleting destructor (vtable slot +8, flags 1) and clears the slot.
// FUNCTION: GP4 0x0045ee80
void __cdecl FUN_0045ee80() {
    for (uint32_t off = 0; off < 0x50; off += 4) {
        void* obj = GP4_GLOBAL(void*, 0x009fb3f8 + off);
        if (obj != nullptr) {
            DeletingDtor_t dtor = reinterpret_cast<DeletingDtor_t*>((*reinterpret_cast<void***>(obj)))[2];
            dtor(obj, nullptr, 1);
            GP4_GLOBAL(void*, 0x009fb3f8 + off) = nullptr;
        }
    }
}
GP4_IMPL(0x0045ee80, FUN_0045ee80, "cdecl() -> void; gfields={0x009fb3f8*20/4:nptr[8]:{0:ptr[16]:{8:u32{=0x0046b3c0}}}}")
