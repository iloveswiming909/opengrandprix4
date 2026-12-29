#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// An output slot of the table lookup 0x005ac770: the record pointer it writes, then a dword it leaves alone.
struct Unknown_005ac050_Slot {
    void* Record;
    uint32_t Unknown04;
};
struct Unknown_005ac050_Table {
    const uint32_t* Vptr00;
    uint16_t Count04;
};
struct Unknown_005ac050 {
    uint8_t Unknown00[0x10];
    void* Object10;
    void* Table14;
    uint8_t Unknown18[4];
    Unknown_005ac050_Table* Table1c;
    uint8_t Unknown20[4];
    void* Manager24;
};
#pragma pack(pop)

typedef int32_t(__thiscall* Slot8_005ac050_t)(Unknown_005ac050_Table*, uint32_t, uint16_t*, uint32_t*);

static int32_t ftol_005ac050(gp4::x87::Ext v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

static __inline void Lookup(Unknown_005ac050* self, uint32_t index, Unknown_005ac050_Slot* out) {
    gp4::thiscall_<0x005ac770, int32_t>(self->Table14, index, &out->Record);
}

static __inline void ReadByte(const Unknown_005ac050_Slot& slot, void* out) {
    gp4::thiscall_<0x005ab610, int32_t>(slot.Record, out);
}

static __inline void ReadValue(const Unknown_005ac050_Slot& slot, void* out) {
    gp4::thiscall_<0x005ab630, int32_t>(slot.Record, out);
}

// Sets up the sound of every entry of the table at +0x1c from a list of event records (0x005ac770 looks them
// up, 0x005ab610/0x005ab630 read them): eight records shared by all entries, then seven per entry. The values
// go to the sound manager at +0x24, plus optional positional data from the object at +0x10. Returns 0.
// FUNCTION: GP4 0x005ac050
int32_t __fastcall FUN_005ac050(Unknown_005ac050* self, void* /*edx*/) {
    uint8_t playByte = 0;
    float base48 = 0.0f;
    float base34 = 0.0f;
    float value4c = 0.0f;
    uint32_t mode3c = 0;
    *(uint8_t*)&mode3c = 0;
    float unusedA8 = 0.0f;
    float position = 0.0f;
    float range = 0.0f;
    float low = 0.0f;
    float high = 0.0f;
    float lowWidth = 0.0f;
    float highWidth = 0.0f;
    float entry38 = 0.0f;
    float entry30 = 0.0f;

    Unknown_005ac050_Slot s0, s1, s2, s3, s4, s5, s6, s7;
    Lookup(self, 0, &s0);
    Lookup(self, 1, &s1);
    Lookup(self, 2, &s2);
    Lookup(self, 3, &s3);
    Lookup(self, 4, &s4);
    Lookup(self, 5, &s5);
    Lookup(self, 6, &s6);
    Lookup(self, 7, &s7);
    ReadByte(s0, &playByte);
    ReadValue(s1, &base48);
    ReadValue(s2, &base34);
    ReadValue(s3, &value4c);
    ReadByte(s4, &mode3c);
    ReadValue(s5, &unusedA8);
    ReadValue(s6, &position);
    ReadValue(s7, &range);

    uint16_t count = self->Table1c->Count04;
    uint16_t i = 0;
    if (count != 0) {
        uint32_t record = 9;
        do {
            Unknown_005ac050_Slot e0, e1, e2, e3, e4, e5;
            Lookup(self, record - 1, &e0);
            Lookup(self, record, &e1);
            Lookup(self, record + 1, &e2);
            Lookup(self, record + 2, &e3);
            Lookup(self, record + 3, &e4);
            Lookup(self, record + 4, &e5);
            ReadValue(e0, &low);
            ReadValue(e1, &high);
            ReadValue(e2, &lowWidth);
            ReadValue(e3, &highWidth);
            ReadValue(e5, &entry38);
            ReadValue(e4, &entry30);

            float gain = 0.0f;
            if (position > low) {
                gain = (position - low) * (range / lowWidth);
            }
            if (position < high) {
                gain = (high - position) * (range / highWidth);
            }

            uint16_t kind;
            uint32_t id;
            Unknown_005ac050_Table* table = self->Table1c;
            ((Slot8_005ac050_t)table->Vptr00[2])(table, i, &kind, &id);

            gp4::thiscall_<0x005a7460, int32_t>(self->Manager24, id,
                ftol_005ac050(gp4::x87::ext_f32(gain) + gp4::x87::ext_f32(entry38) + gp4::x87::ext_f32(base48)));
            gp4::thiscall_<0x005a7540, int32_t>(self->Manager24, id,
                ftol_005ac050(gp4::x87::ext_f32(entry30) + gp4::x87::ext_f32(base34)));
            gp4::Regs set = {};
            set.ecx = (uint32_t)self->Manager24;
            const uint32_t setArgs[2] = {id, mode3c};
            gp4::call_regs_stdcall(0x005a7580, set, setArgs);

            if (self->Object10 != nullptr) {
                uint32_t active = 0;
                gp4::thiscall_<0x004d4cb0, int32_t>(self->Object10, &active);
                gp4::thiscall_<0x005a7680, int32_t>(self->Manager24, id, active);
                if ((uint8_t)active == 0) {
                    uint32_t flag;
                    gp4::thiscall_<0x004d4d50, int32_t>(self->Object10, &flag);
                    int32_t result = gp4::thiscall_<0x005a7950, int32_t>(self->Manager24, id, flag);
                    if ((uint8_t)flag == 1 && result == 0) {
                        uint32_t w0, w1, w2, w3, w4, w5;
                        gp4::thiscall_<0x004d4d70, int32_t>(self->Object10, &w0, &w1, &w2, &w3, &w4, &w5);
                        gp4::thiscall_<0x005a7900, int32_t>(self->Manager24, id, w0, w1, w2, w3, w4, w5);
                    } else {
                        gp4::thiscall_<0x005a76c0, int32_t>(self->Manager24, id,
                            ftol_005ac050(gp4::x87::ext_f32(value4c)));
                    }
                } else {
                    uint32_t x, y, z;
                    gp4::thiscall_<0x004d4cf0, int32_t>(self->Object10, &x, &y, &z);
                    gp4::thiscall_<0x005a7420, int32_t>(self->Manager24, id, x, y, z);
                    gp4::thiscall_<0x004d4d20, int32_t>(self->Object10, &x, &y, &z);
                    gp4::thiscall_<0x005a73e0, int32_t>(self->Manager24, id, x, y, z);
                    uint32_t low38, high3c;
                    gp4::thiscall_<0x004d4cd0, int32_t>(self->Object10, &low38, &high3c);
                    gp4::thiscall_<0x005a75c0, int32_t>(self->Manager24, id, low38, high3c);
                }
            }
            ++i;
            record += 7;
        } while (i < count);
    }
    return 0;
}
GP4_IMPL(0x005ac050, FUN_005ac050,
         "thiscall(ptr[0x28]:{0x10:nptr[0x50]:{*bytes, 0x10:u8{=0,1}, 0x42:u8{=0,1,1}},"
         "0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=22}, 8:ptr[0x60]:{0*22/4:ptr[0x20]:{*bytes, 0x10:u32{=0,1,1,1}, 0x14:f32{=0.0,1.0,2.5,5.0,10.0,-3.0,100.0}}}, 0xc:ptr[0x60]:bytes},"
         "0x1c:ptr[0x20]:{0:u32{=0x005f9a10}, 4:u16{=0,0,1,2},6:u16{=3},8:ptr[0x40]:{0*4/4:u32{=0,1,2}}, 0xc:ptr[0x40]:{0*4/4:u32{=0,1,2}}},"
         "0x24:ptr[0x10]:{4:ptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16{=3}, 8:ptr[0x10]:{0*4/4:ptr[0xb0]:{0x1c:ptr[0x2a0]:{0:u32{=0x005f9eb8}, 4:ptr[0x20]:layout=chan_005b2190, 0x14:ptr[0x20]:zero, 0x18:ptr[0x20]:zero, 0x20:ptr[0x20]:bytes, 0x2c:ptr[0x20]:zero, 0x36:u16{=0,1,2}, 0x3c:u8{=0}, 0x4c:u32{=0,1,2}, 0x130*24/4:f32, 0x25c:ptr[0x20]:layout=dsbtab_005adbd0, 0x260:ptr[0x20]:{0*8/4:nptr[16]:com=IDirectSound3DBuffer}, 0x264:u32{=0,1}}, "
         "0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=0,5}, 8:ptr[0x20]:zero, 0xc:ptr[0x20]:bytes}, 0x3a:u8{=0,1}, 0x3b:u8{=0,1}, 0x54:u16{=0,1},0x56:u8{=0,1}, 0x70:u16{=0,1,0xffff},0x72:u8{=0,1}, 0x76:u8{=0,1}, 0x8c:i8{=-1,0}, 0x8d:u8{=0,1}, 0x8e:u8{=0,1,1,2}, 0xa0:u16, 0xa2:u16}}, 0xc:ptr[8]:bytes}}}}) -> i32; "
         "gfields={0x00a05c28:u32{=0,1}, 0x00a05c2c:u32{=0,1}, 0x00a05c30:u32{=0,1}}")
