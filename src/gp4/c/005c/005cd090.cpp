#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cd090_Node {
    Unknown_005cd090_Node* Next00;
    int32_t Id04;
    int32_t Kind08;
    void* Payload0c;
};
struct Unknown_005cd090 {
    Unknown_005cd090_Node* Head00;
};
struct Unknown_005cd090_Obj {
    const uint32_t* Vptr00;
};
#pragma pack(pop)

typedef void(__fastcall* Unknown_005cd090_Slot)(Unknown_005cd090_Obj* self, void* /*edx*/,
                                              uint32_t a, uint32_t b, uint32_t c);
typedef void(__fastcall* Unknown_005cd090_SlotF)(Unknown_005cd090_Obj* self, void* /*edx*/,
                                               float a, uint32_t b, uint32_t c);

// Empties the linked list at +0 of `self`: each node is applied to the object looked up by its key (by
// node kind, as Menu_FindNodeByKey does), the key is flagged, then the node is destroyed and freed.
// FUNCTION: GP4 0x005cd090
void __fastcall FUN_005cd090(Unknown_005cd090* self) {
    Unknown_005cd090_Node* node = self->Head00;
    if (node == nullptr) {
        self->Head00 = nullptr;
        return;
    }
    do {
        Unknown_005cd090_Obj* obj = reinterpret_cast<Unknown_005cd090_Obj*>(
            gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), node->Id04));
        switch (node->Kind08) {
        case 1:
        case 4:
            reinterpret_cast<Unknown_005cd090_Slot>(obj->Vptr00[6])(
                obj, nullptr, *static_cast<uint32_t*>(node->Payload0c), 1, 0);
            break;
        case 2:
            reinterpret_cast<Unknown_005cd090_SlotF>(obj->Vptr00[5])(
                obj, nullptr, *static_cast<float*>(node->Payload0c), 1, 0);
            break;
        case 3:
            gp4::thiscall_<0x005cb550, void>(obj, node->Payload0c, 1);
            break;
        case 5: {
            uint32_t v = reinterpret_cast<uint32_t>(node->Payload0c);
            v = (v & 0xffffff00u) | *static_cast<uint8_t*>(node->Payload0c);
            reinterpret_cast<Unknown_005cd090_Slot>(obj->Vptr00[4])(obj, nullptr, v, 1, 0);
            break;
        }
        }
        GP4_ARRAY(uint8_t, 0x00b304d4)[node->Id04] = 1;
        GP4_ARRAY(int32_t, 0x00b2f494)[node->Id04] = 9999;
        gp4::thiscall_<0x005bb130, void>(reinterpret_cast<void*>(0x00b348f8), node->Id04, 0);
        Unknown_005cd090_Node* next = node->Next00;
        if (node != nullptr) {
            gp4::thiscall_<0x005ccf00, void>(node);
            gp4::cdecl_<0x00446a60, int>(node);
        }
        node = next;
    } while (node != nullptr);
    self->Head00 = node;
}
GP4_IMPL(0x005cd090, FUN_005cd090, "thiscall(ptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{4:u32{=1,2,3}, 8:u32[0..6], 0xc:ptr[0x40]:u16{=0,0x41,0x7f,0xff,0x20,0x61}}, 4:u32{=1,2,3}, 8:u32[0..6], 0xc:ptr[0x40]:u16{=0,0x41,0x7f,0xff,0x20,0x61}}}) -> void; gfields={0x00b471c4:ptr[0x100]:{0x14:ptr[0x40]:{0:ptr[0x20]:{0x10:u32{=0x005a8350},0x14:u32{=0x005a8350},0x18:u32{=0x005a8350}}, 4:u32, 8:u32[0..1], 0x18:i32[-2..8], 0x24:ptr[0x40]:bytes}, 0x18:ptr[0x40]:{0:ptr[0x20]:{0x10:u32{=0x005a8350},0x14:u32{=0x005a8350},0x18:u32{=0x005a8350}}, 4:u32, 8:u32[0..1], 0x18:i32[-2..8], 0x24:ptr[0x40]:bytes}, 0x1c:ptr[0x40]:{0:ptr[0x20]:{0x10:u32{=0x005a8350},0x14:u32{=0x005a8350},0x18:u32{=0x005a8350}}, 4:u32, 8:u32[0..1], 0x18:i32[-2..8], 0x24:ptr[0x40]:bytes}}}")
