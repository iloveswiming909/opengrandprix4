#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bd1a0_Node {
    Unknown_005bd1a0_Node* Next00;
    uint32_t Field04;
    uint32_t Field08;
    uint32_t Field0c;
    uint16_t Field10;
    uint8_t Pad12[2];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Unknown_005bd1a0 {
    uint8_t Unknown00[0xa4];
    Unknown_005bd1a0_Node* Head_a4;
    uint32_t Field_a8;
    uint32_t Field_ac;
    uint32_t Field_b0;
    uint32_t Field_b4;
    uint16_t Field_b8;
    uint8_t Pad_ba[2];
    uint32_t Mode_bc;
    Unknown_005bd1a0_Node* Tail_c0;
};
#pragma pack(pop)

// Returns the current five-dword record at +0xa8 through out; mode 0/1 refreshes it through
// 0x005c8b70 (mode 1 also queues a copy), other modes pop the queued copy. The SEH frame is
// compiler scaffolding with no net effect.
// FUNCTION: GP4 0x005bd1a0
uint32_t __fastcall FUN_005bd1a0(Unknown_005bd1a0* self, void* /*edx*/, uint32_t* out) {
    if (self->Mode_bc == 0 || self->Mode_bc == 1) {
        uint32_t local_20[5];
        uint32_t* row = reinterpret_cast<uint32_t*>(gp4::thiscall_<0x005c8b70, int32_t>(self, local_20));
        uint32_t* dst = &self->Field_a8;
        for (int i = 0; i < 5; ++i) {
            dst[i] = row[i];
        }
        {
            gp4::Regs r = {};
            r.eax = reinterpret_cast<uint32_t>(row);
            r.ecx = reinterpret_cast<uint32_t>(local_20);
            gp4::call_regs(0x005ae990, r);
        }
        if (self->Mode_bc == 1) {
            void* block = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int>(0x14));
            Unknown_005bd1a0_Node* node = nullptr;
            if (block != nullptr) {
                node = reinterpret_cast<Unknown_005bd1a0_Node*>(gp4::thiscall_<0x0050a0a0, uint32_t>(block));
            }
            node->Field04 = self->Field_ac;
            node->Field08 = self->Field_b0;
            node->Field0c = self->Field_b4;
            node->Field10 = self->Field_b8;
            node->Next00 = nullptr;
            if (self->Tail_c0 == nullptr) {
                self->Head_a4 = node;
            } else {
                self->Tail_c0->Next00 = node;
            }
            self->Tail_c0 = node;
        }
    } else {
        Unknown_005bd1a0_Node* node = self->Head_a4;
        if (node == nullptr) {
            self->Field_ac = 0;
        } else {
            uint32_t* dst = &self->Field_a8;
            const uint32_t* src = reinterpret_cast<const uint32_t*>(node);
            for (int i = 0; i < 5; ++i) {
                dst[i] = src[i];
            }
            self->Head_a4 = node->Next00;
            {
                gp4::Regs r = {};
                r.eax = reinterpret_cast<uint32_t>(node->Next00);
                r.ecx = reinterpret_cast<uint32_t>(node);
                gp4::call_regs(0x005ae990, r);
            }
            gp4::cdecl_<0x00446a60, int>(node);
        }
    }
    uint32_t* dst = out;
    const uint32_t* src = &self->Field_a8;
    for (int i = 0; i < 5; ++i) {
        dst[i] = src[i];
    }
    return reinterpret_cast<uint32_t>(out);
}
GP4_IMPL(0x005bd1a0, FUN_005bd1a0, "thiscall(ptr[0x100]:{0:u32{=0}, 4:u32{=0}, 8:i32{=1,2,3}, 0xc:u32, 0x14:i32{=0,1,2}, 0x18:i32[-1..5], 0xa4:nptr[0x20]:bytes, 0xbc:u32{=0,1,2,2,2,2,2,2}, 0xc0:nptr[0x20]:bytes}, ptr[0x20]:bytes) -> i32; emu=skip:win32 WaitForSingleObject+ReleaseMutex")
