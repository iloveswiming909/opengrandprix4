#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// Per-car crew event record (22 records from 0x00a95db8).
struct CrewCarEvt {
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
// Core car event record (22 records, stride 0x1c).
struct CoreEvtRec {
    uint32_t flags;             // +0x00
    uint32_t Unknown04;
    uint32_t value;             // +0x08
    uint32_t x;                 // +0x0c
    uint32_t y;                 // +0x10
    uint32_t z;                 // +0x14
    uint8_t flag18;             // +0x18
    uint8_t flag19;             // +0x19
    uint8_t Unknown1a[2];
};
#pragma pack(pop)

typedef void (__stdcall *OutputDebugStringA_t)(const char* text);

#define Records GP4_ARRAY(CrewCarEvt, 0x00a95db8)
#define TeamState GP4_ARRAY(int32_t, 0x00a95614)
#define TeamTarget GP4_ARRAY(int32_t, 0x00a956e0)
#define TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)
#define BridgeValue GP4_GLOBAL(uint32_t, 0x00a6987c)
#define EvtRecords GP4_GLOBAL(uint8_t*, 0x00a95564)
#define RawMasks GP4_GLOBAL(uint32_t*, 0x00a95db0)
#define Renderer GP4_GLOBAL(uint8_t*, 0x00a539c0)

static inline uint8_t* RenderCar(int car) {
    return *reinterpret_cast<uint8_t**>(Renderer + 0x48) + car * 0xa0;
}

static inline void ClearPitRequest(int car) {
    RenderCar(car)[0x90] = 0;
    RenderCar(car)[0x91] = 0;
    *reinterpret_cast<uint32_t*>(RenderCar(car) + 0x94) = 0;
}

static inline float WrapCoord(uint32_t a, uint32_t b, float* outY) {
    using gp4::x87::Ext;
    const Ext scale = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0a38));
    Ext x = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(a))) * scale;
    Ext y = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(b))) * scale;
    if ((gp4::x87::fcom(x, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0f90))) & 0x4100u) == 0) {
        x = x - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0f8c));
    }
    if ((gp4::x87::fcom(y, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0f90))) & 0x4100u) == 0) {
        y = y - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0f8c));
    }
    const float fx = gp4::x87::narrow_f32(x * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f082c)));
    *outY = gp4::x87::narrow_f32(y * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f082c)));
    return fx;
}

// Consumes the core car events of this frame for the pit crews and the recovery crews.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004e5a20
void __cdecl CarAnim_ProcessCoreCarEvents(gp4::Regs* r) {
    for (int i = 0; i < 9; ++i) {
        GP4_ARRAY(uint32_t, 0x00a95568)[i] = 0;
    }
    for (int i = 0; i < 22; ++i) {
        Records[i].eventSeen = 0;
    }

    gp4::Regs c = {};
    gp4::call_regs(0x0051f85e, c);
    const uint32_t pitMask = BridgeValue;
    gp4::call_regs(0x0051f9d4, c);
    RawMasks = reinterpret_cast<uint32_t*>(BridgeValue);
    gp4::call_regs(0x0051f9c7, c);
    EvtRecords = reinterpret_cast<uint8_t*>(BridgeValue);

    if (pitMask != GP4_GLOBAL(uint32_t, 0x00a9597c)) {
        GP4_GLOBAL(uint32_t, 0x00a9597c) = pitMask;
        uint8_t inPit[22];
        uint32_t bits = pitMask;
        for (int i = 0; i < 22; ++i) {
            inPit[i] = 0;
            if (bits & 1) {
                inPit[i] = 1;
            }
            bits >>= 1;
        }
        for (int i = 0; i < 22; ++i) {
            const uint8_t now = inPit[i];
            if (now == GP4_ARRAY(uint8_t, 0x00a95590)[i]) {
                continue;
            }
            const uint8_t mode = TeamPitCrewMode;
            GP4_ARRAY(uint8_t, 0x00a95590)[i] = now;
            CrewCarEvt* rec = &Records[i];
            if (mode) {
                if (now) {
                    rec->present = 1;
                } else {
                    rec->present = 0;
                }
                if (now) {
                    const int team = i / 2;
                    if (TeamState[team] == 0) {
                        TeamTarget[team] = i;
                        rec->refuelFirstSeen = 0;
                        rec->refuelSecondSeen = 0;
                        rec->Unknown02[0] = 0;
                        rec->status = 0;
                        rec->statusValid = 0;
                        TeamState[team] = 1;
                        rec->present = 1;
                    }
                }
            } else if (now && TeamState[i] == 0x23) {
                TeamTarget[i] = i;
                rec->flag1c = 0;
                rec->flag1d = 0;
                rec->flag1e = 0;
            }
        }
    }

    if (!TeamPitCrewMode) {
        gp4::call_regs(0x0051f9a3, c);
        GP4_GLOBAL(uint32_t, 0x00a95994) = BridgeValue;
    }

    for (int car = 0; car < 22; ++car) {
        uint8_t* p = RenderCar(car);
        if (p[0x91]) {
            uint32_t out[6];
            const uint32_t* pos = reinterpret_cast<const uint32_t*>(p + 0x68);
            gp4::cdecl_<0x004e5600, int>(car, pos[0], pos[1], pos[2], &out[0], EvtRecords + 0x14 + car * 0x1c);
            const int32_t now = GP4_GLOBAL(int32_t, 0x00a96a84);
            CrewCarEvt* rec = &Records[car];
            rec->posValid = 1;
            *reinterpret_cast<uint32_t*>(&rec->x) = out[0];
            *reinterpret_cast<uint32_t*>(&rec->y) = out[1];
            rec->time = now;
            gp4::cdecl_<0x004e5900, int>(car);
            ClearPitRequest(car);
            // order: +0x90, +0x94, +0x91
        }
    }

    uint32_t edxOut = 0;
    for (int ev = 0; ev < 16; ++ev) {
        edxOut = ev;
        if (RawMasks[ev] == 0) {
            continue;
        }
        uint32_t bit = 1;
        for (int car = 0; car < 22; ++car, bit += bit) {
            if ((RawMasks[ev] & bit) == 0) {
                continue;
            }
            CrewCarEvt* rec = &Records[car];
            bool record = true;
            switch (ev) {
            case 0: {
                const CoreEvtRec* e = reinterpret_cast<const CoreEvtRec*>(EvtRecords + car * 0x1c);
                rec->posValid = 1;
                float y;
                const float x = WrapCoord(e->x, e->y, &y);
                rec->time = GP4_GLOBAL(int32_t, 0x00a96a84);
                rec->x = x;
                rec->y = y;
                rec->z = e->z;
                gp4::cdecl_<0x004e5900, int>(car);
                break;
            }
            case 1: {
                rec->posValid = 0;
                ClearPitRequest(car);
                // falls through to the recovery bookkeeping
                const int crew = rec->crew;
                if (crew >= 0) {
                    GP4_ARRAY(uint8_t, 0x00a95a11)[crew * 24] = 1;
                    GP4_ARRAY(int32_t, 0x00a95a14)[crew * 6] = 1;
                    break;
                }
                int head = GP4_GLOBAL(int32_t, 0x00a96b10);
                const int tail = GP4_GLOBAL(int32_t, 0x00a96b14);
                bool found = false;
                if (head != tail) {
                    do {
                        if (GP4_ARRAY(int32_t, 0x00a95bb0)[head * 6] == car) {
                            found = true;
                            break;
                        }
                        head = (head + 1) % 0x16;
                    } while (head != tail);
                }
                if (found && head != -1) {
                    GP4_ARRAY(int32_t, 0x00a95bb4)[head * 6] = 1;
                } else {
                    ClearPitRequest(car);
                }
                break;
            }
            case 2:
                rec->flag1e = 1;
                record = false;
                break;
            case 3:
                if (TeamState[car] == 0x1f) {
                    TeamTarget[car] = car;
                    TeamState[car] = 0x20;
                }
                break;
            case 4: {
                RenderCar(car)[0x1c] = 1;
                if (TeamPitCrewMode) {
                    const int team = car / 2;
                    uint8_t* renderer = Renderer;
                    uint8_t* t = *reinterpret_cast<uint8_t**>(renderer + 0x44) + team * 0x88;
                    if (t[0]) {
                        if (*reinterpret_cast<int32_t*>(t + 0x28) != car) {
                            const int state = TeamState[team];
                            if (state != 2 && state != 1) {
                                gp4::thiscall_<0x004da6b0, int>(renderer, 0x36, team, car,
                                                                GP4_ARRAY(uint8_t, 0x00a96ac8),
                                                                GP4_ARRAY(uint8_t, 0x00a96aa8));
                                rec->flag1e = 1;
                            } else {
                                TeamTarget[team] = car;
                                gp4::thiscall_<0x004da6b0, int>(renderer, 0x35, team, car,
                                                                GP4_ARRAY(uint8_t, 0x00a96ac8),
                                                                GP4_ARRAY(uint8_t, 0x00a96aa8));
                            }
                        }
                    } else {
                        TeamState[team] = 0x14;
                        TeamTarget[team] = car;
                    }
                }
                break;
            }
            case 5: {
                const CoreEvtRec* e = reinterpret_cast<const CoreEvtRec*>(EvtRecords + car * 0x1c);
                if (!rec->refuelFirstSeen) {
                    rec->refuelFirstSeen = 1;
                    rec->refuelFirst = e->value;
                } else {
                    rec->refuelSecondSeen = 1;
                    rec->refuelSecond = e->value;
                }
                break;
            }
            case 6:
                GP4_ARRAY(uint8_t, 0x00a954da)[car * 4] = 0xff;
                break;
            case 7:
                GP4_ARRAY(uint8_t, 0x00a954da)[car * 4] = 0;
                break;
            case 8:
                if (!TeamPitCrewMode) {
                    gp4::cdecl_<0x004e61d0, void>(car, 8);
                    record = false;
                }
                break;
            case 9: {
                record = false;
                if (!TeamPitCrewMode) {
                    break;
                }
                const uint32_t flags = reinterpret_cast<const CoreEvtRec*>(EvtRecords + car * 0x1c)->flags;
                int32_t status = flags & 4;
                if (status && (flags & 8)) {
                    status = 4;
                } else if (status) {
                    status = 2;
                } else if (flags & 8) {
                    status = 3;
                } else if (flags & 0x40) {
                    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00663da0));
                    status = 0;
                } else if (flags & 0x10) {
                    status = 5;
                } else {
                    int pick = -1;
                    if (flags & 0x20) {
                        gp4::Regs rnd = {};
                        gp4::call_regs(0x0051f9b0, rnd);
                        pick = static_cast<int32_t>(BridgeValue) % 4;
                    }
                    if (pick == 0) {
                        status = 6;
                    } else if (pick == 1) {
                        status = 7;
                    } else if (pick == 2) {
                        status = 8;
                    } else if (pick == 3) {
                        status = 9;
                    } else {
                        status = ((flags & 0xff) >> 1) & 1;
                    }
                }
                rec->statusValid = 1;
                rec->status = status;
                break;
            }
            case 10:
                if (!TeamPitCrewMode) {
                    gp4::cdecl_<0x004e61d0, void>(car, 0xa);
                    rec->flag1c = 1;
                    record = false;
                }
                break;
            case 11: {
                const int crew = rec->crew;
                GP4_ARRAY(uint8_t, 0x00a95a11)[crew * 24] = 1;
                GP4_ARRAY(int32_t, 0x00a95a14)[crew * 6] = 0xb;
                const uint8_t f = reinterpret_cast<const CoreEvtRec*>(EvtRecords + car * 0x1c)->flag19;
                const uint8_t mode = TeamPitCrewMode;
                rec->flag36 = f != 0;
                const uint32_t carBit = 1u << car;
                GP4_GLOBAL(uint32_t, 0x00a95588) |= carBit;
                if (!mode) {
                    gp4::call_regs(0x0051f9d4, c);
                    RawMasks = reinterpret_cast<uint32_t*>(BridgeValue);
                    RawMasks[15] |= carBit;
                }
                break;
            }
            case 12: {
                rec->flag34 = 1;
                rec->flag35 = reinterpret_cast<const CoreEvtRec*>(EvtRecords + car * 0x1c)->flag18 ? 1 : 0;
                record = false;
                break;
            }
            case 13:
                rec->flag1d = 1;
                record = false;
                break;
            case 14:
                if (!TeamPitCrewMode) {
                    gp4::cdecl_<0x004e61d0, void>(car, 0xe);
                    record = false;
                }
                break;
            case 15:
                rec->eventType = 0xf;
                rec->eventSeen = 1;
                record = false;
                break;
            default:
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00663dd0));
                break;
            }
            if (record) {
                rec->eventType = ev;
                rec->eventSeen = 1;
            }
        }
        edxOut = 22 * 0x1c;
    }
    r->edx = edxOut;
}
GP4_IMPL(0x004e5a20, CarAnim_ProcessCoreCarEvents, "regs() -> (edx); globals=layout=state_0066d8c0; gfields={0x00a955bc*22/4:ptr[0x24]:{*bytes, 0x1c:ptr[0x130]:{*bytes, 0x118*4/4:i32{0x40000000,0x7fff0000,-1073741824}}}, 0x0063b960:u32, 0x0063b964:u32, 0x0062ff6c*16:u32{0,0,0x5,0x200001,0x3fffff}, 0x0062ffac*22/0x1c:u32{0,4,8,0xc,0x10,0x20,0x40,2,0x22}, 0x0062ffb4*22/0x1c:u32, 0x0062ffb8*22/0x1c:u32, 0x0062ffbc*22/0x1c:u32, 0x0062ffc0*22/0x1c:u32, 0x0062ffc4*22/0x1c:u8{=0,1}, 0x0062ffc5*22/0x1c:u8{=0,1}, 0x00a539c0:ptr[0x70]:{4:ptr[0x20]:{0x10:ptr[0x40]:bytes}, 0x30:ptr[0x200]:bytes, 0x5c:u8{=1}, 0x44:ptr[0x5e0]:{0*11/0x88:u8{=0,1}, 0x28*11/0x88:i32[0..21]}, 0x48:ptr[0xdc8]:{0x68*22/0xa0:f32{=0.0,1.0,100.0}, 0x6c*22/0xa0:f32{=0.0,1.0,100.0}, 0x70*22/0xa0:f32{=0.0,1.0,100.0}, 0x91*22/0xa0:u8{=0,0,0,1}}}, 0x00aa1b54:u8{=0,1}, 0x00a9597c:u32{=0,1}, 0x00a95590*22:u8{=0,1}, 0x00a95614*22:u32{=0,1,2,0x1f,0x23}, 0x00a95db8*22/0x38:u8{=0,1}, 0x00a95dd8*22/0x38:i32{=0xffffffff,0,1,5,21}, 0x00a96b10:i32{=0xffffffff,0,1,5,21}, 0x00a96b14:i32[0..21], 0x00a95bb0*22/0x18:i32[0..21], 0x00a96a84:i32[0..100000], 0x00a96ac8:i32[0..3]}")
