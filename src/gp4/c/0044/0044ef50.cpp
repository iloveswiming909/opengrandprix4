#include <gp4/gp4.h>

// Vector of 0xc-byte records (the tracked D3DX object list): the capacity at +0xba0, the
// record table at +0xba8 (null while the capacity is 0) and the next-free hint index at
// +0xbac (-1 = none). The lead layout vec_0044ef50 correlates the three fields.
#pragma pack(push, 1)
struct Vec_0044ef50 {
    uint8_t pad0[0xba0];
    uint32_t capacity;      // +0xba0
    uint8_t pad1[0x4];
    uint8_t* table;         // +0xba8
    int32_t hint;           // +0xbac
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void*(__stdcall* HeapReAlloc_t)(void*, uint32_t, void*, uint32_t);

// Appends the record {a3, a1, a2} at the first slot whose second dword is zero, growing the
// table by 0x400 slots when no slot is free. A nonzero hint index selects the slot directly
// and is cleared. After the write the hint advances to the next slot while it is free.
// Callers read eax (the written slot's byte offset) and ecx (the tail compare's last loaded
// value: capacity-1, the next slot's dword, or 0), so this is a regs reconstruction.
// FUNCTION: GP4 0x0044ef50
void __cdecl FUN_0044ef50(gp4::Regs* r, int32_t a1, int32_t a2, int32_t a3) {
    Vec_0044ef50* self = reinterpret_cast<Vec_0044ef50*>(r->ecx);
    uint32_t index;
    if (self->hint != -1) {
        index = static_cast<uint32_t>(self->hint);
        self->hint = -1;
    } else {
        index = 0;
        const uint32_t cap = self->capacity;
        uint8_t* table = self->table;
        while (index < cap && *reinterpret_cast<uint32_t*>(table + index * 0xc + 4) != 0) {
            ++index;
        }
        if (index >= cap) {
            const uint32_t newCap = cap + 0x400;
            uint8_t* grown = self->table;
            self->capacity = newCap;
            if (grown == nullptr) {
                grown = static_cast<uint8_t*>(GP4_IAT(HeapAlloc_t, 0x5f02a8)(
                    GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, newCap * 0xc));
            } else {
                grown = static_cast<uint8_t*>(GP4_IAT(HeapReAlloc_t, 0x5f029c)(
                    GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, grown, newCap * 0xc));
            }
            self->table = grown;
            uint32_t* clear = reinterpret_cast<uint32_t*>(grown + cap * 0xc);
            for (uint32_t i = 0; i < 0xc00; ++i) {
                clear[i] = 0;
            }
            index = cap;
        }
    }
    uint32_t* slot = reinterpret_cast<uint32_t*>(self->table + index * 0xc);
    slot[0] = static_cast<uint32_t>(a3);
    slot[1] = static_cast<uint32_t>(a1);
    slot[2] = static_cast<uint32_t>(a2);
    const uint32_t cap = self->capacity;
    uint32_t ecx_out;
    if (index < cap - 1) {
        const uint32_t next = *reinterpret_cast<uint32_t*>(self->table + index * 0xc + 0x10);
        if (next == 0) {
            self->hint = static_cast<int32_t>(index + 1);
        }
        ecx_out = next;
    } else {
        ecx_out = cap - 1;
    }
    r->eax = index * 0xc;
    r->ecx = ecx_out;
}
GP4_IMPL(0x0044ef50, FUN_0044ef50, "regs(ecx:ptr[0xbb0]:layout=vec_0044ef50, arg0:i32, arg1:i32, arg2:i32) -> (eax, ecx); pop=12")
