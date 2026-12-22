#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Record_004acc30 {
    uint8_t Unknown000[0x208];
    uint32_t Slot208;
    uint8_t Unknown20c[0x18];
    uint8_t Used224;
    uint8_t Unknown225[0xb];
};
struct Node_004acc30 {
    Record_004acc30 Data000;
    Node_004acc30* Next230;
};
#pragma pack(pop)

// Moves each pending heap node into its free slot of the record table and frees the node.
// FUNCTION: GP4 0x004acc30
void __cdecl FUN_004acc30() {
    Node_004acc30* node = GP4_GLOBAL(Node_004acc30*, 0x00a64f50);
    while (GP4_GLOBAL(Node_004acc30*, 0x00a64f50) != nullptr) {
        uint32_t slot = node->Data000.Slot208;
        Record_004acc30* table = GP4_ARRAY(Record_004acc30, 0x00a64f54);
        if (table[slot].Used224 == 0) {
            Record_004acc30 copy = node->Data000;
            GP4_GLOBAL(Node_004acc30*, 0x00a64f50) = node->Next230;
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, node);
            table[slot] = copy;
            table[slot].Used224 = 1;
        }
        node = node->Next230;
    }
}
GP4_IMPL(0x004acc30, FUN_004acc30, "cdecl() -> void; gfields={0x00a64f50:nptr[0x234]:{*bytes, 0x208:u32{=0,1}, 0x230:ptr[0x234]:{*bytes, 0x208:u32{=2,3}, 0x230:u32{=0}}@heap}@heap, 0x00a65178*2/0x230:u8{=0,0,1}, 0x00a655d8*2/0x230:u8{=0}}")
