#include <gp4/gp4.h>
#include <gp4/types/Class_005f0cdc.h>

#pragma pack(push, 1)
struct SoundEventRec {
    uint8_t type;
    uint8_t arg;
    uint8_t active;
    uint8_t rest[0x11];
};
#pragma pack(pop)

// FUNCTION: GP4 0x004ca2c0
int __fastcall FUN_004ca2c0(Class_005f0cdc* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    uint8_t* owner = (uint8_t*)self->arg_068;
    self->field_06c = *(uint32_t*)(*(uint8_t**)(owner + 0x238) + 8);
    if (self->field_06c == 0) {
        return 1;
    }
    uint8_t* state = *(uint8_t**)(owner + 0x258);
    if (state == 0) {
        return 1;
    }
    SoundEventRec* rec = (SoundEventRec*)(state + 0x156c);
    if (rec == 0) {
        return 1;
    }
    int count = 0x10;
    do {
        gp4::cdecl_<0x005ae990, void>();
        if (rec->active != 0) {
            switch (rec->type) {
            case 1:
                gp4::thiscall_<0x004ca680, int>(self, 0x9b, rec);
                gp4::thiscall_<0x004ca740, int>(self, 0xa9, rec);
                break;
            case 2:
                gp4::thiscall_<0x004ca680, int>(self, 0x9e, rec);
                gp4::thiscall_<0x004ca740, int>(self, 0xac, rec);
                break;
            case 3:
                gp4::thiscall_<0x004ca680, int>(self, 0x9c, rec);
                gp4::thiscall_<0x004ca740, int>(self, 0xaa, rec);
                break;
            case 4:
                gp4::thiscall_<0x004ca680, int>(self, 0x9d, rec);
                gp4::thiscall_<0x004ca740, int>(self, 0xab, rec);
                break;
            case 5:
                switch (rec->arg) {
                case 2: gp4::thiscall_<0x004ca680, int>(self, 0xad, rec); break;
                case 3: gp4::thiscall_<0x004ca680, int>(self, 0xae, rec); break;
                case 4: gp4::thiscall_<0x004ca680, int>(self, 0xaf, rec); break;
                case 5: gp4::thiscall_<0x004ca680, int>(self, 0xb0, rec); break;
                case 6: gp4::thiscall_<0x004ca680, int>(self, 0xb1, rec); break;
                }
                break;
            case 6:
                switch (rec->arg) {
                case 7:
                case 9: gp4::thiscall_<0x004ca680, int>(self, 0x9a, rec); break;
                case 10: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 7:
                switch (rec->arg) {
                case 8: gp4::thiscall_<0x004ca680, int>(self, 0x99, rec); break;
                case 11: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 8:
                switch (rec->arg) {
                case 8: gp4::thiscall_<0x004ca680, int>(self, 0xa4, rec); break;
                case 11: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 9:
                switch (rec->arg) {
                case 7:
                case 9: gp4::thiscall_<0x004ca680, int>(self, 0xa1, rec); break;
                case 10: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 10:
                switch (rec->arg) {
                case 8: gp4::thiscall_<0x004ca680, int>(self, 0xa2, rec); break;
                case 11: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 11:
                switch (rec->arg) {
                case 7:
                case 9: gp4::thiscall_<0x004ca680, int>(self, 0x9f, rec); break;
                case 10: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 12:
                switch (rec->arg) {
                case 7:
                case 9: gp4::thiscall_<0x004ca680, int>(self, 0xa0, rec); break;
                case 10: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 13:
                switch (rec->arg) {
                case 8: gp4::thiscall_<0x004ca680, int>(self, 0xa3, rec); break;
                case 11: gp4::thiscall_<0x004ca680, int>(self, 0xfa, rec); break;
                }
                break;
            case 15:
                switch (rec->arg) {
                case 14: gp4::thiscall_<0x004ca680, int>(self, 0xa6, rec); break;
                case 15: gp4::thiscall_<0x004ca680, int>(self, 0xa5, rec); break;
                case 17: gp4::thiscall_<0x004ca680, int>(self, 0xb2, rec); break;
                }
                break;
            case 16:
                switch (rec->arg) {
                case 0x13: gp4::thiscall_<0x004ca680, int>(self, 0xa6, rec); break;
                case 0x14: gp4::thiscall_<0x004ca680, int>(self, 0xa8, rec); break;
                case 0x16: gp4::thiscall_<0x004ca680, int>(self, 0xa7, rec); break;
                }
                break;
            case 17:
                gp4::thiscall_<0x004ca7f0, int>(self, rec);
                break;
            case 18:
                for (uint16_t id = 0x99; id < 0xc3; id++) {
                    gp4::thiscall_<0x005a77a0, int>((void*)self->field_06c, (int)id);
                }
                gp4::thiscall_<0x005a77a0, int>((void*)self->field_06c, 0xfa);
                gp4::thiscall_<0x005a77a0, int>((void*)self->field_06c, 0xfc);
                break;
            }
        }
        rec++;
    } while (--count != 0);
    return 0;
}
GP4_IMPL(0x004ca2c0, FUN_004ca2c0, "thiscall(ptr[0x70]:{0x68:ptr[0x260]:{0x208:u32{=0}, 0x238:ptr[0x10]:{8:nptr[0x20]:{4:u32{=0}}}, 0x258:nptr[0x16c0]:{0x156c*320:u8[0..0x17], 0x160c*8/20:u8{=5,13,16}, 0x160d*8/20:u8{=2,6,8,19,20,21,22}}}}) -> i32")
