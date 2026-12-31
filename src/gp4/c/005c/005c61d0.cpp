#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct GraphNode_005c61d0 {
    uint8_t Unknown00[0x3c];
    GraphNode_005c61d0* Next3c;
};
struct GraphWindow_005c61d0 {
    uint8_t Unknown00[0x104];
    GraphNode_005c61d0* Graphs104;
    uint8_t Unknown108[0x2ac - 0x108];
    float ViewRight2ac;
    float ViewLeft2b0;
    float ViewWidth2b4;
    float ViewTop2b8;
    float ViewBottom2bc;
    float ViewHeight2c0;
    float SelectRight2c4;
    float SelectLeft2c8;
    float SelectTop2cc;
    float SelectBottom2d0;
    float LimitRight2d4;
    float LimitLeft2d8;
    float LimitTop2dc;
    float LimitBottom2e0;
};
#pragma pack(pop)

#define DAT_005fa2b8 GP4_GLOBAL(double, 0x005fa2b8)   // smallest selection height
#define DAT_005fa2c0 GP4_GLOBAL(double, 0x005fa2c0)   // smallest selection width
#define DAT_005fa2c8 GP4_GLOBAL(double, 0x005fa2c8)   // below this width the selection is ignored

static uint32_t& Bits(float& value) { return reinterpret_cast<uint32_t&>(value); }

static bool Less(const gp4::x87::Ext& a, const gp4::x87::Ext& b) { return (gp4::x87::fcom(a, b) & 0x100) != 0; }
static bool Greater(const gp4::x87::Ext& a, const gp4::x87::Ext& b) { return (gp4::x87::fcom(a, b) & 0x4100) == 0; }

// Zooms the graph window to the selected rectangle: the selection (widened to the smallest size) becomes the
// view, is clamped to its limits, and the grid, the markers, the graphs and the linked scroll bars and values
// are rebuilt. refreshSliders (a byte) also updates the two zoom sliders. Callers read edx, which is what the
// last callee leaves, so the callees run on the live register file.
// FUNCTION: GP4 0x005c61d0
void __cdecl FUN_005c61d0(gp4::Regs* r, uint32_t refreshSliders) {
    using namespace gp4::x87;
    GraphWindow_005c61d0* self = reinterpret_cast<GraphWindow_005c61d0*>(r->ecx);
    const Ext width = ext_f32(self->SelectRight2c4) - ext_f32(self->SelectLeft2c8);
    if (Less(width, ext(DAT_005fa2c8))) return;
    if (Less(width, ext(DAT_005fa2c0))) {
        self->SelectRight2c4 = narrow_f32(ext_f32(self->SelectLeft2c8) + ext(DAT_005fa2c0));
    }
    if (Less(ext_f32(self->SelectTop2cc) - ext_f32(self->SelectBottom2d0), ext(DAT_005fa2b8))) {
        self->SelectTop2cc = narrow_f32(ext_f32(self->SelectBottom2d0) + ext(DAT_005fa2b8));
    }
    const float right = self->SelectRight2c4;
    const float left = self->SelectLeft2c8;
    const float top = self->SelectTop2cc;
    const float bottom = self->SelectBottom2d0;
    self->ViewRight2ac = right;
    self->ViewLeft2b0 = left;
    self->ViewWidth2b4 = narrow_f32(ext_f32(right) - ext_f32(left));
    self->ViewTop2b8 = top;
    self->ViewBottom2bc = bottom;
    self->ViewHeight2c0 = narrow_f32(ext_f32(top) - ext_f32(bottom));
    if (Less(ext_f32(bottom), ext_f32(self->LimitBottom2e0))) Bits(self->SelectBottom2d0) = Bits(self->LimitBottom2e0);
    if (Greater(ext_f32(top), ext_f32(self->LimitTop2dc))) Bits(self->SelectTop2cc) = Bits(self->LimitTop2dc);
    if (Less(ext_f32(left), ext_f32(self->LimitLeft2d8))) Bits(self->SelectLeft2c8) = Bits(self->LimitLeft2d8);
    if (Greater(ext_f32(right), ext_f32(self->LimitRight2d4))) Bits(self->SelectRight2c4) = Bits(self->LimitRight2d4);

    const uint32_t window = r->ecx;
    gp4::Regs c = *r;
    gp4::call_regs(0x005c6580, c);
    {
        const uint32_t horizontal[1] = {0};
        c.ecx = window;
        gp4::call_regs_stdcall(0x005c69b0, c, horizontal);
        const uint32_t vertical[1] = {1};
        c.ecx = window;
        gp4::call_regs_stdcall(0x005c69b0, c, vertical);
    }
    c.ecx = window;
    gp4::call_regs(0x005c53d0, c);
    for (GraphNode_005c61d0* graph = self->Graphs104; graph != nullptr; graph = graph->Next3c) {
        const uint32_t owner[1] = {window};
        c.ecx = reinterpret_cast<uint32_t>(graph);
        gp4::call_regs_stdcall(0x005c4760, c, owner);
    }
    c.ecx = window;
    gp4::call_regs(0x005c6f50, c);
    if (static_cast<uint8_t>(refreshSliders) != 0) {
        c.ecx = window;
        gp4::call_regs(0x005c6030, c);
    }
    c.ecx = window;
    gp4::call_regs(0x005c60a0, c);
    r->edx = c.edx;
}
GP4_IMPL(0x005c61d0, FUN_005c61d0, "regs(ecx:ptr[0x3e0]:layout=graph_005c4d50, edx:u32, arg0:u32{=0,1,1,0x100,0x55}) -> (edx); pop=4; cases=200; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off")
