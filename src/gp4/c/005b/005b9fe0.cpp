#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005b9fe0_Node { uint32_t V00; uint32_t V04; uint32_t V08; uint32_t V0c; uint32_t V10; float V14; Unknown_005b9fe0_Node* Next18; };
struct Unknown_005b9fe0 {
    uint8_t Unknown00[0x24];
    Unknown_005b9fe0_Node* Head24;
    uint32_t Rect28;
    uint32_t Rect2c;
    uint32_t Rect30;
    uint32_t Rect34;
    uint32_t Rect38;
    float Rect3c;
};
#pragma pack(pop)

// Pops the head node of the viewport stack at +0x24: restores the six rectangle values at +0x28..+0x3c from it,
// applies them through 0x005cc820, unlinks the node and frees it.
// FUNCTION: GP4 0x005b9fe0
void __fastcall FUN_005b9fe0(Unknown_005b9fe0* self, void* /*edx*/) {
    Unknown_005b9fe0_Node* node = self->Head24;
    if (node == nullptr) {
        return;
    }
    self->Rect28 = node->V00;
    self->Rect2c = node->V04;
    self->Rect30 = node->V08;
    self->Rect34 = node->V0c;
    self->Rect38 = node->V10;
    float last = gp4::x87::narrow_f32(gp4::x87::ext_f32(node->V14));
    self->Rect3c = last;
    gp4::thiscall_<0x005cc820, int>(self, self->Rect28, self->Rect2c, self->Rect30, self->Rect34, self->Rect38, last);
    Unknown_005b9fe0_Node* old = self->Head24;
    self->Head24 = old->Next18;
    if (old != nullptr) {
        gp4::cdecl_<0x005ae990, void>();
        gp4::cdecl_<0x00446a60, int>(old);
    }
}
GP4_IMPL(0x005b9fe0, FUN_005b9fe0, "thiscall(u32{=0x00b475c8}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8")
