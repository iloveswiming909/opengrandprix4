#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

#define g_nCarPhys_SteerAngleAtTickStart_NoReader GP4_GLOBAL(int32_t, 0x0060355c)
#define g_nCarPerfSim_DurationBrake_fx16 GP4_GLOBAL(int32_t, 0x006037b8)
#define g_nCarPerfSim_ElapsedTime_fx16 GP4_GLOBAL(int32_t, 0x006037c0)
#define g_nCarPerfSim_FieldsThisStep GP4_GLOBAL(int32_t, 0x006037c4)
#define g_nCarPerfSim_CurAccel GP4_GLOBAL(int32_t, 0x006037c8)
#define g_nCarPerfSim_CurSpeed GP4_GLOBAL(int32_t, 0x006037cc)
#define g_nCarPerfSim_PrevAccel GP4_GLOBAL(int32_t, 0x006037d0)
#define g_nCarPerfSim_PrevSpeed GP4_GLOBAL(int32_t, 0x006037d4)
#define g_nCarPerfSim_MaxFieldsPerStepDecel_NoReader GP4_GLOBAL(int32_t, 0x006037dc)
#define g_nPhys_StepDt GP4_GLOBAL(int32_t, 0x0060384c)
#define g_bCarPerfTab_UseHeavyVariant GP4_GLOBAL(uint8_t, 0x00622426)
#define g_nAero_DragForceGround_Z GP4_GLOBAL(int32_t, 0x00637fac)
#define g_nCarPhys_ForceSumGroundZ GP4_GLOBAL(int32_t, 0x00637fd0)
#define g_anCarPerfTab_BrakeDecelBySpeed GP4_ARRAY(int32_t, 0x0063a194)

enum { kFields = 0x168, kFieldSpeed = 0x400000, kTopSpeed = 0x5a000000 };

static int32_t Less(int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); }

// Runs the car one step and notes its speed and what it gains, in 1/2048 of the force per unit of weight.
static void RunStep(gp4::Regs* r, const CarDynamicData* car)
{
    gp4::Regs c = *r;
    gp4::call_regs(0x00418138, c);  // Car_PhysicsStep_FullModel_ESI
    gp4::call_regs(0x0040489c, c);  // Car_CalcSpeedFromVelocityVector
    g_nCarPerfSim_CurSpeed = car->speed;
    int32_t rest;
    const int32_t force = Less(g_nCarPhys_ForceSumGroundZ, g_nAero_DragForceGround_Z);
    g_nCarPerfSim_CurAccel =
        gp4::idiv64(static_cast<int64_t>(force) * 2048, static_cast<int32_t>(static_cast<uint32_t>(car->weight)), &rest) >> 8;
}

// The value for a speed between those of the last two steps.
static int32_t Interpolate(int32_t speed)
{
    int32_t span = Less(g_nCarPerfSim_PrevSpeed, g_nCarPerfSim_CurSpeed);
    if (span == 0) span = 1;
    int32_t rest;
    const int64_t part = static_cast<int64_t>(Less(g_nCarPerfSim_PrevSpeed, speed)) *
                         Less(g_nCarPerfSim_CurAccel, g_nCarPerfSim_PrevAccel);
    return gp4::idiv64(part, span, &rest) + g_nCarPerfSim_PrevAccel;
}

// Table of the deceleration against speed with the brakes on, measured by braking the reference car from top speed.
// The heavy car's table follows the light one; the fields below the last speed of either run down to the start of the light one.
// FUNCTION: GP4 0x004407d3
void __cdecl CarPerfTab_BuildDecelTable_Braking(gp4::Regs* r)
{
    CarDynamicData* const car = reinterpret_cast<CarDynamicData*>(r->esi);
    for (int i = 0; i < kFields; ++i) g_anCarPerfTab_BrakeDecelBySpeed[i] = 0;
    car->digitalControl = 0;
    car->digitalControl |= 2;  // brake
    car->currentGear = 6;
    car->engineRPM = 16000;
    car->unk_0a0 = 0x4000;
    GP4_GLOBAL(int32_t, 0x00638114) = 0;  // the work of the four wheels
    GP4_GLOBAL(int32_t, 0x00638414) = 0;
    GP4_GLOBAL(int32_t, 0x00638714) = 0;
    GP4_GLOBAL(int32_t, 0x00638a14) = 0;
    car->unk_36c = 0;
    car->unk_370 = 0;
    car->unk_374 = 0;
    car->unk_378 = 0;
    car->speedX = 0;
    g_nCarPhys_SteerAngleAtTickStart_NoReader = 0;
    g_nCarPerfSim_PrevAccel = -0x3000;
    car->speedY = kTopSpeed;
    g_nCarPerfSim_PrevSpeed = kTopSpeed;

    int32_t* field = g_anCarPerfTab_BrakeDecelBySpeed + kFields - 1;
    if (g_bCarPerfTab_UseHeavyVariant != 0) field += kFields;
    int32_t speed = kTopSpeed - kFieldSpeed;
    g_nCarPerfSim_ElapsedTime_fx16 = 0;
    g_nCarPerfSim_MaxFieldsPerStepDecel_NoReader = 0;
    do {
        RunStep(r, car);
        g_nCarPerfSim_FieldsThisStep = 0;
        while (speed > g_nCarPerfSim_CurSpeed) {
            *field = Interpolate(speed);
            g_nCarPerfSim_FieldsThisStep += 1;
            --field;
            speed -= kFieldSpeed;
            if (speed < 0) return;
        }
        if (g_nCarPerfSim_MaxFieldsPerStepDecel_NoReader < g_nCarPerfSim_FieldsThisStep)
            g_nCarPerfSim_MaxFieldsPerStepDecel_NoReader = g_nCarPerfSim_FieldsThisStep;
        g_nCarPerfSim_PrevAccel = g_nCarPerfSim_CurAccel;
        g_nCarPerfSim_PrevSpeed = g_nCarPerfSim_CurSpeed;
        g_nCarPerfSim_ElapsedTime_fx16 = g_nPhys_StepDt + g_nCarPerfSim_ElapsedTime_fx16;
    } while (g_nCarPerfSim_ElapsedTime_fx16 < g_nCarPerfSim_DurationBrake_fx16);

    const int32_t last = field[1];
    for (; field >= g_anCarPerfTab_BrakeDecelBySpeed; --field) *field = last;
}
GP4_IMPL(0x004407d3, CarPerfTab_BuildDecelTable_Braking, "regs(esi:ptr[0x420]:{*bytes, 0x98:i32{=0}, 0xb2:u16{=0x1f4,0x258,0x2bc}}, edi:u32) -> (); gfields={0x00622426:u8{=0,1}, 0x0060384c:i32{=0x440}, 0x006037b8:i32{=0x500,0x2000,0x6000,0x8000}}; model=0x418138+0x40489c")
