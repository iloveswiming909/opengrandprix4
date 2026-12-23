#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005ccf40_Node {
    uint32_t Next00;
    uint32_t Key04;
    uint32_t Type08;
    uint32_t Data0c;
};

struct Unknown_005ccf40_Desc {
    uint8_t Unknown00[4];
    uint32_t Type04;
    uint8_t Unknown08[0x10];
    uint32_t Count18;
    uint8_t Unknown1c[4];
    uint8_t Value20[8];
};
#pragma pack(pop)

#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)

// Prepends a heap node describing the indexed value. The descriptor table object is the global
// at 0x00b471c4; its slots hold descriptors whose +4 dword selects how the value is copied.
// edx survives the leaf accessors and allocation wrappers on the paths that do not overwrite it,
// so the register contract is part of the function.
// FUNCTION: GP4 0x005ccf40
void __cdecl FUN_005ccf40(gp4::Regs* r, int32_t key) {
    uint32_t* self = reinterpret_cast<uint32_t*>(r->ecx);
    Unknown_005ccf40_Node* node = reinterpret_cast<Unknown_005ccf40_Node*>(
        gp4::cdecl_<0x00446a40, int32_t>(0x10));
    if (node != nullptr) {
        node = reinterpret_cast<Unknown_005ccf40_Node*>(
            gp4::thiscall_<0x005ccef0, int32_t>(node));
    }

    Unknown_005ccf40_Desc* desc = reinterpret_cast<Unknown_005ccf40_Desc*>(
        gp4::thiscall_<0x005bcd00, int32_t>(DAT_00b471c4, key));
    node->Key04 = static_cast<uint32_t>(key);
    node->Type08 = desc->Type04;

    uint32_t out_eax;
    uint32_t out_edx = 0;
    switch (desc->Type04) {
    case 1: {
        node->Data0c = static_cast<uint32_t>(gp4::cdecl_<0x00446a40, int32_t>(4));
        int32_t value = gp4::thiscall_<0x005cb680, int32_t>(desc);
        *reinterpret_cast<int32_t*>(node->Data0c) = value;
        out_eax = static_cast<uint32_t>(value);
        break;
    }
    case 2: {
        node->Data0c = static_cast<uint32_t>(gp4::cdecl_<0x00446a40, int32_t>(4));
        *reinterpret_cast<float*>(node->Data0c) =
            gp4::thiscall_<0x005cb2e0, float>(desc);
        out_eax = node->Data0c;
        break;
    }
    case 3: {
        uint32_t byte_count = desc->Count18 * 2 + 1;
        node->Data0c = static_cast<uint32_t>(gp4::cdecl_<0x00446a40, int32_t>(byte_count + 1));
        const uint8_t* src = reinterpret_cast<const uint8_t*>(static_cast<uint32_t>(
            gp4::thiscall_<0x005cb4c0, int32_t>(desc)));
        uint8_t* dst = reinterpret_cast<uint8_t*>(node->Data0c);
        for (uint32_t i = 0; i < byte_count; ++i) {
            dst[i] = src[i];
        }
        out_eax = byte_count;
        out_edx = byte_count;
        break;
    }
    case 4: {
        node->Data0c = static_cast<uint32_t>(gp4::cdecl_<0x00446a40, int32_t>(4));
        int32_t value = gp4::thiscall_<0x005cb4c0, int32_t>(desc);
        *reinterpret_cast<int32_t*>(node->Data0c) = value;
        out_eax = static_cast<uint32_t>(value);
        out_edx = node->Data0c;
        break;
    }
    case 5: {
        node->Data0c = static_cast<uint32_t>(gp4::cdecl_<0x00446a40, int32_t>(1));
        gp4::Regs c = *r;
        c.ecx = reinterpret_cast<uint32_t>(desc);
        c.eax = node->Data0c;
        gp4::call_regs(0x005cbd90, c);
        out_eax = c.eax;
        *reinterpret_cast<uint8_t*>(node->Data0c) = static_cast<uint8_t>(c.eax);
        break;
    }
    default:
        out_eax = desc->Type04 - 1;
        break;
    }

    node->Next00 = *self;
    *self = reinterpret_cast<uint32_t>(node);
    r->eax = out_eax;
    r->edx = out_edx;
}
GP4_IMPL(0x005ccf40, FUN_005ccf40, "regs(ecx:ptr[0x100]:bytes, edx:u32, arg0:i32[1..0x38]) -> (eax, edx); pop=4; gfields={0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{*bytes,0:u32{=0x005fa5b8},4:u32{=1,2,3,4,5,6},0x18:u32[0..8],0x20:f32{=0.25,4.0},0x24:ptr[0x30]:bytes}}}")
