#include <gp4/gp4.h>

#pragma pack(push, 1)
struct RecA_004fc4b0 {  // stride 0xa0; only the dwords 0x00..0x38 and the byte 0x98 are zeroed
    int32_t Field00;
    int32_t Field04;
    int32_t Field08;
    int32_t Field0c;
    int32_t Field10;
    int32_t Field14;
    int32_t Field18;
    int32_t Field1c;
    int32_t Field20;
    int32_t Field24;
    int32_t Field28;
    int32_t Field2c;
    int32_t Field30;
    int32_t Field34;
    int32_t Field38;
    uint8_t Pad3c[0x5c];
    uint8_t Field98;
    uint8_t Pad99[7];
};
struct RecB_004fc4b0 {  // stride 0x20
    int32_t Field00;
    int32_t Field04;
    int32_t Field08;
    uint8_t Field0c;
    uint8_t Field0d;
    uint8_t Pad0e[2];
    int32_t Field10;
    int32_t Field14;
    int32_t Field18;
    int32_t Field1c;
};
struct RecC_004fc4b0 {  // stride 0x18
    int32_t Field00;
    int32_t Field04;
    int32_t Field08;
    uint8_t Field0c;
    uint8_t Field0d;
    uint8_t Pad0e[2];
    int32_t Field10;
    int32_t Field14;
};
struct Unknown_004fc4b0 {
    uint8_t Pad00[0x10];
    uint8_t* Bytes10;
    uint8_t Pad14[0x10];
    uint8_t* Bytes24;
    uint8_t* Bytes28;
    int32_t* Dwords2c;
    int32_t Count30;
    uint8_t Pad34[0x20];
    int32_t Count54;
    uint8_t Pad58[0x13c];
    void* Obj194;
    uint8_t Pad198[0x80];
    RecA_004fc4b0* Recs218;
    uint8_t Pad21c[8];
    int32_t Field224;
    uint8_t Pad228[0x428];
    RecB_004fc4b0* Recs650;
    RecC_004fc4b0* Recs654;
    uint8_t Pad658[0x10];
    int32_t Field668;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004fc4b0
// Renderer reset: clears Field668 and Field224, then for each of Count54 entries zeroes
// the 0xa0-stride record at Recs218, resets the 0x20-stride record at Recs650 and the
// 0x18-stride record at Recs654 to their initial state (first calling 0x004e37c0 and
// 0x004e3620 with this = Obj194 on the pre-reset field values), clears Count54 bytes at
// Bytes24/Bytes28 and Count54 dwords at Dwords2c, and finally clears Count30 bytes at
// Bytes10. Returns Count30 when it is positive, else 0 (the original's eax at ret).
// The test spec pins the fields feeding the todo callees (RecB Field10/Field18, RecC
// Field10) to {-2, -1}: -1 skips the call, -2 calls and the callee early-outs on the
// negative index before dereferencing this, so the callees' in-range paths (HeapFree of
// record elements) are not covered by this function's cases.
int32_t __fastcall FUN_004fc4b0(Unknown_004fc4b0* self, void* /*edx*/) {
    self->Field668 = 0;
    self->Field224 = 0;
    int32_t i = 0;
    if (self->Count54 > 0) {
        do {
            RecA_004fc4b0* a = self->Recs218 + i;
            a->Field00 = 0;
            a->Field04 = 0;
            a->Field08 = 0;
            a->Field0c = 0;
            a->Field10 = 0;
            a->Field14 = 0;
            a->Field18 = 0;
            a->Field1c = 0;
            a->Field20 = 0;
            a->Field24 = 0;
            a->Field28 = 0;
            a->Field2c = 0;
            a->Field30 = 0;
            a->Field34 = 0;
            a->Field38 = 0;
            a->Field98 = 0;
            RecB_004fc4b0* b = self->Recs650 + i;
            b->Field08 = 0;
            if (b->Field0d != 0) {
                const int32_t v1 = b->Field10;
                if (v1 != -1) {
                    gp4::thiscall_<0x004e37c0, int32_t>(self->Obj194, v1);
                }
            }
            const int32_t v2 = b->Field18;
            if (v2 != -1) {
                gp4::thiscall_<0x004e3620, int32_t>(self->Obj194, v2);
            }
            RecC_004fc4b0* c = self->Recs654 + i;
            if (c->Field0d != 0) {
                const int32_t v3 = c->Field10;
                if (v3 != -1) {
                    gp4::thiscall_<0x004e37c0, int32_t>(self->Obj194, v3);
                }
            }
            b->Field0d = 0;
            b->Field10 = -1;
            b->Field14 = 0;
            b->Field0c = 1;
            b->Field00 = -1;
            b->Field18 = -1;
            b->Field1c = 0;
            b->Field04 = 0;
            c->Field08 = 0;
            c->Field0c = 0;
            c->Field0d = 0;
            c->Field10 = -1;
            c->Field14 = 0;
            c->Field00 = -1;
            c->Field04 = 0;
            self->Bytes24[i] = 0;
            self->Bytes28[i] = 0;
            self->Dwords2c[i] = 0;
            i++;
        } while (i < self->Count54);
    }
    int32_t result = 0;
    if (self->Count30 > 0) {
        do {
            uint8_t* p = self->Bytes10;
            result++;
            p[result - 1] = 0;
        } while (result < self->Count30);
    }
    return result;
}
GP4_IMPL(0x004fc4b0, FUN_004fc4b0, "thiscall(ptr[0x670]:{0x10:ptr[0x24]:bytes, 0x24:ptr[4]:bytes, 0x28:ptr[4]:bytes, 0x2c:ptr[0x10]:bytes, 0x30:i32[0..32], 0x54:i32[0..3], 0x194:nptr[0x100]:bytes, 0x218:ptr[0x280]:bytes, 0x650:ptr[0x80]:{0xc*4/0x20:u32{=0x00000000,0x00000100}, 0x10*4/0x20:i32{=0xfffffffe,0xffffffff}, 0x18*4/0x20:i32{=0xfffffffe,0xffffffff}}, 0x654:ptr[0x60]:{0xc*4/0x18:u32{=0x00000000,0x00000100}, 0x10*4/0x18:i32{=0xfffffffe,0xffffffff}}}) -> i32")
