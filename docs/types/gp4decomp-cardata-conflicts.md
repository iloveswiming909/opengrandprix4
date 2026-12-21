# gp4-decomp CarDynamicData conflicts

Step 5 of `docs/tasks/GP4DECOMP-IMPORT.md`. The comparison input was deoka31/gp4-decomp
`src/include/gp4_car.h` (MIT; compared revision 1ae0becb86ef) plus the annotated assembly modules; our input was the adopted
`include/gp4/types/CarDynamicData.h`. The proposal copies the adopted header and renames fields
only; none of the width, grouping or meaning questions below is settled by the laptop.

Proposed renames: 53. Full offset-by-offset table: `docs/types/gp4decomp-cardata.tsv`.

## Width, grouping and representation questions for the lead

| offset(s) | issue | evidence and call needed |
|---|---|---|
| 0x010,0x014 | angle X/Y representation | gp4-decomp splits each dword into two words (the high words are wAngle_12/wAngle_16); the adopted header keeps dword angleX/angleY. Unlike angleZ/speed, no high-word aliases exist yet. |
| 0x00c,0x098 | fixed-point word pairs already unioned | gp4-decomp splits angleZ and speed into fraction/high-word pairs. The adopted header already has high-word union aliases; 0x00e and 0x09a are renamed in this proposal, while the low fractions remain implementation detail. |
| 0x09c | pitLaneState uint16_t vs byte flags | gp4-decomp keeps 0x09c and 0x09d as separate bytes; ours widened 0x09c under the straddle rule. The byte accesses dominate, but the lead owns whether a union view is wanted. |
| 0x0ca..0x0cb | byte pair vs word | gp4-decomp has separate bytes bFlags_CA/bFlags_CB. The adopted union already represents the word and the high byte, so this is representation evidence rather than a new layout request. |
| 0x148,0x14c | dwords vs word pairs | gp4-decomp splits each dword into two words (0x14a/0x14e are the high words); neither project has a proven meaning for them, so this is representation only. |
| 0x199..0x19b | three scalars vs u8[3] | gp4-decomp groups the scheduled pit-stop laps as aPitStopLap[3]; ours names the three bytes individually. Same bytes, grouping only. |
| 0x218..0x21b | wheelsB dword vs four bytes | gp4-decomp keeps four separate bytes; ours has a partial dword WheelsB field. Accepted evidence is byte access, but the lead owns the representation. |
| 0x110,0x114,0x118,0x124,0x128,0x12c,0x130 | typed car pointers vs uint32_t | gp4-decomp types these as GP4_Car*; ours keeps uint32_t placeholders. Widths agree, so this is a type-quality question rather than a layout conflict. |
| 0x240 | u8 wheelWetness[4] vs uint32_t | gp4-decomp types one wetness byte per wheel and its comments say so (car_sound_records.asm, car_effectbits_part_mass.asm); ours is a packed dword. |
| 0x2bc..0x2cb | u32 wheelLoadSmoothed[4] vs four int32 scalars | gp4-decomp groups the smoothed wheel loads; ours has four separately widened scalars. Same byte span, grouping/sign question. |
| 0x188,0x2cc,0x2dc,0x2ec,0x2fc,0x30c,0x31c,0x32c,0x33c,0x34c,0x35c,0x36c,0x37c,0x38c,0x39c,0x3ac,0x3bc,0x3cc,0x3dc,0x3ec,0x3fc | per-wheel dword arrays | gp4-decomp types these as u32/s32[4]. Most of ours are byte[16] compatibility arrays because GP4PP's WheelsD layout was not imported; 0x36c..0x378 are four scalars. Accepted-code dword accesses support the gp4-decomp element width, but the lead must choose the representation. |

## Signedness questions

gp4-decomp types these renamed scalar fields as signed while ours is unsigned: 0x094, 0x0a0,
0x0b6, 0x0da, 0x0de, 0x100, 0x11c, 0x11e, 0x13c, 0x144, 0x1a0, 0x1a4, 0x24c, 0x24e and 0x28c
(and signed dword wheel speeds at 0x39c). It also types already-named 0x090, 0x0d8, 0x0f6 and the
gear bytes as signed. No signedness is changed in the proposal.

## gp4-decomp names not proposed

- 0x0ea `wState_EA` and 0x1f6 `bCount_1F6` are still offset-keyed rather than explanatory.
- 0x240 `aWheelWetness` and 0x2bc `aAdwWheelLoadSmoothed` are semantically strong but are left
  unnamed until the lead chooses the representation (see the width/grouping table).
- 0x012 `wAngle_12` and 0x016 `wAngle_16` are names only in a formal sense; they have no proven
  meaning beyond being angle high words.

## Meaning disagreements for the lead

| offset(s) | ours vs gp4-decomp | evidence |
|---|---|---|
| 0x054 | timerBlackFlag vs warning end time | gp4-decomp leaves the header field unnamed, but plank_jacks_wheel_state.asm says the warning ends when this time is reached and ties it to car+0x83 bit 4, not specifically to a black flag. |
| 0x064 | carHeight vs pitSceneMask | pitbox_profile_pitstop_service.asm calls this the random pit-scene mask (race only); GP4PP's carHeight looks wrong. |
| 0x090 | segPosX vs lateralOffset | gp4-decomp consistently treats this as lateral offset in the segment frame, not an X coordinate. |
| 0x092 | segPosY vs posInSeg | gp4-decomp consistently treats this as distance/position along the segment, not a Y coordinate. |
| 0x096 | segDist vs posInSegOnLane | the meaning is close, but gp4-decomp distinguishes position on the car's own lane from plain segment distance. |
| 0x0fd | teamIndex_0x0FD vs pitBoxIndex | car_fuel_strategy_init.asm and pitbox_profile_pitstop_service.asm identify the pit-box number/index; team index is not the evidenced meaning. |
| 0x202 | carID_0x202 vs slotIndex | gp4-decomp calls it the car-array slot index (0..21). That may be what GP4PP meant by carID, but the precise name is slotIndex. |
| 0x214 | wheelsB_0x214 vs unreferenced pad | gp4-decomp has pad_214[4] and its notes call the per-wheel byte table unknown; this neither confirms GP4PP's WheelsB nor gives a better proven name. |
| 0x32c | susensionTravel vs springDeflection | gp4-decomp's comments call x=car+0x32c the spring deflection; our field name is both misspelt and less precise. |
| 0x3ec,0x3fc | wddSlowRebound2/wddSlowBump2 vs damper knee force | car_setup_wheels_gears.asm says the pair are damper force at the knee and are written, never read; that contradicts GP4PP's second slow rebound/bump interpretation. |
| 0x415 | racePos vs race-order index x2 | the assembly notes show a live rank/order value stored as 2*r, not merely an initial value as gp4-decomp's header suffix Init suggests. Either way the x2 scale is missing from our name. |
| 0x416 | segDist_0x416 vs racingLineHeading | several geometry and racing-line modules call this the absolute racing-line heading at the car position, not a segment distance. |

## Useful agreements that needed no rename

- 0x198/0x199 scheduled pit stops
- 0x19c fuel amount
- 0x1c6 gear ratios
- 0x1e2 brake balance
- 0x244 engine temperature
- 0x24a brake command
- 0x2ec wheel load
- 0x2fc wheel ride height
- 0x35c packers
- 0x40c/0x410 anti-roll bars

## Existing non-placeholder names replaced

Most renames are of `unk_` placeholders. The exceptions are GP4PP placeholder-style or vague
timer/flag names whose gp4-decomp evidence is more precise: 0x0c0 timeAbsLast -> lapStartTime,
0x1e4 timerFailure -> failureStageTime, 0x1f0 timer1F0 -> returnLockUntil, 0x1f5 flags1F5 ->
aiMistakeRollSkipCount, 0x1f7 flags1F7 -> wallContactTimer, 0x1fc timer1FC -> pitTimeShowUntil
and 0x274 timer274 -> pitStopStartOrDuration. The `wheelsD`/`wdd` array names are GP4PP
compatibility names; the table below keeps the original gp4-decomp spelling beside each rename.

## Proposed renames

| offset | adopted name | proposed name | gp4-decomp name | evidence files |
|---|---|---|---|---|
| 0x00e | unk_00e | yawAngle | wYawAngle | ai_freephys_recovery.asm,ai_lane_steer_trackmodel.asm,aitraffic_lanefree_yield_defend.asm (+19 more) |
| 0x07e | unk_07e | pitBoxApproachMode | bPitBoxApproachMode | pitbox_profile_pitstop_service.asm,pitstop_statemachine_pitguide.asm |
| 0x094 | unk_094 | racingLineLateralOffset | nRacingLineLatOffset | ai_lane_steer_trackmodel.asm,aitraffic_follow_lanefree.asm,aitraffic_lanefree_yield_defend.asm (+12 more) |
| 0x09a | unk_09a | speed16 | nSpeed | ai_lane_steer_trackmodel.asm,aiperf_strategy_passzones.asm,aispeed_brake_integrate.asm (+34 more) |
| 0x0a0 | unk_0a0 | shiftDriveScale | nShiftDriveScale | car_physics_tick_sim_step.asm,carperf_failure_tyresets.asm,cornerspeed_mistakes_driveforce.asm (+2 more) |
| 0x0a2 | unk_0a2 | averageTyreGrip | wAvgTyreGrip | aispeed_brake_integrate.asm,carperf_failure_tyresets.asm,corner_speed.asm (+3 more) |
| 0x0b0 | unk_0b0 | edgeLimitThisSide | wEdgeLimitThisSide | ai_freephys_recovery.asm,ai_lane_steer_trackmodel.asm,aitraffic_follow_lanefree.asm (+16 more) |
| 0x0b6 | unk_0b6 | aiMistakePressure | nAiMistakePressure | aitraffic_pass_follow_pitzone.asm,cornerspeed_mistakes_driveforce.asm |
| 0x0ba | unk_0ba | averageWheelWetness | wAvgWheelWetness | aispeed_brake_integrate.asm,car_physics_tick_sim_step.asm,corner_speed.asm (+1 more) |
| 0x0bc | unk_0bc | cornerSpeedSqDiff | dwCornerSpeedSqDiff_BC | aispeed_brake_integrate.asm,aitraffic_pass_follow_pitzone.asm,cornerspeed_mistakes_driveforce.asm |
| 0x0c0 | timeAbsLast | lapStartTime | dwLapStartTime | driverswitch_nonrace_handover.asm,hud_timing_bridges.asm,lap_events_radio.asm (+1 more) |
| 0x0d0 | unk_0d0 | speedSquaredHigh | dwSpeedSqHi | aitraffic_pass_follow_pitzone.asm,car_physics_tick_sim_step.asm |
| 0x0da | unk_0da | accelerationPerTick | nAccelPerTick | aispeed_brake_integrate.asm,aitraffic_lanefree_yield_defend.asm,car_physics_tick_sim_step.asm (+4 more) |
| 0x0de | unk_0de | distancePerTick | nDistPerTick | aitraffic_pass_follow_pitzone.asm,aitraffic_react_sidestep.asm,car_physics_tick_sim_step.asm (+3 more) |
| 0x100 | unk_100 | cornerMaxSpeed | nCornerMaxSpeed | aispeed_brake_integrate.asm,aitraffic_lanefree_yield_defend.asm,cornerspeed_mistakes_driveforce.asm |
| 0x11c | unk_11c | usableWidthNegative | nUsableWidthNeg | ai_lane_steer_trackmodel.asm,aitraffic_passside_latpos.asm,aitraffic_passzone_side.asm (+8 more) |
| 0x11e | unk_11e | usableWidthPositive | nUsableWidthPos | aitraffic_lanestate_dispatch.asm,aitraffic_react_sidestep.asm,car_physics_tick_sim_step.asm (+1 more) |
| 0x13c | unk_13c | aiCornerSpeedVariance | nAiCornerSpeedVariance_13C | cornerspeed_mistakes_driveforce.asm |
| 0x140 | unk_140 | cornerBlendFactor | wCornerBlendFactor_140 | aitraffic_pass_follow_pitzone.asm,aitraffic_react_sidestep.asm,cornerspeed_mistakes_driveforce.asm |
| 0x144 | unk_144 | cornerReferenceSpeed | nCornerRefSpeed_144 | cornerspeed_mistakes_driveforce.asm |
| 0x146 | unk_146 | effectiveSegmentLength | wSegEffLength | ai_lane_steer_trackmodel.asm,car_physics_tick_sim_step.asm,car_placement_math.asm (+2 more) |
| 0x168 | unk_168 | baseMassOverride | wBaseMassOverride | car_effectbits_part_mass.asm,car_fuel_strategy_init.asm |
| 0x176 | unk_176 | extraDeceleration | wExtraDecel | aispeed_brake_integrate.asm,corner_speed.asm |
| 0x188 | wheelsD_0x188 | tyreWear | aAdwTyreWear | car_physics_step_fullmodel.asm,carperf_failure_tyresets.asm,carphys_accel_integrate_ffb.asm |
| 0x1a0 | unk_1a0 | currentLateralRatioQ14 | nLatRatioRefToEdgeQ14 | ai_freephys_recovery.asm,ai_lane_steer_trackmodel.asm,aispeed_brake_integrate.asm (+7 more) |
| 0x1a4 | unk_1a4 | targetLateralRatioQ14 | nLatRatioRefToEdge2Q14 | ai_lane_steer_trackmodel.asm,car_track_geometry.asm |
| 0x1ae | unk_1ae | shiftTimeLeft | wShiftTimeLeft | car_physics_tick_sim_step.asm,datalog_autogear_shift.asm,engine_power_clutch_drivetrain.asm (+1 more) |
| 0x1e4 | timerFailure | failureStageTime | dwFailStageTime | carperf_failure_tyresets.asm |
| 0x1f0 | timer1F0 | returnLockUntil | dwReturnLockUntil | ai_freephys_recovery.asm |
| 0x1f5 | flags1F5 | aiMistakeRollSkipCount | bAiMistakeRollSkipCount | cornerspeed_mistakes_driveforce.asm |
| 0x1f7 | flags1F7 | wallContactTimer | bWallContactTimer | car_physics_tick_sim_step.asm,carwall_damage_parts.asm,lcd_msg_freephys_sim_step.asm |
| 0x1fc | timer1FC | pitTimeShowUntil | dwPitTimeShowUntil | lap_events_radio.asm |
| 0x20c | unk_20c | networkOwnerPeer | bNetOwnerPeer | car_fuel_strategy_init.asm,netsync_peers_tick.asm |
| 0x234 | unk_234 | cornerIndex | bCornerIdx | aispeed_brake_integrate.asm,aitraffic_lanefree_yield_defend.asm,aitraffic_pass_follow_pitzone.asm (+1 more) |
| 0x238 | unk_238 | launchDriveScale | wThrottleScale_238 | aispeed_brake_integrate.asm,car_effectbits_part_mass.asm,session_airuns_clock_startlights.asm |
| 0x24c | unk_24c | maxDriveForce | nMaxDriveForce | aispeed_brake_integrate.asm,car_physics_tick_sim_step.asm,carperf_failure_tyresets.asm (+1 more) |
| 0x24e | unk_24e | maxBrakeForce | nMaxBrakeForce | aispeed_brake_integrate.asm,corner_speed.asm |
| 0x25e | unk_25e | physicsBodySlot | bPhysBodySlot | car_effectbits_part_mass.asm,car_fuel_strategy_init.asm,car_physics_step_fullmodel.asm (+3 more) |
| 0x274 | timer274 | pitStopStartOrDuration | dwPitStopStartOrDuration | lap_events_radio.asm,pitbox_profile_pitstop_service.asm,session_cars_quat14.asm |
| 0x28c | unk_28c | yawRate | nYawRate | car_fuel_strategy_init.asm,fuel_braketemp_spray_steerwheel.asm,lcd_msg_freephys_sim_step.asm |
| 0x29c | unk_29c | laneHoldTimer | dwGateTime_29C | aitraffic_lanestate_dispatch.asm,aitraffic_pass_follow_pitzone.asm |
| 0x2bb | unk_2bb | wheelsOnPitSegmentMask | bWheelsOnPitSegMask | ground_contact_wheels.asm,ground_frame_transforms.asm,lcd_msg_freephys_sim_step.asm (+1 more) |
| 0x2cc | wddSprings | springRate | aAdwSpringRate | car_setup_wheels_gears.asm,carphys_substeps_steerhelp.asm,corner_speed.asm (+1 more) |
| 0x2dc | wddRideHeight | rideHeightSetup | aAdwSetup_2DC | car_setup_wheels_gears.asm,carphys_substeps_steerhelp.asm,ground_contact_wheels.asm |
| 0x31c | unk_31c | tyreDeflection | aAdwTyreDeflection | car_setup_wheels_gears.asm,susp_forces_body_substep.asm |
| 0x33c | unk_33c | suspensionStaticOffset | aAdwSuspStaticOfs | car_setup_wheels_gears.asm,rigidbody_contact_shape.asm,susp_forces_body_substep.asm |
| 0x37c | unk_37c | groundBumpPrevious | aAdwGroundBumpPrev | car_physics_step_fullmodel.asm,carphys_accel_integrate_ffb.asm,datalog_autogear_shift.asm (+3 more) |
| 0x39c | wddWheelSpeed | wheelSpeed | aWheelSpeed | car_physics_step_fullmodel.asm,car_physics_tick_sim_step.asm,car_queries_session_init.asm (+4 more) |
| 0x3ac | wddSlowRebound | slowRebound | aAdwSetup_3AC | car_setup_wheels_gears.asm,susp_forces_body_substep.asm |
| 0x3bc | wddFastRebound | fastRebound | aAdwSetup_3BC | car_setup_wheels_gears.asm,susp_forces_body_substep.asm |
| 0x3cc | wddSlowBump | slowBump | aAdwSetup_3CC | car_setup_wheels_gears.asm,susp_forces_body_substep.asm |
| 0x3dc | wddFastBump | fastBump | aAdwSetup_3DC | car_setup_wheels_gears.asm |
| 0x41b | unk_41b | aiMistakeTriggerSegments | bAiMistakeTriggerSegs | cornerspeed_mistakes_driveforce.asm |
