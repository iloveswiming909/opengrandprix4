#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

#define DAT_00a9f520 GP4_GLOBAL(uint32_t, 0x00a9f520)
#define DAT_00a9f524 GP4_GLOBAL(uint32_t, 0x00a9f524)
#define DAT_00a9f528 GP4_GLOBAL(uint8_t, 0x00a9f528)

#pragma pack(push, 1)
struct Rec650 {                 // stride 0x20, base [self+0x650]
    int32_t Field00;
    int32_t Field04;
    int32_t Field08;
    uint8_t Field0c;
    uint8_t Field0d;
    uint8_t Pad0e[0x18 - 0x0e];
    int32_t Index18;            // release index for 0x004e3620 (-1 = none)
    int32_t Field1c;
};
struct Rec654 {                 // stride 0x18, base [self+0x654]
    int32_t Field00;
    int32_t Field04;
    int32_t Field08;
    uint8_t Field0c;
    uint8_t Field0d;
    uint8_t Pad0e[0x10 - 0x0e];
    int32_t Index10;            // release index for 0x004e37c0 (-1 = none)
    int32_t Field14;
};
struct Unknown_004f4860 {
    uint8_t Pad00[0x30];
    int32_t Count30;            // 0x30: bound of the first loop
    uint8_t Pad34[0x54 - 0x34];
    int32_t Count54;            // 0x54: bound of the second loop, also the return value
    uint8_t Pad58[0x188 - 0x58];
    uint8_t* Ptr188;            // 0x188: -> record whose +4 dword is an element count
    uint8_t Pad18c[0x194 - 0x18c];
    uint8_t* Ptr194;            // 0x194: object passed as ecx to 0x004e3620/0x004e37c0
    uint8_t Pad198[0x1fc - 0x198];
    uint8_t* Bytes1fc;          // 0x1fc: byte array, Count30 entries
    uint8_t* Bytes200;          // 0x200: byte array, Count30 entries
    uint8_t Pad204[0x20c - 0x204];
    uint8_t* Bytes20c;          // 0x20c: byte array, Count54 entries
    uint8_t* Matrices210;       // 0x210: Count54 4x4 float matrices (0x40 bytes each)
    uint8_t* Bytes214;          // 0x214: byte array, Count54 entries
    uint8_t* Recs218;           // 0x218: Count54 records of stride 0xa0 (fields at +0x38, +0x90)
    uint8_t Pad21c[0x650 - 0x21c];
    Rec650* Recs650;            // 0x650: Count54 records of stride 0x20
    Rec654* Recs654;            // 0x654: Count54 records of stride 0x18
    int32_t* Dwords658;         // 0x658: dword array, Count30 entries
    uint8_t Pad65c[0x664 - 0x65c];
    uint8_t* Bytes664;          // 0x664: byte array, Count54 entries
    int32_t Field668;           // 0x668
};
#pragma pack(pop)

// Resets a renderer object's per-item state. First loop zeroes the Count30 byte arrays at +0x1fc/
// +0x200 and the dword array at +0x658. Second loop, per item i of Count54: zeroes the byte arrays
// at +0x20c/+0x214; when the low byte of the argument is set and the item's slot at
// [Recs218 + i*0xa0 + 0x90] is empty, allocates count*0x1c bytes (count = [[+0x188]+4]) with
// HeapAlloc and stores the pointer there; zeroes the record field at +0x38; writes a 4x4 identity
// matrix (1.0f on the diagonal) at [Matrices210 + i*0x40]; calls the todo release routines
// 0x004e3620/0x004e37c0 on the object at +0x194 with the item's index when the record index fields
// (+0x18 of the 0x20-stride records at +0x650, +0x10 of the 0x18-stride records at +0x654) are not
// -1; resets both item records; zeroes the byte array at +0x664. Finally zeroes the globals
// 0x00a9f520/0x00a9f524 (dwords) and 0x00a9f528 (byte) and the field at +0x668, and returns the
// Count54 value in eax. Test-spec note: the object at +0x194 has its count field (+0x30) pinned to
// 0, so the todo callees take their no-op path (their own branches are covered when they are
// reconstructed).
// FUNCTION: GP4 0x004f4860
int32_t __fastcall FUN_004f4860(Unknown_004f4860* self, void* /*edx*/, int32_t arg)
{
    for (int32_t k = 0; k < self->Count30; ++k) {
        self->Bytes1fc[k] = 0;
        self->Bytes200[k] = 0;
        self->Dwords658[k] = 0;
    }
    for (int32_t i = 0; i < self->Count54; ++i) {
        self->Bytes20c[i] = 0;
        self->Bytes214[i] = 0;
        if ((arg & 0xff) != 0 && *(int32_t*)(self->Recs218 + i * 0xa0 + 0x90) == 0) {
            const int32_t n = *(const int32_t*)(self->Ptr188 + 4);
            void* heap = GP4_IAT(GetProcessHeap_t, 0x5f02a4)();
            *(void**)(self->Recs218 + i * 0xa0 + 0x90) =
                GP4_IAT(HeapAlloc_t, 0x5f02a8)(heap, 0, (uint32_t)n * 0x1c);
        }
        *(int32_t*)(self->Recs218 + i * 0xa0 + 0x38) = 0;
        uint32_t* m = (uint32_t*)(self->Matrices210 + i * 0x40);
        m[0] = 0x3f800000u; m[1] = 0; m[2] = 0; m[3] = 0;          // 1.0f on the diagonal
        m[4] = 0; m[5] = 0x3f800000u; m[6] = 0; m[7] = 0;          // of the 4x4 identity matrix
        m[8] = 0; m[9] = 0; m[10] = 0x3f800000u; m[11] = 0;
        m[12] = 0; m[13] = 0; m[14] = 0; m[15] = 0x3f800000u;
        Rec650* r650 = self->Recs650 + i;
        const int32_t idx650 = r650->Index18;
        if (idx650 != -1) {
            gp4::thiscall_<0x004e3620, int32_t>(self->Ptr194, idx650);
            r650 = self->Recs650 + i;   // the original re-reads [self+0x650] after the call
        }
        r650->Field1c = 0;
        r650->Index18 = -1;
        r650->Field00 = 0;
        r650->Field04 = 0;
        r650->Field08 = 0;
        r650->Field0c = 1;
        r650->Field0d = 0;
        r650->Index18 = -1;
        r650->Field1c = 0;
        Rec654* r654 = self->Recs654 + i;
        r654->Field08 = 0;
        r654->Field0c = 0;
        r654->Field0d = 0;
        r654->Field00 = 0;
        r654->Field04 = 0;
        const int32_t idx654 = r654->Index10;
        if (idx654 != -1) {
            gp4::thiscall_<0x004e37c0, int32_t>(self->Ptr194, idx654);
            r654 = self->Recs654 + i;   // the original re-reads [self+0x654] after the call
        }
        r654->Index10 = -1;
        r654->Field14 = 0;
        self->Bytes664[i] = 0;
    }
    DAT_00a9f524 = 0;
    DAT_00a9f520 = 0;
    DAT_00a9f528 = 0;
    self->Field668 = 0;
    return self->Count54;
}
GP4_IMPL(0x004f4860, FUN_004f4860, "thiscall(ptr[0x670]:{0x30:i32[-1..3], 0x54:i32[-1..3], 0x188:ptr[8]:{4:i32[0..3]}, 0x194:ptr[0x40]:{0x30:i32{=0}}, 0x1fc:ptr[0x10]:bytes, 0x200:ptr[0x10]:bytes, 0x20c:ptr[0x10]:bytes, 0x210:ptr[0xc0]:bytes, 0x214:ptr[0x10]:bytes, 0x218:ptr[0x1e0]:{0x90:u32{=0,1}, 0x130:u32{=0,1}, 0x1d0:u32{=0,1}}, 0x650:ptr[0x60]:{0x18:i32{=0xffffffff,0,1}, 0x38:i32{=0xffffffff,0,1}, 0x58:i32{=0xffffffff,0,1}}, 0x654:ptr[0x48]:{0x10:i32{=0xffffffff,0,1}, 0x28:i32{=0xffffffff,0,1}, 0x40:i32{=0xffffffff,0,1}}, 0x658:ptr[0x20]:bytes, 0x664:ptr[0x10]:bytes}, i32[0..3]) -> i32; gfields={0x00a9f520:u32{=0,1}, 0x00a9f524:u32{=0,1}, 0x00a9f528:u8{=0,1}}")
