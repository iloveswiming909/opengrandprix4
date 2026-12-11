#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ccb50 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x60];
    void** Child70;
    void** Child74;
    void** Child78;
    void** Child7c;
    void** Child80;
    void** Child84;
    void** Child88;
    uint8_t Flag8c;
};
#pragma pack(pop)

typedef void(__fastcall* DeleteFn)(void* self, void* edx, int32_t flags);

// Delete the object behind a pointer through its vtable slot 0 (deleting destructor, flag 1).
static inline void destroy(void** obj) {
    if (obj != nullptr) {
        void** vtbl = reinterpret_cast<void**>(*obj);
        reinterpret_cast<DeleteFn>(vtbl[0])(obj, nullptr, 1);
    }
}

// Destructor body: stamps the vptrs, deletes the owned children (+0x70, +0x84, and when +0x8c == 1 also
// +0x74..+0x80 and +0x88), then runs base body 0x004d4990. eax on exit is that base body's result.
// FUNCTION: GP4 0x004ccb50
int32_t __fastcall FUN_004ccb50(Unknown_004ccb50* self, void* /*edx*/) {
    self->Vptr00 = 0x005f0e00;
    self->Vptr0c = 0x005f0df8;
    destroy(self->Child70);
    destroy(self->Child84);
    if (self->Flag8c == 1) {
        destroy(self->Child74);
        destroy(self->Child78);
        destroy(self->Child7c);
        destroy(self->Child80);
        destroy(self->Child88);
    }
    return gp4::thiscall_<0x004d4990, int32_t>(self);
}
GP4_IMPL(0x004ccb50, FUN_004ccb50, "thiscall(ptr[0x98]:{0x70:nptr[0x98]:{0:u32{=0x005f0d14}}, 0x74*4/4:nptr[0x98]:{0:u32{=0x005f0d14}}, 0x84:nptr[0x98]:{0:u32{=0x005f0d14}}, 0x88:nptr[0x98]:{0:u32{=0x005f0d14}}, 0x8c:u8{=0,1}}) -> i32")
