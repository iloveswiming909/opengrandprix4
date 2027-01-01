#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

#pragma pack(push, 1)
struct GraphNode_005c5630 {
    uint8_t Unknown00[0x3c];
    GraphNode_005c5630* Next3c;
};
#pragma pack(pop)

static uint32_t& Bits(float& value) { return reinterpret_cast<uint32_t&>(value); }

// Virtual slot 3 of the graph window (vtable 0x005fa228): sets its size (also as the home size at +0x6c/+0x70
// when setHome's low byte is nonzero), resizes the background image and the frame, and rebuilds the selection
// box, both grid line sets and every graph. The size travels as bits: the original copies the dwords.
// FUNCTION: GP4 0x005c5630
void __fastcall FUN_005c5630(Class_005fa228* self, void* /*edx*/, uint32_t width, uint32_t height, uint32_t setHome) {
    if (static_cast<uint8_t>(setHome) != 0) {
        self->field_54[6] = width;
        self->field_54[7] = height;
    }
    Bits(self->field_8c) = width;
    Bits(self->field_90) = height;
    gp4::thiscall_<0x005cd420, void>(&self->member_128, width, height, 1, 1);
    gp4::thiscall_<0x005bc720, void>(&self->member_260, width, height);
    gp4::thiscall_<0x005c6580, void>(self);
    gp4::thiscall_<0x005c69b0, void>(self, 0);
    gp4::thiscall_<0x005c69b0, void>(self, 1);
    gp4::thiscall_<0x005c5410, void>(self);
    for (GraphNode_005c5630* graph = GP4_FIELD(GraphNode_005c5630*, self, 0x104); graph != nullptr;
         graph = graph->Next3c) {
        gp4::thiscall_<0x005c4760, void>(graph, self);
    }
}
GP4_IMPL(0x005c5630, FUN_005c5630, "thiscall(ptr[0x3e0]:layout=graph_005c4d50, f32{=0.25,0.5,1.0,100.0}, f32{=0.25,0.5,1.0,48.0}, u32{=0,1,0x100,0x37}) -> void; cases=160; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off")
