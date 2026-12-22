#include <gp4/gp4.h>
#include <gp4/types/Class_005f0ed4.h>

// Constructor: runs the base constructor 0x004d4800, stores its vtable pair, creates the 0x28-byte child at +0x8c
// (0x005ab7b0), initialises the word fields, then tunes two sub-objects of the child.
// FUNCTION: GP4 0x004d2330
uint32_t __fastcall Class_005f0ed4_Constructor(Class_005f0ed4* self, void* /*edx*/, int32_t a, int32_t b, int32_t c)
{
    gp4::thiscall_<0x004d4800, uint32_t>(self, a, b, 0, 2, 0);
    self->vtable = reinterpret_cast<const void*>(0x005f0ed4);
    self->vtable_00c = reinterpret_cast<const void*>(0x005f0ecc);
    int32_t mem = gp4::cdecl_<0x00446a40, int32_t>(0x28);
    void* obj = nullptr;
    if (mem != 0) {
        obj = reinterpret_cast<void*>(gp4::thiscall_<0x005ab7b0, uint32_t>(reinterpret_cast<void*>(mem), 4, 0, 0, c));
    }
    self->held_08c = obj;
    if (obj != nullptr) {
        typedef void(__fastcall * Fn)(void*, void*);
        const uint32_t* vt = *reinterpret_cast<uint32_t**>(obj);
        reinterpret_cast<Fn>(vt[6])(obj, nullptr);
    }
    gp4::thiscall_<0x005ab780, int32_t>(self->held_08c, reinterpret_cast<int32_t>(self));
    self->field_06a = 0;
    self->values_07a[0] = 0;
    self->values_07a[1] = 0;
    self->values_07a[2] = 0;
    self->values_07a[3] = 0;
    self->field_06c = 3000;
    self->field_06e = 10000;
    self->field_070 = 14000;
    self->field_078 = 0;
    self->field_074 = 0;
    self->field_076 = 0;
    self->field_068 = 0;
    uint32_t r = gp4::thiscall_<0x005ab750, uint32_t>(self->held_08c, 2);
    if (r != 0) {
        gp4::thiscall_<0x005ab5e0, uint32_t>(reinterpret_cast<void*>(r), 0);
    }
    r = gp4::thiscall_<0x005ab750, uint32_t>(self->held_08c, 4);
    if (r != 0) {
        r = gp4::thiscall_<0x005ab5c0, uint32_t>(reinterpret_cast<void*>(r), 1);
    }
    gp4::Regs rg = {};
    rg.eax = r;
    gp4::call_regs(0x005ae990, rg);
    return reinterpret_cast<uint32_t>(self);
}
GP4_IMPL(0x004d2330, Class_005f0ed4_Constructor, "thiscall(ptr[0x90]:bytes, i32, i32, nptr[0x10]:bytes) -> u32; allocfail=@4")
