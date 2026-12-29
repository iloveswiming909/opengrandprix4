#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// Auto-detects / loads the audio device config: clears the state fields, builds a
// CAAudioDriverDX8EAX driver when none is set (driver slot +0x7c does the DirectSound
// init), enumerates DirectSound devices with callback 0x004d4fd0, counts the result
// strings (0x004d5540) and reads HKLM\Software\Infogrames\Grand Prix 4\Audio
// ("GUID" via 0x004d5af0, "Desc" -> +0x8f, "Module" -> +0x0f, "EAX" -> +0x120).
// Returns 6 (no driver and no mode), 2 (driver alloc/init failed), 3 (driver has no
// DirectSound8 object at +0x1a4), else 0.

typedef long(__stdcall* RegOpenKeyExA_t)(uint32_t, const char*, uint32_t, uint32_t, uint32_t*);
typedef long(__stdcall* RegQueryValueExA_t)(uint32_t, const char*, uint32_t, uint32_t*, uint8_t*, uint32_t*);
typedef long(__stdcall* RegCloseKey_t)(uint32_t);

#define RegOpenKeyExA GP4_IAT(RegOpenKeyExA_t, 0x005f0008)
#define RegQueryValueExA GP4_IAT(RegQueryValueExA_t, 0x005f0014)
#define RegCloseKey GP4_IAT(RegCloseKey_t, 0x005f0004)

typedef int32_t(__fastcall* SlotNoArgs)(CAAudioDriverDX8EAX* self, void* edx);
typedef void(__fastcall* SlotOneArg)(CAAudioDriverDX8EAX* self, void* edx, int32_t a);

#pragma pack(push, 1)
struct Unknown_004d5140 {
    uint8_t Unknown00[4];            // +0x000
    uint8_t Flag04;                  // +0x004
    uint8_t Unknown05[3];            // +0x005
    uint32_t Mode08;                 // +0x008 (driver ctor's third argument)
    uint8_t Ready0c;                 // +0x00c
    uint8_t Saved0d;                 // +0x00d
    uint8_t Unknown0e;               // +0x00e
    char Module0f[0x80];             // +0x00f
    char Desc8f[0x81];               // +0x08f
    uint32_t Guid110[4];             // +0x110
    uint8_t Eax120;                  // +0x120
    uint8_t Have121;                 // +0x121
    uint8_t Have122;                 // +0x122
    uint8_t Have123;                 // +0x123
    uint8_t Configured124;           // +0x124
    uint8_t Unknown125[0xc];         // +0x125..0x130
    uint8_t Unknown131[3];           // +0x131
    int32_t Count134;                // +0x134
    int32_t Count138;                // +0x138
    uint8_t* Str13c;                 // +0x13c
    uint8_t* Str140;                 // +0x140
    uint32_t* Guid144;               // +0x144
    uint8_t Eax148;                  // +0x148
    uint8_t Unknown149[3];           // +0x149
    CAAudioDriverDX8EAX* Driver14c;  // +0x14c
};
#pragma pack(pop)

static void StrCopy(char* dst, const uint8_t* src) {
    char c;
    do {
        c = (char)*src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != 0);
}

// FUNCTION: GP4 0x004d5140
int __fastcall FUN_004d5140(Unknown_004d5140* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    self->Ready0c = 0;
    self->Eax120 = 0;
    self->Have121 = 0;
    self->Have122 = 0;
    self->Have123 = 0;
    self->Configured124 = 0;
    self->Module0f[0] = 0;
    self->Desc8f[0] = 0;
    self->Count134 = 0;
    self->Count138 = 0;
    self->Str13c = nullptr;
    self->Str140 = nullptr;
    self->Guid144 = nullptr;
    self->Eax148 = 0;
    self->Saved0d = 0;
    for (int i = 0; i < 0xc; i++) self->Unknown125[i] = 0;
    self->Flag04 = 0;
    if (self->Driver14c == nullptr) {
        if (self->Mode08 == 0) return 6;
        CAAudioDriverDX8EAX* drv =
            reinterpret_cast<CAAudioDriverDX8EAX*>(gp4::cdecl_<0x00446a40, int>(0x290));
        if (drv != nullptr) {
            drv = reinterpret_cast<CAAudioDriverDX8EAX*>(
                gp4::thiscall_<0x005ac7a0, int>(drv, 0x40, 10, self->Mode08));
        }
        self->Driver14c = drv;
        if (drv == nullptr) return 2;
        if (((SlotNoArgs)drv->vtable[0x7c / 4])(drv, (void*)drv->vtable) != 0) {
            CAAudioDriverDX8EAX* d = self->Driver14c;
            if (d != nullptr) ((SlotOneArg)d->vtable[0x18 / 4])(d, (void*)d->vtable, 1);
            self->Driver14c = nullptr;
            return 2;
        }
    }
    self->Guid144 = nullptr;
    self->Str140 = nullptr;
    self->Str13c = nullptr;
    if (self->Driver14c->unk_1a4 == 0) return 3;
    gp4::stdcall_<0x005a49a8, int>(0x004d4fd0, self);  // DirectSoundEnumerateA
    self->Eax148 = (uint8_t)(((SlotNoArgs)self->Driver14c->vtable[0xac / 4])(
                               self->Driver14c, (void*)self->Driver14c->vtable) & 1);
    self->Count138 = gp4::thiscall_<0x004d5540, int>(self, 1, 0, 0x20);
    self->Count134 = gp4::thiscall_<0x004d5540, int>(self, 1, 1, 0x20);
    self->Ready0c = (uint8_t)(self->Count138 + self->Count134 > 0);
    uint32_t software;
    if (RegOpenKeyExA(0x80000002, "Software", 0, 1, &software) != 0) return 0;
    self->Have121 = 1;
    uint32_t infogrames;
    if (RegOpenKeyExA(software, "Infogrames", 0, 1, &infogrames) != 0) {
        RegCloseKey(software);
        return 0;
    }
    RegCloseKey(software);
    self->Have122 = 1;
    uint32_t gp4key;
    if (RegOpenKeyExA(infogrames, "Grand Prix 4", 0, 1, &gp4key) != 0) {
        RegCloseKey(infogrames);
        return 0;
    }
    RegCloseKey(infogrames);
    self->Have123 = 1;
    uint32_t audio;
    if (RegOpenKeyExA(gp4key, "Audio", 0, 1, &audio) != 0) {
        RegCloseKey(gp4key);
        return 0;
    }
    RegCloseKey(gp4key);
    self->Configured124 = 1;
    uint8_t guid[16];
    uint32_t cb = 0x10;
    if (RegQueryValueExA(audio, "GUID", 0, nullptr, guid, &cb) == 0) {
        gp4::stdcall_<0x004d5af0, void>(self->Guid110, guid);
    }
    uint8_t desc[0x80];
    cb = 0x80;
    if (RegQueryValueExA(audio, "Desc", 0, nullptr, desc, &cb) == 0) {
        StrCopy(self->Desc8f, desc);
    }
    uint8_t module[0x80];
    cb = 0x80;
    if (RegQueryValueExA(audio, "Module", 0, nullptr, module, &cb) == 0) {
        StrCopy(self->Module0f, module);
    }
    uint8_t eax;
    cb = 1;
    if (RegQueryValueExA(audio, "EAX", 0, nullptr, &eax, &cb) == 0) {
        self->Eax120 = (uint8_t)(eax == 1);
    }
    RegCloseKey(audio);
    return 0;
}
// The driver is either built here (null pointer: the real constructor and vtable 0x005f9c80 run) or a
// ready one whose voice slots are small accepted stubs, as in the spec of the voice test 0x004d5540.
GP4_IMPL(0x004d5140, FUN_004d5140,
    "thiscall(ptr[0x158]:{*bytes, 8:u32{=0,0,1,2,3}, 0x14c:nptr[0x290]:{*bytes, 0:ptr[0x100]:{0x2c:u32{=0x005a8270,0x005a8270,0x005a82b0}, "
    "0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a8270}, 0x80:u32{=0x005a8270}, "
    "0x84:u32{=0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a8350,0x005a9d40}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}, 0xac:u32{=0x005ae580}, "
    "0xbc:u32{=0x005cb680}}, 0x1a4:u32{=0,1,1,1}, 0x274:u8{=0,1}}}) -> i32; "
    "cases=32; allocfail=0x290#1; comfail=fail:Lock; maxinsn=64000000; wall=1800")
