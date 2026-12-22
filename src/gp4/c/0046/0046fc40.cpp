#include <gp4/gp4.h>

#pragma pack(push, 1)
struct CockpitDisplayState {
    uint8_t Unknown00[0x9c8];
    uint8_t Field9c8;
    uint8_t Unknown9c9[0xa49 - 0x9c9];
    uint32_t FieldA49;
    uint32_t FieldA4d;
    uint32_t FieldA51;
    uint16_t FieldA55;
    uint8_t UnknownA57[0xaa1 - 0xa57];
    uint8_t FieldAa1;
    uint8_t FieldAa2;
    uint8_t FieldAa3;
    uint8_t FieldAa4;
    uint8_t FieldAa5;
    uint8_t FieldAa6;
    uint8_t FieldAa7;
    uint8_t FieldAa8;
    uint8_t FieldAa9;
    uint32_t FieldAaa[6];
    uint8_t FieldAc2;
    uint8_t FieldAc3;
    uint8_t FieldAc4;
    uint8_t FieldAc5;
    uint8_t FieldAc6;
    uint8_t FieldAc7;
    uint8_t FieldAc8;
    uint8_t FieldAc9;
    uint8_t FieldAca;
    uint8_t FieldAcb;
    uint8_t FieldAcc;
    uint8_t FieldAcd;
    uint8_t UnknownAce[0xad8 - 0xace];
    uint8_t FieldAd8;
    uint8_t FieldAd9;
    uint8_t FieldAda;
    uint8_t UnknownAdb[0xae8 - 0xadb];
    uint8_t FieldAe8;
    uint8_t FieldAe9;
    uint8_t FieldAea;
    uint8_t FieldAeb;
    uint8_t FieldAec;
    uint8_t FieldAed;
    uint8_t UnknownAee[0xc68 - 0xaee];
    uint32_t FieldC68;
    uint32_t FieldC6c;
    uint8_t UnknownC70[0xc78 - 0xc70];
    uint32_t FieldC78;
    uint8_t UnknownC7c[0xc80 - 0xc7c];
    uint32_t FieldC80;
    uint8_t UnknownC84[0xc90 - 0xc84];
};
#pragma pack(pop)

// FUNCTION: GP4 0x0046fc40
int32_t __fastcall Cockpit_ResetAllDisplayParts(CockpitDisplayState* self, void* /*edx*/) {
    self->FieldAeb = 0;
    self->FieldAec = 0;
    self->FieldAed = 1;
    gp4::thiscall_<0x00470130, void>(self, 0);

    self->Field9c8 = 1;
    self->FieldAc6 = 0;
    self->FieldAc7 = 0;
    self->FieldAc8 = 0;
    self->FieldAc9 = 0;
    self->FieldAca = 0;
    self->FieldAcb = 0;
    self->FieldAcc = 0;
    self->FieldAcd = 0;
    self->FieldC6c = 0xffffffff;
    self->FieldAe8 = 0;
    self->FieldAe9 = 0;
    self->FieldAea = 0;
    self->FieldAa1 = 0;
    self->FieldAa3 = 0;
    self->FieldAa4 = 0;
    self->FieldAa5 = 0;
    self->FieldAa6 = 0;
    self->FieldAa7 = 0;
    self->FieldAa8 = 0;
    self->FieldAa9 = 0;
    self->FieldAa2 = 1;
    gp4::thiscall_<0x004707e0, void>(self, 0xffffffffu);
    gp4::thiscall_<0x00470860, void>(self, 0xffff);
    gp4::thiscall_<0x004702c0, void>(self, 0xffffffff);
    gp4::thiscall_<0x00470200, void>(self, 0xffffffff);

    self->FieldC78 = 0xffffffff;
    self->FieldAc2 = 0;
    self->FieldAc3 = 0;
    self->FieldAc4 = 0;
    self->FieldAc5 = 0;
    self->FieldC80 = 0xffffffff;
    self->FieldAd8 = 0;
    self->FieldAd9 = 0;
    self->FieldAda = 0;
    gp4::thiscall_<0x00470630, void>(self, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);

    for (int i = 0; i < 6; ++i) {
        self->FieldAaa[i] = 0;
    }

    gp4::thiscall_<0x004703a0, void>(self, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);

    self->FieldC68 = 0xffffffff;
    self->FieldA49 = 0;
    self->FieldA4d = 0;
    self->FieldA51 = 0;
    self->FieldA55 = 0;
    return gp4::thiscall_<0x00470580, int32_t>(self, 0xffffffff, 0xffffffff, 0xffffffff);
}
GP4_IMPL(0x0046fc40, Cockpit_ResetAllDisplayParts, "thiscall(ptr[0xc90]:bytes) -> i32")
