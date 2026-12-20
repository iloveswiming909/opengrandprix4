# Adopted shared types

Written by `tools/adopt_types.py`. Each header was copied from `include/gp4/types/proposed/` (the laptop's drafts) after it compiled on MSVC 19.44 x86 and `tools/check_types.py` found no straddling access by today's accepted code. Status words are the proposal's (see `docs/types/README.md`): confirmed, probable, partial, declared, provisional. The last column is the desktop's check today. Anonymous-union compatibility views added for the phase-6
judgement rows on 2026-12-19 overlap the primary fields and are documented in the headers rather than listed
as separate rows here; plain fields newly split out of padding are listed.

## Fields

| header | struct | offset | bytes | field | status | desktop check |
|---|---|---|---|---|---|---|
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
| Class_005fa2f8 | Class_005fa2f8 | 0x174 | 1 | `unk_174` | confirmed | exact use |
| Class_005fa2f8 | Class_005fa2f8 | 0x175 | 1 | `unk_175` | confirmed | exact use |
| Class_005fa2f8 | Class_005fa2f8 | 0x180 | 580 | `member_180` | provisional | - |
| Class_005fa2f8 | Class_005fa2f8 | 0x3c4 | 4 | `field_3c4` | confirmed | exact use |
| Class_005fa2f8 | Class_005fa2f8 | 0x3c8 | 4 | `field_3c8` | confirmed | exact use |
| Class_005fa45c | Class_005fa45c | 0x18 | 4 | `field_18` | confirmed | exact use |
| Class_005fa45c | Class_005fa45c | 0x1c | 4 | `field_1c` | confirmed | exact use |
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
| ResourceCache | ResourceRecord | 0x8 | 4 | `unk_008` | confirmed | exact use |
| ResourceCache | ResourceRecord | 0xc | 4 | `unk_00c` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceRecord | 0x14 | 4 | `base` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceRecord | 0x18 | 4 | `cursor` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceRecord | 0x24 | 4 | `unk_024` | confirmed | not seen by the linear this-scan |
| ResourceCache | ResourceCache | 0x4 | 4 | `blocks` | confirmed | exact use |
| ResourceCache | ResourceCache | 0x8 | 4 | `cursor` | confirmed | exact use |
| ResourceCache | ResourceCache | 0xc | 512 | `flags` | partial | - |
| ResourceCache | ResourceCache | 0x20c | 4 | `unk_20c` | confirmed | - |
| ResourceCache | ResourceCache | 0x210 | 4 | `records` | confirmed | exact use |
| VoiceSlotTable | VoiceSlotTable | 0x0 | 16 | `base` | confirmed | exact use |
| Class_005f0524 | Class_005f0524 | 0x298 | 4 | `last_index` | confirmed | exact use |
| Class_005f0524 | Class_005f0524 | 0x29c | 4 | `field_29c` | provisional | - |
| Class_005f0524 | Class_005f0524 | 0x2a0 | 4 | `entries` | confirmed | exact use |
| Class_005f0524 | Class_005f0524 | 0x2a4 | 4 | `call_count` | confirmed | exact use |
| Class_005f0524 | Class_005f0524 | 0x2a8 | 128 | `first_call` | confirmed | not seen by the linear this-scan |
| Class_005f0524 | Class_005f0524 | 0x328 | 1 | `record_points` | confirmed | exact use |
| Class_005f0524 | Class_005f0524 | 0x32c | 40 | `member_32c` | provisional | - |
| Class_005f0758 | Class_005f0758 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0758 | Class_005f0758 | 0x4 | 4 | `rest_004` | confirmed | not seen by the linear this-scan |
| Class_005f0758 | Class_005f0758 | 0x8 | 4 | `part_008` | confirmed | exact use |
| Class_005f0758 | Class_005f0758 | 0xc | 4 | `part_00c` | confirmed | exact use |
| Class_005f0758 | Class_005f0758 | 0x10 | 4 | `part_010` | provisional | - |
| Class_005f0758 | Class_005f0758 | 0x14 | 24 | `words_014` | provisional | - |
| Class_005f0758 | Class_005f0758 | 0x2c | 4 | `value` | confirmed | exact use |
| Class_005f0850 | Class_005f0850 | 0x0 | 4 | `vtable` | provisional | - |
| Class_005f0850 | Class_005f0850 | 0x4 | 16 | `field_004` | provisional | - |
| Class_005f0850 | Class_005f0850 | 0x14 | 4 | `field_014` | provisional | - |
| Class_005f0850 | Class_005f0850 | 0x18 | 4 | `field_018` | provisional | - |
| Class_005f0850 | Class_005f0850 | 0x1c | 4 | `field_01c` | provisional | - |
| Class_005f0850 | Class_005f0850 | 0xa0 | 16 | `field_0a0` | provisional | - |
| Class_005f0850 | Class_005f0850 | 0xb0 | 1 | `field_0b0` | confirmed | exact use |
| Class_005f0850 | Class_005f0850 | 0xb1 | 1 | `field_0b1` | confirmed | exact use |
| Class_005f0850 | Class_005f0850 | 0xb4 | 4 | `field_0b4` | confirmed | exact use |
| Class_005f0850 | Class_005f0850 | 0xb8 | 4 | `field_0b8` | confirmed | exact use |
| Class_005f0850 | Class_005f0850 | 0xbc | 4 | `field_0bc` | confirmed | exact use |
| Class_005f0850_members | CountedString | 0x0 | 1 | `field_00` | provisional | - |
| Class_005f0850_members | CountedString | 0x4 | 4 | `data` | provisional | - |
| Class_005f0850_members | CountedString | 0x8 | 4 | `field_08` | provisional | - |
| Class_005f0850_members | CountedString | 0xc | 4 | `field_0c` | provisional | - |
| Class_005f0d3c | Class_005f0d3c | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0d3c | Class_005f0d3c | 0x4 | 4 | `field_004` | confirmed | exact use |
| Class_005f0d3c | Class_005f0d3c | 0x8 | 4 | `field_008` | confirmed | exact use |
| Class_005f0ed4 | Class_005f0ed4 | 0x68 | 2 | `field_068` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x6a | 2 | `field_06a` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x6c | 2 | `field_06c` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x6e | 2 | `field_06e` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x70 | 2 | `field_070` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x74 | 2 | `field_074` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x76 | 2 | `field_076` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x78 | 2 | `field_078` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x7a | 16 | `values_07a` | provisional | - |
| Class_005f0ed4 | Class_005f0ed4 | 0x8c | 4 | `held_08c` | confirmed | exact use |
| Class_005fa05c | Class_005fa05c | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005fa05c | Class_005fa05c | 0x4 | 4 | `driver` | confirmed | exact use |
| Class_005fa05c | Class_005fa05c | 0x8 | 4 | `field_008` | provisional | - |
| Class_005fa05c | Class_005fa05c | 0xc | 4 | `table` | confirmed | exact use |
| Class_005fa068 | Class_005fa068 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005fa068 | Class_005fa068 | 0x4 | 4 | `field_004` | confirmed | exact use |
| Class_005fa068 | Class_005fa068 | 0x8 | 4 | `field_008` | confirmed | exact use |
| F1AudioDataTransfer | F1AudioDataTransfer | 0xc | 5484 | `block_00c` | confirmed | not seen by the linear this-scan |
| F1AudioDataTransfer | F1AudioDataTransfer | 0x1578 | 320 | `records_1578` | provisional | - |
| F1AudioDataTransfer | F1AudioDataTransfer | 0x16c4 | 224 | `records_16c4` | provisional | - |
| F1AudioDataTransfer | F1AudioDataTransfer | 0x17a4 | 48 | `block_17a4` | provisional | - |
| F1AudioDataTransfer | F1AudioDataTransfer | 0x17d4 | 4 | `receiver` | confirmed | exact use |
| GP4ScreenPosObject | GP4ScreenPosObject | 0xc0 | 4 | `field_0c0` | provisional | - |
| GP4ScreenPosObject | GP4ScreenPosObject | 0xc4 | 4 | `field_0c4` | provisional | - |
| GP4ScreenTextObject | GP4ScreenTextObject | 0xc0 | 4 | `field_0c0` | provisional | - |
| Rec300_006380d8 | Rec300_006380d8 | 0x0 | 4 | `unk_000` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x4 | 4 | `unk_004` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x14 | 4 | `unk_014` | declared | - |
| Rec300_006380d8 | Rec300_006380d8 | 0x18 | 4 | `unk_018` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1c | 4 | `unk_01c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x20 | 4 | `unk_020` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x28 | 4 | `unk_028` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2d | 1 | `unk_02d` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2e | 1 | `unk_02e` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x30 | 4 | `unk_030` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x34 | 4 | `unk_034` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x38 | 4 | `unk_038` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x3c | 4 | `unk_03c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x40 | 4 | `unk_040` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x48 | 4 | `unk_048` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x4c | 4 | `unk_04c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x50 | 4 | `unk_050` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x54 | 4 | `unk_054` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x6c | 4 | `unk_06c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x74 | 4 | `unk_074` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x78 | 4 | `unk_078` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x7c | 4 | `unk_07c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x80 | 4 | `unk_080` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x84 | 4 | `unk_084` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x88 | 4 | `unk_088` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x8c | 4 | `unk_08c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x90 | 4 | `unk_090` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x94 | 4 | `unk_094` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x9c | 4 | `unk_09c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xb0 | 4 | `unk_0b0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xb4 | 4 | `unk_0b4` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xb8 | 4 | `unk_0b8` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xbc | 4 | `unk_0bc` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xc4 | 4 | `unk_0c4` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xc8 | 4 | `unk_0c8` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xcc | 4 | `unk_0cc` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xe0 | 4 | `unk_0e0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0xe8 | 4 | `unk_0e8` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x114 | 4 | `unk_114` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x118 | 4 | `unk_118` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x11c | 4 | `unk_11c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x120 | 4 | `unk_120` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x124 | 4 | `unk_124` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x128 | 4 | `unk_128` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x12c | 4 | `unk_12c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x130 | 4 | `unk_130` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x134 | 4 | `unk_134` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x138 | 4 | `unk_138` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x13c | 4 | `unk_13c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x140 | 4 | `unk_140` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x144 | 4 | `unk_144` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x148 | 4 | `unk_148` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x14c | 4 | `unk_14c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x150 | 4 | `unk_150` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x15c | 4 | `unk_15c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x160 | 4 | `unk_160` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x164 | 4 | `unk_164` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x168 | 4 | `unk_168` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x16c | 4 | `unk_16c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x174 | 4 | `unk_174` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x178 | 4 | `unk_178` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x190 | 4 | `unk_190` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x194 | 4 | `unk_194` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x198 | 4 | `unk_198` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1a0 | 4 | `unk_1a0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1c8 | 4 | `unk_1c8` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1cc | 4 | `unk_1cc` | declared | - |
| Rec300_006380d8 | Rec300_006380d8 | 0x1d0 | 4 | `unk_1d0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1d4 | 4 | `unk_1d4` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1d8 | 4 | `unk_1d8` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1e0 | 4 | `unk_1e0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1e4 | 4 | `unk_1e4` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x1f0 | 4 | `unk_1f0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x200 | 4 | `unk_200` | declared | - |
| Rec300_006380d8 | Rec300_006380d8 | 0x204 | 4 | `unk_204` | declared | - |
| Rec300_006380d8 | Rec300_006380d8 | 0x208 | 4 | `unk_208` | declared | - |
| Rec300_006380d8 | Rec300_006380d8 | 0x240 | 4 | `unk_240` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x244 | 4 | `unk_244` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x248 | 4 | `unk_248` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x24c | 4 | `unk_24c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x250 | 4 | `unk_250` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x254 | 4 | `unk_254` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x258 | 4 | `unk_258` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x25c | 4 | `unk_25c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x260 | 4 | `unk_260` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x264 | 4 | `unk_264` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x268 | 1 | `unk_268` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x26c | 4 | `unk_26c` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x270 | 4 | `unk_270` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x274 | 4 | `unk_274` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x278 | 8 | `unk_278` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x280 | 8 | `unk_280` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x288 | 8 | `unk_288` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x290 | 8 | `unk_290` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2ac | 4 | `unk_2ac` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2b0 | 4 | `unk_2b0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2b4 | 4 | `unk_2b4` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2c0 | 4 | `unk_2c0` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2c4 | 4 | `unk_2c4` | confirmed | not seen by the linear this-scan |
| Rec300_006380d8 | Rec300_006380d8 | 0x2c8 | 4 | `unk_2c8` | confirmed | not seen by the linear this-scan |
| CarDynamicData | CarDynamicData | 0x0 | 4 | `posX` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x4 | 4 | `posY` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8 | 4 | `posZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc | 4 | `angleZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10 | 4 | `angleX` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x14 | 4 | `angleY` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x18 | 2 | `speedAngleZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c | 4 | `pSeg` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20 | 4 | `timeLastSplit1` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24 | 4 | `timeLastSplit2` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x28 | 4 | `timeLast` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c | 4 | `timeBestSplit1` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x30 | 4 | `timeBestSplit2` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x34 | 4 | `timeBest` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x38 | 4 | `timePrevBest` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3c | 4 | `steer` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x40 | 4 | `missingCarParts` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x44 | 4 | `prevMissingCarParts` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x48 | 4 | `unk_048` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x4c | 4 | `timerLeds` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x50 | 4 | `timer_0x050` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x54 | 4 | `timerBlackFlag` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x58 | 2 | `massCentroidX` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x5a | 2 | `massCentroidY` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x5c | 2 | `massCentroidZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x5e | 2 | `forceFeedback` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x60 | 2 | `fuelLaps` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x62 | 2 | `engineRPM` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x64 | 2 | `carHeight` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x66 | 2 | `segNrDist_0x066` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x68 | 2 | `segNr` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6a | 2 | `steerRaw` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6c | 1 | `brakeRaw` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6d | 1 | `clutchRaw` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6e | 1 | `throttleRaw` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x6f | 1 | `digitalControl` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x70 | 1 | `currentLap` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x71 | 1 | `flags_0x71` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x72 | 1 | `currentGear` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x73 | 1 | `teamIndex` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x74 | 1 | `split` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x75 | 1 | `failureWheel` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x76 | 1 | `unk_076` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x78 | 1 | `drivingAids` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7a | 1 | `flags_0x7A` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7b | 1 | `flags_0x7B` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7c | 1 | `id` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7d | 1 | `trackOrderIndex` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7e | 1 | `unk_07e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x7f | 1 | `tyreCompoundIndex` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x80 | 1 | `flagsDamage1` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x81 | 1 | `flagsDamage2` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x82 | 1 | `flagsLeds` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x83 | 1 | `flagsRaceFlags` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x84 | 1 | `failureType` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x85 | 1 | `warning` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x86 | 1 | `flags_0x086` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x87 | 1 | `flags_0x087` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x88 | 1 | `lcdRenderFlags_0x088` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x89 | 1 | `lcdRenderFlags_0x089` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8a | 1 | `lcdRenderFlags_0x08A` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8b | 1 | `lcdRenderFlags_0x08B` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8d | 1 | `pitFlags` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x8f | 1 | `unk_08f` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x90 | 2 | `segPosX` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x92 | 2 | `segPosY` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x94 | 2 | `unk_094` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x96 | 2 | `segDist` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x98 | 4 | `speed` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x9c | 2 | `pitLaneState` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x9e | 1 | `failureLapNr` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x9f | 1 | `failureSeg` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa0 | 2 | `unk_0a0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa2 | 2 | `unk_0a2` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa4 | 4 | `speedX` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xa8 | 4 | `speedY` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xac | 4 | `unk_0ac` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb0 | 2 | `unk_0b0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb2 | 2 | `weight` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb4 | 2 | `steerAfterSH` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb6 | 2 | `unk_0b6` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xb8 | 2 | `unk_0b8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xba | 2 | `unk_0ba` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xbc | 4 | `unk_0bc` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc0 | 4 | `timeAbsLast` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc4 | 2 | `dragRelated_0x0C4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc6 | 2 | `unk_0c6` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xc8 | 2 | `unk_0c8` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xca | 2 | `unk_0ca` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xcc | 1 | `flags_0x0CC` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xcd | 1 | `flags_0x0CD` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xce | 1 | `flags_0x0CE` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xcf | 1 | `ctrlFlags_0x0CF` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xd0 | 4 | `unk_0d0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xd4 | 2 | `unk_0d4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xd6 | 2 | `weightFactor` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xd8 | 2 | `ccSpeed` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xda | 2 | `unk_0da` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xdc | 2 | `unk_0dc` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xde | 2 | `unk_0de` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe0 | 2 | `unk_0e0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe2 | 2 | `numFeetIntoLap` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe4 | 1 | `pitSeq` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe5 | 1 | `flags_0x0E5` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe6 | 1 | `analogControl` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe7 | 1 | `flags_0x0E7` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xe8 | 2 | `unk_0e8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xea | 2 | `unk_0ea` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xec | 2 | `unk_0ec` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xee | 2 | `throttle` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf0 | 4 | `timerPitSeq` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf4 | 2 | `unk_0f4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf6 | 2 | `powerMultiplier` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xf8 | 4 | `drivenDistInSegs` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xfd | 1 | `teamIndex_0x0FD` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xfe | 1 | `flags_0x0FE` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0xff | 1 | `flags_0x0FF` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x100 | 2 | `unk_100` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x102 | 2 | `unk_102` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x104 | 4 | `setupDiff_0x104` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x108 | 2 | `unk_108` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10a | 2 | `unk_10a` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10c | 2 | `unk_10c` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x10e | 2 | `grip` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x110 | 4 | `pCar_0x110` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x114 | 4 | `pCar_0x114` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x118 | 4 | `pCar_0x118` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x11c | 2 | `unk_11c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x11e | 2 | `unk_11e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x120 | 1 | `unk_120` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x121 | 1 | `gear_0x121` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x122 | 1 | `flags_0x122` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x123 | 1 | `flags_0x123` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x124 | 4 | `pCar_0x124` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x128 | 4 | `pCar_0x128` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x12c | 4 | `pCar_0x12C` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x130 | 4 | `pCar_0x130` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x134 | 1 | `flags_0x134` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x135 | 1 | `flags_0x135` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x136 | 1 | `numPitstopsDone` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x137 | 1 | `flags_0x137` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x138 | 2 | `unk_138` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x13a | 2 | `unk_13a` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x13c | 2 | `unk_13c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x13e | 2 | `unk_13e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x140 | 2 | `unk_140` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x142 | 2 | `unk_142` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x144 | 2 | `unk_144` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x146 | 2 | `unk_146` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x148 | 4 | `unk_148` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x14c | 4 | `unk_14c` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x150 | 4 | `unk_150` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x154 | 4 | `unk_154` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x158 | 4 | `unk_158` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x15c | 4 | `unk_15c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x160 | 1 | `tyreSetRel_0x160` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x161 | 1 | `flags_0x161` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x162 | 1 | `flags_0x162` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x163 | 1 | `flags_0x163` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x164 | 4 | `downforceRearWing` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x168 | 2 | `unk_168` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x16a | 2 | `downforceFrontWing` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x16c | 4 | `unk_16c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x170 | 2 | `unk_170` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x172 | 1 | `differential` | declared | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x173 | 1 | `ffScaling` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x174 | 2 | `unk_174` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x176 | 2 | `unk_176` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x178 | 1 | `steerHelp` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x179 | 1 | `flags_0x179` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x17a | 1 | `steerLSZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x17b | 1 | `throttleLSZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x17c | 4 | `time_0x17C` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x180 | 2 | `unk_180` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x182 | 2 | `unk_182` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x184 | 2 | `unk_184` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x186 | 2 | `unk_186` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x188 | 16 | `wheelsD_0x188` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x198 | 1 | `numScheduledPitstops` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x199 | 1 | `scheduledPitStop1_0x199` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x19a | 1 | `scheduledPitStop2_0x19A` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x19b | 1 | `scheduledPitStop3_0x19B` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x19c | 4 | `fuel` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1a0 | 4 | `unk_1a0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1a4 | 4 | `unk_1a4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1a8 | 4 | `unk_1a8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ac | 2 | `unk_1ac` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ae | 2 | `unk_1ae` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1b4 | 2 | `unk_1b4` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1b6 | 2 | `unk_1b6` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1b8 | 4 | `pSeg_0x1B8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1bc | 2 | `carOS_0x1BC` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1be | 2 | `unk_1be` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c0 | 2 | `unk_1c0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c2 | 2 | `unk_1c2` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c4 | 1 | `unk_1c4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c5 | 1 | `unk_1c5` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1c6 | 7 | `gearRatios` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1cd | 1 | `numGears` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ce | 1 | `unk_1ce` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1cf | 1 | `unk_1cf` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d0 | 1 | `maxLock` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d1 | 1 | `steerRWS` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d2 | 1 | `brakeLSZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d3 | 1 | `clutchLSZ` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d4 | 4 | `time1D4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1d8 | 4 | `timerPitSeq3` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1dc | 4 | `timerPitSeq2` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e0 | 2 | `unk_1e0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e2 | 2 | `brakeBias` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e4 | 4 | `timerFailure` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1e8 | 4 | `timer1E8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1ec | 4 | `timer1EC` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f0 | 4 | `timer1F0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f4 | 1 | `unk_1f4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f5 | 1 | `flags1F5` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f6 | 1 | `unk_1f6` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f7 | 1 | `flags1F7` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1f8 | 4 | `unk_1f8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x1fc | 4 | `timer1FC` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x200 | 1 | `unk_200` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x201 | 1 | `index_0x201` | declared | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x202 | 1 | `carID_0x202` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x203 | 1 | `flags_0x203` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x204 | 2 | `physicsRelated_0x204` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x206 | 2 | `physicsRelated_0x206` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x208 | 2 | `physicsRelated_0x208` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20a | 2 | `unk_20a` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20c | 1 | `unk_20c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20d | 1 | `unk_20d` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20e | 1 | `unk_20e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x20f | 1 | `unk_20f` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x210 | 4 | `wheelsB_0x210` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x214 | 4 | `wheelsB_0x214` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x218 | 4 | `wheelsB_0x218` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x21c | 2 | `unk_21c` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x21e | 2 | `unk_21e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x220 | 4 | `timer220` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x224 | 2 | `fuelLaps_0x224` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x226 | 1 | `tyreSetSelLapsDone` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x227 | 1 | `rearWing` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x228 | 4 | `unk_228` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x22c | 4 | `unk_22c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x230 | 1 | `flags_0x230` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x231 | 1 | `flags_0x231` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x232 | 1 | `unk_232` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x233 | 1 | `unk_233` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x234 | 1 | `unk_234` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x235 | 1 | `counter_0x235` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x237 | 1 | `unk_237` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x238 | 2 | `unk_238` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x23a | 2 | `unk_23a` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x23c | 2 | `unk_23c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x23e | 2 | `unk_23e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x240 | 4 | `unk_240` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x244 | 4 | `engineTemperature` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x248 | 2 | `unk_248` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24a | 2 | `brake` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24c | 2 | `unk_24c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x24e | 2 | `unk_24e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x250 | 4 | `timer250` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x254 | 4 | `unk_254` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x258 | 4 | `unk_258` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25c | 1 | `unk_25c` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25d | 1 | `unk_25d` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25e | 1 | `unk_25e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x25f | 1 | `unk_25f` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x260 | 4 | `timer260` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x264 | 2 | `revsRel_0x264` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x266 | 1 | `diffDec` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x267 | 1 | `diffAcc` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x26a | 1 | `frontWing` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x26b | 1 | `unk_26b` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x26c | 4 | `unk_26c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x270 | 2 | `unk_270` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x272 | 1 | `unk_272` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x273 | 1 | `unk_273` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x274 | 4 | `timer274` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x278 | 2 | `unk_278` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x27a | 2 | `unk_27a` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x27c | 2 | `unk_27c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x27e | 2 | `unk_27e` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x280 | 2 | `unk_280` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x282 | 2 | `unk_282` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x284 | 4 | `unk_284` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x288 | 4 | `unk_288` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x28c | 4 | `unk_28c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x290 | 4 | `unk_290` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x294 | 1 | `unk_294` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x295 | 1 | `unk_295` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x296 | 2 | `unk_296` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x29c | 4 | `unk_29c` | probable | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2a0 | 4 | `timer2A0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2a4 | 4 | `unk_2a4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2a8 | 4 | `unk_2a8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2ac | 12 | `arTimer_0x2AC` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2b8 | 3 | `unk_2b8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2bb | 1 | `unk_2bb` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2bc | 4 | `unk_2bc` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c0 | 4 | `unk_2c0` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c4 | 4 | `unk_2c4` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2c8 | 4 | `unk_2c8` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2cc | 16 | `wddSprings` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2dc | 16 | `wddRideHeight` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2ec | 16 | `tyreLoad_0x2EC` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x2fc | 16 | `actualRideHeight` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x30c | 16 | `unk_30c` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x31c | 16 | `unk_31c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x32c | 16 | `susensionTravel` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x33c | 16 | `unk_33c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x34c | 16 | `unk_34c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x35c | 16 | `adPackers` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x36c | 4 | `unk_36c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x370 | 4 | `unk_370` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x374 | 4 | `unk_374` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x378 | 4 | `unk_378` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x37c | 16 | `unk_37c` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x38c | 16 | `unk_38c` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x39c | 16 | `wddWheelSpeed` | partial | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3ac | 16 | `wddSlowRebound` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3bc | 16 | `wddFastRebound` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3cc | 16 | `wddSlowBump` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3dc | 16 | `wddFastBump` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3ec | 16 | `wddSlowRebound2` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x3fc | 16 | `wddSlowBump2` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x40c | 4 | `antiRollbarRear` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x410 | 4 | `antiRollbarFront` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x414 | 1 | `flags_0x414` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x415 | 1 | `racePos` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x416 | 2 | `segDist_0x416` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x418 | 2 | `unk_418` | confirmed | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x41a | 1 | `controlMethodType` | provisional | adoption list: 584 rows, all accepted |
| CarDynamicData | CarDynamicData | 0x41b | 1 | `unk_41b` | confirmed | adoption list: 584 rows, all accepted |
| Class_005fa138 | Class_005fa138 | 0xe0 | 20 | `member_0e0` | provisional | - |
| Class_005fa138 | Class_005fa138 | 0xf4 | 68 | `member_0f4` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x138 | 4 | `field_138` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x13c | 4 | `field_13c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x140 | 4 | `field_140` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x148 | 4 | `field_148` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x14c | 4 | `field_14c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x150 | 4 | `field_150` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x154 | 4 | `field_154` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x158 | 4 | `field_158` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x15c | 1 | `field_15c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x160 | 4 | `field_160` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x164 | 4 | `field_164` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x168 | 4 | `field_168` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x16c | 4 | `field_16c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x170 | 4 | `field_170` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x174 | 4 | `field_174` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x178 | 4 | `field_178` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x17c | 4 | `field_17c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x180 | 4 | `field_180` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x184 | 4 | `field_184` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x188 | 4 | `field_188` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x18c | 4 | `field_18c` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x190 | 4 | `field_190` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x194 | 4 | `field_194` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x1a0 | 4 | `field_1a0` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x1b4 | 4 | `field_1b4` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5c4 | 4 | `field_5c4` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5c8 | 4 | `field_5c8` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5cc | 4 | `field_5cc` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5d0 | 1 | `field_5d0` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5d1 | 1 | `field_5d1` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5d4 | 4 | `field_5d4` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5d8 | 4 | `field_5d8` | confirmed | exact use |
| Class_005fa138 | Class_005fa138 | 0x5dc | 1 | `field_5dc` | confirmed | exact use |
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
| Class_005fa4d0 | Class_005fa4d0 | 0x18 | 4 | `field_18` | confirmed | exact use |
| Class_005fa4d0 | Class_005fa4d0 | 0x1c | 4 | `field_1c` | confirmed | exact use |
| Class_005fa4d0 | Class_005fa4d0 | 0x20 | 4 | `field_20` | confirmed | exact use |
| Class_005fa62c | Class_005fa62c | 0x18 | 1 | `field_18` | confirmed | exact use |
| Class_005fa6b0_members | Member_005bb210 | 0x0 | 16 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005bc2e0 | 0x0 | 44 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005c0250 | 0x0 | 20 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005cc800 | 0x0 | 32 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005cd290 | 0x0 | 64 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005ceed0 | 0x0 | 68 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005d92b0 | 0x0 | 188 | `data` | provisional | - |
| Class_005fa6b0_members | Member_005d9fe0 | 0x0 | 337 | `data` | provisional | - |
| Class_005fa754 | Class_005fa754 | 0xe0 | 740 | `member_0e0` | confirmed | exact use |
| Class_005fa850 | Class_005fa850 | 0xe0 | 476 | `member_0e0` | confirmed | exact use |
| Class_005fa850 | Class_005fa850 | 0x2bc | 4 | `field_2bc` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0xe0 | 64 | `member_0e0` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x120 | 80 | `member_120` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x170 | 4 | `field_170` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x178 | 4 | `field_178` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x17c | 4 | `field_17c` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x180 | 4 | `field_180` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x184 | 4 | `field_184` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x188 | 4 | `field_188` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x18c | 4 | `field_18c` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x190 | 4 | `field_190` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x194 | 4 | `field_194` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x1cc | 4 | `field_1cc` | confirmed | exact use |
| Class_005fa8cc | Class_005fa8cc | 0x1d8 | 1 | `field_1d8` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0xe0 | 64 | `member_0e0` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x120 | 64 | `member_120` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x160 | 7524 | `member_160` | provisional | - |
| Class_005fa958 | Class_005fa958 | 0x1ec4 | 1 | `field_1ec4` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1ed8 | 4 | `field_1ed8` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1edc | 4 | `field_1edc` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1ee0 | 4 | `field_1ee0` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1ee4 | 4 | `field_1ee4` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1ee8 | 4 | `field_1ee8` | confirmed | exact use |
| Class_005fa958 | Class_005fa958 | 0x1eec | 4 | `field_1eec` | confirmed | exact use |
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
| FontManager | FontListEntry | 0x84 | 4 | `sizes` | confirmed | L4: size list head {size,next} (0x5b9d10, 0x5b9d80) |
| FontManager | FontListEntry | 0x88 | 4 | `next` | confirmed | not seen by the linear this-scan |
| FontManager | FontManager | 0x0 | 4 | `fonts` | confirmed | exact use |
| FontManager | FontManager | 0x4 | 4 | `fontCursor` | confirmed | exact use |
| FontManager | FontManager | 0x8 | 4 | `entries` | confirmed | exact use |
| FontManager | FontManager | 0xc | 4 | `entryCursor` | confirmed | exact use |
| SlotTable | SlotTable | 0x0 | 4 | `vtable` | confirmed | exact use |
| SlotTable | SlotTable | 0x4 | 2 | `count` | confirmed | exact use |
| SlotTable | SlotTable | 0x6 | 2 | `capacity` | confirmed | exact use |
| SlotTable | SlotTable | 0x8 | 4 | `values` | confirmed | exact use |
| SlotTable | SlotTable | 0xc | 4 | `tags` | confirmed | exact use |
| TrackSector | TrackSector | 0x0 | 2 | `angleZ` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x2 | 2 | `angleXChase` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x4 | 2 | `posX` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x6 | 2 | `posZ` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x8 | 2 | `posY` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xa | 2 | `angleA` | declared | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xc | 2 | `rightSideX` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xe | 2 | `rightSideY` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x10 | 1 | `flags_0x010` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x11 | 1 | `extraSideX` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x12 | 1 | `flags_0x012` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x13 | 1 | `extraSideY` | declared | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x14 | 2 | `angleZChangeMulHalfPI` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x16 | 2 | `ccLine` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x18 | 2 | `ccLineRAngle` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x1a | 2 | `nr` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x1c | 1 | `ccLineDraw_0x1C` | declared | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x1d | 1 | `ccLineDraw` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x1e | 2 | `objectID` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x21 | 1 | `finePosXY` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x24 | 1 | `flags_0x024` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x26 | 2 | `angleY` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x28 | 1 | `unk_028` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x29 | 1 | `unk_029` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x2a | 1 | `unk_02a` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x2b | 1 | `swivelArmIndex` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x2c | 4 | `flagsTexture` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x30 | 4 | `flags30` | declared | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x34 | 4 | `flags34` | partial | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x38 | 4 | `flags38` | partial | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x3c | 4 | `flags3C` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x40 | 4 | `flags40` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x44 | 4 | `pSegPitlane` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x48 | 2 | `pitFlags` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x4c | 2 | `leftSideX` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x4e | 2 | `leftSideY` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x51 | 1 | `flags_0x051` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x52 | 2 | `unk_052` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x54 | 2 | `unk_054` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x56 | 2 | `texture56` | declared | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x60 | 2 | `widthLeft` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x62 | 2 | `widthRight` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x64 | 1 | `flagsSplit` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x65 | 1 | `bumpiness` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x68 | 1 | `speedLimitBlackFlagLeft` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x69 | 1 | `speedLimitBlackFlagRight` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x6b | 1 | `unk_06b` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x6c | 2 | `angle_0x06C` | declared | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x6e | 2 | `angle_0x06E` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x70 | 1 | `flags_0x070` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x71 | 1 | `cclineSegCounter` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x73 | 1 | `unk_073` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x74 | 2 | `unk_074` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x76 | 2 | `unk_076` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x78 | 2 | `sceneryStabilizingFlags` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x7a | 2 | `tyreMarkIndex` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x7c | 1 | `pitSegIndexStart` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x7d | 1 | `pitSegIndexEnd` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x88 | 2 | `unk_088` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x8a | 2 | `unk_08a` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x8e | 2 | `unk_08e` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x90 | 2 | `shadowLength` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x92 | 1 | `pitlaneJoinFlags` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x9c | 2 | `unk_09c` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x9f | 1 | `flags_0x09F` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xa4 | 2 | `unk_0a4` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xa6 | 2 | `unk_0a6` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xa8 | 1 | `flags_0xA8` | declared | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xa9 | 1 | `unk_0a9` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xaa | 1 | `kerbProfileLeft` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xab | 1 | `kerbProfileRight` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xac | 4 | `shadowRel_0xAC` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xb0 | 2 | `unk_0b0` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xb2 | 2 | `unk_0b2` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xb6 | 1 | `unk_0b6` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xb8 | 2 | `unk_0b8` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xba | 2 | `unk_0ba` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xc0 | 2 | `unk_0c0` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xc2 | 2 | `unk_0c2` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xc8 | 2 | `unk_0c8` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xca | 2 | `unk_0ca` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xcc | 2 | `angleDelta` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xce | 2 | `unk_0ce` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xd0 | 2 | `unk_0d0` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xd2 | 2 | `unk_0d2` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xe4 | 4 | `absoluteAngleZ` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xe8 | 4 | `absoluteAngleX` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xec | 4 | `absoluteAngleA` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xf0 | 4 | `absolutePosX` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xf4 | 4 | `absolutePosZ` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0xf8 | 4 | `absolutePosY` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x100 | 4 | `unk_100` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x104 | 4 | `unk_104` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x10c | 4 | `unk_10c` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x110 | 4 | `unk_110` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x130 | 2 | `unk_130` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x134 | 1 | `unk_134` | probable | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x135 | 1 | `unk_135` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x136 | 1 | `leftVergeUnk1` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x137 | 1 | `rightVergeUnk1` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x138 | 2 | `unk_138` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x13e | 2 | `unk_13e` | confirmed | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x144 | 2 | `leftVergeWidth` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x146 | 2 | `leftVergeExternalHeight` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x148 | 2 | `leftVergeUnk2` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x14a | 2 | `rightVergeWidth` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x14c | 2 | `rightVergeExternalHeight` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x14e | 2 | `rightVergeUnk2` | provisional | adoption list: 80 rows, all accepted |
| TrackSector | TrackSector | 0x15c | 2 | `unk_15c` | probable | adoption list: 80 rows, all accepted |
| Rec40_00b475c8 | Rec40_00b475c8 (+ _Node 0x1c) | 0x24..0x3c | - | view stack, rectangle | 8 confirmed, rest provisional | L2 2026-12-11: from accepted 0x5b9de0, 0x5b9e60, 0x5ba060, 0x5ba0a0, 0x5ba0b0; layouts viewstack_00b475c8, viewnode_00b475c8 |
| Class_005f0e3c | Class_005f0e3c (: Class_005f0f38) | 0x68..0x110 | - | renderer/UI class, vtable 0x005f0e3c (+0xc: 0x005f0e34), size 0x114 | confirmed from 0x4cd220/0x4cd2f0/0x4cd360/0x4cd4d0 | L3 2026-12-11; docs/t3/vtables.json merges 0x005f0e3c into 0x005f0e34 |
| Class_005f0cec | Class_005f0cec | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0cec | Class_005f0cec | 0x4 | 4 | `field_004` | confirmed | exact use |
| Class_005f0cec | Class_005f0cec | 0x8 | 4 | `field_008` | confirmed | exact use |
| Class_005f0cec | Class_005f0cec | 0xc | 4 | `field_00c` | confirmed | exact use |
| Class_005f0cec | Class_005f0cec | 0x10 | 4 | `field_010` | confirmed | exact use |
| Class_005f0e00 | Class_005f0e00 | 0x68 | 4 | `field_068` | provisional | - |
| Class_005f0e00 | Class_005f0e00 | 0x6c | 4 | `arg_06c` | provisional | - |
| Class_005f0e00 | Class_005f0e00 | 0x70 | 4 | `child_070` | confirmed | exact use |
| Class_005f0e00 | Class_005f0e00 | 0x74 | 16 | `children_074` | confirmed | exact use |
| Class_005f0e00 | Class_005f0e00 | 0x84 | 4 | `child_084` | confirmed | exact use |
| Class_005f0e00 | Class_005f0e00 | 0x88 | 4 | `child_088` | confirmed | exact use |
| Class_005f0e00 | Class_005f0e00 | 0x8c | 1 | `mode_08c` | confirmed | exact use |
| Class_005f0e00 | Class_005f0e00 | 0x8d | 1 | `field_08d` | provisional | - |
| Class_005f0e00 | Class_005f0e00 | 0x90 | 4 | `field_090` | provisional | - |
| Class_005f0e00 | Class_005f0e00 | 0x94 | 1 | `field_094` | provisional | - |
| Class_005f0eec | Class_005f0eec | 0x68 | 10 | `words_068` | provisional | - |
| Class_005f0eec | Class_005f0eec | 0x74 | 12 | `words_074` | provisional | - |
| Class_005f0eec | Class_005f0eec | 0x82 | 6 | `words_082` | provisional | - |
| Class_005f0eec | Class_005f0eec | 0x88 | 16 | `values_088` | provisional | - |
| Class_005f0eec | Class_005f0eec | 0x98 | 4 | `scale_098` | provisional | - |
| Class_005f0eec | Class_005f0eec | 0x9c | 4 | `held_09c` | confirmed | exact use |
| Class_005f0eec | Class_005f0eec | 0xa0 | 4 | `held_0a0` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x4 | 2 | `id` | provisional | - |
| Class_005f9e9c | Class_005f9e9c | 0x8 | 4 | `value` | provisional | - |
| Class_005f9e9c | Class_005f9e9c | 0xc | 4 | `vtable_00c` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x10 | 4 | `field_010` | provisional | - |
| Class_005f9e9c | Class_005f9e9c | 0x14 | 4 | `field_014` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x18 | 2 | `field_018` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x1a | 1 | `flag_01a` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x1b | 1 | `field_01b` | declared | - |
| Class_005f9e9c | Class_005f9e9c | 0x1c | 4 | `target` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x20 | 4 | `source` | confirmed | exact use |
| Class_005f9e9c | Class_005f9e9c | 0x24 | 4 | `object_024` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005fa6b0 | Class_005fa6b0 | 0x4 | 4 | `field_04` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x8 | 1 | `field_08` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0xc | 4 | `field_0c` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x10 | 4 | `field_10` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x14 | 4 | `field_14` | provisional | - |
| Class_005fa6b0 | Class_005fa6b0 | 0x18 | 4 | `field_18` | provisional | - |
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
| Class_005fa6b0 | Class_005fa6b0 | 0x74 | 16 | `field_74` | confirmed | exact use |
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
| Class_005fa7d4 | Class_005fa7d4 | 0xe4 | 64 | `member_0e4` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x124 | 64 | `member_124` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x164 | 68 | `member_164` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x1a8 | 1564 | `member_1a8` | provisional | - |
| Class_005fa7d4 | Class_005fa7d4 | 0x7c4 | 4 | `field_7c4` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0x68 | 28 | `values_068` | provisional | - |
| Class_005f0cc4 | Class_005f0cc4 | 0x84 | 20 | `words_084` | provisional | - |
| Class_005f0cc4 | Class_005f0cc4 | 0x98 | 1 | `flag_098` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0x99 | 1 | `field_099` | declared | - |
| Class_005f0cc4 | Class_005f0cc4 | 0x9a | 2 | `value_09a` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0x9c | 4 | `field_09c` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0xa0 | 2 | `value_0a0` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0xa2 | 2 | `value_0a2` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0xa4 | 4 | `field_0a4` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0xa8 | 2 | `value_0a8` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0xaa | 4 | `field_0aa` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0xae | 4 | `field_0ae` | confirmed | exact use |
| Class_005f0cc4 | Class_005f0cc4 | 0xb2 | 1 | `field_0b2` | provisional | - |
| Class_005f0cc4 | Class_005f0cc4 | 0xb3 | 1 | `field_0b3` | provisional | - |
| Class_005f0cc4 | Class_005f0cc4 | 0xb4 | 1 | `field_0b4` | provisional | - |
| Class_005f0cdc | Class_005f0cdc | 0x68 | 4 | `arg_068` | confirmed | exact use |
| Class_005f0cdc | Class_005f0cdc | 0x6c | 4 | `field_06c` | confirmed | exact use |
| Class_005f0db8 | Class_005f0db8 | 0x68 | 4 | `field_068` | provisional | - |
| Class_005f0db8 | Class_005f0db8 | 0x6c | 4 | `field_06c` | provisional | - |
| Class_005f0db8 | Class_005f0db8 | 0x70 | 20 | `values_070` | provisional | - |
| Class_005f0db8 | Class_005f0db8 | 0x84 | 14 | `words_084` | confirmed | exact use |
| Class_005f0db8 | Class_005f0db8 | 0x96 | 2 | `field_096` | provisional | - |
| Class_005f0e18 | Class_005f0e18 | 0x68 | 28 | `objects_068` | confirmed | exact use |
| Class_005f0e18 | Class_005f0e18 | 0x84 | 2 | `id_084` | confirmed | not seen by the linear this-scan |
| Class_005f0e18 | Class_005f0e18 | 0x86 | 2 | `id_086` | confirmed | not seen by the linear this-scan |
| Class_005f0e6c | Class_005f0e6c | 0x68 | 4 | `field_068` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x6c | 4 | `field_06c` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x70 | 4 | `field_070` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x74 | 4 | `field_074` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x78 | 4 | `field_078` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x7c | 54 | `words_07c` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xb4 | 4 | `field_0b4` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xb8 | 1 | `mode_0b8` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xba | 2 | `field_0ba` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xbc | 4 | `field_0bc` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xc0 | 1 | `field_0c0` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xc2 | 1 | `field_0c2` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xc4 | 4 | `field_0c4` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xc8 | 4 | `field_0c8` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xcc | 1 | `field_0cc` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xcd | 1 | `field_0cd` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xce | 1 | `field_0ce` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xd0 | 2 | `field_0d0` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xd2 | 1 | `field_0d2` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xd3 | 1 | `field_0d3` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xd4 | 1 | `field_0d4` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xd6 | 2 | `field_0d6` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xd8 | 2 | `field_0d8` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xdc | 4 | `field_0dc` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xe0 | 4 | `limit_0e0` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xe4 | 1 | `field_0e4` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0xe8 | 4 | `arg_0e8` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x27c | 1 | `flag_27c` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x280 | 24 | `children_280` | confirmed | exact use |
| Class_005f0e6c | Class_005f0e6c | 0x298 | 4 | `first_298` | provisional | - |
| Class_005f0e6c | Class_005f0e6c | 0x29c | 4 | `child_29c` | confirmed | exact use |
| Class_005f0f20 | Class_005f0f20 | 0x68 | 4 | `arg_068` | confirmed | exact use |
| Class_005f0f20 | Class_005f0f20 | 0x6c | 24 | `values_06c` | provisional | - |
| Class_005f0f20 | Class_005f0f20 | 0x84 | 8 | `words_084` | provisional | - |
| Class_005f04e8 | Class_005f04e8 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f04e8 | Class_005f04e8 | 0x4 | 4 | `value_04` | confirmed | exact use |
| Class_005f04e8 | Class_005f04e8 | 0x8 | 64 | `matrix_08` | confirmed | exact use |
| Class_005f04e8 | Class_005f04e8 | 0x48 | 64 | `name_48` | provisional | - |
| Class_005f04e8 | Class_005f04e8 | 0x88 | 4 | `owner_88` | provisional | - |
| Class_005f0580 | Class_005f0580 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0580 | Class_005f0580 | 0x4 | 4 | `head_04` | confirmed | not seen by the linear this-scan |
| Class_005f0580 | Class_005f0580 | 0x8 | 4 | `field_08` | confirmed | not seen by the linear this-scan |
| Class_005f0584 | Class_005f0584 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0584 | Class_005f0584 | 0x4 | 4 | `head_04` | confirmed | not seen by the linear this-scan |
| Class_005f0584 | Class_005f0584 | 0x8 | 4 | `field_08` | confirmed | not seen by the linear this-scan |
| Class_005f0584 | Class_005f0584 | 0xc | 4 | `arg_0c` | confirmed | not seen by the linear this-scan |
| Class_005f0588 | Class_005f0588 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0588 | Class_005f0588 | 0x4 | 4 | `owned_04` | confirmed | exact use |
| Class_005f0588 | Class_005f0588 | 0x8 | 4 | `field_08` | confirmed | exact use |
| Class_005f0588 | Class_005f0588 | 0x10 | 1 | `flag_10` | confirmed | exact use |
| Class_005f0588 | Class_005f0588 | 0x11 | 1 | `flag_11` | confirmed | exact use |
| Class_005f0588 | Class_005f0588 | 0x12 | 1 | `flag_12` | confirmed | exact use |
| Class_005f05bc | Class_005f05bc | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f05bc | Class_005f05bc | 0x4 | 4 | `owner_04` | confirmed | exact use |
| Class_005f05bc | Class_005f05bc | 0x8 | 4 | `aux_08` | confirmed | exact use |
| Class_005f05bc | Class_005f05bc | 0xc | 4 | `index_0c` | confirmed | exact use |
| Class_005f05bc | Class_005f05bc | 0x18 | 4 | `owned_18` | confirmed | exact use |
| Class_005f05c8 | Class_005f05c8 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f05c8 | Class_005f05c8 | 0x4 | 4 | `owner_04` | confirmed | exact use |
| Class_005f05c8 | Class_005f05c8 | 0x8 | 4 | `value_08` | confirmed | exact use |
| Class_005f05c8 | Class_005f05c8 | 0xc | 4 | `value_0c` | confirmed | exact use |
| Class_005f05c8 | Class_005f05c8 | 0x10 | 4 | `value_10` | confirmed | exact use |
| Class_005f05c8 | Class_005f05c8 | 0x14 | 64 | `matrix_14` | confirmed | exact use |
| Class_005f05cc | Class_005f05cc | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f05cc | Class_005f05cc | 0x4 | 4 | `field_04` | confirmed | exact use |
| Class_005f05cc | Class_005f05cc | 0x8 | 4 | `field_08` | confirmed | exact use |
| Class_005f05cc | Class_005f05cc | 0xc | 4 | `buffer_0c` | confirmed | exact use |
| Class_005f05cc | Class_005f05cc | 0x10 | 4 | `field_10` | confirmed | exact use |
| Class_005f05cc | Class_005f05cc | 0x20 | 4 | `buffer_20` | confirmed | exact use |
| Class_005f05cc | Class_005f05cc | 0x26 | 1 | `field_26` | confirmed | exact use |
| Class_005f0ebc | Class_005f0ebc | 0x68 | 1 | `flag_068` | confirmed | exact use |
| Class_005f0ebc | Class_005f0ebc | 0x6c | 4 | `child_06c` | confirmed | exact use |
| Class_005f0ebc | Class_005f0ebc | 0x74 | 4 | `arg_074` | confirmed | exact use |
| Class_005f0ebc | Class_005f0ebc | 0x78 | 1 | `seed_078` | confirmed | exact use |
| Class_005f0ebc | Class_005f0ebc | 0x79 | 1 | `flag_079` | confirmed | exact use |
| Class_005f0ebc | Class_005f0ebc | 0x7c | 4 | `field_07c` | confirmed | exact use |
| Class_005f0ebc | Class_005f0ebc | 0x80 | 1 | `flag_080` | confirmed | exact use |
| Class_005f0efc | Class_005f0efc | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0efc | Class_005f0efc | 0x8 | 84 | `words_008` | confirmed | not seen by the linear this-scan |
| Class_005f0efc | Class_005f0efc | 0x5c | 42 | `marks_05c` | confirmed | not seen by the linear this-scan |
| Class_005f0efc | Class_005f0efc | 0x86 | 42 | `marks_086` | confirmed | not seen by the linear this-scan |
| Class_005f0efc | Class_005f0efc | 0xb0 | 672 | `blocks_0b0` | provisional | - |
| Class_005f0f08 | Class_005f0f08 | 0x68 | 4 | `child_068` | confirmed | exact use |
| Class_005f0f08 | Class_005f0f08 | 0x6c | 4 | `child_06c` | confirmed | exact use |
| Class_005f0f08 | Class_005f0f08 | 0x70 | 4 | `child_070` | confirmed | exact use |
| Class_005f0f08 | Class_005f0f08 | 0x74 | 4 | `arg_074` | confirmed | exact use |
| Class_005f0f48 | Class_005f0f48 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0f48 | Class_005f0f48 | 0x8 | 4 | `field_08` | confirmed | exact use |
| Class_005f0f48 | Class_005f0f48 | 0xe | 1 | `code_0e` | confirmed | exact use |
| Class_005f0f48 | Class_005f0f48 | 0x131 | 1 | `armed_131` | confirmed | exact use |
| Class_005f0f48 | Class_005f0f48 | 0x14c | 4 | `target_14c` | confirmed | exact use |
| Class_005f0f64 | Class_005f0f64 | 0x270 | 4 | `arg_270` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x4 | 2 | `id_004` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x8 | 4 | `value_008` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0xc | 4 | `vtableSecondary_00c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x10 | 4 | `value_010` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x14 | 4 | `params_014` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x18 | 2 | `field_018` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x1c | 4 | `sound_01c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x20 | 24 | `field_020` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x38 | 2 | `field_038` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x3a | 1 | `field_03a` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x3b | 1 | `field_03b` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x3c | 4 | `field_03c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x40 | 4 | `field_040` | declared | - |
| Class_005f9c08 | Class_005f9c08 | 0x44 | 4 | `field_044` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x48 | 4 | `field_048` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x4c | 1 | `field_04c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x50 | 4 | `field_050` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x54 | 2 | `channel_054` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x56 | 1 | `state_056` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x57 | 1 | `field_057` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x58 | 4 | `field_058` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x5c | 4 | `field_05c` | confirmed | not seen by the linear this-scan |
| Class_005f9c08 | Class_005f9c08 | 0x60 | 4 | `field_060` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x64 | 4 | `field_064` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x68 | 4 | `field_068` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x6c | 2 | `field_06c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x6e | 2 | `field_06e` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x70 | 2 | `field_070` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x72 | 1 | `field_072` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x73 | 1 | `flag_073` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x74 | 2 | `field_074` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x76 | 1 | `field_076` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x77 | 1 | `field_077` | confirmed | not seen by the linear this-scan |
| Class_005f9c08 | Class_005f9c08 | 0x78 | 4 | `field_078` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x7c | 1 | `field_07c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x7d | 1 | `flag_07d` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x7e | 2 | `field_07e` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x80 | 4 | `field_080` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x84 | 1 | `field_084` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x88 | 4 | `field_088` | provisional | - |
| Class_005f9c08 | Class_005f9c08 | 0x8c | 1 | `field_08c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x8d | 1 | `field_08d` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x8e | 1 | `field_08e` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x8f | 1 | `field_08f` | confirmed | not seen by the linear this-scan |
| Class_005f9c08 | Class_005f9c08 | 0x90 | 12 | `field_090` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0x9c | 4 | `field_09c` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0xa0 | 2 | `field_0a0` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0xa2 | 2 | `field_0a2` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0xa4 | 4 | `field_0a4` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0xa8 | 4 | `block_0a8` | confirmed | exact use |
| Class_005f9c08 | Class_005f9c08 | 0xac | 4 | `field_0ac` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28_Row | 0x0 | 4 | `cells_00` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28_Row | 0x4 | 4 | `lines_04` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28_Row | 0x8 | 4 | `bytes_08` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28_Row | 0xc | 4 | `field_00c` | declared | - |
| Class_005f9e28 | Class_005f9e28_Lists | 0x0 | 4 | `columns_00` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28_Lists | 0x4 | 4 | `lines_04` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28_Lists | 0x8 | 4 | `rows_08` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x4 | 4 | `field_004` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x8 | 4 | `columns` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0xc | 4 | `lines` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x10 | 4 | `row_bytes` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x14 | 4 | `rows` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x18 | 4 | `current_018` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x1c | 1 | `flag_01c` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x20 | 4 | `rows_020` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x24 | 4 | `lists_024` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x28 | 4 | `column_pairs_028` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x2c | 4 | `line_pairs_02c` | confirmed | exact use |
| Class_005f9e28 | Class_005f9e28 | 0x30 | 4 | `stream_030` | provisional | - |
| Class_005f9e74 | Class_005f9e74 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f9e74 | Class_005f9e74 | 0x4 | 4 | `bank_004` | confirmed | exact use |
| GPAudio | GPAudio | 0x0 | 4 | `vtable` | confirmed | exact use |
| GPAudio | GPAudio | 0x4 | 1 | `flag_004` | confirmed | exact use |
| GPAudio | GPAudio | 0x6 | 2 | `value_006` | confirmed | exact use |
| GPAudio | GPAudio | 0x8 | 1 | `flag_008` | confirmed | exact use |
| GPAudio | GPAudio | 0xc | 4 | `field_00c` | confirmed | exact use |
| GPAudio | GPAudio | 0x1fc | 2 | `value_1fc` | confirmed | exact use |
| GPAudio | GPAudio | 0x1fe | 1 | `flag_1fe` | confirmed | exact use |
| GPAudio | GPAudio | 0x1ff | 1 | `flag_1ff` | confirmed | exact use |
| GPAudio | GPAudio | 0x200 | 1 | `flag_200` | confirmed | exact use |
| GPAudio | GPAudio | 0x204 | 4 | `table_204` | confirmed | exact use |
| GPAudio | GPAudio | 0x208 | 4 | `child_208` | confirmed | exact use |
| GPAudio | GPAudio | 0x20c | 24 | `children_20c` | partial | - |
| GPAudio | GPAudio | 0x224 | 4 | `field_224` | confirmed | exact use |
| GPAudio | GPAudio | 0x228 | 4 | `field_228` | confirmed | exact use |
| GPAudio | GPAudio | 0x22c | 4 | `field_22c` | confirmed | exact use |
| GPAudio | GPAudio | 0x230 | 4 | `field_230` | confirmed | exact use |
| GPAudio | GPAudio | 0x234 | 4 | `sound_234` | confirmed | exact use |
| GPAudio | GPAudio | 0x238 | 4 | `object_238` | confirmed | exact use |
| GPAudio | GPAudio | 0x23c | 4 | `field_23c` | confirmed | exact use |
| GPAudio | GPAudio | 0x240 | 4 | `field_240` | confirmed | exact use |
| GPAudio | GPAudio | 0x248 | 4 | `field_248` | confirmed | exact use |
| GPAudio | GPAudio | 0x24c | 4 | `object_24c` | confirmed | exact use |
| GPAudio | GPAudio | 0x250 | 4 | `field_250` | confirmed | exact use |
| GPAudio | GPAudio | 0x254 | 4 | `field_254` | confirmed | exact use |
| GPAudio | GPAudio | 0x258 | 4 | `field_258` | confirmed | exact use |
| GPAudio | GPAudio | 0x260 | 4 | `arg_260` | confirmed | exact use |
| GPAudio | GPAudio | 0x264 | 2 | `value_264` | confirmed | exact use |
| GPAudio | GPAudio | 0x266 | 1 | `flag_266` | confirmed | exact use |
| GPAudio | GPAudio | 0x267 | 1 | `flag_267` | confirmed | exact use |
| GPAudio | GPAudio | 0x268 | 1 | `flag_268` | confirmed | exact use |
| GPAudio | GPAudio | 0x269 | 1 | `flag_269` | confirmed | exact use |
| GPAudio | GPAudio | 0x26a | 1 | `flag_26a` | confirmed | exact use |
| GPAudio | GPAudio | 0x26b | 1 | `flag_26b` | confirmed | exact use |
| GPAudio | GPAudio | 0x26c | 1 | `count_26c` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x0 | 4 | `vtable` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x4 | 4 | `manager_004` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x8 | 4 | `count_008` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0xc | 4 | `records_00c` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x10 | 4 | `cap_010` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x14 | 4 | `block_014` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x18 | 4 | `field_018` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x1c | 4 | `field_01c` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x40 | 4 | `field_040` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x104 | 1 | `flag_104` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x108 | 4 | `tilesX_108` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x10c | 4 | `tilesY_10c` | confirmed | exact use |
| RenderTextureManager | RenderTextureManager | 0x110 | 4 | `cells_110` | confirmed | exact use |
| SampleBank | SampleBank | 0x0 | 4 | `vtable` | confirmed | exact use |
| SampleBank | SampleBank | 0x4 | 2 | `count_004` | confirmed | exact use |
| SampleBank | SampleBank | 0x8 | 4 | `index_008` | confirmed | exact use |
| SampleBank | SampleBank | 0xc | 4 | `aux_00c` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x0 | 4 | `vtable` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x4 | 4 | `unk_004` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x8 | 4 | `unk_008` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0xc | 4 | `link_00c` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x10 | 4 | `object_010` | provisional | - |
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
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x50 | 4 | `table_050` | partial | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x58 | 4 | `table_058` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x5c | 4 | `table_05c` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x71 | 1 | `active_071` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x72 | 2 | `next_072` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0xf4 | 4 | `unk_0f4` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x130 | 48 | `block_130` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x190 | 20 | `byteTable` | partial | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x1a4 | 4 | `unk_1a4` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x1cc | 4 | `object_1cc` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x1d0 | 4 | `listener` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x25c | 4 | `buffers` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x260 | 4 | `buffers3d` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x264 | 4 | `unk_264` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x274 | 1 | `flag_274` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x278 | 4 | `unk_278` | provisional | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x284 | 4 | `eaxListener` | confirmed | exact use |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x288 | 1 | `unk_288` | confirmed | - |
| CAAudioDriverDX8EAX | CAAudioDriverDX8EAX | 0x289 | 1 | `flag_289` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x0 | 4 | `vtable` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x4 | 4 | `handles_004` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x8 | 4 | `device_008` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0xc | 4 | `d3d_00c` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x10 | 4 | `field_010` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x14 | 4 | `field_014` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x18 | 4 | `field_018` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x1c | 24 | `viewport_01c` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x34 | 1024 | `stateCurrent_034` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x434 | 256 | `stateFlags_434` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x534 | 32 | `lightEnabled_534` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x554 | 4 | `field_554` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x559 | 1 | `stageCount_559` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x55c | 4 | `field_55c` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x560 | 4 | `field_560` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x564 | 4 | `field_564` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x568 | 4 | `field_568` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x570 | 4 | `field_570` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x574 | 256 | `stateSlot_574` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x674 | 2048 | `statePending_674` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0xe74 | 1 | `statePendingCount_e74` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0xe78 | 1024 | `tssCurrent_e78` | confirmed | not seen by the linear this-scan |
| Class_005f04b8 | Class_005f04b8 | 0x1278 | 256 | `tssFlags_1278` | confirmed | not seen by the linear this-scan |
| Class_005f04b8 | Class_005f04b8 | 0x1378 | 1024 | `tssSlot_1378` | confirmed | not seen by the linear this-scan |
| Class_005f04b8 | Class_005f04b8 | 0x1778 | 2048 | `tssPending_1778` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x1f78 | 1 | `tssPendingCount_1f78` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x1f7c | 32 | `stageTexture_1f7c` | confirmed | not seen by the linear this-scan |
| Class_005f04b8 | Class_005f04b8 | 0x1f9c | 8 | `textureFlags_1f9c` | confirmed | not seen by the linear this-scan |
| Class_005f04b8 | Class_005f04b8 | 0x1fa4 | 1 | `texturesDirty_1fa4` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x1fa8 | 4 | `material_1fa8` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x1fac | 1 | `materialDirty_1fac` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x1fb0 | 16 | `field_1fb0` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x1fc0 | 16 | `field_1fc0` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x1fd0 | 4 | `field_1fd0` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x1fd4 | 4 | `field_1fd4` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x20d8 | 1 | `lightCached_20d8` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x20e0 | 960 | `light0_20e0` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24a0 | 4 | `field_24a0` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24a4 | 1 | `flag_24a4` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24a8 | 4 | `field_24a8` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24ac | 4 | `queueCap_24ac` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24b0 | 4 | `queueBlock_24b0` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24b4 | 4 | `queueIndex_24b4` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24b8 | 1 | `flag_24b8` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24b9 | 1 | `flag_24b9` | confirmed | exact use |
| Class_005f04b8 | Class_005f04b8 | 0x24ba | 1 | `flag_24ba` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24bc | 4 | `field_24bc` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x24c0 | 4 | `field_24c0` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x2ac4 | 1 | `flag_2ac4` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x2ac5 | 1 | `flag_2ac5` | provisional | - |
| Class_005f04b8 | Class_005f04b8 | 0x2ac8 | 4 | `node_2ac8` | provisional | - |
| Class_005f04b8_members | PendingRenderState_005f04b8 | 0x0 | 4 | `value` | provisional | - |
| Class_005f04b8_members | PendingRenderState_005f04b8 | 0x4 | 1 | `state` | provisional | - |
| Class_005f04b8_members | PendingStageState_005f04b8 | 0x0 | 4 | `value` | provisional | - |
| Class_005f04b8_members | PendingStageState_005f04b8 | 0x4 | 1 | `stage` | provisional | - |
| Class_005f04b8_members | PendingStageState_005f04b8 | 0x5 | 1 | `type` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0504 | Class_005f0504 | 0x4 | 4 | `owner_004` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x8 | 4 | `field_008` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xc | 4 | `field_00c` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x14 | 1 | `flag_014` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x18 | 4 | `field_018` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x1c | 5 | `cfg_01c` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x24 | 4 | `pool_024` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x28 | 4 | `pool_028` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x2c | 4 | `table_02c` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x30 | 4 | `last_030` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x34 | 4 | `last_034` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x38 | 4 | `last_038` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x3c | 4 | `cap_03c` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x40 | 4 | `cap_040` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x44 | 4 | `cap_044` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x48 | 3 | `drive_048` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x4b | 255 | `dir_04b` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x14a | 1 | `flag_14a` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x14b | 260 | `buf_14b` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x24f | 1 | `flag_24f` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x250 | 519 | `buf_250` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x457 | 128 | `path_457` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x4d7 | 1041 | `buf_4d7` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x8e8 | 4 | `field_8e8` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x8ec | 1 | `field_8ec` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x8f0 | 4 | `field_8f0` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x8f4 | 4 | `field_8f4` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0x8f8 | 4 | `field_8f8` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xb7c | 1 | `flag_b7c` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xb80 | 4 | `count_b80` | confirmed | exact use |
| Class_005f0504 | Class_005f0504 | 0xb84 | 4 | `cap_b84` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xb90 | 4 | `slots_b90` | confirmed | exact use |
| Class_005f0504 | Class_005f0504 | 0xb94 | 4 | `slots_b94` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xb98 | 4 | `last_b98` | confirmed | not seen by the linear this-scan |
| Class_005f0504 | Class_005f0504 | 0xb9c | 4 | `last_b9c` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xba0 | 4 | `cap_ba0` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xba8 | 4 | `slots_ba8` | provisional | - |
| Class_005f0504 | Class_005f0504 | 0xbac | 4 | `last_bac` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x0 | 4 | `vtable` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x18 | 4 | `mode` | confirmed | exact use |
| Class_005f0548 | Class_005f0548 | 0x1c | 4 | `field_01c` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0xa0 | 1 | `field_0a0` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1a4 | 4 | `field_1a4` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1a8 | 4 | `field_1a8` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1ac | 4 | `owner` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1b0 | 4 | `group_1b0` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1b4 | 4 | `object_1b4` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1b8 | 28 | `blocks_1b8` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1d4 | 4 | `flag_1d4` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1d8 | 4 | `object_1d8` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1dc | 4 | `flag_1dc` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1e0 | 4 | `object_1e0` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1e4 | 4 | `block_1e4` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1e8 | 4 | `unk_1e8` | confirmed | exact use |
| Class_005f0548 | Class_005f0548 | 0x1ec | 4 | `field_1ec` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1f0 | 4 | `records` | confirmed | exact use |
| Class_005f0548 | Class_005f0548 | 0x1f4 | 4 | `field_1f4` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1f8 | 1 | `field_1f8` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x1fc | 4 | `field_1fc` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x200 | 4 | `count_200` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x204 | 4 | `list_204` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x208 | 4 | `count_208` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x20c | 4 | `list_20c` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x210 | 4 | `chain_210` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x214 | 4 | `chain_214` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x218 | 1 | `flag_218` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x21c | 4 | `loader_21c` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x220 | 4 | `field_220` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x224 | 4 | `scale_224` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x228 | 4 | `field_228` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x22c | 16 | `values_22c` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x23c | 1 | `flag_23c` | confirmed | exact use |
| Class_005f0548 | Class_005f0548 | 0x254 | 4 | `field_254` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x258 | 4 | `field_258` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x280 | 4 | `scale_280` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x284 | 4 | `field_284` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x28c | 4 | `field_28c` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x290 | 4 | `field_290` | provisional | - |
| Class_005f0548 | Class_005f0548 | 0x294 | 1 | `flag_294` | provisional | - |
| Class_005f0b44 | Class_005f0b44 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0b44 | Class_005f0b44 | 0x4 | 4 | `owner_004` | provisional | - |
| Class_005f0b44 | Class_005f0b44 | 0x8 | 4 | `arg_008` | provisional | - |
| Class_005f0b44 | Class_005f0b44 | 0xc | 1 | `mode_00c` | provisional | - |
| Class_005f0b44 | Class_005f0b44 | 0x10 | 4 | `count_010` | confirmed | exact use |
| Class_005f0b44 | Class_005f0b44 | 0x14 | 4 | `cursor_014` | provisional | - |
| Class_005f0b44 | Class_005f0b44 | 0x18 | 4 | `items64_018` | confirmed | exact use |
| Class_005f0b44 | Class_005f0b44 | 0x1c | 4 | `items4_01c` | confirmed | exact use |
| Class_005f0b44 | Class_005f0b44 | 0x20 | 4 | `flags8_020` | confirmed | exact use |
| Class_005f0b44 | Class_005f0b44 | 0x24 | 4 | `items12_024` | confirmed | exact use |
| Class_005f0b44 | Class_005f0b44 | 0x28 | 4 | `emit_028` | provisional | - |
| Class_005f0e54 | Class_005f0e54 | 0x68 | 4 | `owner_068` | confirmed | exact use |
| Class_005f0e54 | Class_005f0e54 | 0x6c | 4 | `inner_06c` | confirmed | not seen by the linear this-scan |
| Class_005f0e54 | Class_005f0e54 | 0x70 | 4 | `block_070` | confirmed | not seen by the linear this-scan |
| Class_005f0e54 | Class_005f0e54 | 0x74 | 4 | `held_074` | confirmed | not seen by the linear this-scan |
| Class_005f0e54 | Class_005f0e54 | 0x78 | 852 | `member_078` | confirmed | exact use |
| Class_005f0e54 | Class_005f0e54 | 0x3cc | 1 | `flag_3cc` | confirmed | exact use |
| Class_005f0e54 | Class_005f0e54 | 0x3cd | 1 | `flag_3cd` | confirmed | not seen by the linear this-scan |
| Class_005f0f38 | Class_005f0f38 | 0x0 | 4 | `vtable` | confirmed | exact use |
| Class_005f0f38 | Class_005f0f38 | 0x4 | 2 | `id` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x8 | 4 | `value` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0xc | 4 | `vtable_00c` | confirmed | exact use |
| Class_005f0f38 | Class_005f0f38 | 0x10 | 1 | `flag_010` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x14 | 4 | `field_014` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x18 | 4 | `field_018` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x1c | 4 | `field_01c` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x20 | 4 | `field_020` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x24 | 4 | `field_024` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x28 | 4 | `field_028` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x2c | 4 | `field_02c` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x30 | 4 | `field_030` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x34 | 4 | `field_034` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x38 | 4 | `scale_038` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x3c | 4 | `limit_03c` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x40 | 2 | `field_040` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x42 | 1 | `field_042` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x44 | 12 | `words_044` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x50 | 1 | `field_050` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x54 | 4 | `table_054` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x58 | 4 | `link_058` | confirmed | exact use |
| Class_005f0f38 | Class_005f0f38 | 0x5c | 4 | `voices_05c` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x60 | 4 | `array_060` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x64 | 1 | `count_064` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x65 | 1 | `field_065` | provisional | - |
| Class_005f0f38 | Class_005f0f38 | 0x66 | 1 | `field_066` | provisional | - |
| Class_005f0f38_members | Member_004d3940 | 0x0 | 4 | `vtable` | provisional | - |
| Class_005f0f38_members | Member_004d3940 | 0x8 | 84 | `values_008` | provisional | - |
| Class_005f0f38_members | Member_004d3940 | 0x5c | 42 | `words_05c` | provisional | - |
| Class_005f0f38_members | Member_004d3940 | 0x86 | 42 | `words_086` | provisional | - |
| Class_005f0f38_members | Member_004d3940 | 0xb0 | 672 | `records_0b0` | provisional | - |
| CReflectedScene | CReflectedScene | 0x0 | 4 | `vtable` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x4 | 4 | `owner_004` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x8 | 1 | `flag_008` | provisional | - |
| CReflectedScene | CReflectedScene | 0xc | 4 | `tex_00c` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x10 | 4 | `iface_010` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x14 | 4 | `iface_014` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x18 | 24 | `view_018` | provisional | - |
| CReflectedScene | CReflectedScene | 0x30 | 4 | `tex_030` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x34 | 4 | `iface_034` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x38 | 4 | `iface_038` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x3c | 24 | `view_03c` | provisional | - |
| CReflectedScene | CReflectedScene | 0x54 | 1 | `flag_054` | provisional | - |
| CReflectedScene | CReflectedScene | 0x58 | 4 | `node_058` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x5c | 4 | `field_05c` | provisional | - |
| CReflectedScene | CReflectedScene | 0x60 | 4 | `field_060` | provisional | - |
| CReflectedScene | CReflectedScene | 0x64 | 4 | `mode_064` | provisional | - |
| CReflectedScene | CReflectedScene | 0x68 | 4 | `flags_068` | provisional | - |
| CReflectedScene | CReflectedScene | 0x6c | 4 | `field_06c` | provisional | - |
| CReflectedScene | CReflectedScene | 0x70 | 64 | `buf_070` | provisional | - |
| CReflectedScene | CReflectedScene | 0xb0 | 64 | `buf_0b0` | provisional | - |
| CReflectedScene | CReflectedScene | 0xf0 | 4 | `node_0f0` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0xf4 | 4 | `count_0f4` | provisional | - |
| CReflectedScene | CReflectedScene | 0xf8 | 4 | `count_0f8` | provisional | - |
| CReflectedScene | CReflectedScene | 0xfc | 1 | `dirty_0fc` | provisional | - |
| CReflectedScene | CReflectedScene | 0x100 | 4 | `block_100` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x104 | 24 | `cache_104` | provisional | - |
| CReflectedScene | CReflectedScene | 0x11c | 4 | `field_11c` | provisional | - |
| CReflectedScene | CReflectedScene | 0x120 | 24 | `block_120` | confirmed | exact use |
| CReflectedScene | CReflectedScene | 0x138 | 4 | `field_138` | provisional | - |
