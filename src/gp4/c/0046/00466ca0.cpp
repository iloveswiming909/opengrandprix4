#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef int(__stdcall* GetAttributeTable_t)(void* mesh, void* table, uint32_t* count);

#pragma pack(push, 1)
struct Obj_00466ca0 {
    uint8_t Unknown00[0x130];
    void*** Mesh130;
    uint8_t Unknown134[0x3c];
    uint32_t Count170;
    uint8_t* Out174;
};
#pragma pack(pop)

// FUNCTION: GP4 0x00466ca0
uint32_t __fastcall FUN_00466ca0(Obj_00466ca0* self, void* /*edx*/) {
    uint32_t count;
    void*** mesh = self->Mesh130;
    ((GetAttributeTable_t)(*mesh)[18])(mesh, nullptr, &count);
    uint32_t* table = static_cast<uint32_t*>(
        GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, count * 0x14));
    mesh = self->Mesh130;
    ((GetAttributeTable_t)(*mesh)[18])(mesh, table, &count);
    for (uint32_t i = 0, off = 0; i < self->Count170; i++, off += 0x40) {
        uint32_t* out = reinterpret_cast<uint32_t*>(self->Out174 + off);
        out[0x3c / 4] = table[i * 5];
        out[0x2c / 4] = table[i * 5 + 1];
        out[0x30 / 4] = table[i * 5 + 2];
        out[0x34 / 4] = table[i * 5 + 3];
        out[0x38 / 4] = table[i * 5 + 4];
    }
    return GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, table);
}
GP4_IMPL(0x00466ca0, FUN_00466ca0, "thiscall(ptr[0x180]:{0x130:ptr[16]:com=ID3DXMesh{attr_count=2},0x170:u32{=0,1,2},0x174:ptr[0x200]:bytes}) -> i32; comfail=off")
