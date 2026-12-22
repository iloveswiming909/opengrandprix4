#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct GadgetRect {
    uint8_t Unknown00[0x84];
    float Left84;
    float Top88;
    uint8_t Unknown8c[0x84];
    float OffsetX110;
    float OffsetY114;
};
struct GadgetHolder {
    uint8_t Unknown00[0x10];
    int32_t Mode10;
    uint8_t Unknown14[0x1c];
    float OriginX30;
    float OriginY34;
    uint8_t Unknown38[0xc];
    int32_t Parent44;
};
#pragma pack(pop)

// Converts the point (*x, *y) from screen to this gadget's local space: mode 2 subtracts the origin at +0x30/+0x34;
// otherwise a parent gadget (index +0x44 into the gadget table) is converted recursively through its holder and then
// its own offsets are applied. The edx register is left holding the parent index when the parent branch runs.
// FUNCTION: GP4 0x005c2210
void __cdecl Gadget_ScreenToLocal(gp4::Regs* r, float* x, float* y) {
    using namespace gp4::x87;
    GadgetHolder* self = (GadgetHolder*)r->ecx;
    if (self->Mode10 == 2) {
        *x = narrow_f32(ext((double)*x) - ext((double)self->OriginX30));
        *y = narrow_f32(ext((double)*y) - ext((double)self->OriginY34));
        return;
    }
    if (self->Parent44 == 0) return;
    GadgetRect* parent = GP4_ARRAY(GadgetRect*, 0x00b3d52c)[self->Parent44];
    GadgetHolder* holder = GP4_ARRAY(GadgetHolder*, 0x00b35afc)[*(uint32_t*)((uint8_t*)parent + 0x2c)];
    gp4::Regs c = *r;
    c.ecx = (uint32_t)(uintptr_t)holder;
    const uint32_t args[2] = {(uint32_t)(uintptr_t)x, (uint32_t)(uintptr_t)y};
    gp4::call_regs_stdcall(0x005c2210, c, args);
    GadgetRect* p1 = GP4_ARRAY(GadgetRect*, 0x00b3d52c)[self->Parent44];
    *x = narrow_f32(ext((double)p1->OffsetX110) - ext((double)p1->Left84) + ext((double)*x));
    GadgetRect* p2 = GP4_ARRAY(GadgetRect*, 0x00b3d52c)[self->Parent44];
    *y = narrow_f32(fchs(ext((double)p2->OffsetY114)) - ext((double)p2->Top88) + ext((double)*y));
    r->edx = (uint32_t)self->Parent44;
}
GP4_IMPL(0x005c2210, Gadget_ScreenToLocal, "regs(ecx:ptr[0x60]:{0x10:u32{=0,1,2}, 0x30:f32[-4..4], 0x34:f32[-4..4], 0x44:u32{=0,1,2}}, edx:u32, arg0:ptr[8]:f32[-4..4], arg1:ptr[8]:f32[-4..4]) -> (edx); pop=8; gfields={0x00b3d52c*4/4:ptr[0x120]:{0x2c:u32{=0,1}, 0x84:f32[-4..4], 0x88:f32[-4..4], 0x110:f32[-4..4], 0x114:f32[-4..4]}, 0x00b35afc*2/4:ptr[0x60]:{0x10:u32{=2}, 0x30:f32[-4..4], 0x34:f32[-4..4], 0x44:u32{=0}}}")
