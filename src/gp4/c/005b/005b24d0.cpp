#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f9e9c.h>

// The counted table behind Class_005f9e9c::target.
#pragma pack(push, 1)
struct Unknown_005b24d0_Table { void* const* Vptr00; uint16_t Count04; };
#pragma pack(pop)

typedef void (__fastcall* Unknown_005b24d0_Get)(void*, void*, uint32_t, uint8_t*, uint32_t*);

// Truncating float to int conversion through the CRT's __ftol.
static __forceinline int32_t Ftol(gp4::x87::Ext value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// Reads the constant events (0..5) of the event source at +0x14, then for every entry of the table at +0x1c
// sends the summed values to the object at +0x24 and, when +0x10 is set, the position of that object.
// FUNCTION: GP4 0x005b24d0
int32_t __fastcall FUN_005b24d0(Class_005f9e9c* self, void* /*edx*/) {
    void* events = (void*)self->field_014;
    void* e0;
    void* e1;
    void* e2;
    void* e3;
    void* e4;
    void* e5;
    gp4::thiscall_<0x005ac770, int32_t>(events, 0, &e0);
    gp4::thiscall_<0x005ac770, int32_t>((void*)self->field_014, 1, &e1);
    gp4::thiscall_<0x005ac770, int32_t>((void*)self->field_014, 2, &e2);
    gp4::thiscall_<0x005ac770, int32_t>((void*)self->field_014, 3, &e3);
    gp4::thiscall_<0x005ac770, int32_t>((void*)self->field_014, 4, &e4);
    gp4::thiscall_<0x005ac770, int32_t>((void*)self->field_014, 5, &e5);

    uint8_t byte0;
    float value1;
    float value2;
    float value3;
    uint32_t value4;
    float value5;
    gp4::thiscall_<0x005ab610, int32_t>(e0, &byte0);
    gp4::thiscall_<0x005ab630, int32_t>(e1, &value1);
    gp4::thiscall_<0x005ab630, int32_t>(e2, &value2);
    gp4::thiscall_<0x005ab630, int32_t>(e3, &value3);
    gp4::thiscall_<0x005ab610, int32_t>(e4, &value4);
    gp4::thiscall_<0x005ab630, int32_t>(e5, &value5);

    int32_t count = ((Unknown_005b24d0_Table*)self->target)->Count04;
    int32_t i = 0;
    if (count > 0) {
        int32_t event = 10;
        do {
            void* first;
            void* second;
            float firstValue;
            float secondValue;
            gp4::thiscall_<0x005ac770, int32_t>((void*)self->field_014, event - 1, &first);
            gp4::thiscall_<0x005ac770, int32_t>((void*)self->field_014, event, &second);
            gp4::thiscall_<0x005ab630, int32_t>(first, &firstValue);
            gp4::thiscall_<0x005ab630, int32_t>(second, &secondValue);

            uint16_t unused;
            uint32_t id;
            Unknown_005b24d0_Table* table = (Unknown_005b24d0_Table*)self->target;
            ((Unknown_005b24d0_Get)table->Vptr00[2])(table, 0, i, (uint8_t*)&unused, &id);

            int32_t sum = Ftol(gp4::x87::ext_f32(firstValue) + gp4::x87::ext_f32(value1));
            gp4::thiscall_<0x005a7460, int32_t>(self->object_024, id, sum);
            sum = Ftol(gp4::x87::ext_f32(secondValue) + gp4::x87::ext_f32(value2));
            gp4::thiscall_<0x005a7540, int32_t>(self->object_024, id, sum);
            gp4::thiscall_<0x005a7580, int32_t>(self->object_024, id, value4);
            if (self->field_010 != 0) {
                uint32_t flag;
                *(uint8_t*)&flag = 0;
                gp4::thiscall_<0x004d4cb0, int32_t>((void*)self->field_010, (uint8_t*)&flag);
                gp4::thiscall_<0x005a7680, int32_t>(self->object_024, id, flag);
                if (*(uint8_t*)&flag == 0) {
                    int32_t v = Ftol(gp4::x87::ext_f32(value3));
                    gp4::thiscall_<0x005a76c0, int32_t>(self->object_024, id, v);
                } else {
                    uint32_t x;
                    uint32_t y;
                    uint32_t z;
                    gp4::thiscall_<0x004d4cf0, int32_t>((void*)self->field_010, &x, &y, &z);
                    gp4::thiscall_<0x005a7420, int32_t>(self->object_024, id, x, y, z);
                    gp4::thiscall_<0x004d4d20, int32_t>((void*)self->field_010, &x, &y, &z);
                    gp4::thiscall_<0x005a73e0, int32_t>(self->object_024, id, x, y, z);
                    uint32_t a;
                    uint32_t b;
                    gp4::thiscall_<0x004d4cd0, int32_t>((void*)self->field_010, &a, &b);
                    gp4::thiscall_<0x005a75c0, int32_t>(self->object_024, id, a, b);
                }
            }
            i = i + 1;
            event = event + 4;
        } while ((i & 0xffff) < count);
    }
    return 0;
}
GP4_IMPL(0x005b24d0, FUN_005b24d0, "thiscall(ptr[0x40]:{0x10:nptr[0x80]:{*bytes, 0x10:u8{=0,1}}, 0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=32}, 6:u16{=32}, 8:ptr[0x80]:{0:ptr[0x20]:{0x10:u32{=0}, 0x14:u32}, 4*3/4:ptr[0x20]:{0x10:u32{=1}, 0x14:f32[-1000..1000]}, 0x10:ptr[0x20]:{0x10:u32{=0}, 0x14:u32}, 0x14*27/4:ptr[0x20]:{0x10:u32{=1}, 0x14:f32[-1000..1000]}}, 0xc:ptr[0x80]:bytes}, 0x1c:ptr[0x20]:{0:u32{=0x005f9a10}, 4:u16[0..3], 6:u16{=4}, 8:ptr[0x40]:{0*16/4:u32{=0,1,2,3}}, 0xc:ptr[0x20]:bytes}, 0x24:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0xffff,0,1,2}, 0x56:u8{=0,1,2}}}, 0xc:ptr[8]:bytes}}}}) -> i32")
