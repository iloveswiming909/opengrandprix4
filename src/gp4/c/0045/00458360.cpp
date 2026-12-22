#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00458360_VObj {
    void** Vtbl;
};
struct Unknown_00458360_Entry {
    uint32_t Flags;
    uint8_t Unknown04[0x10];
};
struct Unknown_00458360_Slot {
    Unknown_00458360_VObj* Obj;
    uint8_t Unknown04[0x20];
};
struct Unknown_00458360_Inner {
    uint8_t Unknown00[0x24];
    uint32_t Index24;
    uint8_t Unknown28[0x18];
};
struct Unknown_00458360_Item {
    uint8_t Unknown00[0x168];
    Unknown_00458360_VObj* Fallback168;
    uint8_t Unknown16c[4];
    uint32_t Count170;
    Unknown_00458360_Inner* Inner174;
    uint8_t Unknown178[0x54];
};
struct Unknown_00458360 {
    uint8_t Unknown00[0x1ac];
    void* Arg1ac;
    uint32_t Count1b0;
    uint8_t Unknown1b4[4];
    Unknown_00458360_Entry* Entries1b8;
    uint8_t Unknown1bc[0x10];
    Unknown_00458360_Slot* Slots1cc;
    uint8_t Unknown1d0[0x1c];
    uint32_t Count1ec;
    Unknown_00458360_Item* Items1f0;
};
#pragma pack(pop)

static __declspec(noinline) int32_t __fastcall ReturnFirstArg(int32_t value, uint32_t /*edx*/) {
    return value;
}

// Clears bit 2 of Entries[lo..hi] (hi = arg, or Count1b0-1 when arg is -1 and
// lo is 0), then for each inner record whose Index24 is in range and whose
// entry bit 2 is clear, calls vtable slot +0x10 of Slots[idx].Obj (or the
// item fallback object) with (Arg1ac, item, record); on a nonzero return
// sets bit 2 of Entries[idx].  Returns Count1ec (eax at exit).
// Callers read edx after the call, so edxLive tracks the value the
// original leaves in edx on each path (0 after the clearing loop, then
// idx*5 / idx*9 / the object vptr / Entries base in the inner loop) and
// the exit call restores it in edx.
// FUNCTION: GP4 0x00458360
int32_t __fastcall FUN_00458360(Unknown_00458360* self, void* /*edx*/, int32_t param2_) {
    uint32_t param2 = (uint32_t)param2_;
    uint32_t lo;
    if (param2 == 0xffffffffu) {
        param2 = self->Count1b0 - 1;
        lo = 0;
    } else {
        lo = param2;
    }
    uint32_t edxLive = param2;
    if (lo <= param2) {
        uint32_t remaining = param2 - lo + 1;
        Unknown_00458360_Entry* entry = self->Entries1b8 + lo;
        do {
            entry->Flags = entry->Flags & 0xfffffffbu;
            entry++;
            remaining--;
        } while (remaining != 0);
        edxLive = 0;
    }
    uint32_t outerCount = self->Count1ec;
    Unknown_00458360_Item* item = self->Items1f0;
    for (uint32_t outer = 0; outer < outerCount; outer++, item++) {
        Unknown_00458360_Inner* rec = item->Inner174;
        uint32_t innerCount = item->Count170;
        for (uint32_t inner = 0; inner < innerCount; inner++, rec++) {
            uint32_t idx = rec->Index24;
            edxLive = idx * 5;
            if ((self->Entries1b8[idx].Flags & 4u) != 0)
                continue;
            if (idx < lo || idx > param2)
                continue;
            edxLive = idx * 9;
            Unknown_00458360_VObj* obj = self->Slots1cc[idx].Obj;
            if (obj == nullptr)
                obj = item->Fallback168;
            if (obj == nullptr)
                continue;
            edxLive = (uint32_t)(uintptr_t)obj->Vtbl;
            typedef uint8_t(__fastcall* VFn)(Unknown_00458360_VObj*, void*, void*, void*, void*);
            VFn fn = (VFn)obj->Vtbl[4];
            uint8_t result = fn(obj, (void*)obj->Vtbl, self->Arg1ac, (void*)item, (void*)rec);
            if (result != 0) {
                edxLive = (uint32_t)(uintptr_t)self->Entries1b8;
                self->Entries1b8[idx].Flags = self->Entries1b8[idx].Flags | 4u;
            }
        }
    }
    return ReturnFirstArg((int32_t)outerCount, edxLive);
}
GP4_IMPL(0x00458360, FUN_00458360, "thiscall(ptr[0x200]:{*bytes, 0x1ac:ptr[0x10]:bytes, 0x1b0:u32{=1,2,3,4,5}, 0x1b8:ptr[0xa0]:bytes, 0x1cc:ptr[0x120]:{0*8/0x24:nptr[0x10]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}}}, 0x1ec:u32[0..3], 0x1f0:ptr[0x740]:{*bytes, 0x168*4/0x1cc:nptr[0x10]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}}, 0x170*4/0x1cc:u32{=0,1,2,3}, 0x174*4/0x1cc:ptr[0x100]:{*bytes, 0x24*4/0x40:u32{=0,1,2,3,4,5,6,7}}}}, i32{=0xffffffff,0,1,2,3,4}) -> i32")
