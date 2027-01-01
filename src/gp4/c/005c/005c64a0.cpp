#include <gp4/gp4.h>

#pragma pack(push, 1)
struct GraphNode_005c64a0 {
    uint8_t Unknown00[0x3c];
    GraphNode_005c64a0* Next3c;
};
struct GraphWindow_005c64a0 {
    uint8_t Unknown00[0x104];
    GraphNode_005c64a0* Graphs104;
};
#pragma pack(pop)

// Rebuilds the graph window after its view moved: both grid line sets, the markers, every graph of the list at
// +0x104, the selection box and the linked values.
// FUNCTION: GP4 0x005c64a0
void __fastcall FUN_005c64a0(GraphWindow_005c64a0* self, void* /*edx*/) {
    gp4::thiscall_<0x005c69b0, void>(self, 0);
    gp4::thiscall_<0x005c69b0, void>(self, 1);
    gp4::thiscall_<0x005c53d0, void>(self);
    for (GraphNode_005c64a0* graph = self->Graphs104; graph != nullptr; graph = graph->Next3c) {
        gp4::thiscall_<0x005c4760, void>(graph, self);
    }
    gp4::thiscall_<0x005c6580, void>(self);
    gp4::thiscall_<0x005c60a0, void>(self);
}
GP4_IMPL(0x005c64a0, FUN_005c64a0, "thiscall(ptr[0x3e0]:layout=graph_005c4d50) -> void; cases=160; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off")
