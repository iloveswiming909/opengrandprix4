#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

// CarPerfTab_BuildAccelTable_FullThrottle (0x004405a4)
//
// Builds the full-throttle acceleration-by-speed table for the reference car in esi,
// standing on the track segment in edi. It puts the car in first gear at full throttle
// from rest, then repeatedly runs the full physics step (0x00418138) and the speed
// derivation (0x0040489c); each step turns the measured force/mass into an acceleration
// and fills every table slot whose speed lies below the new speed by interpolating
// between the previous and the current (speed, acceleration) point. The run ends when
// the simulated time reaches g_nCarPerfSim_DurationAccel_fx16 or the table is full.
// Finally the slots above the last non-zero entry are extrapolated with the last slope.
//
// The original is hand-written assembly: a pushal/popal clear of the table, then the
// loop. The single caller (0x0044054e) reads no register or flag after the call, so the
// routine declares no outputs; every register the callees need is threaded explicitly.

#define g_nCarPhys_SteerAngleAtTickStart_NoReader GP4_GLOBAL(int32_t, 0x0060355c)
#define g_nCarPerfSim_DurationAccel_fx16 GP4_GLOBAL(int32_t, 0x006037b4)
#define g_nCarPerfSim_ElapsedTime_fx16 GP4_GLOBAL(int32_t, 0x006037c0)
#define g_nCarPerfSim_FieldsThisStep GP4_GLOBAL(int32_t, 0x006037c4)
#define g_nCarPerfSim_CurAccel GP4_GLOBAL(int32_t, 0x006037c8)
#define g_nCarPerfSim_CurSpeed GP4_GLOBAL(int32_t, 0x006037cc)
#define g_nCarPerfSim_PrevAccel GP4_GLOBAL(int32_t, 0x006037d0)
#define g_nCarPerfSim_PrevSpeed GP4_GLOBAL(int32_t, 0x006037d4)
#define g_nCarPerfSim_MaxFieldsPerStepAccel_NoReader GP4_GLOBAL(int32_t, 0x006037d8)
#define g_nPhys_StepDt GP4_GLOBAL(int32_t, 0x0060384c)
#define g_bCarPerfTab_UseHeavyVariant GP4_GLOBAL(uint8_t, 0x00622426)
#define g_nAero_DragForceGround_Z GP4_GLOBAL(int32_t, 0x00637fac)
#define g_nCarPhys_ForceSumGroundZ GP4_GLOBAL(int32_t, 0x00637fd0)
#define g_anCarPerfTab_AccelBySpeed GP4_ARRAY(int32_t, 0x00639654)

// FUNCTION: GP4 0x004405a4
void __cdecl CarPerfTab_BuildAccelTable_FullThrottle(gp4::Regs* r) {
    CarDynamicData* car = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));

    // pushal/popal rep stosd: clear the 0x168-entry light table.
    for (int32_t i = 0; i < 0x168; ++i) g_anCarPerfTab_AccelBySpeed[i] = 0;

    car->digitalControl = 0;
    car->digitalControl |= 1;  // throttle, 75 %
    car->currentGear = 1;
    car->engineRPM = 0x2ee0;   // 12000
    car->unk_0a0 = 0x4000;
    car->flags_0x7B |= 2;      // engine on
    car->flags_0x0FE |= 0x20;
    car->flags_0x0CE &= 0xfe;

    g_nCarPhys_SteerAngleAtTickStart_NoReader = 0;
    g_nCarPerfSim_PrevAccel = 0x400;
    g_nCarPerfSim_PrevSpeed = 0;
    car->unk_36c = 0;
    car->unk_370 = 0;
    car->unk_374 = 0;
    car->unk_378 = 0;
    GP4_GLOBAL(int32_t, 0x00638114) = 0;  // wheel work +0x3c of the four wheels
    GP4_GLOBAL(int32_t, 0x00638414) = 0;
    GP4_GLOBAL(int32_t, 0x00638714) = 0;
    GP4_GLOBAL(int32_t, 0x00638a14) = 0;

    // The heavy variant fills a second table 0x168 entries above the light one; the final
    // extrapolation below always scans the light table, exactly as the original does.
    const int32_t heavy = (g_bCarPerfTab_UseHeavyVariant != 0) ? 1 : 0;
    int32_t* table = g_anCarPerfTab_AccelBySpeed + heavy * 0x168;

    int32_t speedCursor = 0;
    g_nCarPerfSim_ElapsedTime_fx16 = 0;
    g_nCarPerfSim_MaxFieldsPerStepAccel_NoReader = 0;

    for (;;) {
        gp4::Regs c = *r;
        gp4::call_regs(0x00418138, c);  // Car_PhysicsStep_FullModel_ESI
        gp4::call_regs(0x0040489c, c);  // Car_CalcSpeedFromVelocityVector (writes car->speed)

        g_nCarPerfSim_CurSpeed = car->speed;

        // accel = ((ForceSumGroundZ - DragForceGround_Z) << 11) / weight >> 8, signed.
        const int32_t forceDiff = static_cast<int32_t>(
            static_cast<uint32_t>(g_nCarPhys_ForceSumGroundZ) -
            static_cast<uint32_t>(g_nAero_DragForceGround_Z));
        int32_t rem;
        const int32_t quotient = gp4::idiv64(
            static_cast<int64_t>(forceDiff) * 2048,
            static_cast<int32_t>(static_cast<uint32_t>(car->weight)), &rem);
        int32_t accel = quotient >> 8;
        if (accel < 0) accel = 0;
        if (accel < 0x800 && speedCursor < 0xb000000) accel = 0x800;
        g_nCarPerfSim_CurAccel = accel;

        g_nCarPerfSim_FieldsThisStep = 0;
        bool tableFull = false;
        while (speedCursor < g_nCarPerfSim_CurSpeed) {
            int32_t den = static_cast<int32_t>(
                static_cast<uint32_t>(g_nCarPerfSim_CurSpeed) -
                static_cast<uint32_t>(g_nCarPerfSim_PrevSpeed));
            if (den == 0) den = 1;
            const int32_t dSpeed = static_cast<int32_t>(
                static_cast<uint32_t>(speedCursor) -
                static_cast<uint32_t>(g_nCarPerfSim_PrevSpeed));
            const int32_t dAccel = static_cast<int32_t>(
                static_cast<uint32_t>(g_nCarPerfSim_CurAccel) -
                static_cast<uint32_t>(g_nCarPerfSim_PrevAccel));
            int32_t rem2;
            const int32_t step = gp4::idiv64(
                static_cast<int64_t>(dSpeed) * static_cast<int64_t>(dAccel), den, &rem2);
            *table = step + g_nCarPerfSim_PrevAccel;
            ++table;
            ++g_nCarPerfSim_FieldsThisStep;
            speedCursor += 0x400000;
            if (speedCursor >= 0x5a000000) {  // table index 0x168: full
                tableFull = true;
                break;
            }
        }
        if (tableFull) break;

        if (g_nCarPerfSim_MaxFieldsPerStepAccel_NoReader < g_nCarPerfSim_FieldsThisStep)
            g_nCarPerfSim_MaxFieldsPerStepAccel_NoReader = g_nCarPerfSim_FieldsThisStep;
        g_nCarPerfSim_PrevAccel = g_nCarPerfSim_CurAccel;
        g_nCarPerfSim_PrevSpeed = g_nCarPerfSim_CurSpeed;
        g_nCarPerfSim_ElapsedTime_fx16 += g_nPhys_StepDt;
        if (!(g_nCarPerfSim_ElapsedTime_fx16 < g_nCarPerfSim_DurationAccel_fx16)) break;
    }

    // Extrapolate the slots above the last filled one with the last slope, unless the last
    // filled slot is the final one or lies below 0xdc.
    {
        int32_t idx = 0x167;
        while (g_anCarPerfTab_AccelBySpeed[idx] == 0) {
            --idx;
            if (idx < 0) goto done;
        }
        if (idx == 0x167) goto done;
        if (idx < 0xdc) goto done;
        int32_t value = g_anCarPerfTab_AccelBySpeed[idx];
        int32_t delta = value - g_anCarPerfTab_AccelBySpeed[idx - 1];
        ++idx;
        do {
            value += delta;
            if (value < 0) value = 0;
            g_anCarPerfTab_AccelBySpeed[idx] = value;
            ++idx;
        } while (idx != 0x168);
    }
done:
    return;
}
GP4_IMPL(0x004405a4, CarPerfTab_BuildAccelTable_FullThrottle,
         "regs(esi:ptr[0x420]:{*bytes, 0x98:i32{=0}, 0xb2:u16{=0x1f4,0x258,0x2bc}}, edi:u32) -> (); gfields={0x00622426:u8{=0,1}, 0x0060384c:i32{=0x440}, 0x006037b4:i32{=0x500,0x2000,0x6000,0x8000}}; model=0x418138+0x40489c")
