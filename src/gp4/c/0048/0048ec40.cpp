#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0048ec40_Owner {
    uint8_t Unknown00[4];
    void* Device04;
};

struct Unknown_0048ec40 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    Unknown_0048ec40_Owner* Owner0c;
    uint8_t Unknown10[0x4d4 - 0x10];
    uint32_t Field4d4;
    uint8_t Unknown4d8[0x15c0 - 0x4d8];
    uint32_t Field15c0;
    uint8_t Unknown15c4[4];
    int32_t Handle15c8;
    int32_t Handle15cc;
    int32_t Handle15d0;
    uint8_t Unknown15d4[0x8b2c - 0x15d4];
    int32_t Handle8b2c;
    int32_t Handle8b30;
    uint32_t Field8b34;
    uint8_t Unknown8b38[0x99c4 - 0x8b38];
    uint32_t Field99c4;
};
#pragma pack(pop)

// Release a handle through 0x00451220 (eax holds the handle, edx and ecx as the original leaves them).
static void ReleaseHandle(gp4::Regs& c, void* device, int32_t* slot) {
    c.eax = (uint32_t)*slot;
    if (*slot != -1) {
        c.ecx = (uint32_t)device;
        const uint32_t args[1] = {(uint32_t)*slot};
        gp4::call_regs_stdcall(0x00451220, c, args);
        *slot = -1;
    }
}

static void ReleaseField(gp4::Regs& c, Unknown_0048ec40* self, uint32_t* field) {
    c.ecx = (uint32_t)self->Owner0c->Device04;
    const uint32_t args[1] = {(uint32_t)field};
    gp4::call_regs_stdcall(0x0044f350, c, args);
}

// Destructor body: stamps the vtable, releases the three fields and the five handles through the owner's
// device. The caller reads eax (the last handle test / release result) and the edx the callees leave.
// FUNCTION: GP4 0x0048ec40
void __cdecl Class_005f09c8_Destructor(gp4::Regs* r) {
    Unknown_0048ec40* self = reinterpret_cast<Unknown_0048ec40*>(r->ecx);
    gp4::Regs c = *r;
    self->Vptr00 = 0x005f09c8;
    if (self->Field15c0 != 0) {
        ReleaseField(c, self, &self->Field15c0);
    }
    if (self->Field4d4 != 0) {
        ReleaseField(c, self, &self->Field4d4);
    }
    if (self->Field8b34 != 0) {
        c.edx = (uint32_t)self->Owner0c;
        ReleaseField(c, self, &self->Field8b34);
    }
    if (GP4_GLOBAL(uint32_t, 0x009fa984) == 0) {
        ReleaseField(c, self, &self->Field99c4);
    }
    c.edx = (uint32_t)self->Owner0c;
    void* device = self->Owner0c->Device04;
    ReleaseHandle(c, device, &self->Handle15cc);
    ReleaseHandle(c, device, &self->Handle15c8);
    ReleaseHandle(c, device, &self->Handle15d0);
    ReleaseHandle(c, device, &self->Handle8b2c);
    ReleaseHandle(c, device, &self->Handle8b30);
    r->eax = c.eax;
}
GP4_IMPL(0x0048ec40, Class_005f09c8_Destructor,
         "regs(ecx:ptr[0x9a00]:{0xc:ptr[0x10]:{4:ptr[0xbc0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 0x15c0:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x4d4:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x8b34:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x99c4:u32{=0,0x00a80100,0x00a80200,0x00a80400}, 0x15c8*3/4:i32{=-1,0,1}, 0x8b2c*2/4:i32{=-1,0,1}}, edx:u32) -> (eax); gfields={0x009fa984:u32{=0,1}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
