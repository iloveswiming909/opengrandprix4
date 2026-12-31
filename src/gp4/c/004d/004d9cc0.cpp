#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct CrewStageStep {  // one animation step of a stage, 0x30 bytes, passed by value
    int32_t Unknown00[9];
    int32_t Duration;
    int32_t EventCount;
    void* Events;
};
struct CrewStage {
    uint8_t Unknown00[0x24];
    CrewStageStep* Steps;
    uint8_t Unknown28[4];
};
struct CrewAnimState {
    uint8_t Active;
    uint8_t Finished;
    uint8_t HasNext;
    uint8_t Stopping;
    int32_t Unknown04;
    float Speed;
    int32_t Step;
    int32_t NextStep;
    int32_t PreviousTime;
    int32_t Time;
    int32_t NextTime;
    int32_t NextPreviousTime;
    int32_t Stage;
    uint8_t Unknown28[0x60];
};
struct CrewAnimOwner {
    uint8_t Unknown00[0x1fc];
    uint8_t* CrewBusy1FC;
};
struct CrewAnimSystem {
    int32_t Unknown00;
    CrewAnimOwner* Owner;
    uint8_t Unknown08[0x28];
    CrewStage* Stages;
    int32_t Unknown34;
    int32_t CrewCount;
    uint8_t Unknown3C[8];
    CrewAnimState* Crews;
};
#pragma pack(pop)

#define g_bCrewSys_TimeWentBackwards GP4_GLOBAL(uint8_t, 0x00a96a8c)
#define DAT_00aa1b56 GP4_GLOBAL(int8_t, 0x00aa1b56)  // > 0: each crew member runs at its own speed

static __forceinline int32_t ScaledTime(int32_t elapsed, float speed) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_i32(elapsed) * gp4::x87::ext_f32(speed));
    gp4::call_regs(0x005daabc, c);  // __ftol
    return (int32_t)c.eax;
}

static __forceinline void RunStepEvents(CrewAnimSystem* self, int crew, CrewStageStep step, int from, int to) {
    gp4::thiscall_<0x004da0e0, void>(self, crew, step, from, to);
}

// Advances every active crew member's animation by the elapsed time, switches to the next step
// when the current one has finished, and runs the events passed on the way.
// FUNCTION: GP4 0x004d9cc0
int __fastcall FUN_004d9cc0(CrewAnimSystem* self, void* /*edx*/, int elapsed) {
    int i = 0;
    for (; i < self->CrewCount; i++) {
        if (!self->Crews[i].Active) continue;

        if (self->Crews[i].Finished) {
            if (self->Crews[i].HasNext) {
                self->Crews[i].Finished = 0;
                self->Crews[i].HasNext = 0;
                self->Crews[i].Step = self->Crews[i].NextStep;
                self->Crews[i].PreviousTime = self->Crews[i].NextPreviousTime;
                self->Crews[i].Time = self->Crews[i].NextTime;
                self->Crews[i].NextPreviousTime = 0;
                self->Crews[i].NextTime = 0;
            } else if (self->Crews[i].Stopping && !self->Owner->CrewBusy1FC[i]) {
                self->Crews[i].Active = 0;
                self->Crews[i].Finished = 1;
                self->Crews[i].HasNext = 0;
                self->Crews[i].Stopping = 0;
                self->Crews[i].Step = -1;
                self->Crews[i].NextStep = -1;
                self->Crews[i].Time = 0;
                self->Crews[i].NextTime = 0;
                self->Crews[i].NextPreviousTime = 0;
                self->Crews[i].PreviousTime = 0;
                self->Crews[i].Unknown04 = 0;
                if (!g_bCrewSys_TimeWentBackwards) {
                    int32_t unused[8];  // event 0x14 carries no data
                    gp4::thiscall_<0x004dc340, void>(self, i, 0x14, (void*)0, unused);
                }
            }
        }

        if (!self->Crews[i].Finished) {
            self->Crews[i].PreviousTime = self->Crews[i].Time;
            self->Crews[i].Time += DAT_00aa1b56 > 0 ? ScaledTime(elapsed, self->Crews[i].Speed) : elapsed;
            if (self->Crews[i].HasNext) {
                self->Crews[i].NextPreviousTime = self->Crews[i].NextTime;
                self->Crews[i].NextTime += DAT_00aa1b56 > 0 ? ScaledTime(elapsed, self->Crews[i].Speed) : elapsed;
            }
        }

        if (!self->Crews[i].Finished) {
            CrewStageStep step = self->Stages[self->Crews[i].Stage].Steps[self->Crews[i].Step];
            RunStepEvents(self, i, step, self->Crews[i].PreviousTime, self->Crews[i].Time);
            if (self->Crews[i].Time > step.Duration) self->Crews[i].Finished = 1;
            if (self->Crews[i].HasNext == 1) {
                RunStepEvents(self, i, self->Stages[self->Crews[i].Stage].Steps[self->Crews[i].NextStep],
                              self->Crews[i].NextPreviousTime, self->Crews[i].NextTime);
            }
        }
    }
    return self->CrewCount;
}
#define EVENTS "ptr[0x60]:{0*4/0x18:i32{=0,5,40,500,2000}, 4*4/0x18:u32{=0,1,1,2}, 8*4/0x18:u32[0..15], 0xc*4/0x18:u32{=0,1}}"
GP4_IMPL(0x004d9cc0, FUN_004d9cc0,
    "thiscall(ptr[0x100]:{4:ptr[0x400]:{*bytes, 0x1fc:ptr[0x40]:u8{=0,0,1}}, "
    "0x30:ptr[0xb0]:{0x24*4/0x2c:ptr[0x90]:{0x24*3/0x30:i32{=10,100,1000,100000}, 0x28*3/0x30:i32[0..4], 0x2c*3/0x30:" EVENTS "}}, "
    "0x38:i32{=0,1,2,3,4,6}, 0x44:ptr[0x330]:{*bytes, 0*6/0x88:u8{=0,1,1,1}, 1*6/0x88:u8{=0,1}, 2*6/0x88:u8{=0,0,1,1,2}, "
    "3*6/0x88:u8{=0,1}, 8*6/0x88:f32{=0.0,0.5,1.0,2.0,-1.5}, 0xc*6/0x88:i32[0..2], 0x10*6/0x88:i32[0..2], "
    "0x14*6/0x88:i32[0..500], 0x18*6/0x88:i32[0..500], 0x1c*6/0x88:i32[0..500], 0x20*6/0x88:i32[0..500], "
    "0x24*6/0x88:i32[0..3], 0x28*6/0x88:u32[0..21]}, 0x48:ptr[0xdc0]:bytes, 0x58:ptr[0x100]:bytes, 0x5c:u8{=0,0,0,1}, "
    "0x60:ptr[0x1000]:bytes, 0x64:u32[0..50], 0x68:u32[0..3]}, i32{=0,1,20,100,1000,-100}) -> i32; "
    "gfields={0x00a95568*9/4:u32, 0x00a96a84:u32, 0x00a9f520:i32[0..39], 0x00a9f524:i32[0..39], 0x00a9f528:u8{=0,1}, "
    "0x007ad8b8:u32{=0,100,1000,65536}, 0x00a96a8c:u8{=0,0,0,1}, 0x00aa1b56:u8{=0,1,0xff}}")
