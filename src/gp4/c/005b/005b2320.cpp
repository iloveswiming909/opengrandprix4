#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e9c.h>

struct Object_005b2320;
typedef int32_t(__fastcall* Get_005b2320)(Object_005b2320* self, void* /*edx*/, uint32_t index, uint16_t* type,
                                          uint32_t* value);

#pragma pack(push, 1)
struct Object_005b2320 { const Get_005b2320* Vptr00; uint16_t Count04; };
struct Holder_005b2320 { uint8_t Unknown00[8]; void* List08; };
#pragma pack(pop)

// Reads property 6 of the set at +0x14 as a time, then for every item of the list at +0x1c reads the properties
// 7+4i and 8+4i (a window) and adds the item to (time inside [from, to): 0x005a7770) or removes it from
// (otherwise: 0x005a77a0) the object held at +0x20. Returns 1 when there is no such object, else 0.
// FUNCTION: GP4 0x005b2320
int32_t __fastcall FUN_005b2320(Class_005f9e9c* self, void* /*edx*/) {
    // +0x14 holds the property set; the item table is the owned object at +0x1c.
    void* props = reinterpret_cast<void*>(self->field_014);
    Object_005b2320* items = static_cast<Object_005b2320*>(self->target);
    uint32_t record = 0;
    gp4::thiscall_<0x005ac770, int32_t>(props, 6u, &record);
    float now;
    gp4::thiscall_<0x005ab630, int32_t>(reinterpret_cast<void*>(record), &now);
    void* list = static_cast<Holder_005b2320*>(self->source)->List08;
    if (list == nullptr) {
        return 1;
    }
    uint32_t item = 0;
    const int32_t count = items->Count04;
    for (uint32_t i = 0; static_cast<int32_t>(i & 0xffff) < count; i++) {
        uint16_t type;
        static_cast<Object_005b2320*>(self->target)->Vptr00[2](static_cast<Object_005b2320*>(self->target), nullptr, i,
                                                               &type, &item);
        uint32_t toRecord = 0;
        gp4::thiscall_<0x005ac770, int32_t>(reinterpret_cast<void*>(self->field_014), i * 4 + 8, &toRecord);
        float to = 0.0f;
        if (toRecord != 0) {
            gp4::thiscall_<0x005ab630, int32_t>(reinterpret_cast<void*>(toRecord), &to);
        }
        uint32_t fromRecord = 0;
        gp4::thiscall_<0x005ac770, int32_t>(reinterpret_cast<void*>(self->field_014), i * 4 + 7, &fromRecord);
        float from = 0.0f;
        if (fromRecord != 0) {
            gp4::thiscall_<0x005ab630, int32_t>(reinterpret_cast<void*>(fromRecord), &from);
        }
        if (now >= from && now < to) {
            gp4::thiscall_<0x005a7770, int32_t>(list, item);
        } else {
            gp4::thiscall_<0x005a77a0, int32_t>(list, item);
        }
    }
    self->flag_01a = 1;
    return 0;
}
GP4_IMPL(0x005b2320, FUN_005b2320, "thiscall(ptr[0x28]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=20,24}, 8:ptr[0x60]:{0*20/4:nptr[0x20]:{0x10:u32{=0,1,1,1}, 0x14:f32{=0.0,0.5,1.0,2.0}}, 0x18:ptr[0x20]:{0x10:u32{=0,1,1,1}, 0x14:f32{=0.0,0.5,1.0,2.0}}}, 0xc:ptr[0x60]:bytes}, 0x1c:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0,1,2,3}, 6:u16{=3,4}, 8:ptr[0x20]:{0*4/4:nptr[0x20]:{0x10:u32{=0,1}, 0x14:u32{=0,1,2}}}, 0xc:ptr[0x20]:bytes}, 0x20:ptr[0x10]:{8:nptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0xffff,0,1,2}, 0x56:u8{=0,1,2}}}, 0xc:ptr[8]:bytes}}}}}) -> i32")
