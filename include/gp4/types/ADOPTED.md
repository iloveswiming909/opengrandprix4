# Adopted shared types

Written by `tools/adopt_types.py`. Each header was copied from `include/gp4/types/proposed/` (the laptop's drafts) after it compiled on MSVC 19.44 x86 and `tools/check_types.py` found no straddling access by today's accepted code. Status words are the proposal's (see `docs/types/README.md`): confirmed, probable, partial, declared, provisional. The last column is the desktop's check today.

## Fields

| header | struct | offset | bytes | field | status | desktop check |
|---|---|---|---|---|---|---|
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x0 | 4 | `vtable` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x4 | 4 | `unk_004` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x8 | 4 | `unk_008` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0xc | 4 | `link_00c` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x10 | 4 | `unk_010` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x14 | 4 | `table_014` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x18 | 4 | `entries_018` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x2c | 4 | `channelFlags` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x36 | 2 | `channelCount` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x3b | 1 | `flag_03b` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x3c | 1 | `busy` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x3d | 1 | `flag_03d` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x40 | 4 | `state_040` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x44 | 4 | `unk_044` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x48 | 4 | `unk_048` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x4c | 4 | `mode_04c` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x50 | 4 | `table_050` | declared | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x58 | 4 | `table_058` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x5c | 4 | `table_05c` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x71 | 1 | `active_071` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x72 | 2 | `next_072` | confirmed | not seen by the linear this-scan |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0xf4 | 4 | `unk_0f4` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x130 | 48 | `block_130` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x190 | 20 | `byteTable` | partial | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x1a4 | 4 | `unk_1a4` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x1cc | 4 | `object_1cc` | declared | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x1d0 | 4 | `listener` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x25c | 4 | `buffers` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x260 | 4 | `buffers3d` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x264 | 4 | `unk_264` | confirmed | not seen by the linear this-scan |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x274 | 1 | `flag_274` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x278 | 4 | `unk_278` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x284 | 4 | `eaxListener` | confirmed | not seen by the linear this-scan |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x288 | 1 | `unk_288` | declared | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x289 | 1 | `flag_289` | confirmed | not seen by the linear this-scan |
| CGP4AdvancedCarShader | CGP4AdvancedCarShader | 0x60 | 1 | `field_60` | confirmed | exact use |
| CGP4AdvancedCarShader | CGP4AdvancedCarShader | 0x61 | 1 | `field_61` | confirmed | exact use |
| CGP4AdvancedCarShader | CGP4AdvancedCarShader | 0x64 | 4 | `field_64` | confirmed | exact use |
| CGP4AdvancedCarShader | CGP4AdvancedCarShader | 0x68 | 4 | `field_68` | confirmed | exact use |
| CGP4CarShader | CGP4CarShader | 0x60 | 1 | `field_60` | confirmed | exact use |
| CGP4CarShader | CGP4CarShader | 0x61 | 1 | `field_61` | confirmed | exact use |
| CGP4CarShader | CGP4CarShader | 0x64 | 4 | `field_64` | confirmed | exact use |
| CGP4CarShadowShader | CGP4CarShadowShader | 0x60 | 4 | `unk_60` | confirmed | exact use |
| CGP4CockpitShader | CGP4CockpitShader | 0x60 | 1 | `field_60` | confirmed | exact use |
| CGP4HeatShader | CGP4HeatShader | 0x60 | 4 | `field_60` | confirmed | exact use |
| CGP4LightMapShader | CGP4LightMapShader | 0x60 | 1 | `field_60` | confirmed | exact use |
| CGP4ReflectionShader | CGP4ReflectionShader | 0x60 | 1 | `field_60` | confirmed | exact use |
| CGP4ReflectionShader | CGP4ReflectionShader | 0x64 | 4 | `field_64` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x0 | 4 | `vtable` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x4 | 1 | `unk_04` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x5 | 1 | `unk_05` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x8 | 4 | `unk_08` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0xc | 4 | `unk_0c` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x10 | 4 | `unk_10` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x14 | 4 | `name` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x18 | 64 | `unk_18` | confirmed | not seen by the linear this-scan |
| CGP4Shader | CGP4Shader | 0x58 | 4 | `unk_58` | confirmed | exact use |
| CGP4Shader | CGP4Shader | 0x5c | 4 | `unk_5c` | confirmed | exact use |
| CGP4ShadowShader | CGP4ShadowShader | 0x60 | 4 | `field_60` | confirmed | exact use |
| CGP4ShadowShader | CGP4ShadowShader | 0x64 | 4 | `field_64` | confirmed | exact use |
| CGP4SingleTextureShader | CGP4SingleTextureShader | 0x60 | 1 | `field_60` | confirmed | exact use |
| CGP4SteeringWheelShader | CGP4SteeringWheelShader | 0x60 | 4 | `field_60` | confirmed | exact use |
| CGP4TexGenShader | CGP4TexGenShader | 0x60 | 4 | `field_60` | confirmed | exact use |
| CGP4TrackShader | CGP4TrackShader | 0x60 | 4 | `field_60` | confirmed | exact use |
| CGP4VertexBlendShader | CGP4VertexBlendShader | 0x60 | 1 | `field_60` | confirmed | exact use |
| CGP4WorldShader | CGP4WorldShader | 0x61 | 1 | `field_61` | confirmed | exact use |
| CGP4WorldShader | CGP4WorldShader | 0x62 | 1 | `field_62` | confirmed | exact use |
| CGP4WorldShader | CGP4WorldShader | 0x68 | 4 | `field_68` | confirmed | exact use |
| CarDynamicData | CarDynamicData | 0x0 | 4 | `posX` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x4 | 4 | `posY` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8 | 4 | `posZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc | 4 | `angleZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10 | 4 | `angleX` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x14 | 4 | `angleY` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x18 | 2 | `speedAngleZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c | 4 | `pSeg` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20 | 4 | `timeLastSplit1` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24 | 4 | `timeLastSplit2` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x28 | 4 | `timeLast` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c | 4 | `timeBestSplit1` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x30 | 4 | `timeBestSplit2` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x34 | 4 | `timeBest` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x38 | 4 | `timePrevBest` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3c | 4 | `steer` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x40 | 4 | `missingCarParts` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x44 | 4 | `prevMissingCarParts` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x48 | 4 | `unk_048` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x4c | 4 | `timerLeds` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x50 | 4 | `timer_0x050` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x54 | 4 | `timerBlackFlag` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x58 | 2 | `massCentroidX` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x5a | 2 | `massCentroidY` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x5c | 2 | `massCentroidZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x5e | 2 | `forceFeedback` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x60 | 2 | `fuelLaps` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x62 | 2 | `engineRPM` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x64 | 2 | `carHeight` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x66 | 2 | `segNrDist_0x066` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x68 | 2 | `segNr` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6a | 2 | `steerRaw` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6c | 1 | `brakeRaw` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6d | 1 | `clutchRaw` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6e | 1 | `throttleRaw` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6f | 1 | `digitalControl` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x70 | 1 | `currentLap` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x71 | 1 | `flags_0x71` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x72 | 1 | `currentGear` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x73 | 1 | `teamIndex` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x74 | 1 | `split` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x75 | 1 | `failureWheel` | declared | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x76 | 1 | `unk_076` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x78 | 1 | `drivingAids` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7a | 1 | `flags_0x7A` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7b | 1 | `flags_0x7B` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7c | 1 | `id` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7d | 1 | `trackOrderIndex` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7e | 1 | `unk_07e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7f | 1 | `tyreCompoundIndex` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x80 | 1 | `flagsDamage1` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x81 | 1 | `flagsDamage2` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x82 | 1 | `flagsLeds` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x83 | 1 | `flagsRaceFlags` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x84 | 1 | `failureType` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x85 | 1 | `warning` | declared | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x86 | 1 | `flags_0x086` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x87 | 1 | `flags_0x087` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x88 | 1 | `lcdRenderFlags_0x088` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x89 | 1 | `lcdRenderFlags_0x089` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8a | 1 | `lcdRenderFlags_0x08A` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8b | 1 | `lcdRenderFlags_0x08B` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8d | 1 | `pitFlags` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8f | 1 | `unk_08f` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x90 | 2 | `segPosX` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x92 | 2 | `segPosY` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x94 | 2 | `unk_094` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x96 | 2 | `segDist` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x98 | 4 | `speed` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x9c | 2 | `pitLaneState` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x9e | 1 | `failureLapNr` | declared | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x9f | 1 | `failureSeg` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa0 | 2 | `unk_0a0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa2 | 2 | `unk_0a2` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa4 | 4 | `speedX` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa8 | 4 | `speedY` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xac | 4 | `unk_0ac` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb0 | 2 | `unk_0b0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb2 | 2 | `weight` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb4 | 2 | `steerAfterSH` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb6 | 2 | `unk_0b6` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb8 | 2 | `unk_0b8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xba | 2 | `unk_0ba` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xbc | 4 | `unk_0bc` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc0 | 4 | `timeAbsLast` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc4 | 2 | `dragRelated_0x0C4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc6 | 2 | `unk_0c6` | partial | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc8 | 2 | `unk_0c8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xca | 2 | `unk_0ca` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xcc | 1 | `flags_0x0CC` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xcd | 1 | `flags_0x0CD` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xce | 1 | `flags_0x0CE` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xcf | 1 | `ctrlFlags_0x0CF` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xd4 | 2 | `unk_0d4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xd6 | 2 | `weightFactor` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xd8 | 2 | `ccSpeed` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xda | 2 | `unk_0da` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xdc | 2 | `unk_0dc` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xde | 2 | `unk_0de` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe0 | 2 | `unk_0e0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe2 | 2 | `numFeetIntoLap` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe4 | 1 | `pitSeq` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe5 | 1 | `flags_0x0E5` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe6 | 1 | `analogControl` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe7 | 1 | `flags_0x0E7` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe8 | 2 | `unk_0e8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xea | 2 | `unk_0ea` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xec | 2 | `unk_0ec` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xee | 2 | `throttle` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf0 | 4 | `timerPitSeq` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf4 | 2 | `unk_0f4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf6 | 2 | `powerMultiplier` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf8 | 4 | `drivenDistInSegs` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xfd | 1 | `teamIndex_0x0FD` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xfe | 1 | `flags_0x0FE` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xff | 1 | `flags_0x0FF` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x100 | 2 | `unk_100` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x102 | 2 | `unk_102` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x104 | 4 | `setupDiff_0x104` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x108 | 2 | `unk_108` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10a | 2 | `unk_10a` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10c | 2 | `unk_10c` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10e | 2 | `grip` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x110 | 4 | `pCar_0x110` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x114 | 4 | `pCar_0x114` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x118 | 4 | `pCar_0x118` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x11c | 2 | `unk_11c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x11e | 2 | `unk_11e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x121 | 1 | `gear_0x121` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x122 | 1 | `flags_0x122` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x123 | 1 | `flags_0x123` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x124 | 4 | `pCar_0x124` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x128 | 4 | `pCar_0x128` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x12c | 4 | `pCar_0x12C` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x130 | 4 | `pCar_0x130` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x134 | 1 | `flags_0x134` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x135 | 1 | `flags_0x135` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x136 | 1 | `numPitstopsDone` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x137 | 1 | `flags_0x137` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x13c | 2 | `unk_13c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x13e | 2 | `unk_13e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x140 | 2 | `unk_140` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x142 | 2 | `unk_142` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x144 | 2 | `unk_144` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x146 | 2 | `unk_146` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x148 | 4 | `unk_148` | partial | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x14c | 4 | `unk_14c` | partial | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x150 | 4 | `unk_150` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x154 | 4 | `unk_154` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x158 | 4 | `unk_158` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x15c | 4 | `unk_15c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x160 | 1 | `tyreSetRel_0x160` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x161 | 1 | `flags_0x161` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x162 | 1 | `flags_0x162` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x163 | 1 | `flags_0x163` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x164 | 4 | `downforceRearWing` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x168 | 2 | `unk_168` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x16a | 2 | `downforceFrontWing` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x16c | 4 | `unk_16c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x170 | 2 | `unk_170` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x172 | 1 | `differential` | declared | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x173 | 1 | `ffScaling` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x174 | 2 | `unk_174` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x176 | 2 | `unk_176` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x178 | 1 | `steerHelp` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x179 | 1 | `flags_0x179` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x17a | 1 | `steerLSZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x17b | 1 | `throttleLSZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x17c | 4 | `time_0x17C` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x180 | 2 | `unk_180` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x182 | 2 | `unk_182` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x184 | 2 | `unk_184` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x186 | 2 | `unk_186` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x188 | 16 | `wheelsD_0x188` | partial | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x198 | 1 | `numScheduledPitstops` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x199 | 1 | `scheduledPitStop1_0x199` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x19a | 1 | `scheduledPitStop2_0x19A` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x19b | 1 | `scheduledPitStop3_0x19B` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x19c | 4 | `fuel` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1a0 | 4 | `unk_1a0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1a4 | 4 | `unk_1a4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1a8 | 4 | `unk_1a8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ac | 2 | `unk_1ac` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ae | 2 | `unk_1ae` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1b4 | 2 | `unk_1b4` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1b6 | 2 | `unk_1b6` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1b8 | 4 | `pSeg_0x1B8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1bc | 2 | `carOS_0x1BC` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1be | 2 | `unk_1be` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c0 | 2 | `unk_1c0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c2 | 2 | `unk_1c2` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c4 | 1 | `unk_1c4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c5 | 1 | `unk_1c5` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c6 | 7 | `gearRatios` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1cd | 1 | `numGears` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ce | 1 | `unk_1ce` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1cf | 1 | `unk_1cf` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d0 | 1 | `maxLock` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d1 | 1 | `steerRWS` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d2 | 1 | `brakeLSZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d3 | 1 | `clutchLSZ` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d4 | 4 | `time1D4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d8 | 4 | `timerPitSeq3` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1dc | 4 | `timerPitSeq2` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e0 | 2 | `unk_1e0` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e2 | 2 | `brakeBias` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e4 | 4 | `timerFailure` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e8 | 4 | `timer1E8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ec | 4 | `timer1EC` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f0 | 4 | `timer1F0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f5 | 1 | `flags1F5` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f6 | 1 | `unk_1f6` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f7 | 1 | `flags1F7` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f8 | 4 | `unk_1f8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1fc | 4 | `timer1FC` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x200 | 1 | `unk_200` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x201 | 1 | `index_0x201` | declared | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x202 | 1 | `carID_0x202` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x203 | 1 | `flags_0x203` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x204 | 2 | `physicsRelated_0x204` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x206 | 2 | `physicsRelated_0x206` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x208 | 2 | `physicsRelated_0x208` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20a | 2 | `unk_20a` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20e | 1 | `unk_20e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20f | 1 | `unk_20f` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x210 | 4 | `wheelsB_0x210` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x214 | 4 | `wheelsB_0x214` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x218 | 4 | `wheelsB_0x218` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x21c | 2 | `unk_21c` | partial | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x21e | 2 | `unk_21e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x220 | 4 | `timer220` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x224 | 2 | `fuelLaps_0x224` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x226 | 1 | `tyreSetSelLapsDone` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x227 | 1 | `rearWing` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x228 | 4 | `unk_228` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x22c | 4 | `unk_22c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x230 | 1 | `flags_0x230` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x231 | 1 | `flags_0x231` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x232 | 1 | `unk_232` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x233 | 1 | `unk_233` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x234 | 1 | `unk_234` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x235 | 1 | `counter_0x235` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x237 | 1 | `unk_237` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x238 | 2 | `unk_238` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x23a | 2 | `unk_23a` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x23c | 2 | `unk_23c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x23e | 2 | `unk_23e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x240 | 4 | `unk_240` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x244 | 4 | `engineTemperature` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x248 | 2 | `unk_248` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24a | 2 | `brake` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24c | 2 | `unk_24c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24e | 2 | `unk_24e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x250 | 4 | `timer250` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x254 | 4 | `unk_254` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x258 | 4 | `unk_258` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25c | 1 | `unk_25c` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25d | 1 | `unk_25d` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25e | 1 | `unk_25e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25f | 1 | `unk_25f` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x260 | 4 | `timer260` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x264 | 2 | `revsRel_0x264` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x266 | 1 | `diffDec` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x267 | 1 | `diffAcc` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x26a | 1 | `frontWing` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x26b | 1 | `unk_26b` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x26c | 4 | `unk_26c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x270 | 2 | `unk_270` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x272 | 1 | `unk_272` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x273 | 1 | `unk_273` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x274 | 4 | `timer274` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x278 | 2 | `unk_278` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x27a | 2 | `unk_27a` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x27c | 2 | `unk_27c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x27e | 2 | `unk_27e` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x280 | 2 | `unk_280` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x282 | 2 | `unk_282` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x284 | 4 | `unk_284` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x288 | 4 | `unk_288` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x28c | 4 | `unk_28c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x290 | 4 | `unk_290` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x294 | 1 | `unk_294` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x295 | 1 | `unk_295` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x296 | 2 | `unk_296` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x29c | 4 | `unk_29c` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2a0 | 4 | `timer2A0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2a4 | 4 | `unk_2a4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2a8 | 4 | `unk_2a8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2ac | 12 | `arTimer_0x2AC` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2b8 | 3 | `unk_2b8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2bb | 1 | `unk_2bb` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2bc | 4 | `unk_2bc` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c0 | 4 | `unk_2c0` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c4 | 4 | `unk_2c4` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c8 | 4 | `unk_2c8` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2cc | 16 | `wddSprings` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2dc | 16 | `wddRideHeight` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2ec | 16 | `tyreLoad_0x2EC` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2fc | 16 | `actualRideHeight` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x31c | 16 | `unk_31c` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x32c | 16 | `susensionTravel` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x33c | 16 | `unk_33c` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x34c | 16 | `unk_34c` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x35c | 16 | `adPackers` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x36c | 4 | `unk_36c` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x370 | 4 | `unk_370` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x374 | 4 | `unk_374` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x378 | 4 | `unk_378` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x37c | 16 | `unk_37c` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x38c | 16 | `unk_38c` | partial | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x39c | 16 | `wddWheelSpeed` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3ac | 16 | `wddSlowRebound` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3bc | 16 | `wddFastRebound` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3cc | 16 | `wddSlowBump` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3dc | 16 | `wddFastBump` | probable | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3ec | 16 | `wddSlowRebound2` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3fc | 16 | `wddSlowBump2` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x40c | 4 | `antiRollbarRear` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x410 | 4 | `antiRollbarFront` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x414 | 1 | `flags_0x414` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x415 | 1 | `racePos` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x416 | 2 | `segDist_0x416` | confirmed | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x41a | 1 | `controlMethodType` | provisional | adoption list: 315 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x41b | 1 | `unk_41b` | confirmed | adoption list: 315 rows, all accepted |
| Class_005fa138 | Class_005fa138 | 0xe0 | 20 | `member_0e0` | provisional | - |
| Class_005fa138 | Class_005fa138 | 0xf4 | 88 | `member_0f4` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x14c | 4 | `field_14c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x154 | 4 | `field_154` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x174 | 4 | `field_174` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x178 | 4 | `field_178` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x180 | 4 | `field_180` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x184 | 4 | `field_184` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x188 | 4 | `field_188` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x18c | 4 | `field_18c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5cc | 4 | `field_5cc` | confirmed | exact use |
| Class_005fa228 | Class_005fa228 | 0xf8 | 4 | `field_0f8` | confirmed | exact use |
| Class_005fa228 | Class_005fa228 | 0x128 | 64 | `member_128` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x168 | 64 | `member_168` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x1a8 | 44 | `member_1a8` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x1d4 | 44 | `member_1d4` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x200 | 44 | `member_200` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x22c | 52 | `member_22c` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x260 | 240 | `member_260` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x350 | 48 | `member_350` | provisional | - |
| Class_005fa228 | Class_005fa228 | 0x380 | 1 | `field_380` | confirmed | exact use |
| Class_005fa228 | Class_005fa228 | 0x398 | 4 | `field_398` | confirmed | exact use |
| Class_005fa228 | Class_005fa228 | 0x39c | 4 | `field_39c` | confirmed | exact use |
| Class_005fa228 | Class_005fa228 | 0x3a0 | 4 | `field_3a0` | confirmed | exact use |
| Class_005fa228 | Class_005fa228 | 0x3a4 | 4 | `field_3a4` | confirmed | exact use |
| Class_005fa228 | Class_005fa228 | 0x3a8 | 4 | `field_3a8` | confirmed | exact use |
| Class_005fa2f8 | Class_005fa2f8 | 0xe0 | 64 | `member_0e0` | provisional | - |
| Class_005fa2f8 | Class_005fa2f8 | 0x120 | 96 | `member_120` | provisional | - |
| Class_005fa2f8 | Class_005fa2f8 | 0x180 | 580 | `member_180` | provisional | - |
| Class_005fa2f8 | Class_005fa2f8 | 0x3c4 | 4 | `field_3c4` | confirmed | exact use |
| Class_005fa2f8 | Class_005fa2f8 | 0x3c8 | 4 | `field_3c8` | confirmed | exact use |
| Class_005fa374 | Class_005fa374 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005fa374 | Class_005fa374 | 0x4 | 4 | `field_04` | confirmed | exact use |
| Class_005fa374 | Class_005fa374 | 0x8 | 4 | `field_08` | confirmed | exact use |
| Class_005fa374 | Class_005fa374 | 0xc | 1 | `field_0c` | confirmed | exact use |
| Class_005fa374 | Class_005fa374 | 0xd | 1 | `field_0d` | confirmed | exact use |
| Class_005fa374 | Class_005fa374 | 0x10 | 4 | `field_10` | confirmed | exact use |
| Class_005fa374 | Class_005fa374 | 0x14 | 4 | `field_14` | confirmed | exact use |
| Class_005fa3e8 | Class_005fa3e8 | 0x18 | 4 | `field_18` | confirmed | exact use |
| Class_005fa3e8 | Class_005fa3e8 | 0x1c | 4 | `field_1c` | confirmed | exact use |
| Class_005fa3e8 | Class_005fa3e8 | 0x20 | 4 | `field_20` | confirmed | exact use |
| Class_005fa45c | Class_005fa45c | 0x18 | 4 | `field_18` | confirmed | exact use |
| Class_005fa45c | Class_005fa45c | 0x1c | 4 | `field_1c` | confirmed | exact use |
| Class_005fa4d0 | Class_005fa4d0 | 0x18 | 4 | `field_18` | confirmed | exact use |
| Class_005fa4d0 | Class_005fa4d0 | 0x1c | 4 | `field_1c` | confirmed | exact use |
| Class_005fa4d0 | Class_005fa4d0 | 0x20 | 4 | `field_20` | confirmed | exact use |
| Class_005fa544 | Class_005fa544 | 0x18 | 4 | `field_18` | confirmed | exact use |
| Class_005fa544 | Class_005fa544 | 0x1c | 4 | `field_1c` | confirmed | exact use |
| Class_005fa544 | Class_005fa544 | 0x20 | 4 | `field_20` | confirmed | exact use |
| Class_005fa544 | Class_005fa544 | 0x24 | 4 | `field_24` | confirmed | exact use |
| Class_005fa5b8 | Class_005fa5b8 | 0x18 | 4 | `field_18` | confirmed | exact use |
| Class_005fa5b8 | Class_005fa5b8 | 0x1c | 4 | `field_1c` | confirmed | exact use |
| Class_005fa5b8 | Class_005fa5b8 | 0x20 | 4 | `field_20` | confirmed | exact use |
| Class_005fa5b8 | Class_005fa5b8 | 0x24 | 4 | `field_24` | confirmed | exact use |
| Class_005fa5b8 | Class_005fa5b8 | 0x28 | 4 | `field_28` | confirmed | exact use |
| Class_005fa5b8 | Class_005fa5b8 | 0x2c | 4 | `field_2c` | confirmed | exact use |
| Class_005fa5b8 | Class_005fa5b8 | 0x30 | 1 | `field_30` | confirmed | exact use |
| Class_005fa62c | Class_005fa62c | 0x18 | 1 | `field_18` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x4 | 4 | `field_04` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x8 | 1 | `field_08` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0xc | 4 | `field_0c` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x10 | 4 | `field_10` | confirmed | not seen by the linear this-scan |
| Class_005fa6b0 | Class_005fa6b0 | 0x14 | 4 | `field_14` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x18 | 4 | `field_18` | confirmed | not seen by the linear this-scan |
| Class_005fa6b0 | Class_005fa6b0 | 0x1c | 4 | `field_1c` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x20 | 4 | `field_20` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x24 | 4 | `field_24` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x28 | 4 | `field_28` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x30 | 4 | `field_30` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x34 | 4 | `field_34` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x38 | 4 | `field_38` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x3c | 4 | `field_3c` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x40 | 4 | `field_40` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x44 | 4 | `field_44` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x48 | 4 | `field_48` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x4c | 4 | `field_4c` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x50 | 4 | `field_50` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x54 | 32 | `field_54` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x74 | 16 | `field_74` | partial | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x84 | 4 | `field_84` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x88 | 4 | `field_88` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x8c | 4 | `field_8c` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x90 | 4 | `field_90` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x94 | 4 | `field_94` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x98 | 1 | `field_98` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x99 | 1 | `field_99` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x9a | 1 | `field_9a` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x9c | 52 | `field_9c` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0xd0 | 16 | `field_d0` | confirmed | exact use |
| Class_005fa6b0_members | Member_005bb210 | 0x0 | 16 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005bc2e0 | 0x0 | 44 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005c0250 | 0x0 | 20 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005cc800 | 0x0 | 32 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005cd290 | 0x0 | 64 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005ceed0 | 0x0 | 68 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005d92b0 | 0x0 | 188 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005d9fe0 | 0x0 | 337 | `data` | provisional | - |
| Class_005fa754 | Class_005fa754 | 0xe0 | 740 | `member_0e0` | confirmed | exact use |
| Class_005fa7d4 | Class_005fa7d4 | 0xe4 | 64 | `member_0e4` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x124 | 64 | `member_124` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x164 | 68 | `member_164` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x1a8 | 1564 | `member_1a8` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x7c4 | 4 | `field_7c4` | confirmed | exact use |
| Class_005fa850 | Class_005fa850 | 0xe0 | 476 | `member_0e0` | confirmed | exact use |
| Class_005fa850 | Class_005fa850 | 0x2bc | 4 | `field_2bc` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0xe0 | 64 | `member_0e0` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x120 | 80 | `member_120` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x170 | 4 | `field_170` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x178 | 4 | `field_178` | declared | - |
| Class_005fa8cc | Class_005fa8cc | 0x17c | 4 | `field_17c` | provisional | - |
| Class_005fa8cc | Class_005fa8cc | 0x180 | 4 | `field_180` | provisional | - |
| Class_005fa8cc | Class_005fa8cc | 0x184 | 4 | `field_184` | provisional | - |
| Class_005fa8cc | Class_005fa8cc | 0x188 | 4 | `field_188` | declared | - |
| Class_005fa8cc | Class_005fa8cc | 0x18c | 4 | `field_18c` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x190 | 4 | `field_190` | provisional | - |
| Class_005fa8cc | Class_005fa8cc | 0x194 | 4 | `field_194` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x1cc | 4 | `field_1cc` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x1d8 | 1 | `field_1d8` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0xe0 | 64 | `member_0e0` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x120 | 64 | `member_120` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x160 | 7524 | `member_160` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x1ec4 | 1 | `field_1ec4` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1ed8 | 4 | `field_1ed8` | declared | - |
| Class_005fa958 | Class_005fa958 | 0x1edc | 4 | `field_1edc` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x1ee0 | 4 | `field_1ee0` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x1ee4 | 4 | `field_1ee4` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x1ee8 | 4 | `field_1ee8` | declared | - |
| Class_005fa958 | Class_005fa958 | 0x1eec | 4 | `field_1eec` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x1ef0 | 4 | `field_1ef0` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1ef4 | 4 | `field_1ef4` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1ef8 | 4 | `field_1ef8` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1efc | 4 | `field_1efc` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1f00 | 4 | `field_1f00` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1f04 | 4 | `field_1f04` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1f08 | 4 | `field_1f08` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1f0c | 4 | `field_1f0c` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1f10 | 4 | `field_1f10` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1f14 | 4 | `field_1f14` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1f44 | 4 | `field_1f44` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0xe0 | 64 | `member_0e0` | provisional | - |
| Class_005fa9d4 | Class_005fa9d4 | 0x120 | 1512 | `member_120` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x708 | 4 | `field_708` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x70c | 4 | `field_70c` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x710 | 4 | `field_710` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x718 | 4 | `field_718` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x71c | 4 | `field_71c` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x720 | 4 | `field_720` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x724 | 4 | `field_724` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x728 | 4 | `field_728` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x72c | 4 | `field_72c` | confirmed | exact use |
| Class_005fa9d4 | Class_005fa9d4 | 0x738 | 4 | `field_738` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0xe8 | 20 | `member_0e8` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0xfc | 4 | `field_0fc` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x108 | 4 | `field_108` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x10c | 4 | `field_10c` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x110 | 4 | `field_110` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x114 | 4 | `field_114` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x11c | 4 | `field_11c` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x120 | 4 | `field_120` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x124 | 4 | `field_124` | confirmed | exact use |
| Class_005faa50 | Class_005faa50 | 0x128 | 4 | `field_128` | confirmed | not seen by the linear this-scan |
| Class_005faa50 | Class_005faa50 | 0x12c | 4 | `field_12c` | confirmed | not seen by the linear this-scan |
| Class_005faacc | Class_005faacc | 0xe0 | 64 | `member_0e0` | confirmed | exact use |
| Class_005faacc | Class_005faacc | 0x120 | 4 | `field_120` | confirmed | exact use |
| Class_005faacc | Class_005faacc | 0x124 | 4 | `field_124` | confirmed | exact use |
| Class_005faacc | Class_005faacc | 0x128 | 4 | `field_128` | confirmed | exact use |
| Class_005faacc | Class_005faacc | 0x12c | 4 | `field_12c` | confirmed | exact use |
| Class_005faacc | Class_005faacc | 0x130 | 4 | `field_130` | confirmed | exact use |
| Class_005faacc | Class_005faacc | 0x134 | 4 | `field_134` | confirmed | exact use |
| FontManager | FontNode | 0x2148c | 4 | `texture` | provisional | - |
| FontManager | FontNode | 0x21514 | 4 | `next` | confirmed | not seen by the linear this-scan |
| FontManager | FontManager | 0x0 | 4 | `fonts` | confirmed | exact use |
| FontManager | FontManager | 0x4 | 4 | `unk_004` | confirmed | exact use |
| FontManager | FontManager | 0x8 | 4 | `entries` | confirmed | exact use |
| FontManager | FontManager | 0xc | 4 | `unk_00c` | confirmed | exact use |
| ResourceCache | ResourceRecord | 0x8 | 4 | `unk_008` | confirmed | exact use |
| ResourceCache | ResourceRecord | 0xc | 4 | `unk_00c` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceRecord | 0x14 | 4 | `base` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceRecord | 0x18 | 4 | `cursor` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceRecord | 0x24 | 4 | `unk_024` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceCache | 0x4 | 4 | `blocks` | confirmed | exact use |
| ResourceCache | ResourceCache | 0x8 | 4 | `cursor` | confirmed | exact use |
| ResourceCache | ResourceCache | 0xc | 512 | `flags` | partial | - |
| ResourceCache | ResourceCache | 0x20c | 4 | `unk_20c` | declared | - |
| ResourceCache | ResourceCache | 0x210 | 4 | `records` | confirmed | exact use |
| SlotTable | SlotTable | 0x0 | 4 | `vtable` | confirmed | exact use |
| SlotTable | SlotTable | 0x4 | 2 | `count` | confirmed | exact use |
| SlotTable | SlotTable | 0x6 | 2 | `capacity` | confirmed | exact use |
| SlotTable | SlotTable | 0x8 | 4 | `values` | confirmed | exact use |
| SlotTable | SlotTable | 0xc | 4 | `tags` | confirmed | exact use |
| TrackSector | TrackSector | 0x0 | 2 | `angleZ` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x2 | 2 | `angleXChase` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x4 | 2 | `posX` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x6 | 2 | `posZ` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x8 | 2 | `posY` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xa | 2 | `angleA` | declared | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xc | 2 | `rightSideX` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xe | 2 | `rightSideY` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x10 | 1 | `flags_0x010` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x11 | 1 | `extraSideX` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x12 | 1 | `flags_0x012` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x13 | 1 | `extraSideY` | declared | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x14 | 2 | `angleZChangeMulHalfPI` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x16 | 2 | `ccLine` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x18 | 2 | `ccLineRAngle` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x1a | 2 | `nr` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x1c | 1 | `ccLineDraw_0x1C` | declared | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x1d | 1 | `ccLineDraw` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x1e | 2 | `objectID` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x21 | 1 | `finePosXY` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x24 | 1 | `flags_0x024` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x26 | 2 | `angleY` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x28 | 1 | `unk_028` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x29 | 1 | `unk_029` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x2b | 1 | `swivelArmIndex` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x2c | 4 | `flagsTexture` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x30 | 4 | `flags30` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x34 | 4 | `flags34` | partial | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x38 | 4 | `flags38` | partial | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x3c | 4 | `flags3C` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x40 | 4 | `flags40` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x44 | 4 | `pSegPitlane` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x48 | 2 | `pitFlags` | partial | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x4c | 2 | `leftSideX` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x4e | 2 | `leftSideY` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x51 | 1 | `flags_0x051` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x52 | 2 | `unk_052` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x54 | 2 | `unk_054` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x56 | 2 | `texture56` | declared | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x60 | 2 | `widthLeft` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x62 | 2 | `widthRight` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x64 | 1 | `flagsSplit` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x65 | 1 | `bumpiness` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x68 | 1 | `speedLimitBlackFlagLeft` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x69 | 1 | `speedLimitBlackFlagRight` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x6b | 1 | `unk_06b` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x6c | 2 | `angle_0x06C` | declared | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x6e | 2 | `angle_0x06E` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x70 | 1 | `flags_0x070` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x71 | 1 | `cclineSegCounter` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x74 | 2 | `unk_074` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x76 | 2 | `unk_076` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x78 | 2 | `sceneryStabilizingFlags` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x7a | 2 | `tyreMarkIndex` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x7c | 1 | `pitSegIndexStart` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x7d | 1 | `pitSegIndexEnd` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x8e | 2 | `unk_08e` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x90 | 2 | `shadowLength` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x92 | 1 | `pitlaneJoinFlags` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x9f | 1 | `flags_0x09F` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xa6 | 2 | `unk_0a6` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xa8 | 1 | `flags_0xA8` | declared | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xaa | 1 | `kerbProfileLeft` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xab | 1 | `kerbProfileRight` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xac | 4 | `shadowRel_0xAC` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xb0 | 2 | `unk_0b0` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xb2 | 2 | `unk_0b2` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xc8 | 2 | `unk_0c8` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xca | 2 | `unk_0ca` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xcc | 2 | `angleDelta` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xce | 2 | `unk_0ce` | probable | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xe4 | 4 | `absoluteAngleZ` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xe8 | 4 | `absoluteAngleX` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xec | 4 | `absoluteAngleA` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xf0 | 4 | `absolutePosX` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xf4 | 4 | `absolutePosZ` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0xf8 | 4 | `absolutePosY` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x130 | 2 | `unk_130` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x135 | 1 | `unk_135` | confirmed | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x136 | 1 | `leftVergeUnk1` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x137 | 1 | `rightVergeUnk1` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x144 | 2 | `leftVergeWidth` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x146 | 2 | `leftVergeExternalHeight` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x148 | 2 | `leftVergeUnk2` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x14a | 2 | `rightVergeWidth` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x14c | 2 | `rightVergeExternalHeight` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x14e | 2 | `rightVergeUnk2` | provisional | adoption list: 23 rows, all accepted |
| TrackSector | TrackSector | 0x15c | 2 | `unk_15c` | probable | adoption list: 23 rows, all accepted |
| VoiceSlotTable | VoiceSlotTable | 0x0 | 16 | `base` | confirmed | exact use |
