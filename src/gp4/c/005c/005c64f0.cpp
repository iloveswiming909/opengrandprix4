#include <gp4/gp4.h>

#pragma pack(push, 1)
struct GraphNode_005c64f0 {
    uint8_t Unknown00[0x3c];
    GraphNode_005c64f0* Next3c;
};
struct GraphWindow_005c64f0 {
    uint8_t Unknown00[0x104];
    GraphNode_005c64f0* Graphs104;
    uint8_t Unknown108[0x2ac - 0x108];
    float ViewRight2ac;
    float ViewLeft2b0;
    float ViewWidth2b4;
    float ViewTop2b8;
    float ViewBottom2bc;
    float ViewHeight2c0;
};
#pragma pack(pop)

// Resets the graph window's view to the whole graph (0..1 in both directions) and rebuilds the grid, the
// markers, the graphs and the linked scroll bars, sliders and values. Callers read edx, which is what the last
// callee leaves, so the callees run on the live register file.
// FUNCTION: GP4 0x005c64f0
void __cdecl FUN_005c64f0(gp4::Regs* r) {
    const uint32_t window = r->ecx;
    GraphWindow_005c64f0* self = reinterpret_cast<GraphWindow_005c64f0*>(window);
    self->ViewRight2ac = 1.0f;
    self->ViewTop2b8 = 1.0f;
    self->ViewLeft2b0 = 0.0f;
    self->ViewBottom2bc = 0.0f;
    self->ViewWidth2b4 = 1.0f;
    self->ViewHeight2c0 = 1.0f;
    gp4::Regs c = *r;
    gp4::call_regs(0x005c6580, c);
    const uint32_t horizontal[1] = {0};
    c.ecx = window;
    gp4::call_regs_stdcall(0x005c69b0, c, horizontal);
    const uint32_t vertical[1] = {1};
    c.ecx = window;
    gp4::call_regs_stdcall(0x005c69b0, c, vertical);
    c.ecx = window;
    gp4::call_regs(0x005c53d0, c);
    for (GraphNode_005c64f0* graph = self->Graphs104; graph != nullptr; graph = graph->Next3c) {
        const uint32_t owner[1] = {window};
        c.ecx = reinterpret_cast<uint32_t>(graph);
        gp4::call_regs_stdcall(0x005c4760, c, owner);
    }
    c.ecx = window;
    gp4::call_regs(0x005c6f50, c);
    c.ecx = window;
    gp4::call_regs(0x005c6030, c);
    c.ecx = window;
    gp4::call_regs(0x005c60a0, c);
    r->edx = c.edx;
}
GP4_IMPL(0x005c64f0, FUN_005c64f0, "regs(ecx:ptr[0x3e0]:layout=graph_005c4d50, edx:u32) -> (edx); cases=160; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off")
