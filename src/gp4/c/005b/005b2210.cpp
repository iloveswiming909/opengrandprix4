#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e9c.h>

#pragma pack(push, 1)
struct Unknown_005b2210_Source { uint8_t Unknown00[8]; uint32_t Value08; };
#pragma pack(pop)

// Constructor: runs the base constructor 0x005ab660 with the 2nd and 3rd arguments, then stores the
// vtable pointers 0x005f9e9c (+0) and 0x005f9e94 (+0xc), the low word of the first argument (+0x18)
// and the source pointer (+0x20); +0x24 gets the dword at source+8, or 0 for a null source.
// Returns the object.
// FUNCTION: GP4 0x005b2210
Class_005f9e9c* __fastcall Class_005f9e9c_Constructor(Class_005f9e9c* self, void* /*edx*/, uint32_t word, uint32_t id, uint32_t value,
                                          Unknown_005b2210_Source* source) {
    gp4::thiscall_<0x005ab660, void>(self, id, value);
    (*reinterpret_cast<const uint32_t**>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = GP4_ARRAY(const uint32_t, 0x005f9e9c);
    (*reinterpret_cast<const uint32_t**>(const_cast<void*>(static_cast<const void*>(&self->vtable_00c)))) = GP4_ARRAY(const uint32_t, 0x005f9e94);
    self->field_018 = static_cast<uint16_t>(word);
    (*reinterpret_cast<Unknown_005b2210_Source**>(const_cast<void*>(static_cast<const void*>(&self->source)))) = source;
    if (source != nullptr) {
        (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->object_024)))) = source->Value08;
        return self;
    }
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->object_024)))) = 0;
    return self;
}
GP4_IMPL(0x005b2210, Class_005f9e9c_Constructor, "thiscall(ptr[0x100]:bytes, u32, i32, i32, nptr[0x10]:bytes) -> u32")
