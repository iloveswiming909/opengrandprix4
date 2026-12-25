#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Mat_00457be0 { uint32_t m[16]; };
struct Node_00457be0 {
    float Pos[3];
    Mat_00457be0 Local;    // +0x0c
    Mat_00457be0 World;    // +0x4c
    uint8_t Unknown8c[4];
    uint8_t Translate;     // +0x90
    uint8_t Done;          // +0x91
    uint8_t Unknown92[2];
};
struct Type_00457be0 { uint32_t Flags; uint8_t Unknown04[0x10]; };
struct Entry_00457be0 {
    uint8_t Unknown00[8];
    Type_00457be0** Types;  // +0x08
    int32_t Type;           // +0x0c
    uint8_t Unknown10[0x24];
};
struct Link_00457be0 { int32_t Parent; int32_t Child; int32_t Sibling; };
struct Slot_00457be0 { uint8_t Unknown00[0x38]; uint8_t Valid; uint8_t Unknown39[3]; };
struct Unknown_00457be0 {
    uint8_t Unknown00[0x1b0];
    int32_t Count1b0;
    Entry_00457be0* Entries1b4;
    uint8_t Unknown1b8[4];
    Slot_00457be0* Slots1bc;
    Node_00457be0* Nodes1c0;
    Link_00457be0* Links1c4;
};
#pragma pack(pop)

// Recomputes the world matrix of node `index` from its parent, then does the same for its children.
// FUNCTION: GP4 0x00457be0
void __fastcall FUN_00457be0(Unknown_00457be0* self, void* /*edx*/, int32_t index, int32_t force) {
    Mat_00457be0 translation;
    if (self->Entries1b4 == nullptr) return;
    if (index < 0) return;
    if (index >= self->Count1b0) return;
    if (self->Nodes1c0[index].Done == 0 || (uint8_t)force != 0) {
        int32_t parent = self->Links1c4[index].Parent;
        if (parent == -1) {
            Entry_00457be0* entry = &self->Entries1b4[index];
            if (((*entry->Types)[entry->Type].Flags >> 1) & 1) {
                self->Nodes1c0[index].Translate = 1;
            } else {
                self->Nodes1c0[index].Translate = 0;
            }
            Node_00457be0* node = &self->Nodes1c0[index];
            if (node->Translate != 0) {
                gp4::stdcall_<0x0055ccbb, void>(&translation, node->Pos[0], node->Pos[1], node->Pos[2]);
                gp4::stdcall_<0x0055c3ee, void>(&self->Nodes1c0[index].World, &translation,
                                                &self->Nodes1c0[index].Local);
            } else {
                node->World = node->Local;
            }
        } else {
            if (self->Nodes1c0[parent].Translate != 0 ||
                (((*self->Entries1b4[index].Types)[self->Entries1b4[index].Type].Flags >> 1) & 1)) {
                self->Nodes1c0[index].Translate = 1;
            } else {
                self->Nodes1c0[index].Translate = 0;
            }
            Entry_00457be0* entry = &self->Entries1b4[index];
            if ((*entry->Types)[entry->Type].Flags & 1) {
                self->Nodes1c0[index].World = self->Nodes1c0[self->Links1c4[index].Parent].World;
            } else if (((*entry->Types)[entry->Type].Flags >> 1) & 1) {
                gp4::stdcall_<0x0055ccbb, void>(&translation, self->Nodes1c0[index].Pos[0],
                                                self->Nodes1c0[index].Pos[1], self->Nodes1c0[index].Pos[2]);
                gp4::stdcall_<0x0055c3ee, void>(&translation, &translation, &self->Nodes1c0[index].Local);
                gp4::stdcall_<0x0055c3ee, void>(&self->Nodes1c0[index].World, &translation,
                                                &self->Nodes1c0[self->Links1c4[index].Parent].World);
            } else {
                gp4::stdcall_<0x0055c3ee, void>(&self->Nodes1c0[index].World, &self->Nodes1c0[index].Local,
                                                &self->Nodes1c0[self->Links1c4[index].Parent].World);
            }
        }
        *(uint8_t*)&force = 1;
        self->Nodes1c0[index].Done = 1;
        self->Slots1bc[index].Valid = 0;
    }
    for (int32_t child = self->Links1c4[index].Child; child != -1; child = self->Links1c4[child].Sibling) {
        gp4::thiscall_<0x00457be0, void>(self, child, force);
    }
}
GP4_IMPL(0x00457be0, FUN_00457be0, "thiscall(ptr[0x1c8]:{0x1b0:u32{=0,2,4,4,4}, 0x1b4:nptr[0xd0]:{0x8*4/0x34:ptr[0x10]:{0:ptr[0x60]:bytes}, 0xc*4/0x34:i32[0..3]}, 0x1bc:ptr[0xf0]:bytes, 0x1c0:ptr[0x250]:{0*148/4:f32, 0x90*4/0x94:u8{=0,1}, 0x91*4/0x94:u8{=0,1}}, 0x1c4:ptr[0x30]:{0:i32{=-1,-1,1,2,3}, 4:i32{=-1,1}, 8:i32{=-1}, 0xc:i32{=-1,0,0,2,3}, 0x10:i32{=-1,2}, 0x14:i32{=-1,3}, 0x18:i32{=-1,0,1,3}, 0x1c:i32{=-1,3}, 0x20:i32{=-1,3}, 0x24:i32{=-1,0,1,2}, 0x28:i32{=-1}, 0x2c:i32{=-1}}}, i32{=-1,0,0,1,1,2,3,4}, i32{=0,1,0x100,0x101}) -> void")
