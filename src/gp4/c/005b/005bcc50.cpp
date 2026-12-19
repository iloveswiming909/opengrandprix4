#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bcc50 {
    uint8_t Unknown00[8];
    uint32_t Head08;
    uint32_t Count0c;
};
struct Unknown_005bcc50Node {
    uint32_t Unknown00;
    uint32_t Type04;
    uint8_t Unknown08[8];
    Unknown_005bcc50Node* Next10;
};
#pragma pack(pop)

// Walks the list at +8, runs the destructor matching each node's type (1..6) and frees the node, then
// clears the head and count.
// FUNCTION: GP4 0x005bcc50
void __fastcall Class_005fa374_DestroyByType(Unknown_005bcc50* self, void* /*edx*/)
{
    Unknown_005bcc50Node* node = (Unknown_005bcc50Node*)self->Head08;
    while (node) {
        Unknown_005bcc50Node* next = node->Next10;
        switch (node->Type04) {
        case 1:
            if (node) { gp4::thiscall_<0x005cae70, int>(node); gp4::cdecl_<0x00446a60, int>(node); }
            break;
        case 2:
            if (node) { gp4::thiscall_<0x005cb170, int>(node); gp4::cdecl_<0x00446a60, int>(node); }
            break;
        case 3:
            if (node) { gp4::thiscall_<0x005cb460, int>(node); gp4::cdecl_<0x00446a60, int>(node); }
            break;
        case 4:
            if (node) { gp4::thiscall_<0x005cb970, int>(node); gp4::cdecl_<0x00446a60, int>(node); }
            break;
        case 5:
            if (node) { gp4::thiscall_<0x005cbd30, int>(node); gp4::cdecl_<0x00446a60, int>(node); }
            break;
        case 6:
            if (node) { gp4::thiscall_<0x005cb0a0, int>(node); gp4::cdecl_<0x00446a60, int>(node); }
            break;
        default: break;
        }
        node = next;
    }
    self->Head08 = 0;
    self->Count0c = 0;
}
GP4_IMPL(0x005bcc50, Class_005fa374_DestroyByType, "thiscall(ptr[0x20]:{8:nptr[0x40]:{4:u32[0..7], 0x10:nptr[0x40]:{4:u32[0..7], 0x10:u32{=0}}}}) -> void")
