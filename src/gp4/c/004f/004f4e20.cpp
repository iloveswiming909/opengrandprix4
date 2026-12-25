#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TweenSysEvent {
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t d;
    int32_t e;
    float f[8];
};
struct ElemA {                      // 0x20 bytes
    int32_t Unknown00;
    int32_t Unknown04;
    int32_t Unknown08;
    uint8_t Unknown0c;
    uint8_t Unknown0d;
    uint8_t pad0e[2];
    int32_t Unknown10;
    int32_t Unknown14;
    int32_t Unknown18;
    int32_t* Unknown1c;
};
struct ElemB {                      // 0x18 bytes
    uint8_t Unknown00[0xc];
    uint8_t Unknown0c;
    uint8_t pad0d[3];
    int32_t Unknown10;
    int32_t Unknown14;
};
struct ElemC {                      // 0xa0 bytes
    uint8_t Unknown00[0x38];
    int32_t Unknown38;
    uint8_t Unknown3c[0x64];
};
struct ScriptEntry {                // 0x10 bytes
    int32_t count;
    int32_t Unknown04;
    int32_t* ids;
    int32_t Unknown0c;
};
struct ScriptTable {
    ScriptEntry* entries;
    int32_t Unknown04;
};
struct Unknown_004f4e20 {
    uint8_t pad00[0x14];
    int32_t* groupSizes;            // 0x14
    uint8_t pad18[0x194 - 0x18];
    void* Unknown194;
    uint8_t pad198[0x1fc - 0x198];
    uint8_t* groupActive;           // 0x1fc
    uint8_t pad200[0xc];
    uint8_t* elemActive;            // 0x20c
    uint8_t pad210[8];
    ElemC* Unknown218;
    uint8_t pad21c[8];
    int32_t Unknown224;
    uint8_t pad228[0x650 - 0x228];
    ElemA* Unknown650;
    ElemB* Unknown654;
    int32_t* Unknown658;
    int32_t* Unknown65c;
    int32_t* Unknown660;
    uint8_t* Unknown664;
};
#pragma pack(pop)

#define DAT_00a9ec64 GP4_ARRAY(ScriptTable, 0x00a9ec64)
#define DAT_00a9ed00 GP4_ARRAY(TweenSysEvent, 0x00a9ed00)
#define DAT_00a9f520 GP4_GLOBAL(int32_t, 0x00a9f520)
#define DAT_00a9f524 GP4_GLOBAL(int32_t, 0x00a9f524)
#define DAT_00a9f528 GP4_GLOBAL(uint8_t, 0x00a9f528)

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// FUNCTION: GP4 0x004f4e20
void __fastcall FUN_004f4e20(Unknown_004f4e20* self, void* /*edx*/, int delta)
{
    int index = 0;
    for (int group = 0; group < 13; ++group) {
        if (!self->groupActive[group]) {
            index += self->groupSizes[group];
            continue;
        }
        for (int n = 0; n < self->groupSizes[group]; ++n, ++index) {
            if (!self->elemActive[index])
                continue;
            self->Unknown218[index].Unknown38 += delta;
            int32_t* seq = self->Unknown650[index].Unknown1c;
            if (!seq)
                continue;
            int32_t limit = *(int32_t*)(seq[1] + seq[0] * 0x50 - 0x48);
            if (limit <= 0)
                continue;
            int32_t* time = &self->Unknown218[index].Unknown38;
            if (*time >= limit) {
                if (self->Unknown654[index].Unknown0c)
                    *time -= limit;
                else
                    *time = limit;
                self->Unknown650[index].Unknown0c = 1;
                if (!self->Unknown654[index].Unknown0c) {
                    const ScriptEntry& entry =
                        DAT_00a9ec64[self->Unknown65c[index]].entries[self->Unknown650[index].Unknown04];
                    for (int k = 0; k < entry.count; ++k) {
                        if (entry.ids[k] == 0x11) {
                            if (k != -1) {
                                if (!self->Unknown664[index]) {
                                    TweenSysEvent ev;
                                    ev.a = 0x11;
                                    ev.b = group;
                                    ev.c = 0;
                                    ev.d = 0;
                                    ev.e = 0;
                                    ev.f[0] = 0.0f;
                                    ev.f[1] = 0.0f;
                                    ev.f[2] = 0.0f;
                                    ev.f[3] = 0.0f;
                                    ev.f[4] = 0.0f;
                                    ev.f[5] = 0.0f;
                                    ev.f[6] = 0.0f;
                                    ev.f[7] = 0.0f;
                                    if (!gp4::thiscall_<0x004f4cf0, bool>(self, ev)) {
                                        int slot = DAT_00a9f524;
                                        int next = slot + 1;
                                        DAT_00a9ed00[slot] = ev;
                                        DAT_00a9f524 = next;
                                        if (next >= 40) {
                                            next = 0;
                                            DAT_00a9f524 = 0;
                                        }
                                        if (next == DAT_00a9f520 && DAT_00a9f528)
                                            GP4_IAT(OutputDebugStringA_t, 0x5f0290)("ERROR: Event buffer full.\n");
                                        DAT_00a9f528 = 1;
                                    }
                                }
                                self->Unknown664[index] = 1;
                            }
                            break;
                        }
                    }
                }
                if (DAT_00a9ec64[self->Unknown65c[index]].entries[self->Unknown650[index].Unknown04].ids[0] == 8) {
                    self->Unknown650[index].Unknown00 = 0;
                    self->Unknown650[index].Unknown04 = 0;
                    self->Unknown650[index].Unknown08 = self->Unknown660[index];
                    self->Unknown650[index].Unknown0c = 1;
                    self->Unknown650[index].Unknown0d = 0;
                    gp4::thiscall_<0x004e37c0, void>(self->Unknown194, self->Unknown650[index].Unknown10);
                    GP4_IAT(OutputDebugStringA_t, 0x5f0290)("** Released dynamic script.\n");
                    self->Unknown650[index].Unknown10 = -1;
                    self->Unknown650[index].Unknown14 = 0;
                    gp4::thiscall_<0x004e3620, int>(self->Unknown194, self->Unknown650[index].Unknown18);
                    GP4_IAT(OutputDebugStringA_t, 0x5f0290)("** Released dynamic sequence.\n");
                    self->Unknown650[index].Unknown18 = -1;
                    self->Unknown650[index].Unknown1c = 0;
                    self->Unknown654[index].Unknown0c = 0;
                    self->Unknown654[index].Unknown10 = -1;
                    self->Unknown654[index].Unknown14 = 0;
                    self->Unknown218[index].Unknown38 = 0;
                    self->elemActive[index] = 0;
                    --self->Unknown658[group];
                }
            }
            if (!self->Unknown658[group]) {
                self->groupActive[group] = 0;
                --self->Unknown224;
            }
        }
    }
}
GP4_IMPL(0x004f4e20, FUN_004f4e20, "thiscall(ptr[0x668]:{0x14:ptr[0x34]:i32[0..2], 0x194:ptr[0x40]:{0x2c:ptr[0xe0]:{0*56:u32, 0x14*4/0x38:nptr[8]:bytes, 0x30*4/0x38:nptr[8]:bytes}, 0x30:i32[0..4], 0x3c:ptr[0x28]:{0*5/8:u32{=0}}}, 0x1fc:ptr[0x10]:u8{=0,1,1}, 0x20c:ptr[0x20]:u8{=0,1,1,1}, 0x218:ptr[0x1040]:{0x38*26/0xa0:i32[-50..150]}, 0x224:i32[0..20], 0x650:ptr[0x340]:{4*26/0x20:u32{=0,1}, 0x10*26/0x20:i32[-2..3], 0x18*26/0x20:i32[-2..3], 0x1c*26/0x20:nptr[8]:{0:u32{=1,2}, 4:ptr[0xa0]:{8:i32[-20..100], 0x58:i32[-20..100]}}}, 0x654:ptr[0x270]:{0xc*26/0x18:u8{=0,1}}, 0x658:ptr[0x34]:i32[0..2], 0x65c:ptr[0x68]:i32[0..1], 0x660:ptr[0x68]:bytes, 0x664:ptr[0x20]:u8{=0,0,1}}, i32[-20..100]) -> void; gfields={0x00a9ec64*2/8:ptr[0x20]:{0*2/16:i32[1..3], 8*2/16:ptr[0x10]:{0*4/4:u32{=1,8,0x11}}}, 0x00a9f520:u32[0..39], 0x00a9f524:u32[0..39], 0x00a9f528:u8{=0,1}, 0x00a9ed00*40/0x34:u32{=0,1,2,3,4,5,6,0x11}, 0x00a9ed04*40/0x34:u32{=0,13,14}, 0x00a9ed08*40/0x34:u32{=1,2}, 0x00a9ed0c*40/0x34:u32{=1,2}, 0x00a9ed10*40/0x34:u32{=1,2}, 0x00a9ed14*40/0x34:f32{=1.0,2.0}, 0x00a9ed18*40/0x34:f32{=1.0,2.0}, 0x00a9ed1c*40/0x34:f32{=1.0,2.0}, 0x00a9ed20*40/0x34:f32{=1.0,2.0}, 0x00a9ed24*40/0x34:f32{=1.0,2.0}, 0x00a9ed28*40/0x34:f32{=1.0,2.0}, 0x00a9ed2c*40/0x34:f32{=1.0,2.0}, 0x00a9ed30*40/0x34:f32{=1.0,2.0}}")
