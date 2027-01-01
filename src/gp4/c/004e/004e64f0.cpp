#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct CrewCarState {
    uint8_t refuelFirstSeen;    // +0x00
    uint8_t refuelSecondSeen;   // +0x01
    uint8_t Unknown02[2];
    int32_t refuelFirst;        // +0x04
    int32_t refuelSecond;       // +0x08
    uint8_t present;            // +0x0c
    uint8_t statusValid;        // +0x0d
    uint8_t Unknown0e[2];
    int32_t status;             // +0x10
    uint8_t eventSeen;          // +0x14
    uint8_t Unknown15[3];
    int32_t eventType;          // +0x18
    uint8_t flag1c;             // +0x1c
    uint8_t flag1d;             // +0x1d
    uint8_t flag1e;             // +0x1e
    uint8_t posValid;           // +0x1f
    int32_t crew;               // +0x20
    int32_t time;               // +0x24
    float x;                    // +0x28
    float y;                    // +0x2c
    uint32_t z;                 // +0x30
    uint8_t flag34;             // +0x34
    uint8_t flag35;             // +0x35
    uint8_t flag36;             // +0x36
    uint8_t Unknown37;
};
struct RecoveryCrewState {
    uint8_t busy;               // +0x00
    uint8_t requestSeen;        // +0x01
    uint8_t Unknown02[2];
    int32_t requestType;        // +0x04
    int32_t car;                // +0x08
    float x;                    // +0x0c
    float y;                    // +0x10
    uint8_t Unknown14[4];
};
#pragma pack(pop)

#define CarStates GP4_ARRAY(CrewCarState, 0x00a95db8)
#define RecoveryCrews GP4_ARRAY(RecoveryCrewState, 0x00a95a10)
#define CrewState GP4_ARRAY(int32_t, 0x00a95614)
#define CrewTargetCar GP4_ARRAY(int32_t, 0x00a956e0)
#define CrewCounter GP4_ARRAY(int32_t, 0x00a95924)
#define CarInPit GP4_ARRAY(uint8_t, 0x00a95590)
#define CarByteGP4 GP4_ARRAY(uint8_t, 0x00a954da)
#define NumPitCrews GP4_GLOBAL(int32_t, 0x00aa1b20)
#define NumRecoveryCrews GP4_GLOBAL(int32_t, 0x00aa1b24)
#define TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)
#define Renderer GP4_GLOBAL(uint8_t*, 0x00a539c0)
#define CarContext GP4_GLOBAL(uint8_t*, 0x00a539bc)
#define Bridge878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define Bridge87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define CommandInt GP4_GLOBAL(uint32_t, 0x00a96ac8)
#define CommandFloat GP4_GLOBAL(float, 0x00a96aa8)
#define PickupPoint GP4_ARRAY(float, 0x00a96aa8)   // position, then direction
#define ReturnPoint GP4_ARRAY(float, 0x00a96ab8)   // position, then direction
#define RecoveryBitmask GP4_GLOBAL(uint32_t, 0x00a95588)
#define PitBlockedMask GP4_GLOBAL(uint32_t, 0x00a95994)

static inline uint8_t* RenderCar(int car) {
    return *reinterpret_cast<uint8_t**>(Renderer + 0x48) + car * 0xa0;
}

static inline uint8_t* TeamRecord(int team) {
    return *reinterpret_cast<uint8_t**>(Renderer + 0x44) + team * 0x88;
}

static inline int SendCommand(int stage, int crew, int car) {
    return gp4::thiscall_<0x004da6b0, int>(Renderer, stage, crew, car,
                                           GP4_ARRAY(uint8_t, 0x00a96ac8),
                                           GP4_ARRAY(uint8_t, 0x00a96aa8));
}

static inline uint8_t Check3db0(int slot) {
    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(CarContext);
    const uint32_t args[1] = {static_cast<uint32_t>(slot)};
    gp4::call_regs_stdcall<1>(0x004f3db0, r, args);
    return static_cast<uint8_t>(r.eax);
}

static inline uint8_t Check3ff0(int slot) {
    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(CarContext);
    const uint32_t args[1] = {static_cast<uint32_t>(slot)};
    gp4::call_regs_stdcall<1>(0x004f3ff0, r, args);
    return static_cast<uint8_t>(r.eax);
}

static inline uint8_t Check40c0(int slot) {
    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(CarContext);
    const uint32_t args[1] = {static_cast<uint32_t>(slot)};
    gp4::call_regs_stdcall<1>(0x004f40c0, r, args);
    return static_cast<uint8_t>(r.eax);
}

static inline uint8_t Check4120(int slot) {
    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(CarContext);
    const uint32_t args[1] = {static_cast<uint32_t>(slot)};
    gp4::call_regs_stdcall<1>(0x004f4120, r, args);
    return static_cast<uint8_t>(r.eax);
}

static inline void RandomStageDelay() {
    gp4::Regs r = {};
    gp4::call_regs(0x0051f9b0, r);
    const int32_t remainder = static_cast<int32_t>(Bridge87C) % 50;
    const gp4::x87::Ext delay =
        gp4::x87::ext_i32(remainder) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04e4)) +
        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428));
    CommandFloat = gp4::x87::narrow_f32(delay);
}

static inline void ApplyRefuel(CrewCarState* rec) {
    if (rec->refuelSecondSeen) {
        rec->refuelFirst += rec->refuelSecond;
        rec->refuelSecondSeen = 0;
    }
}

// Stores the unit vector from (fromX, fromY) to (toX, toY); only the x difference is rounded to float.
static inline void StoreDirection(const float& toX, const float& toY, const float& fromX,
                                  const float& fromY, float* direction) {
    using gp4::x87::Ext;
    using gp4::x87::ext_f32;
    using gp4::x87::narrow_f32;
    const float dx = narrow_f32(ext_f32(toX) - ext_f32(fromX));
    const Ext dy = ext_f32(toY) - ext_f32(fromY);
    const Ext scale = ext_f32(GP4_GLOBAL(float, 0x005f0428)) /
        gp4::x87::fsqrt(dy * dy + ext_f32(dx) * ext_f32(dx));
    direction[0] = narrow_f32(ext_f32(dx) * scale);
    direction[1] = narrow_f32(dy * scale);
}

// Animation member record of a recovery crew's first member; +0x74/+0x7c hold its position.
static inline uint8_t* RecoveryMember(int recovery) {
    const int index = GP4_GLOBAL(int32_t, 0x00aa1b30) * NumPitCrews +
        GP4_GLOBAL(int32_t, 0x00aa1b34) * recovery;
    return *reinterpret_cast<uint8_t**>(CarContext + 0x218) + index * 0xa0;
}

// Return point of a recovered car: the recovery position and the direction to it.
static inline void StoreReturnPoint(const RecoveryCrewState* rec, int recovery) {
    const uint8_t* member = RecoveryMember(recovery);
    ReturnPoint[0] = rec->x;
    ReturnPoint[1] = rec->y;
    StoreDirection(ReturnPoint[0], ReturnPoint[1], *reinterpret_cast<const float*>(member + 0x74),
                   *reinterpret_cast<const float*>(member + 0x7c), &ReturnPoint[2]);
}

// Return point taken from the nearer boundary of the car's track segment.
static inline void PickReturnPoint(const RecoveryCrewState* rec, int recovery) {
    const uint8_t* member = RecoveryMember(recovery);
    gp4::cdecl_<0x004e5760, void>(rec->car, *reinterpret_cast<const uint32_t*>(member + 0x74),
                                  *reinterpret_cast<const uint32_t*>(member + 0x7c), &ReturnPoint[0]);
}

static inline bool ZeroFinishIfArrived(int crew, int car) {
    CrewCarState* rec = &CarStates[car];
    if (rec->eventSeen && rec->eventType == 0xf) {
        SendCommand(0x34, crew, car);
        CrewState[crew] = 0x1f;
        return true;
    }
    return false;
}

static inline void RecoveryFinish(int crew, int recovery, int car, bool setMask) {
    SendCommand(0x34, crew, car);
    CarStates[car].posValid = 0;
    CrewState[crew] = 0;
    RecoveryCrewState* rec = &RecoveryCrews[recovery];
    const int oldCar = rec->car;
    rec->busy = 0;
    rec->car = -1;
    CarStates[oldCar].crew = -1;
    if (setMask) {
        RecoveryBitmask |= 1u << car;
    }
}

static inline void RecoveryFinishNoCommand(int crew, int recovery, bool useTarget, int target) {
    CrewState[crew] = 0;
    RecoveryCrewState* rec = &RecoveryCrews[recovery];
    const int oldCar = rec->car;
    rec->busy = 0;
    rec->car = -1;
    CarStates[useTarget ? target : oldCar].crew = -1;
}

// Consumes this frame's core car events, assigns queued recovery requests, then advances the state
// machine of every pit crew (one per team or one per car, by TeamPitCrewMode), every recovery crew
// and the marshal crews, and counts down the per-car refuel times.
// The spec keeps the marshal crew count at -1 (0x004e83d0 is proven on its own) and at least one
// recovery crew (0x004e63b0 divides by that count when a request is queued).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004e64f0
void __cdecl CrewSys_UpdateAllCrewStateMachines()
{
    gp4::Regs core = {};
    gp4::call_regs(0x004e5a20, core);
    gp4::cdecl_<0x004e63b0, int>();

    for (int crew = 0; crew < NumPitCrews; ++crew) {
        int car = CrewTargetCar[crew];
        CrewCarState* rec = &CarStates[car];
        if (TeamPitCrewMode) {
            switch (CrewState[crew]) {
            case 0: {
                const int pairBase = crew * 0x70;
                int newCar;
                if (GP4_ARRAY(uint8_t, 0x00a95dc4)[pairBase]) {
                    newCar = crew + crew;
                } else {
                    if (!GP4_ARRAY(uint8_t, 0x00a95dfc)[pairBase]) {
                        break;
                    }
                    newCar = crew + crew + 1;
                }
                CrewTargetCar[crew] = newCar;
                CrewState[crew] = 1;
                CrewCarState* nrec = &CarStates[newCar];
                nrec->refuelFirstSeen = 0;
                nrec->refuelSecondSeen = 0;
                nrec->Unknown02[0] = 0;
                break;
            }
            case 1:
                if (rec->statusValid) {
                    CommandInt = rec->status;
                    gp4::stdcall_<0x004f2d70, void>(crew);
                    SendCommand(0, crew, CrewTargetCar[crew]);
                    CrewState[crew] = 2;
                }
                break;
            case 2:
                if (rec->eventSeen && rec->eventType == 4) {
                    CommandInt = gp4::thiscall_<0x004d8fe0, int>(Renderer, car) & 0xff;
                    RandomStageDelay();
                    SendCommand(1, crew, car);
                    CrewState[crew] = 6;
                } else {
                    bool stage4 = false;
                    if (rec->flag1e) {
                        if (Check40c0(crew) && rec->eventType == 4) {
                            rec->flag1e = 0;
                            RandomStageDelay();
                            SendCommand(1, crew, car);
                            CrewState[crew] = 6;
                            break;
                        }
                    }
                    Bridge878 = GP4_ARRAY(uint32_t, 0x00a955bc)[car];
                    gp4::Regs running = {};
                    gp4::call_regs(0x0051f95b, running);
                    if (!Bridge87C || !CarInPit[car] ||
                        (rec->eventSeen && rec->eventType == 0)) {
                        stage4 = true;
                    }
                    if (stage4) {
                        SendCommand(4, crew, car);
                        CrewState[crew] = 0x13;
                        rec->statusValid = 0;
                        rec->status = 0;
                    }
                }
                break;
            case 6:
                if (rec->eventSeen && rec->refuelFirstSeen) {
                    CrewState[crew] = rec->refuelFirst <= 0 ? 0xb : 7;
                }
                break;
            case 7: {
                ApplyRefuel(rec);
                const uint8_t ready = Check3db0(crew);
                const int teamState = *reinterpret_cast<int32_t*>(TeamRecord(crew) + 0x24);
                bool send1c = false;
                if (teamState == 5) {
                    if (gp4::thiscall_<0x004f3f90, uint8_t>(CarContext, crew)) {
                        send1c = true;
                    }
                } else if (rec->refuelFirst <= 0) {
                    send1c = true;
                }
                if (send1c) {
                    SendCommand(0x1c, crew, car);
                    CrewState[crew] = 0xb;
                } else if (ready && CarByteGP4[car * 4] == 0xff) {
                    CarByteGP4[car * 4] = 0;
                    SendCommand(0x1b, crew, car);
                    CrewState[crew] = 0xf;
                }
                break;
            }
            case 0xb:
                if (rec->refuelSecondSeen) {
                    SendCommand(0x21, crew, car);
                    rec->refuelFirst += rec->refuelSecond;
                    rec->refuelSecondSeen = 0;
                    CrewState[crew] = 0xc;
                } else if (Check3db0(crew) && CarByteGP4[car * 4] != 0xff) {
                    CarByteGP4[car * 4] = 0;
                    SendCommand(0x1b, crew, car);
                    CrewState[crew] = 0x10;
                }
                break;
            case 0xd:
                ApplyRefuel(rec);
                if (rec->refuelFirst < 0 && gp4::thiscall_<0x004f3f90, uint8_t>(CarContext, crew)) {
                    SendCommand(0x1c, crew, car);
                    CrewState[crew] = 0x10;
                }
                break;
            case 0xf:
                CrewState[crew] = rec->refuelFirst <= 0 ? 0x10 : 0xe;
                break;
            case 0xe:
                ApplyRefuel(rec);
                if (rec->refuelFirst <= 0) {
                    SendCommand(0x1c, crew, car);
                    CrewState[crew] = 0x10;
                }
                break;
            case 0x10: {
                SendCommand(0x1e, crew, car);
                CrewState[crew] = 0x11;
                RenderCar(car)[0x1d] = 0;
                break;
            }
            case 0x11:
                if (!CarInPit[car]) {
                    CommandFloat = 1.0f;
                    SendCommand(3, crew, car);
                    rec->refuelFirstSeen = 0;
                    rec->refuelFirst = 0;
                    const uint8_t occupied = TeamRecord(crew)[0x4c];
                    CrewState[crew] = occupied ? 0x16 : 0x12;
                }
                break;
            case 0x12:
                if (Check3db0(crew)) {
                    CrewState[crew] = 0;
                }
                break;
            case 0x13:
                if (Check40c0(crew)) {
                    CrewState[crew] = 0;
                    rec->present = 0;
                }
                break;
            case 0x16:
                if (TeamRecord(crew)[0] == 0) {
                    CommandInt = rec->status;
                    gp4::stdcall_<0x004f2d70, void>(crew);
                    const int newTarget = *reinterpret_cast<int8_t*>(TeamRecord(crew) + 0x4d);
                    CrewTargetCar[crew] = newTarget;
                    TeamRecord(crew)[0x4c] = 0;
                    SendCommand(0, crew, newTarget);
                    CrewState[crew] = 2;
                }
                break;
            case 0x14:
                CommandInt = rec->statusValid ? rec->status : 0;
                gp4::stdcall_<0x004f2d70, void>(crew);
                SendCommand(0, crew, car);
                CrewState[crew] = 0x15;
                break;
            case 0x15:
                if (Check40c0(crew)) {
                    CommandInt = gp4::thiscall_<0x004d8fe0, int>(Renderer, car) & 0xff;
                    RandomStageDelay();
                    SendCommand(1, crew, car);
                    CrewState[crew] = 6;
                }
                break;
            default:
                break;
            }
        } else {
            switch (CrewState[crew]) {
            case 0x20:
                CommandInt = 0;
                if (SendCommand(0x26, crew, car)) {
                    SendCommand(0x34, crew, car);
                    SendCommand(0x26, crew, car);
                    CrewState[crew] = 0x1f;
                }
                CrewState[crew] = 0x21;
                break;
            case 0x21:
                if (Check3ff0(crew) && ((1u << (car & 0x1f)) & PitBlockedMask) == 0) {
                    SendCommand(0x27, crew, car);
                    CrewState[crew] = 0x22;
                } else {
                    ZeroFinishIfArrived(crew, car);
                }
                break;
            case 0x22:
                if (CarInPit[car]) {
                    ZeroFinishIfArrived(crew, car);
                } else {
                    SendCommand(0x28, crew, car);
                    CrewState[crew] = 0x23;
                }
                break;
            case 0x23:
                if (rec->eventSeen && rec->eventType == 0xf) {
                    ZeroFinishIfArrived(crew, car);
                } else if (CarInPit[car]) {
                    CommandInt = 1;
                    SendCommand(0x2a, crew, car);
                    CrewState[crew] = 0x24;
                }
                break;
            case 0x24:
                if (rec->flag1c) {
                    SendCommand(0x2b, crew, car);
                    CrewState[crew] = 0x25;
                } else if (rec->eventSeen && rec->eventType == 0xf) {
                    ZeroFinishIfArrived(crew, car);
                } else if (!CarInPit[crew]) {
                    SendCommand(0x50, crew, car);
                    rec->flag1c = 0;
                    CrewState[crew] = 0x29;
                }
                break;
            case 0x25:
                if (rec->flag1d && gp4::thiscall_<0x004f4070, uint8_t>(CarContext, crew)) {
                    SendCommand(0x2c, crew, car);
                    CrewState[crew] = 0x26;
                } else {
                    ZeroFinishIfArrived(crew, car);
                }
                break;
            case 0x26:
                if (!gp4::thiscall_<0x004f4070, uint8_t>(CarContext, crew)) {
                    ZeroFinishIfArrived(crew, car);
                } else {
                    SendCommand(0x2d, crew, car);
                    CrewState[crew] = 0x27;
                }
                break;
            case 0x27:
                if (!rec->flag1e) {
                    ZeroFinishIfArrived(crew, car);
                } else {
                    SendCommand(0x2e, crew, car);
                    CrewState[crew] = 0x28;
                    CrewCounter[crew] = 0;
                }
                break;
            case 0x28:
                ++CrewCounter[crew];
                if (CrewCounter[crew] <= 0x14 || !Check3ff0(crew)) {
                    ZeroFinishIfArrived(crew, car);
                } else {
                    CrewState[crew] = 0x1f;
                    rec->flag1c = 0;
                    rec->flag1d = 0;
                    rec->flag1e = 0;
                }
                break;
            case 0x29:
                if (!ZeroFinishIfArrived(crew, car)) {
                    if (Check3ff0(crew)) {
                        CrewState[crew] = 0x23;
                    }
                    if (!CarInPit[crew]) {
                        rec->flag1c = 0;
                    }
                }
                break;
            default:
                break;
            }
        }
    }

    const int totalRecoveryEnd = NumPitCrews + NumRecoveryCrews;
    for (int crew = NumPitCrews; crew < totalRecoveryEnd; ++crew) {
        const int car = CrewTargetCar[crew];
        const int recovery = crew - NumPitCrews;
        CrewCarState* carRec = &CarStates[car];
        RecoveryCrewState* rec = &RecoveryCrews[recovery];
        switch (CrewState[crew]) {
        case 0x17:
            if (carRec->eventSeen && carRec->eventType == 0xf) {
                RecoveryFinish(crew, recovery, car, false);
                break;
            }
            {
                uint8_t* renderCar = RenderCar(car);
                PickupPoint[0] = rec->x;
                PickupPoint[1] = rec->y;
                StoreDirection(*reinterpret_cast<float*>(renderCar + 0x68),
                               *reinterpret_cast<float*>(renderCar + 0x70), PickupPoint[0],
                               PickupPoint[1], &PickupPoint[2]);
                CommandInt = TeamPitCrewMode ? 10u : 2u;
                if (!carRec->flag34) {
                    break;
                }
                int stage;
                if (carRec->flag35) {
                    stage = *reinterpret_cast<int32_t*>(renderCar + 0x14) == 1 ? 0x3a : 0x24;
                } else {
                    const int kind = *reinterpret_cast<int32_t*>(renderCar + 0x18);
                    stage = kind == 3 ? 0x37 : kind == 4 ? 0x38 : kind == 5 ? 0x39 : 0x11;
                }
                SendCommand(stage, crew, car);
                CrewState[crew] = 0x18;
                renderCar[0x86] = 1;
                renderCar[0x84] = 0;
                renderCar[0x85] = 0;
                *reinterpret_cast<uint32_t*>(renderCar + 0x88) = *reinterpret_cast<uint32_t*>(renderCar + 0x68);
                *reinterpret_cast<uint32_t*>(renderCar + 0x8c) = *reinterpret_cast<uint32_t*>(renderCar + 0x70);
            }
            break;
        case 0x18:
            if (carRec->eventSeen && carRec->eventType == 0xf) {
                RecoveryFinish(crew, recovery, car, false);
                break;
            }
            if (Check4120(crew)) {
                SendCommand(0x12, crew, car);
                CrewState[crew] = 0x19;
                uint8_t* renderCar = RenderCar(car);
                renderCar[0x90] = 0;
                renderCar[0x91] = 0;
                *reinterpret_cast<uint32_t*>(renderCar + 0x94) = 0;
            } else if (rec->requestSeen && rec->requestType == 1) {
                StoreReturnPoint(rec, recovery);
                SendCommand(0x22, crew, car);
                CrewState[crew] = 0x1d;
                rec->requestSeen = 0;
                uint8_t* renderCar = RenderCar(car);
                renderCar[0x86] = 0;
                renderCar[0x90] = 0;
                renderCar[0x91] = 0;
                *reinterpret_cast<uint32_t*>(renderCar + 0x94) = 0;
            } else {
                uint8_t* renderCar = RenderCar(car);
                if (renderCar[0x84] || renderCar[0x85]) {
                    StoreReturnPoint(rec, recovery);
                    SendCommand(0x22, crew, car);
                    CrewState[crew] = 0x1d;
                    rec->requestSeen = 0;
                    renderCar[0x86] = 0;
                    renderCar[0x90] = 1;
                    renderCar[0x91] = 0;
                    *reinterpret_cast<uint32_t*>(renderCar + 0x94) = 0;
                    *reinterpret_cast<uint32_t*>(renderCar + 0x98) = *reinterpret_cast<uint32_t*>(renderCar + 0x68);
                    *reinterpret_cast<uint32_t*>(renderCar + 0x9c) = *reinterpret_cast<uint32_t*>(renderCar + 0x70);
                    rec->car = -1;
                    carRec->crew = -1;
                }
            }
            break;
        case 0x19:
            if (carRec->eventSeen && carRec->eventType == 0xf) {
                RecoveryFinish(crew, recovery, car, true);
                break;
            }
            if (rec->requestSeen && rec->requestType == 1) {
                PickReturnPoint(rec, recovery);
                SendCommand(0x13, crew, car);
                CrewState[crew] = 0x1c;
                RenderCar(car)[0x86] = 0;
            } else if (RenderCar(rec->car)[0x84]) {
                PickReturnPoint(rec, recovery);
                SendCommand(0x13, crew, car);
                CrewState[crew] = 0x1d;
                RenderCar(car)[0x86] = 0;
            } else if (rec->requestSeen && rec->requestType == 0xb) {
                PickReturnPoint(rec, recovery);
                if (carRec->flag36) {
                    SendCommand(0x13, crew, car);
                    CrewState[crew] = 0x1c;
                } else {
                    CrewState[crew] = 0x1b;
                    CrewCounter[car] = 0;
                    SendCommand(0x13, crew, car);
                }
                RenderCar(car)[0x86] = 0;
            }
            break;
        case 0x1b:
            if (carRec->eventSeen && carRec->eventType == 0xf) {
                RecoveryFinish(crew, recovery, car, false);
                break;
            }
            if (CrewCounter[car] > 1) {
                CrewState[crew] = 0x1c;
                RecoveryBitmask |= 1u << car;
            } else {
                ++CrewCounter[car];
            }
            break;
        case 0x1c:
            if (Check4120(crew)) {
                RecoveryFinishNoCommand(crew, recovery, false, car);
            }
            break;
        case 0x1d:
            if (Check4120(crew)) {
                RecoveryFinishNoCommand(crew, recovery, true, car);
            }
            break;
        default:
            break;
        }
    }

    gp4::cdecl_<0x004e83d0, int>();
    const int32_t frameDelta = GP4_GLOBAL(int32_t, 0x00a96a88);
    for (int car = 0; car < 22; ++car) {
        CrewCarState* rec = &CarStates[car];
        if (rec->eventSeen && rec->eventType == 0xf) {
            rec->eventSeen = 0;
            rec->eventType = 0;
        }
        if (rec->refuelFirst > 0) {
            rec->refuelFirst -= frameDelta;
        }
    }
}
GP4_IMPL(0x004e64f0, CrewSys_UpdateAllCrewStateMachines, 
    "cdecl() -> void; globals=layout=state_0066d8c0; gfields={"
    // core car state: pointers, event masks (one dword per event) and event records
    "0x00a955bc*22/4:ptr[0x90]:{*bytes, 0x1c:ptr[0x130]:{*bytes, 0x118*4/4:i32{0x40000000,0x7fff0000,-1073741824}}, "
    "0x7a:u8{=0,0,0,0x40,0x80}}, "
    "0x0063b960:u32, 0x0063b964:u32, "
    "0x0062ff6c:u32{=0,0,0,5}, 0x0062ff70:u32{=0,0,0,2}, 0x0062ff74:u32{=0,0,5,0x3fffff}, "
    "0x0062ff78:u32{=0,0,0,0x3fffff}, 0x0062ff7c:u32{=0,5,0x200001,0x3fffff,0x155555}, "
    "0x0062ff80:u32{=0,0,0,5,0x3fffff}, 0x0062ff84:u32{=0,0,0,5}, 0x0062ff88:u32{=0,0,0,5}, "
    "0x0062ff8c:u32{=0,0,0,1}, 0x0062ff90:u32{=0,0,5,0x3fffff}, 0x0062ff94:u32{=0,0,0,2}, "
    "0x0062ff98:u32{=0,0,0,5,0x3fffff}, 0x0062ff9c:u32{=0,5,0x3fffff}, 0x0062ffa0:u32{=0,0,5}, "
    "0x0062ffa4:u32{=0,0,0,1}, 0x0062ffa8:u32{=0,0,0,5,0x200001,0x3fffff}, "
    "0x0062ffac*22/0x1c:u32{=0,4,8,0xc,0x10,0x20,0x40,2,0x22}, 0x0062ffb4*22/0x1c:i32[-100..100], "
    "0x0062ffb8*22/0x1c:u32, 0x0062ffbc*22/0x1c:u32, 0x0062ffc0*22/0x1c:u32, "
    "0x0062ffc4*22/0x1c:u8{=0,1}, 0x0062ffc5*22/0x1c:u8{=0,1}, "
    // renderer: animation owner, stage table, 32 crew records, 22 render cars
    "0x00a539c0:ptr[0x70]:{4:ptr[0x668]:{0x10:ptr[0x40]:bytes, 0x14:ptr[0x80]:i32[0..3], 0x18:ptr[0x80]:i32[0..3], "
    "0x194:ptr[0x40]:{0x30:u32{=0}}, 0x1fc:ptr[0x40]:u8{=0,1}, 0x200:ptr[0x40]:bytes, 0x20c:ptr[0x20]:bytes, "
    "0x210:ptr[0x200]:bytes, 0x214:ptr[0x20]:bytes, 0x218:ptr[0x800]:bytes, 0x224:u32[0..8], "
    "0x650:ptr[0x200]:{*bytes, 0x18*16/0x20:u32{=0xffffffff,1}}, 0x658:ptr[0x80]:bytes, 0x664:ptr[0x20]:bytes}, "
    "0xc:u32{=0}, "
    "0x30:ptr[0x2c0]:{0x20*16/0x2c:u32[0..4], 0x28*16/0x2c:ptr[0x18]:{0*4/4:u32{=0,1,3,4,0x11,0x12,0x13,0x1b,0x1c,0x1e,0x22,0x26,0x2a,0x2e}}}, "
    "0x44:ptr[0x1100]:{*bytes, 0*32/0x88:u8{=0,0,1}, 0x24*32/0x88:i32{=5,5,0,1,4,15}, 0x28*32/0x88:i32[0..21], "
    "0x4c*32/0x88:u8{=0,1}, 0x4d*32/0x88:u8[0..21]}, "
    "0x48:ptr[0xdc0]:{*bytes, 0x14*22/0xa0:i32{=0,1}, 0x18*22/0xa0:i32{=3,4,5,9}, 0x68*22/0xa0:f32[-1000..1000], "
    "0x6c*22/0xa0:f32[-1000..1000], 0x70*22/0xa0:f32[-1000..1000], 0x84*22/0xa0:u8{=0,0,1}, 0x85*22/0xa0:u8{=0,0,1}, "
    "0x86*22/0xa0:u8{=0,1}, 0x90*22/0xa0:u8{=0,1}, 0x91*22/0xa0:u8{=0,0,0,1}}, 0x5c:u8{=1}}, "
    // animation context
    "0x00a539bc:ptr[0x660]:{0x14:ptr[0x80]:i32[0..3], 0x18:ptr[0x80]:i32{=0,0,0,1,20,24}, 0x218:ptr[0x1800]:f32[-1000..1000], "
    "0x650:ptr[0x600]:{*bytes, 0xc*20/0x20:u8{=1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0}, 0x28c*28/0x20:u8{=1,1,1,0}}, "
    "0x654:ptr[0x480]:{*bytes, 0xc*20/0x18:u8{=0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1}, 0x1ec*28/0x18:u8{=0,0,0,1}}}, "
    "0x00aa0820:ptr[0x180]:bytes, "
    // counts and clocks; no marshal crews (0x004e83d0 is proven on its own)
    "0x00aa1b20:i32{=0,1,2,4,4,8,8,8,11,11}, 0x00aa1b24:i32{=1,2}, 0x00aa1b28:i32{=0xffffffff}, 0x00aa1b30:i32[0..2], "
    "0x00aa1b34:i32[0..2], 0x00aa1b54:u8{=0,1}, 0x00a96a8c:u8{=1,1,0}, 0x00a96a98:i32[0..100000], "
    "0x00a96a84:i32[0..100000], 0x00a96a88:i32[0..100], 0x00a9597c:u32{=0,0,0,1,0x3fffff}, "
    "0x00a95994:u32{=0,0,5,0x3fffff}, 0x00a95588:u32, 0x00a95590*22:u8{=0,1}, "
    // crew states: pit crews first, recovery crews at index count, count + 1
    "0x00a95614*32/4:u32{=0,1,2,2,2,2,6,7,7,0xb,0xb,0xc,0xd,0xd,0xe,0xf,0xf,0x10,0x11,0x11,0x12,0x13,0x14,0x15,0x16,0x1f,0x20,0x21,0x22,0x23,0x24,0x24,0x25,0x26,0x27,0x28,0x29}, "
    "0x00a95618*2/4:u32{=1,2,2,6,7,0xb,0xd,0xf,0x11,0x15,0x17,0x18,0x19,0x1b,0x1c,0x1d,0x20,0x22,0x24,0x26,0x27,0x28}, "
    "0x00a95620:u32{=2,7,0xc,0x10,0x17,0x18,0x19,0x1b,0x1c,0x1d,0x21,0x23,0x25,0x29}, "
    "0x00a95624*2/4:u32{=0x17,0x17,0x18,0x18,0x18,0x19,0x19,0x19,0x19,0x1b,0x1c,0x1d,0}, "
    "0x00a95634*2/4:u32{=0x17,0x17,0x18,0x18,0x18,0x19,0x19,0x19,0x19,0x1b,0x1c,0x1d,0}, "
    "0x00a95640*2/4:u32{=0x17,0x17,0x18,0x18,0x18,0x19,0x19,0x19,0x19,0x1b,0x1c,0x1d,0}, "
    "0x00a956e0*32/4:i32[0..21], 0x00a95924*22/4:i32{=0,1,2,0x13,0x14,0x15}, 0x00a954da*22/4:u8{=0,0xff}, "
    // recovery crews and the request queue
    "0x00a95a10*2/0x18:u8{=0,1}, 0x00a95a11*2/0x18:u8{=0,1,1}, 0x00a95a14*2/0x18:i32{=0,1,1,0xb}, 0x00a95a18*2/0x18:i32[0..21], "
    "0x00a95a1c*2/0x18:f32[-1000..1000], 0x00a95a20*2/0x18:f32[-1000..1000], 0x00a95a24*2/0x18:f32[-1000..1000], "
    "0x00a95ba4*22/0x18:f32[-1000..1000], 0x00a95ba8*22/0x18:f32[-1000..1000], 0x00a95bac*22/0x18:f32[-1000..1000], "
    "0x00a95bb0*22/0x18:i32[0..21], 0x00a95bb4*22/0x18:i32{=0,1}, "
    "0x00a96b10:i32{=0,0,1,21}, 0x00a96b14:i32{=0,0,0,1,2}, 0x00a96b18:i32{=0,1}, "
    // per-car crew records
    "0x00a95db8*22/0x38:u8{=0,1}, 0x00a95db9*22/0x38:u8{=0,1}, 0x00a95dba*22/0x38:u8{=0,1}, "
    "0x00a95dbc*22/0x38:i32{=0xfffffffb,0,3,100}, 0x00a95dc0*22/0x38:i32{=0xffffff9c,0,7,50}, "
    "0x00a95dc4*22/0x38:u8{=0,1}, 0x00a95dc5*22/0x38:u8{=0,1}, 0x00a95dc8*22/0x38:i32[0..9], "
    "0x00a95dcc*22/0x38:u8{=0,1}, 0x00a95dd0*22/0x38:i32{=0,4,4,0xf}, 0x00a95dd4*22/0x38:u8{=0,1}, "
    "0x00a95dd5*22/0x38:u8{=0,1}, 0x00a95dd6*22/0x38:u8{=0,1}, 0x00a95dd7*22/0x38:u8{=0,1}, "
    "0x00a95dd8*22/0x38:i32{=0xffffffff,0,1}, 0x00a95ddc*22/0x38:i32[0..100000], 0x00a95de0*22/0x38:f32[-1000..1000], "
    "0x00a95de4*22/0x38:f32[-1000..1000], 0x00a95de8*22/0x38:u32, 0x00a95dec*22/0x38:u8{=0,1}, "
    "0x00a95ded*22/0x38:u8{=0,1}, 0x00a95dee*22/0x38:u8{=0,1}, 0x00a96ac8:i32[0..3]}")
