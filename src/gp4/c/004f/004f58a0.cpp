#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TweenSysEvent {                  // entry of the 40-slot event ring
    int32_t Type;                       // 0x00
    int32_t Group;                      // 0x04, index of the figure group
    int32_t Car;                        // 0x08
    int32_t Unknown0c;
    int32_t Unknown10;
    float Params[8];                    // 0x14, handed to the script instance
};

struct EventStage_004f58a0 {            // built by the event-script parser 0x004f4180
    int32_t MessageCount;               // 0x00
    int32_t Script;                     // 0x04
    int32_t* MessageTypes;              // 0x08
    int32_t* MessageStages;             // 0x0c, stage entered on the message
};

struct EventTree_004f58a0 {
    int32_t StageCount;
    EventStage_004f58a0* Stages;
};

struct ScriptStep_004f58a0 {
    uint8_t Unknown00[0x28];
    uint32_t Value28[2];                // 0x28
    uint8_t Unknown30[8];
    uint32_t Value38[2];                // 0x38
    uint8_t Unknown40[0x10];
};

struct Script_004f58a0 {
    int32_t StepCount;                  // 0x00
    ScriptStep_004f58a0* Steps;         // 0x04
};

struct Current_004f58a0 {               // what a figure is playing
    int32_t Script;                     // 0x00
    int32_t Stage;                      // 0x04
    int32_t Event;                      // 0x08
    uint8_t Done;                       // 0x0c
    uint8_t Unknown0d[0xf];
    Script_004f58a0* Playing;           // 0x1c
};

struct Pending_004f58a0 {               // what a figure plays next
    int32_t Script;                     // 0x00
    int32_t Stage;                      // 0x04
    int32_t Event;                      // 0x08
    uint8_t Ready;                      // 0x0c
    uint8_t Instanced;                  // 0x0d
    uint8_t Unknown0e[2];
    int32_t Instance;                   // 0x10, slot in the script pool
    uint8_t* Record;                    // 0x14
};

struct Unknown_004f58a0 {
    uint8_t Unknown000[0x14];
    int32_t* FigureCounts;              // 0x14, per group
    int32_t* FirstFigures;              // 0x18, per group
    uint8_t Unknown01c[0x14];
    int32_t GroupCount;                 // 0x30
    uint8_t Unknown034[0x14f];
    uint8_t Mirrored183;                // 0x183, reverses the order of the car's four flags
    uint8_t Unknown184[0x10];
    void* ScriptPool;                   // 0x194
    uint8_t Unknown198[0x64];
    uint8_t* GroupActive;               // 0x1fc
    uint8_t Unknown200[0xc];
    uint8_t* FigureActive;              // 0x20c
    uint8_t Unknown210[0x14];
    int32_t ActiveGroups;               // 0x224
    uint8_t Unknown228[0x428];
    Current_004f58a0* Current;          // 0x650, per figure
    Pending_004f58a0* Pending;          // 0x654, per figure
    int32_t* ActiveFigures;             // 0x658, per group
    int32_t* TreeIndices;               // 0x65c, per figure
    int32_t* LastEvents;                // 0x660, per figure
    uint8_t* Flags664;                  // 0x664, per figure
    int32_t PendingCount;               // 0x668
};
#pragma pack(pop)
static_assert(sizeof(TweenSysEvent) == 0x34, "layout");
static_assert(sizeof(ScriptStep_004f58a0) == 0x50, "layout");
static_assert(sizeof(Current_004f58a0) == 0x20, "layout");
static_assert(sizeof(Pending_004f58a0) == 0x18, "layout");
static_assert(sizeof(Unknown_004f58a0) == 0x66c, "layout");

#define EventTrees GP4_ARRAY(EventTree_004f58a0, 0x00a9ec60)
#define EventQueue GP4_ARRAY(TweenSysEvent, 0x00a9ed00)
#define EventRead GP4_GLOBAL(int32_t, 0x00a9f520)
#define EventWrite GP4_GLOBAL(int32_t, 0x00a9f524)
#define DAT_00a539c0 GP4_GLOBAL(uint8_t*, 0x00a539c0)
#define g_nCrewSys_NumPitCrews GP4_GLOBAL(int32_t, 0x00aa1b20)
#define DAT_00aa1b30 GP4_GLOBAL(int32_t, 0x00aa1b30)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Moves the figure to the stage its current stage names for this message.
static __forceinline void EnterStage(Unknown_004f58a0* self, const EventStage_004f58a0* stages, int32_t figure,
                                     int32_t message, int32_t event) {
    self->Pending[figure].Event = event;
    self->Pending[figure].Stage = stages[self->Current[figure].Stage].MessageStages[message];
    self->Pending[figure].Script = stages[self->Pending[figure].Stage].Script;
    self->Pending[figure].Ready = 1;
}

// Gives the pending script an instance of its own when it needs one; Instanced tells the caller to fill it.
static __forceinline void AcquireScript(Unknown_004f58a0* self, int32_t figure) {
    self->Pending[figure].Record = gp4::thiscall_<0x004e38d0, uint8_t*>(
        self->ScriptPool, self->Pending[figure].Script, &self->Pending[figure].Instance);
    self->Pending[figure].Instanced = self->Pending[figure].Record[0x34];
}

static __forceinline void ActivateFigure(Unknown_004f58a0* self, int32_t group, int32_t figure) {
    self->FigureActive[figure] = 1;
    self->ActiveFigures[group]++;
    if (self->GroupActive[group] == 0) {
        self->ActiveGroups++;
        self->GroupActive[group] = 1;
    }
}

// Drains the event ring: every figure of the event's group whose current stage lists the event gets its next stage
// and script. Event 3 becomes 0x4b..0x4e for the crew members 2, 3, 8 and 9 whose bit in the car's flags is clear.
// FUNCTION: GP4 0x004f58a0
void __fastcall FUN_004f58a0(Unknown_004f58a0* self) {
    uint32_t last38[2] = {0, 0};        // both pairs keep the values of the last playing script read
    uint32_t last28[2] = {0, 0};

    while (EventRead != EventWrite) {
        TweenSysEvent* entry = &EventQueue[EventRead];
        const int32_t group = entry->Group;
        int32_t figure = self->FirstFigures[group];
        if (group < self->GroupCount) {
            for (int32_t n = 0; n < self->FigureCounts[group]; n++, figure++) {
                const EventStage_004f58a0* stages = EventTrees[self->TreeIndices[figure]].Stages;
                int32_t event = entry->Type;
                if (event == 3 && figure < g_nCrewSys_NumPitCrews * DAT_00aa1b30) {
                    const int32_t member = figure % DAT_00aa1b30 - 2;
                    const int32_t car = entry->Car;
#define CAR_FLAGS (*(uint8_t**)(DAT_00a539c0 + 0x48))[car * 0xa0 + 3]
                    if (self->Mirrored183 != 0) {
                        switch (member) {
                        case 0: if ((CAR_FLAGS & 8) == 0) event = 0x4b; break;
                        case 1: if ((CAR_FLAGS & 4) == 0) event = 0x4c; break;
                        case 6: if ((CAR_FLAGS & 2) == 0) event = 0x4d; break;
                        case 7: if ((CAR_FLAGS & 1) == 0) event = 0x4e; break;
                        }
                    } else {
                        switch (member) {
                        case 0: if ((CAR_FLAGS & 1) == 0) event = 0x4b; break;
                        case 1: if ((CAR_FLAGS & 2) == 0) event = 0x4c; break;
                        case 6: if ((CAR_FLAGS & 4) == 0) event = 0x4d; break;
                        case 7: if ((CAR_FLAGS & 8) == 0) event = 0x4e; break;
                        }
                    }
#undef CAR_FLAGS
                }

                for (int32_t m = 0; m < stages[self->Current[figure].Stage].MessageCount; m++) {
                    if (stages[self->Current[figure].Stage].MessageTypes[m] != event) {
                        continue;
                    }
                    switch (event) {
                    case 0x08:          // back to the first stage
                        self->Pending[figure].Script = 0;
                        self->Pending[figure].Stage = 0;
                        self->Pending[figure].Event = self->LastEvents[figure];
                        self->Pending[figure].Ready = 1;
                        break;

                    case 0x00:
                    case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a:
                    case 0x1f:
                    case 0x2b: case 0x2c: case 0x2d: case 0x2e:
                    case 0x34:
                    case 0x3d:
                        ActivateFigure(self, group, figure);
                        EnterStage(self, stages, figure, m, 0);
                        self->Current[figure].Done = 1;
                        self->LastEvents[figure] = event;
                        break;

                    case 0x0d:
                    case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25:
                    case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
                        EnterStage(self, stages, figure, m, event);
                        AcquireScript(self, figure);
                        if (self->Pending[figure].Instanced == 1) {
                            gp4::thiscall_<0x004e3760, int>(self->ScriptPool, group, self->Pending[figure].Instance,
                                                            entry->Params, last28[0], last28[1], last38[0], last38[1], 0, 0);
                        }
                        ActivateFigure(self, group, figure);
                        break;

                    case 0x0e: case 0x0f:
                    case 0x11:
                    case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
                    case 0x33:
                    case 0x36: case 0x37: case 0x38:
                    case 0x47: case 0x48: case 0x49: case 0x4a:
                        EnterStage(self, stages, figure, m, event);
                        AcquireScript(self, figure);
                        if (self->Pending[figure].Instanced == 1) {
                            gp4::thiscall_<0x004e3760, int>(self->ScriptPool, group, self->Pending[figure].Instance,
                                                            entry->Params, last28[0], last28[1], last38[0], last38[1], 0, 0);
                        }
                        if (event == 0x0e) {
                            self->Current[figure].Done = 1;
                            self->Flags664[figure] = 0;
                        } else {
                            if (event == 0x0f || event == 0x27 || event == 0x28 || event == 0x38) {
                                self->Current[figure].Done = 1;
                            }
                            if (event == 0x11) {
                                self->Flags664[figure] = 0;
                            }
                        }
                        break;

                    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07:
                    case 0x09: case 0x0a: case 0x0b: case 0x0c:
                    case 0x1b: case 0x1c: case 0x1d: case 0x1e:
                    case 0x2f: case 0x30: case 0x31: case 0x32:
                    case 0x35:
                    case 0x39: case 0x3a: case 0x3b: case 0x3c:
                    case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
                        EnterStage(self, stages, figure, m, event);
                        AcquireScript(self, figure);
                        if (self->Pending[figure].Instanced == 1) {
                            const Script_004f58a0* playing = self->Current[figure].Playing;
                            if (playing != nullptr) {
                                const ScriptStep_004f58a0* last = &playing->Steps[playing->StepCount - 1];
                                last28[0] = last->Value28[0];
                                last28[1] = last->Value28[1];
                                last38[0] = last->Value38[0];
                                last38[1] = last->Value38[1];
                            }
                            gp4::thiscall_<0x004e3760, int>(self->ScriptPool, group, self->Pending[figure].Instance,
                                                            entry->Params, last28[0], last28[1], last38[0], last38[1], 0, 0);
                        }
                        break;

                    default:            // 0x10, 0x3e..0x41 and anything past the table
                        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Received an unhandled event code.\n");
                        break;
                    }
                    self->PendingCount++;
                }
            }
        }
        EventRead++;
        if (EventRead >= 40) {
            EventRead = 0;
        }
    }
}
// Twelve figures in four groups, four event trees of four stages. Message lists hold up to 80 random codes so that
// every code of the switch is matched; 0x194 is the script pool (sources at +0x28, instances at +0x2c with one spare
// slot, because 0x004e38d0 writes slot `count` when none is free).
GP4_IMPL(0x004f58a0, FUN_004f58a0,
         "thiscall(ptr[0x670]:{"
         "0x14:ptr[0x10]:i32[0..3], "
         "0x18:ptr[0x10]:i32{=0,1,2,3,6,7,8,9}, "
         "0x30:i32{=4,3,2,1}, "
         "0x183:u8{=0,1}, "
         "0x194:ptr[0x40]:{"
         "0x28:ptr[0xe0]:{*bytes, 8*4/0x38:u32[3..4], 0x10*4/0x38:u32[0..3], "
         "0x14*4/0x38:ptr[0x78]:{*bytes, 0*3/0x24:i32{=3,10,1}}, 0x30*4/0x38:ptr[0x20]:bytes, 0x34*4/0x38:u8{=0,1,1,2}}, "
         "0x2c:ptr[0x2d8]:{*bytes, 0x10*13/0x38:u32{=0,1,2}, 0x14*13/0x38:nptr[0x50]:bytes, 0x30*13/0x38:nptr[8]:bytes}, "
         "0x30:i32[8..12]}, "
         "0x1fc:ptr[8]:u8{=0,1}, "
         "0x20c:ptr[0x10]:u8{=0,1,2}, "
         "0x224:i32, "
         "0x650:ptr[0x180]:{*bytes, 4*12/0x20:i32[0..3], 0xc*12/0x20:u8{=0,1}, "
         "0x1c*12/0x20:nptr[8]:{0:i32[1..3], 4:ptr[0xf0]:bytes}}, "
         "0x654:ptr[0x120]:{*bytes, 0x10*12/0x18:i32[-1..9]}, "
         "0x658:ptr[0x10]:i32, "
         "0x65c:ptr[0x30]:i32[0..3], "
         "0x660:ptr[0x30]:i32, "
         "0x664:ptr[0x10]:u8{=0,1,2}, "
         "0x668:i32}) -> void; gfields={"
         "0x00a9ec60*4/8:i32{=4}, "
         "0x00a9ec64*4/8:ptr[0x40]:{0*4/0x10:i32{=80,40,3,0}, 4*4/0x10:i32[0..3], "
         "8*4/0x10:ptr[0x140]:i32[0..0x50], 0xc*4/0x10:ptr[0x140]:i32[0..3]}, "
         "0x00a9ed00*520/4:u32, "
         "0x00a9ed00*20/0x68:i32[0..0x4f], "
         "0x00a9ed34*20/0x68:i32{=3,3,3,0,8,0xd,0xe,0xf,0x10,0x11,0x27,0x28,0x38,0x3e,0x50}, "
         "0x00a9ed04*40/0x34:i32[0..3], "
         "0x00a9ed08*40/0x34:i32[0..3], "
         "0x00a9f520:i32[0..39], 0x00a9f524:i32[0..39], "
         "0x00a539c0:ptr[0x70]:{0x48:ptr[0x280]:bytes}, "
         "0x00aa1b20:i32[0..4], 0x00aa1b30:i32{=0x20,0x20,0x10,5}}")
