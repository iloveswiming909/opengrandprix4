#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

using namespace gp4::x87;

// Runs the CRT float-to-int routine 0x005daabc on an extended value kept on the x87 stack.
static inline int32_t FloatToInt(const Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Records of 0x5e4 bytes live in the array at +0x798.
static inline void* Record(Class_005fa7d4* self, int32_t index) {
    return reinterpret_cast<uint8_t*>(GP4_FIELD(uint32_t, self, 0x798)) + index * 0x5e4;
}

static void Deselect(Class_005fa7d4* self, int32_t index) {
    gp4::thiscall_<0x005c8d10, int>(Record(self, index), self->field_74[1]);
    gp4::thiscall_<0x005d27c0, int>(Record(self, GP4_FIELD(int32_t, self, 0x78c)), GP4_FIELD(uint32_t, self, 0x814));
}

// Selects the record under the position y (relative to the widget's top edge and margins), deselecting the previous one.
// FUNCTION: GP4 0x005d3b50
uint8_t __fastcall FUN_005d3b50(Class_005fa7d4* self, void* /*edx*/, int32_t /*unused*/, float y) {
    Ext v = ext_f32(y) - ext_f32(self->field_88);
    if (GP4_FIELD(uint8_t, self, 0x7a9) == 0) v = v - ext_f32(self->field_90);
    else v = v + ext_f32(GP4_FIELD(float, self, 0x790));
    v = v - ext_f32(GP4_FIELD(float, self, 0x7bc));
    int32_t cur = GP4_FIELD(int32_t, self, 0x78c);
    if ((fcom(v, ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x0100) == 0) {
        Ext m = ext_f32(GP4_FIELD(float, self, 0x7bc));
        m = m + m;
        Ext t = ext_f32(GP4_FIELD(float, self, 0x790)) - m;
        if ((fcom(v, t) & 0x4100) != 0) {
            int32_t idx = FloatToInt(v / ext_f32(GP4_FIELD(float, self, 0x7a4)));
            cur = GP4_FIELD(int32_t, self, 0x78c);
            if (idx < GP4_FIELD(int32_t, self, 0x7a0)) {
                if (idx != cur) {
                    if (cur != -1) Deselect(self, cur);
                    GP4_FIELD(int32_t, self, 0x78c) = idx;
                    gp4::thiscall_<0x005c8d10, int>(Record(self, idx), self->field_74[2]);
                    gp4::thiscall_<0x005d27c0, int>(Record(self, idx), GP4_GLOBAL(uint32_t, 0x00b47630));
                }
                return 0;
            }
        }
    }
    if (cur != -1) Deselect(self, cur);
    GP4_FIELD(int32_t, self, 0x78c) = -1;
    return 0;
}
GP4_IMPL(0x005d3b50, FUN_005d3b50, "thiscall(ptr[0x820]:{0x88:f32[-10..10], 0x90:f32[0..10], 0x790:f32[0..5], 0x7a9:u8{=0,1}, 0x7bc:f32[0..1], 0x7a4:f32[0.1..2], 0x7a0:i32[0..4], 0x78c:i32{=-1,0,1,2,3}, 0x798:ptr[0x2000]:{0*4/0x5e4:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x38:u32{=0x005a82a0}}}}, i32, f32[-10..10]) -> u8")
