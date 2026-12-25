#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004a4900_Block {
    void* Owner00;
    int32_t Index04;
    uint32_t Unknown08;
    uint8_t Unknown0c[4];
    float Position10[3];
    float Direction1c[3];
    uint32_t Unknown28;
    uint32_t Unknown2c;
    uint8_t Unknown30;
    uint8_t Unknown31[3];
    uint32_t Unknown34;
    uint8_t Unknown38[4];
    uint32_t Matrix3c[16];
    uint8_t Unknown7c[0x100];
    uint32_t Unknown17c;
    uint32_t Unknown180;
    uint8_t Unknown184[4];
    uint32_t Unknown188;
    uint32_t Unknown18c;
    uint8_t Unknown190[8];
};
struct Unknown_004a4900_Entry {
    uint8_t InUse;
    uint8_t Unknown01[3];
    Unknown_004a4900_Block* Block;
};
struct Unknown_004a4900_Source {
    uint8_t Unknown00[0x334];
    uint32_t Matrix334[16];
    uint8_t Unknown374[0x4b68 - 0x374];
    float Position4b68[3];
};
struct Unknown_004a4900 {
    uint8_t Unknown00[8];
    Unknown_004a4900_Source** Sources08;
    uint8_t Unknown0c[0x10];
    Unknown_004a4900_Entry Entries1c[22];
    uint8_t Count_cc;
};
struct Unknown_004a4900_Vec { float x, y, z; };
struct Unknown_004a4900_Vecu { uint32_t x, y, z; };
struct Unknown_004a4900_Mat { uint32_t m[16]; };
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

// FUNCTION: GP4 0x004a4900
int64_t __fastcall FUN_004a4900(Unknown_004a4900* self, void* /*edx*/, int32_t index) {
    // Returns the entry count in eax; a caller also reads edx (slot index, new block or callee leftover).
    uint32_t count = self->Count_cc;
    uint32_t high;
    Unknown_004a4900_Vec offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -1.5f;
    for (int i = 0; i < 0x16; i++) {
        if (self->Entries1c[i].InUse != 0 && self->Entries1c[i].Block->Index04 == index) {
            return (int64_t)(((uint64_t)(uint32_t)i << 32) | count);
        }
    }
    Unknown_004a4900_Vec position;
    *(Unknown_004a4900_Vecu*)&position = *(Unknown_004a4900_Vecu*)self->Sources08[index]->Position4b68;
    Unknown_004a4900_Mat matrix = *(Unknown_004a4900_Mat*)self->Sources08[index]->Matrix334;
    high = (uint32_t)(gp4::stdcall_<0x0055bdef, uint64_t>(&position, &offset, &matrix) >> 32);
    Unknown_004a4900_Vec target;
    target.x = position.x;
    target.y = position.y + DAT_005f0428;
    target.z = position.z;
    int slot = 0;
    while (slot < 0x16 && self->Entries1c[slot].InUse != 0) {
        slot++;
    }
    if (slot < 0x16) {
        Unknown_004a4900_Vec direction;
        direction.x = target.x - position.x;
        direction.y = target.y - position.y;
        direction.z = target.z - position.z;
        gp4::stdcall_<0x0055bad9, int>(&direction, &direction);
        const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
        self->Entries1c[slot].Block =
            (Unknown_004a4900_Block*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(getHeap(), 0, 0x198);
        self->Entries1c[slot].Block->Unknown08 = 0;
        self->Entries1c[slot].Block->Owner00 = self;
        self->Entries1c[slot].InUse = 1;
        self->Entries1c[slot].Block->Index04 = index;
        *(Unknown_004a4900_Vecu*)self->Entries1c[slot].Block->Position10 = *(Unknown_004a4900_Vecu*)&position;
        self->Entries1c[slot].Block->Unknown28 = 0x3f4ccccd;
        self->Entries1c[slot].Block->Unknown2c = 0x3f99999a;
        self->Entries1c[slot].Block->Unknown34 = 0x3f99999a;
        *(Unknown_004a4900_Vecu*)self->Entries1c[slot].Block->Direction1c = *(Unknown_004a4900_Vecu*)&direction;
        self->Entries1c[slot].Block->Unknown30 = 0;
        uint32_t* m = self->Entries1c[slot].Block->Matrix3c;
        m[14] = 0;
        m[13] = 0;
        m[12] = 0;
        m[11] = 0;
        m[9] = 0;
        m[8] = 0;
        m[7] = 0;
        m[6] = 0;
        m[4] = 0;
        m[3] = 0;
        m[2] = 0;
        m[1] = 0;
        m[15] = 0x3f800000;
        m[10] = 0x3f800000;
        m[5] = 0x3f800000;
        m[0] = 0x3f800000;
        self->Entries1c[slot].Block->Matrix3c[0] = 0x3e4ccccd;
        self->Entries1c[slot].Block->Matrix3c[5] = 0x3e4ccccd;
        self->Entries1c[slot].Block->Unknown180 = 0;
        self->Entries1c[slot].Block->Unknown17c = 0;
        Unknown_004a4900_Block* block = self->Entries1c[slot].Block;
        block->Unknown188 = 0;
        block->Unknown18c = 0;
        self->Count_cc++;
        high = (uint32_t)block;
    }
    return (int64_t)(((uint64_t)high << 32) | count);
}
GP4_IMPL(0x004a4900, FUN_004a4900, "thiscall(ptr[0xd0]:{8:ptr[0x10]:{0*4/4:ptr[0x4b80]:{0x334*16/4:f32[-4..4], 0x4b68*3/4:f32[-100..100]}}, 0x1c*22/8:u8{=1,1,1,1,1,1,1,0}, 0x20*22/8:ptr[0x20]:{4:i32[0..40]}, 0xcc:u8}, i32[0..3]) -> i32")
