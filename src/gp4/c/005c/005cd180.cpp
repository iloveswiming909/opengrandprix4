#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cd180_Node {
    Unknown_005cd180_Node* Next00;
    int32_t Id04;
    int32_t Kind08;
    void* Payload0c;
};
struct Unknown_005cd180 {
    Unknown_005cd180_Node* Head00;
};
struct Unknown_005cd180_Obj {
    const uint32_t* Vptr00;
};
#pragma pack(pop)

typedef void(__fastcall* Unknown_005cd180_Slot)(Unknown_005cd180_Obj* self, void* /*edx*/,
                                              uint32_t a, uint32_t b, uint32_t c);
typedef void(__fastcall* Unknown_005cd180_SlotF)(Unknown_005cd180_Obj* self, void* /*edx*/,
                                               float a, uint32_t b, uint32_t c);

// Walks the singly linked list at +0 of `self` (next link at +0) for the node whose key at +4 equals
// `id`. On a match it looks the key up in the table object at 0x00b471c4 (0x005bcd00) and dispatches on
// the node kind at +8: kinds 1 and 4 call the object's virtual slot +0x18 with (*payload, 1, 0); kind 2
// calls slot +0x14 with the float at *payload; kind 3 runs 0x005cb550 on the object with (payload, 1);
// kind 5 calls slot +0x10 with the byte at *payload (upper bits of the pushed dword keep the pointer's,
// as the original's `mov al, [eax]` leaves them). It then sets the flag byte 0x00b304d4[key] = 1, the
// counter 0x00b2f494[key] = 9999 and pushes the key in 0x00b348f8 (0x005bb130, ecx/edx live).
// FUNCTION: GP4 0x005cd180
void __fastcall Menu_FindNodeByKey(Unknown_005cd180* self, void* /*edx*/, int32_t id) {
    Unknown_005cd180_Node* node = self->Head00;
    if (node == nullptr) {
        return;
    }
    while (node->Id04 != id) {
        node = node->Next00;
        if (node == nullptr) {
            return;
        }
    }
    Unknown_005cd180_Obj* obj = reinterpret_cast<Unknown_005cd180_Obj*>(
        gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), node->Id04));
    switch (node->Kind08) {
    case 1:
    case 4:
        reinterpret_cast<Unknown_005cd180_Slot>(obj->Vptr00[0x18 / 4])(
            obj, (void*)obj->Vptr00, *reinterpret_cast<uint32_t*>(node->Payload0c), 1, 0);
        break;
    case 2:
        reinterpret_cast<Unknown_005cd180_SlotF>(obj->Vptr00[0x14 / 4])(
            obj, (void*)obj->Vptr00, *reinterpret_cast<float*>(node->Payload0c), 1, 0);
        break;
    case 3:
        gp4::thiscall_<0x005cb550, void>(obj, node->Payload0c, 1);
        break;
    case 5: {
        uint32_t a = reinterpret_cast<uint32_t>(node->Payload0c);
        a = (a & ~0xffu) | *reinterpret_cast<uint8_t*>(node->Payload0c);
        reinterpret_cast<Unknown_005cd180_Slot>(obj->Vptr00[0x10 / 4])(
            obj, (void*)obj->Vptr00, a, 1, 0);
        break;
    }
    }
    GP4_ARRAY(uint8_t, 0x00b304d4)[node->Id04] = 1;
    GP4_ARRAY(int32_t, 0x00b2f494)[node->Id04] = 9999;
    gp4::Regs c = {};
    c.eax = (uint32_t)node->Id04;
    c.ecx = 0x00b348f8;
    c.edx = (uint32_t)node->Id04;
    const uint32_t a[2] = {(uint32_t)node->Id04, 0};
    gp4::call_regs_stdcall(0x005bb130, c, a);
}
GP4_IMPL(0x005cd180, Menu_FindNodeByKey,
         "thiscall(ptr[8]:{0:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0}, 4:u32{=1,2,3,4,5,6,7,8}, 8:i32[0..6], 0xc:ptr[0x40]:u16{=0,0x41,0x7f,0xff,0x20,0x61}}, 4:u32{=1,2,3,4,5,6,7,8}, 8:i32[0..6], 0xc:ptr[0x40]:u16{=0,0x41,0x7f,0xff,0x20,0x61}}}, u32{=1,2,3,4,5,6,7,8}) -> void; gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:ptr[0x40]:{0x10:u32{=0x005a8350},0x14:u32{=0x005a8350},0x18:u32{=0x005a8350}}, 4:u32, 8:u32[0..1], 0x18:i32[-2..8], 0x24:ptr[0x40]:bytes}}, 0x00b348f8*64/4:u32}")
