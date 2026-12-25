#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_004aee80 {  // 0x94 bytes
    uint8_t Unknown00[0xc];
    uint32_t Matrix0c[16];
    uint32_t Own4c[16];
    uint32_t* Active8c;
    uint8_t Unknown90[4];
};

struct Flags_004aee80 {  // 0x14 bytes
    uint32_t Flags00;
    uint8_t Unknown04[0x10];
};

struct Block_004aee80 {
    Flags_004aee80* Flags00;
    uint8_t Unknown04[4];
    Node_004aee80* Nodes08;
};

struct Record_004aee80 {  // 0x34 bytes
    uint8_t Unknown00[8];
    Block_004aee80* Block08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};

struct Mesh_004aee80 {
    void** Vtable00;
    uint8_t Unknown04[0x1ac];
    uint32_t Count1b0;
    Record_004aee80* Records1b4;
    uint8_t Unknown1b8[0x40];
    uint8_t Single1f8;
    uint8_t Unknown1f9[3];
    int32_t Current1fc;
};

struct Item_004aee80 {  // 0xc bytes
    int32_t Matrix00;
    int32_t Id04;
    int32_t Unknown08;
};

struct Unknown_004aee80 {
    uint8_t Unknown00[4];
    Mesh_004aee80* Mesh04;
    void* Transform08;
    uint8_t Single0c;
    uint8_t Unknown0d[3];
    int32_t Ready10;
    uint8_t Unknown14[4];
    uint8_t* Matrices18;  // 0x40-byte matrices
    uint8_t Unknown1c[8];
    Item_004aee80* Items24;
    uint32_t Count28;
};
#pragma pack(pop)

typedef void(__fastcall* Draw_004aee80_t)(Mesh_004aee80* mesh, void* edx, int32_t id, void* transform,
                                          int32_t flag);

// FUNCTION: GP4 0x004aee80
void __fastcall FUN_004aee80(Unknown_004aee80* self)
{
    if (self->Ready10 == 0) {
        return;
    }
    if (self->Single0c != 0) {
        if (self->Count28 != 0) {
            gp4::thiscall_<0x00457300, void>(self->Mesh04, -1);
            const uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(4);
            gp4::thiscall_<0x00457260, void>(self->Mesh04, shader, -1, 0);
            Mesh_004aee80* mesh = self->Mesh04;
            Record_004aee80* record = &mesh->Records1b4[mesh->Current1fc];
            struct Matrix {
                uint32_t m[16];
            };
            Matrix saved = *reinterpret_cast<Matrix*>(record->Block08->Nodes08[record->Index0c].Matrix0c);
            gp4::thiscall_<0x004578c0, void>(mesh, self->Matrices18, -1);
            reinterpret_cast<Draw_004aee80_t>(self->Mesh04->Vtable00[4])(self->Mesh04, nullptr,
                                                                        reinterpret_cast<int32_t>(self->Transform08), 0, 0);
            gp4::thiscall_<0x004578c0, void>(self->Mesh04, &saved, -1);
            gp4::thiscall_<0x00457410, void>(self->Mesh04, -1);
        }
        return;
    }

    Mesh_004aee80* mesh = self->Mesh04;
    const uint8_t single = mesh->Single1f8;
    mesh->Single1f8 = 0;
    if (mesh->Records1b4 != nullptr) {
        for (uint32_t i = 0; i < mesh->Count1b0; i++) {
            Record_004aee80* record = &mesh->Records1b4[i];
            uint32_t* own = record->Block08->Nodes08[record->Index0c].Own4c;
            record->Block08->Nodes08[record->Index0c].Active8c = own;
        }
        Record_004aee80* current = &mesh->Records1b4[mesh->Current1fc];
        current->Block08->Flags00[current->Index0c].Flags00 &= 0xfffffffe;
    }

    for (uint32_t n = 0; n < self->Count28; n++) {
        const int32_t id = self->Items24[n].Id04;
        gp4::thiscall_<0x00457300, void>(self->Mesh04, id);
        const uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(4);
        gp4::thiscall_<0x00457260, void>(self->Mesh04, shader, id, 0);
        reinterpret_cast<Draw_004aee80_t>(self->Mesh04->Vtable00[4])(
            self->Mesh04, nullptr, id, self->Matrices18 + (self->Items24[n].Matrix00 << 6), 0);
        gp4::thiscall_<0x00457410, void>(self->Mesh04, id);
    }

    mesh = self->Mesh04;
    mesh->Single1f8 = single;
    if (mesh->Records1b4 != nullptr) {
        for (uint32_t i = 0; i < mesh->Count1b0; i++) {
            Record_004aee80* record;
            uint32_t* own;
            if (single != 0) {
                Record_004aee80* current = &mesh->Records1b4[mesh->Current1fc];
                own = current->Block08->Nodes08[current->Index0c].Own4c;
                record = &mesh->Records1b4[i];
            } else {
                record = &mesh->Records1b4[i];
                own = record->Block08->Nodes08[record->Index0c].Own4c;
            }
            record->Block08->Nodes08[record->Index0c].Active8c = own;
        }
        Record_004aee80* current = &mesh->Records1b4[mesh->Current1fc];
        uint32_t* flags = &current->Block08->Flags00[current->Index0c].Flags00;
        if (single != 0) {
            *flags |= 1;
        } else {
            *flags &= 0xfffffffe;
        }
    }
}
GP4_IMPL(0x004aee80, FUN_004aee80,
         "thiscall(ptr[0x30]:{4:ptr[0x200]:{0:ptr[0x18]:{0x10:u32{=0x005a8350}}, 0x1b0:u32[1..3], 0x1b4:ptr[0xa0]:{8*3/0x34:ptr[0x20]:{0:ptr[0x100]:bytes, 4:ptr[0x400]:bytes, 8:ptr[0x400]:bytes, 0x14:ptr[0x100]:bytes, 0x18:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..2]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}, 8:ptr[0x40]:bytes, 0xc:u8{=0,1}, 0x10:u32{=0,1,1,1}, 0x18:ptr[0x100]:bytes, 0x24:ptr[0x30]:{0*3/0xc:i32[0..3], 4*3/0xc:i32{=-1,0,1,2}}, 0x28:u32[0..3]}) -> void")
