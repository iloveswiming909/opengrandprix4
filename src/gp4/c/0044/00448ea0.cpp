#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>

// Constructor of a class derived from the mesh class (vtable 0x005f0464): runs the base
// constructor, clears the added fields and registers the block at +0x2a0 with the owner's bin.
// FUNCTION: GP4 0x00448ea0
Class_005f0548* __fastcall FUN_00448ea0(Class_005f0548* self, void* /*edx*/, void* owner, int32_t mode) {
    gp4::thiscall_<0x00454370, uint32_t>(self, owner, mode);
    uint8_t* bytes = reinterpret_cast<uint8_t*>(self);
    self->vtable = reinterpret_cast<const void*>(0x005f0464);
    *reinterpret_cast<uint32_t*>(bytes + 0x2e8) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2ec) = 0;
    *reinterpret_cast<float*>(bytes + 0x2b4) = 1.0f;
    *reinterpret_cast<float*>(bytes + 0x2b8) = 1.0f;
    *reinterpret_cast<float*>(bytes + 0x2bc) = 1.0f;
    bytes[0x2f0] = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2a4) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2a8) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2ac) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2c4) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2c8) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2cc) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2d4) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2d8) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2dc) = 0;
    *reinterpret_cast<uint32_t*>(bytes + 0x2e4) = 0;
    void* bin = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->owner) + 4);
    *reinterpret_cast<uint32_t*>(bytes + 0x2f4) =
        gp4::thiscall_<0x00450b20, uint32_t>(bin, bytes + 0x2a0, 0);
    return self;
}
GP4_IMPL(0x00448ea0, FUN_00448ea0, "thiscall(ptr[0x300]:bytes, ptr[0x10]:{4:ptr[0x44]:layout=vec_00450b20}, i32) -> u32")
