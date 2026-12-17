#include <gp4/gp4.h>

#pragma pack(push, 1)
struct SlotEntry_0044f3d0 { uint32_t Field00; uint32_t Field04; void** Object; };
struct SlotOwner_0044f3d0 {
    uint8_t Unknown00[0xb84];
    uint32_t Count;
    uint8_t Unknown88[0xc];
    SlotEntry_0044f3d0* Entries;
    uint32_t Unknown98;
    uint32_t LastFreed;
};
#pragma pack(pop)

typedef int32_t(__stdcall* ReleaseSlot)(void* object);

// Looks up the table entry (12-byte records at +0xb94, count +0xb84) whose object pointer equals *handle, clears
// *handle, calls the object's virtual slot 2 (stdcall, object on the stack), nulls the entry and remembers its
// index at +0xb9c. Returns -1 when the handle is null/empty or not found. Callers read edx afterwards, so it is
// reproduced per path: the incoming edx on the early exits, the count when the scan ends, the table pointer
// after a release.
// FUNCTION: GP4 0x0044f3d0
void __cdecl FUN_0044f3d0(gp4::Regs* r, uint32_t* handle) {
    SlotOwner_0044f3d0* self = reinterpret_cast<SlotOwner_0044f3d0*>(r->ecx);
    r->eax = 0xffffffffu;
    if (handle == nullptr) return;
    uint32_t target = *handle;
    if (target == 0) return;
    uint32_t count = self->Count;
    r->edx = count;
    if (count == 0) return;
    uint32_t index = 0;
    SlotEntry_0044f3d0* entry = self->Entries;
    while (target != reinterpret_cast<uint32_t>(entry->Object)) {
        index++;
        entry++;
        if (index >= count) return;
    }
    *handle = 0;
    void** object = self->Entries[index].Object;
    r->eax = static_cast<uint32_t>(reinterpret_cast<ReleaseSlot>((*reinterpret_cast<void***>(object))[2])(object));
    r->edx = reinterpret_cast<uint32_t>(self->Entries);
    self->Entries[index].Object = nullptr;
    self->LastFreed = index;
}
GP4_IMPL(0x0044f3d0, FUN_0044f3d0, "regs(ecx:ptr[0xba0]:{0xb84:u32[0..3], 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}}, edx:u32, arg0:nptr[8]:{0:u32{=0,0x00a58b88}}) -> (eax, edx); pop=4; gfields={0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")
