#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b1bc0_Object {
    const uint32_t* Vptr00;
};
struct Unknown_005b1bc0 {
    uint8_t Unknown00[0xc];
    Unknown_005b1bc0_Object* Object0c;
};
#pragma pack(pop)

// The virtual slots are declared returning edx:eax so the edx each one leaves (callers of this
// function read edx) is carried through.
typedef uint64_t(__fastcall* Method0)(Unknown_005b1bc0_Object*, uint32_t edx, int32_t);
typedef uint64_t(__fastcall* Method14)(Unknown_005b1bc0_Object*, uint32_t edx, int32_t, int32_t, int32_t*);
typedef uint64_t(__fastcall* Method1c)(Unknown_005b1bc0_Object*, uint32_t edx);
typedef uint64_t(__fastcall* Method20)(Unknown_005b1bc0_Object*, uint32_t edx, int32_t, int32_t*);

static uint64_t Result(uint32_t eax, uint32_t edx) {
    return (static_cast<uint64_t>(edx) << 32) | eax;
}

// Calls into the object at +0xc: slot +0x20 queries entry index+1 (writing through &index), then
// (mode byte 1) slot +0x14 when the query succeeded, or (other modes) slot +0 when it failed,
// followed by slot +0x1c. Returns 1 when there is no object or the check 0x005b1b70 fails, else
// 0 or the chosen slot's result. edx (read by callers) is what the last call leaves.
// FUNCTION: GP4 0x005b1bc0
uint64_t __fastcall FUN_005b1bc0(Unknown_005b1bc0* self, uint32_t edx, int32_t index, int32_t mode) {
    if (self->Object0c == 0) {
        return Result(1, edx);
    }
    const uint64_t check = gp4::thiscall_<0x005b1b70, uint64_t>(self, index);
    if (static_cast<uint32_t>(check) == 0) {
        return Result(1, static_cast<uint32_t>(check >> 32));
    }
    const int32_t next = index + 1;
    Unknown_005b1bc0_Object* obj = self->Object0c;
    const uint64_t found = ((Method20)obj->Vptr00[8])(obj, reinterpret_cast<uint32_t>(&index), next, &index);
    edx = static_cast<uint32_t>(found >> 32);
    if (static_cast<uint8_t>(mode) == 1) {
        if (static_cast<uint32_t>(found) != 0) {
            obj = self->Object0c;
            const uint64_t r = ((Method14)obj->Vptr00[5])(obj, reinterpret_cast<uint32_t>(&index), -1, next, &index);
            obj = self->Object0c;
            const uint64_t end = ((Method1c)obj->Vptr00[7])(obj, static_cast<uint32_t>(r >> 32));
            return Result(static_cast<uint32_t>(r), static_cast<uint32_t>(end >> 32));
        }
    } else if (static_cast<uint32_t>(found) == 0) {
        obj = self->Object0c;
        const uint64_t r = ((Method0)obj->Vptr00[0])(obj, reinterpret_cast<uint32_t>(obj->Vptr00), next);
        obj = self->Object0c;
        const uint64_t end = ((Method1c)obj->Vptr00[7])(obj, static_cast<uint32_t>(r >> 32));
        return Result(static_cast<uint32_t>(r), static_cast<uint32_t>(end >> 32));
    }
    return Result(0, edx);
}
GP4_IMPL(0x005b1bc0, FUN_005b1bc0, "fastcall(ptr[0x20]:{8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..8], 8:ptr[0x40]:bytes, 0xc:ptr[0x20]:bytes}, 0xc:nptr[0x1b0]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x14:u32{=0x005a8350}, 0x1c:u32{=0x005cb680}, 0x20:u32{=0x005a82a0,0x005a8310}}}}, u32, i32{=0,1,2,3,4,5,6,7,8,9,-1}, u32{=0,1,2,0x101}) -> i32")
