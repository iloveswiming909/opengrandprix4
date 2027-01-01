#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// One graph of the graph window (0x40 bytes, constructor 0x005c4450).
struct GraphNode_005c44b0 {
    void* Curve00;
    float RangeXHigh04;
    float RangeXLow08;
    float High0c;            // value drawn by the upper marker
    float Low10;             // value drawn by the lower marker
    uint8_t Unknown14[4];
    float Span18;            // High0c - Low10
    float HighPosition1c;    // marker positions as fractions of the window
    float LowPosition20;
    uint8_t Unknown24[0xc];
    const char* Unit30;
    int32_t Decimals34;
};
struct GraphWindow_005c44b0 {
    uint8_t Unknown00[0x7c];
    uint32_t Colour7c;
};
#pragma pack(pop)

#define STR_mph       GP4_ARRAY(const char, 0x009ed770)   // " mph"
#define STR_009ed76c  GP4_ARRAY(const char, 0x009ed76c)
#define STR_009ed768  GP4_ARRAY(const char, 0x009ed768)
#define STR_009ed764  GP4_ARRAY(const char, 0x009ed764)
#define STR_009ed760  GP4_ARRAY(const char, 0x009ed760)

static uint32_t Bits(float value) { return *reinterpret_cast<uint32_t*>(&value); }

static bool SameText(const char* a, const char* b) {
    while (*a == *b) {
        if (*a == 0) return true;
        ++a;
        ++b;
    }
    return false;
}

// The value in the unit shown: speeds are scaled by 0x005fa214 * 0x005fa208, the four other units by 0x005fa210.
// Passed on as bits: an unscaled value is copied, not reloaded.
static uint32_t InUnit(float value, bool isSpeed, bool isOther) {
    using namespace gp4::x87;
    uint32_t shown = Bits(value);
    if (isSpeed) {
        shown = Bits(narrow_f32(ext_f32(*reinterpret_cast<float*>(&shown)) * ext_f32(GP4_GLOBAL(float, 0x005fa214)) *
                                ext_f32(GP4_GLOBAL(float, 0x005fa208))));
    }
    if (isOther) {
        shown = Bits(narrow_f32(ext_f32(*reinterpret_cast<float*>(&shown)) * ext_f32(GP4_GLOBAL(float, 0x005fa210))));
    }
    return shown;
}

// Draws the three value markers of a graph (lowest, highest and the mean between them) in the window:
// 0x005c5100 with masks 0xc, 3 and 6. Callers read edx, which is what the last draw leaves.
// FUNCTION: GP4 0x005c44b0
void __cdecl FUN_005c44b0(gp4::Regs* r, const GraphWindow_005c44b0* window) {
    using namespace gp4::x87;
    GraphNode_005c44b0* self = reinterpret_cast<GraphNode_005c44b0*>(r->ecx);
    void* target = const_cast<GraphWindow_005c44b0*>(window);

    const float lowPosition = self->LowPosition20;
    const char* unit = self->Unit30;
    const float middle = narrow_f32((ext_f32(lowPosition) + ext_f32(self->HighPosition1c)) *
                                    ext_f32(GP4_GLOBAL(float, 0x005fa0cc)));
    self->Span18 = narrow_f32(ext_f32(self->High0c) - ext_f32(self->Low10));
    const uint32_t colour = window->Colour7c;

    const bool isSpeed = SameText(unit, STR_mph);
    const bool isOther = SameText(unit, STR_009ed76c) || SameText(unit, STR_009ed768) ||
                         SameText(unit, STR_009ed764) || SameText(unit, STR_009ed760);

    gp4::thiscall_<0x005c5100, int32_t>(target, InUnit(self->Low10, isSpeed, isOther), self->Decimals34, unit, 0xc,
                                        Bits(lowPosition), colour);
    gp4::thiscall_<0x005c5100, int32_t>(target, InUnit(self->High0c, isSpeed, isOther), self->Decimals34,
                                        self->Unit30, 3, Bits(self->HighPosition1c), colour);
    const float mean = narrow_f32((ext_f32(self->Low10) + ext_f32(self->High0c)) *
                                  ext_f32(GP4_GLOBAL(float, 0x005fa0cc)));
    const uint64_t last = gp4::thiscall_<0x005c5100, uint64_t>(target, InUnit(mean, isSpeed, isOther),
                                                               self->Decimals34, self->Unit30, 6, Bits(middle),
                                                               colour);
    r->edx = static_cast<uint32_t>(last >> 32);
}
GP4_IMPL(0x005c44b0, FUN_005c44b0, "regs(ecx:ptr[0x40]:layout=graphnode_005c4450, arg0:ptr[0x3e0]:layout=graph_005c4d50) -> (edx); pop=4; cases=200; wall=1200; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off")
