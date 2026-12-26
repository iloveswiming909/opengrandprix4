#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c41f0_Node {
    float Key00;
    uint8_t Unknown04[4];
    Unknown_005c41f0_Node* Next08;
    Unknown_005c41f0_Node* Prev0c;
};
struct Unknown_005c41f0 { uint8_t Unknown00[8]; Unknown_005c41f0_Node* Head08; };
#pragma pack(pop)

// Allocates a node (0x005c3d00 constructs it from key and value) and inserts it into the doubly linked list
// headed at +8, which is sorted by ascending key.
// FUNCTION: GP4 0x005c41f0
void __fastcall FUN_005c41f0(Unknown_005c41f0* self, void* /*edx*/, float key, int value) {
    Unknown_005c41f0_Node* prev = nullptr;
    Unknown_005c41f0_Node* cur = self->Head08;
    void* mem = (void*)gp4::cdecl_<0x00446a40, int>(0x10);
    Unknown_005c41f0_Node* node;
    if (mem != nullptr) {
        node = (Unknown_005c41f0_Node*)gp4::thiscall_<0x005c3d00, uint32_t>(mem, key, value);
    } else {
        node = nullptr;
    }
    while (cur != nullptr && (gp4::x87::fcom(gp4::x87::ext_f32(cur->Key00), gp4::x87::ext_f32(key)) & 0x100)) {
        prev = cur;
        cur = cur->Next08;
    }
    node->Prev0c = prev;
    node->Next08 = cur;
    if (prev != nullptr) {
        prev->Next08 = node;
    } else {
        self->Head08 = node;
    }
    if (cur != nullptr) {
        cur->Prev0c = node;
    }
}
GP4_IMPL(0x005c41f0, FUN_005c41f0, "thiscall(ptr[0x10]:{8:nptr[0x10]:{0:f32{=-5.0,0.0,1.0}, 8:nptr[0x10]:{0:f32{=0.0,2.0,3.0}, 8:nptr[0x10]:{0:f32{=2.0,4.0,9.0}, 8:u32{=0}}}}}, f32{=-6.0,0.0,1.0,2.5,10.0}, i32) -> void")
