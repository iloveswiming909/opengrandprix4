#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005badf0 {
    Node_005badf0* Next00;
    Node_005badf0* Prev04;
    int32_t Index08;
};
struct List_005badf0 {
    Node_005badf0* Head00;
    int32_t Count04;
    Node_005badf0* Slots08[1];
};
#pragma pack(pop)

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

// Loads a node list from a stream (versions 0x404 and later): reads the node count into +4, then
// for each node allocates 0x18 bytes, zero-initialises it (0x005bab70), loads it from the stream
// (0x005bac50), pushes it on the front of the doubly linked list at +0 and files it in the slot table
// at +8 under the index the node itself holds at +8.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nMenuGpm_FileVersion.
// FUNCTION: GP4 0x005badf0
void __fastcall Menu_LoadNodeList(List_005badf0* self, void* /*edx*/, int32_t handle) {
    if (g_nMenuGpm_FileVersion < 0x404) {
        return;
    }
    gp4::cdecl_<0x005c2890, uint32_t>(&self->Count04, 4, 1, handle);
    for (int32_t i = 0; i < self->Count04; i++) {
        Node_005badf0* node;
        int32_t mem = gp4::cdecl_<0x00446a40, int32_t>(0x18);
        if (mem == 0) {
            node = nullptr;
        } else {
            node = reinterpret_cast<Node_005badf0*>(
                gp4::thiscall_<0x005bab70, int32_t>(reinterpret_cast<void*>(mem)));
        }
        gp4::thiscall_<0x005bac50, int32_t>(node, handle);
        node->Next00 = self->Head00;
        if (self->Head00 != nullptr) {
            self->Head00->Prev04 = node;
        }
        self->Head00 = node;
        self->Slots08[node->Index08] = node;
    }
}
GP4_IMPL(0x005badf0, Menu_LoadNodeList, "thiscall(ptr[0x100]:{0:u32{=0}, 8*4/4:u32{=0}}, i32[0..7]) -> void; gfields={0x00b2ec24:i32{=0x403,0x404,0x500}, 0x00b47670*32/4:ptr[0x100]:i32{=0,1,2,3,0x5ea}, 0x00b476b0*32/4:i32{=4,5,8,16,40}, 0x00b476d0*32/4:i32{=0,1,2,3}, 0x00b4771b*8/1:u8{=0,0,1}}")
