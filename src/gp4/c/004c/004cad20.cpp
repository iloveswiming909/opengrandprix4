#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004cad20 {
    uint32_t Vptr00;
    void** Owned04;  // owned polymorphic object, nullable
};
#pragma pack(pop)

typedef int32_t(__fastcall* DeleteFn)(void* self, void* edx, int32_t flags);

// Destructor body: stamps the vptr 0x005f0d14, deletes the owned object through its vtable slot 0
// (flag 1), then runs the base body 0x004cab40 (which keeps eax). eax on exit, read by the caller,
// is the virtual call's result, or the SEH prologue's saved chain head when there is no owned object.
// FUNCTION: GP4 0x004cad20
int32_t __fastcall F1AudioDataReceiver_Destructor(Unknown_004cad20* self, void* /*edx*/) {
    int32_t result = static_cast<int32_t>(gp4::seh_head());
    self->Vptr00 = 0x005f0d14;
    if (self->Owned04 != nullptr) {
        void** vtbl = reinterpret_cast<void**>(*self->Owned04);
        result = reinterpret_cast<DeleteFn>(vtbl[0])(self->Owned04, nullptr, 1);
    }
    gp4::thiscall_<0x004cab40, void>(self);
    return result;
}
GP4_IMPL(0x004cad20, F1AudioDataReceiver_Destructor, "thiscall(ptr[0x10]:{4:nptr[0x20]:{0:u32{=0x005f0d14}}}) -> i32")
