#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ResourceRecord_00459330 {
    uint8_t Unknown00[4];
    const char* Path04;
    uint8_t Unknown08[0x44];
};
struct ResourceTable_00459330 {
    uint8_t Unknown00[0x24];
    ResourceRecord_00459330* Records24;
};
struct ResourcePool_00459330 {
    uint8_t Unknown00[4];
    ResourceTable_00459330* Table04;
};
struct Unknown_00459330 {
    uint8_t Unknown00[0x1ac];
    ResourcePool_00459330* Pool1ac;
    uint8_t Unknown1b0[0x58];
    uint32_t Count208;
    int32_t* Slots20c;
};
#pragma pack(pop)

// Finds the first of the object's resource slots whose path (the part after its last backslash) starts with
// `name` up to its extension (or its whole length without one); returns the slot number or -1. Callers read
// ecx too: it is the slot count, or what the string comparison left behind on a hit, so this is a regs routine.
// FUNCTION: GP4 0x00459330
void __cdecl FUN_00459330(gp4::Regs* r, const char* name) {
    Unknown_00459330* self = reinterpret_cast<Unknown_00459330*>(r->ecx);
    uint32_t index = 0;
    if (self->Count208 != 0) {
        do {
            const int32_t id = self->Slots20c[index];
            const uint32_t recordAddr =
                id == -1 ? 0u : reinterpret_cast<uint32_t>(&self->Pool1ac->Table04->Records24[id]);
            const ResourceRecord_00459330* record = reinterpret_cast<const ResourceRecord_00459330*>(recordAddr);
            if (record->Path04 != nullptr) {
                // The string routines leave scratch registers behind that the callers read through ecx:
                // keep one register file across the three calls.
                gp4::Regs c = *r;
                c.ecx = index;
                const uint32_t baseArgs[2] = {reinterpret_cast<uint32_t>(record->Path04), 0x5c};
                gp4::call_regs_cdecl(0x005db3d0, c, baseArgs);
                const char* base = reinterpret_cast<const char*>(c.eax);
                base = base == nullptr ? record->Path04 : base + 1;
                const uint32_t dotArgs[2] = {reinterpret_cast<uint32_t>(name), 0x2e};
                gp4::call_regs_cdecl(0x005db3d0, c, dotArgs);
                const char* dot = reinterpret_cast<const char*>(c.eax);
                uint32_t length;
                if (dot != nullptr) {
                    length = static_cast<uint32_t>(dot - name);
                } else {
                    length = 0;
                    while (name[length] != 0) {
                        ++length;
                    }
                    c.ecx = length;
                }
                const uint32_t args[3] = {reinterpret_cast<uint32_t>(base), reinterpret_cast<uint32_t>(name), length};
                gp4::call_regs_cdecl(0x005eb150, c, args);
                if (c.eax == 0) {
                    r->eax = index;
                    r->ecx = index;
                    return;
                }
            }
            ++index;
        } while (index < self->Count208);
    }
    r->eax = 0xffffffffu;
    r->ecx = index;
}
GP4_IMPL(0x00459330, FUN_00459330, "regs(ecx:ptr[0x210]:{0x1ac:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{4*2/0x4c:nptr[0x20]:u8{=0,0x5c,0x2e,0x41,0x62}}}}, 0x208:u32[0..3], 0x20c:ptr[0x20]:{0*3/4:i32{=0,1}}}, arg0:ptr[0x20]:u8{=0,0x5c,0x2e,0x41,0x62}) -> (eax, ecx); pop=4")
