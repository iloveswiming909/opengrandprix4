#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Quad_004e38d0 {
    uint32_t V[4];
};
struct Block_004e38d0 {
    uint32_t V[8];
};
struct Item_004e38d0 {
    uint32_t Kind00;
    union {
        Block_004e38d0 All04;
        struct {
            uint32_t Lead04[4];
            Quad_004e38d0 Tail14;
        } Parts;
    } Data;
};
struct Record_004e38d0 {
    uint32_t Value00;
    uint32_t Value04;
    int32_t Count08;
    uint32_t Value0c;
    int32_t Count10;
    Item_004e38d0* Items14;
    uint8_t Value18;
    uint8_t Value19;
    uint8_t Value1a;
    uint8_t Unknown1b;
    Quad_004e38d0 Value1c;
    uint32_t Value2c;
    uint32_t* Table30;
    uint8_t Used34;
    uint8_t Unknown35[3];
};
struct Unknown_004e38d0 {
    uint8_t Unknown00[0x28];
    Record_004e38d0* Source28;
    Record_004e38d0* Slots2c;
    int32_t SlotCount30;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

// Copies the source record `index` into the first free slot (one whose Count10 is zero), giving the copy its own item
// array (Count10 items) and dword table (Count08 entries). The slot previously held in `*handle` is released, `*handle`
// receives the new slot number and the new record is returned. An unused source record stores -1 in `*handle` and
// returns the source record.
// FUNCTION: GP4 0x004e38d0
Record_004e38d0* __fastcall FUN_004e38d0(Unknown_004e38d0* self, void* /*edx*/, int32_t index, int32_t* handle) {
    int32_t slot = 0;
    if (self->Source28[index].Used34 == 0) {
        *handle = -1;
        return &self->Source28[index];
    }
    while (slot < self->SlotCount30 && self->Slots2c[slot].Count10 != 0) {
        slot++;
    }

    self->Slots2c[slot].Value18 = self->Source28[index].Value18;
    self->Slots2c[slot].Value19 = self->Source28[index].Value19;
    self->Slots2c[slot].Value1a = self->Source28[index].Value1a;
    self->Slots2c[slot].Used34 = self->Source28[index].Used34;
    self->Slots2c[slot].Value0c = self->Source28[index].Value0c;
    self->Slots2c[slot].Value00 = self->Source28[index].Value00;
    self->Slots2c[slot].Value04 = self->Source28[index].Value04;
    self->Slots2c[slot].Count10 = self->Source28[index].Count10;
    self->Slots2c[slot].Count08 = self->Source28[index].Count08;
    self->Slots2c[slot].Value2c = self->Source28[index].Value2c;
    self->Slots2c[slot].Value1c = self->Source28[index].Value1c;

    self->Slots2c[slot].Items14 = static_cast<Item_004e38d0*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Slots2c[slot].Count10 * sizeof(Item_004e38d0)));
    for (int32_t i = 0; i < self->Slots2c[slot].Count10; i++) {
        self->Slots2c[slot].Items14[i].Kind00 = self->Source28[index].Items14[i].Kind00;
        self->Slots2c[slot].Items14[i].Data.Parts.Tail14 = self->Source28[index].Items14[i].Data.Parts.Tail14;
        self->Slots2c[slot].Items14[i].Data.All04 = self->Source28[index].Items14[i].Data.All04;
    }

    self->Slots2c[slot].Table30 = static_cast<uint32_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Slots2c[slot].Count08 * sizeof(uint32_t)));
    for (int32_t j = 0; j < self->Slots2c[slot].Count10 - 1; j++) {
        self->Slots2c[slot].Table30[j] = self->Source28[index].Table30[j];
    }

    if (*handle != -1) {
        gp4::thiscall_<0x004e37c0, void>(self, *handle);
    }
    *handle = slot;
    return &self->Slots2c[slot];
}
GP4_IMPL(0x004e38d0, FUN_004e38d0,
         "thiscall(ptr[0x40]:{0x28:ptr[0xe0]:{*bytes, 8*4/0x38:u32[3..4], 0x10*4/0x38:u32[0..3], 0x14*4/0x38:ptr[0x78]:bytes, 0x30*4/0x38:ptr[0x20]:bytes, 0x34*4/0x38:u8{=0,1,1}}, 0x2c:ptr[0x118]:{*bytes, 0x10*5/0x38:u32{=0,1,2}, 0x14*5/0x38:nptr[8]:bytes, 0x30*5/0x38:nptr[8]:bytes}, 0x30:i32[0..4]}, i32[0..3], ptr[8]:{0:i32[-1..3]}) -> i32")
