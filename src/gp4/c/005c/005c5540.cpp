#include <gp4/gp4.h>
#include <gp4/types/Class_005fa228.h>

struct Drawable_005c5540;
typedef void(__fastcall* Slot_005c5540)(Drawable_005c5540* self, void* /*edx*/);

#pragma pack(push, 1)
struct Drawable_005c5540 { const Slot_005c5540* Vtable00; };
// One grid line: a line buffer and, on vertical lines, its label.
struct GridLine_005c5540 {
    uint8_t Line00[0x2c];
    Drawable_005c5540* Label2c;
    GridLine_005c5540* Next30;
};
struct GraphNode_005c5540 {
    uint8_t Unknown00[0x3c];
    GraphNode_005c5540* Next3c;
};
#pragma pack(pop)

#define DAT_00b4764a GP4_GLOBAL(uint8_t, 0x00b4764a)   // set while controls must not update
#define DAT_00b475c8 GP4_ARRAY(uint8_t, 0x00b475c8)    // view stack

static __forceinline void DrawLines(GridLine_005c5540* line) {
    for (; line != nullptr; line = line->Next30) {
        gp4::thiscall_<0x005bc880, void>(line);
        if (line->Label2c != nullptr) {
            line->Label2c->Vtable00[2](line->Label2c, nullptr);
        }
    }
}

static uint32_t& Bits(float& value) { return reinterpret_cast<uint32_t&>(value); }

// Virtual slot 2 of the graph window (vtable 0x005fa228): updates it (slot 25) unless updates are blocked, then
// draws the background and selection images, both grid line sets with their labels, every graph, the frame and the
// nine value markers. The view pushed for the window rectangle is popped again before anything is drawn in it.
// Spec: 0x00b47650 (the control with the text cursor) is never 0, the id of the markers' own label gadgets: they have no
// font yet, and slot 25 would build a cursor from it.
// FUNCTION: GP4 0x005c5540
void __fastcall FUN_005c5540(Class_005fa228* self, void* /*edx*/) {
    if (DAT_00b4764a == 0) {
        Drawable_005c5540* window = reinterpret_cast<Drawable_005c5540*>(self);
        window->Vtable00[0x64 / 4](window, nullptr);
    }
    gp4::thiscall_<0x005cd4d0, void>(&self->member_128);
    gp4::thiscall_<0x005cd4d0, void>(&self->member_168);
    DrawLines(GP4_FIELD(GridLine_005c5540*, self, 0x28c));
    DrawLines(GP4_FIELD(GridLine_005c5540*, self, 0x290));
    for (GraphNode_005c5540* graph = GP4_FIELD(GraphNode_005c5540*, self, 0x104); graph != nullptr;
         graph = graph->Next3c) {
        gp4::thiscall_<0x005c4710, void>(graph, self);
    }
    gp4::thiscall_<0x005b9ea0, void>(DAT_00b475c8, Bits(self->field_84), Bits(self->field_88),
                                     Bits(self->field_8c), Bits(self->field_90), 0, 0, 0);
    gp4::thiscall_<0x005b9fe0, void>(DAT_00b475c8);
    gp4::thiscall_<0x005bc880, void>(&self->member_260);
    uint8_t* marker = reinterpret_cast<uint8_t*>(self) + 0x2e4;
    int32_t count = 9;
    do {
        gp4::thiscall_<0x005c4900, void>(marker);
        marker += 0xc;
    } while (--count != 0);
}
GP4_IMPL(0x005c5540, FUN_005c5540, "thiscall(ptr[0x3e0]:layout=graph_005c4d50) -> void; cases=160; wall=1800; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+viewstack_00b475c8+menustate_00b3d52c; comfail=off; gfields={0x00b47650:u32{=1,2,3}}")
