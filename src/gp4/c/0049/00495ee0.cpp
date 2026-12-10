#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_00495ee0 {
    virtual void Slot0() = 0;
    virtual void Slot1(Object_00495ee0* arg) = 0;
    virtual int32_t Slot2(Object_00495ee0* arg) = 0;
};
struct Holder_00495ee0 {
    uint8_t Unknown00[8];
    Object_00495ee0* Sub;
};
#pragma pack(pop)

// Calls virtual methods 1 and 2 (vtable +4, +8) of the sub-object at [[0x00a4dc28] + 8],
// each with the object itself as the single stack argument (the methods pop it: ret 4).
// The original leaves ecx (first call) and edx (second call) holding the vtable pointer, and eax
// as the second method's result; callers read them.
// FUNCTION: GP4 0x00495ee0
void __cdecl FUN_00495ee0(gp4::Regs* r) {
    Object_00495ee0* obj = GP4_GLOBAL(Holder_00495ee0*, 0x00a4dc28)->Sub;
    const uint32_t vtable = *reinterpret_cast<uint32_t*>(obj);
    obj->Slot1(obj);
    const int32_t result = obj->Slot2(obj);
    r->eax = static_cast<uint32_t>(result);
    r->ecx = vtable;
    r->edx = vtable;
}
GP4_IMPL(0x00495ee0, FUN_00495ee0, "regs() -> (eax, ecx, edx); globals=fuzz:i32; gfields={0x00a4dc28:ptr[0x20]:{8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}}")
