#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ScriptInstance_004e3760 {
    uint8_t Unknown00[0x10];
    int32_t Field10;
    void* Field14;
    uint8_t Field18;
    uint8_t Unknown19[0x38 - 0x19];
};

struct ScriptPool_004e3760 {
    uint8_t Unknown00[0x2c];
    ScriptInstance_004e3760* Instances2c;
    int32_t Count30;
    uint8_t Unknown34[0x40 - 0x34];
};
#pragma pack(pop)

// Returns the script instance at `index` after initialising it via 0x004e3850, or 0 when initialisation fails.
// FUNCTION: GP4 0x004e3760
int __fastcall FUN_004e3760(ScriptPool_004e3760* self, void* /*edx*/, int param_2, int index,
                            void* param_4, void* param_5, void* param_6, int param_7,
                            int param_8, int param_9, int param_10) {
    (void)param_2;
    ScriptInstance_004e3760* instance = &self->Instances2c[index];
    int result = gp4::stdcall_<0x004e3850, int>(instance, param_4, param_5, param_6, param_7, param_8,
                                                param_9, param_10);
    if (result == 0) {
        return (int)instance;
    }
    return 0;
}
GP4_IMPL(0x004e3760, FUN_004e3760,
         "thiscall(ptr[0x40]:{0x2c:ptr[0x2d8]:{*bytes, 0x10*13/0x38:i32{=-1,0,1,2,3,4}, 0x14*13/0x38:ptr[0xa0]:{*bytes, 0*4/0x24:i32{=0,1,3,5,10}}, 0x18*13/0x38:u8{=0,1}, 0x30*13/0x38:nptr[8]:bytes}, 0x30:i32[8..12]}, i32, i32[0..12], ptr[0x20]:bytes, ptr[0x20]:bytes, ptr[0x20]:bytes, i32[-1..5], i32[-1..5], i32, i32) -> i32")
