#include <gp4/gp4.h>

#pragma pack(push, 1)
struct WeatherStateRecord {
    int32_t State;
    int32_t Id;
    int32_t NextState;
};
struct WeatherFSMState {
    int32_t CurrentState;
    uint8_t Gap04[4];
    int32_t States;
    int32_t StatesEnd;
    uint8_t Gap10[4];
    uint8_t Flag14;
};
#pragma pack(pop)

typedef void (__stdcall *OutputDebugStringA_t)(const char*);

// FUNCTION: GP4 0x004c7b50
int32_t __fastcall WeatherFSM_StateTransition(WeatherFSMState* self, void* /*edx*/, int32_t target)
{
    self->Flag14 = 1;
    const int32_t base = self->States;
    const int32_t end = self->StatesEnd;
    const WeatherStateRecord* records = reinterpret_cast<const WeatherStateRecord*>(base);

    if (self->CurrentState == 0xc) {
        const int32_t count = (end - base) / 12;
        for (int32_t index = 0; index < count; ++index) {
            const WeatherStateRecord& rec = records[index];
            if (rec.Id == target && rec.State == 0xd) {
                const int32_t next = rec.NextState;
                self->CurrentState = next;
                return next;
            }
        }
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x006600c0));
        return 0;
    }

    const int32_t count = (end - base) / 12;
    int32_t fallback = -1;
    for (int32_t index = 0; index < count; ++index) {
        const WeatherStateRecord& rec = records[index];
        if (rec.Id == target) {
            if (rec.State == 0xd) {
                fallback = index;
            }
            if (rec.State == self->CurrentState) {
                const int32_t next = rec.NextState;
                self->CurrentState = next;
                return next;
            }
        }
    }

    const int32_t current = self->CurrentState;
    if (fallback == -1 || current == fallback) {
        self->Flag14 = 0;
        return current;
    }
    const int32_t next = records[fallback].NextState;
    self->CurrentState = next;
    return next;
}
GP4_IMPL(0x004c7b50, WeatherFSM_StateTransition, "thiscall(ptr[0x20]:{0:i32{=0xc,0,1}, 8:u32{=0x00b31000}, 0xc:u32{=0x00b31024}, 0x14:u8[0..1]}, i32[0..3]) -> i32; gfields={0x00b31000:i32{=0xd,0,1,2}, 0x00b31004:i32[0..3], 0x00b31008:i32[0..3], 0x00b3100c:i32{=0xd,0,1,2}, 0x00b31010:i32[0..3], 0x00b31014:i32[0..3], 0x00b31018:i32{=0xd,0,1,2}, 0x00b3101c:i32[0..3], 0x00b31020:i32[0..3]}")
