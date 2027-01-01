#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct GraphNode_005c6d90 {
    uint8_t Unknown00[0x38];
    int32_t Index38;
    GraphNode_005c6d90* Next3c;
};
struct GraphWindow_005c6d90 {
    uint8_t Unknown00[0x90];
    float Height90;
    uint8_t Unknown94[0x104 - 0x94];
    GraphNode_005c6d90* Graphs104;
    uint8_t Unknown108[0x120 - 0x108];
    const char* Unit120;
    int32_t Decimals124;
    uint8_t Unknown128[0x294 - 0x128];
    uint32_t RangeRight294;
    uint32_t RangeLeft298;
    uint32_t RangeTop29c;
    uint32_t RangeBottom2a0;
    uint8_t Unknown2a4[0x374 - 0x2a4];
    int32_t GraphCount374;
};
#pragma pack(pop)

// Adds a graph to the graph window: allocates a node with the window's ranges and the two marker positions,
// builds its curve from the value table (xValues may be null: evenly spaced over span), draws it, links it at the
// head of the list and draws its value markers. With xValues the span is the window's right range.
// FUNCTION: GP4 0x005c6d90
void __fastcall FUN_005c6d90(GraphWindow_005c6d90* self, void* /*edx*/, uint32_t colour, const float* xValues,
                             const float* yValues, int32_t count, uint32_t span, const int32_t* labels,
                             uint32_t highPosition, uint32_t lowPosition) {
    using namespace gp4::x87;
    const float margin = narrow_f32(ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc)) * ext_f32(self->Height90) *
                                    ext_f32(GP4_GLOBAL(float, 0x005fa2e8)));
    void* memory = gp4::cdecl_<0x00446a40, void*>(0x40);
    if (memory == nullptr) return;
    GraphNode_005c6d90* graph = gp4::thiscall_<0x005c4450, GraphNode_005c6d90*>(
        memory, self->RangeLeft298, self->RangeRight294, self->RangeBottom2a0, self->RangeTop29c, highPosition,
        lowPosition);
    if (graph == nullptr) return;
    if (xValues != nullptr) {
        gp4::thiscall_<0x005c47f0, void>(graph, colour, xValues, yValues, count, self->RangeRight294, labels,
                                         self->Decimals124, self->Unit120, margin);
    } else {
        gp4::thiscall_<0x005c47f0, void>(graph, colour, static_cast<const float*>(nullptr), yValues, count, span,
                                         labels, self->Decimals124, self->Unit120, margin);
    }
    gp4::thiscall_<0x005c4760, void>(graph, self);
    graph->Next3c = self->Graphs104;
    graph->Index38 = self->GraphCount374;
    self->GraphCount374 = self->GraphCount374 + 1;
    gp4::thiscall_<0x005c44b0, void>(graph, self);
    self->Graphs104 = graph;
}
GP4_IMPL(0x005c6d90, FUN_005c6d90, "thiscall(ptr[0x3e0]:layout=graph_005c4d50, u32, nptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, ptr[0x40]:f32{=0.5,1.0,2.0,3.0,-1.5,10.0}, i32[0..6], f32{=1.0,2.5,7.0}, nptr[0x10]:{0:u32[0..5],4:u32[0..5],8:u32[0..5],12:u32{=0}}, f32{=0.0,0.1,0.5,0.9,1.0}, f32{=0.0,0.25,0.6,1.0}) -> void; cases=160; wall=1800; allocfail=@1; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off")
