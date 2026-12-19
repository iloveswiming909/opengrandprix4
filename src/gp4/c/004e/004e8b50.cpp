#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Rec_004e8b50 { uint8_t Unknown00[8]; void* Ptr08; uint8_t Unknown0c[4]; };
struct Unknown_004e8b50 {
    uint8_t  Unknown00[4];
    int32_t  Count04;                 // element count shared by every pointer table
    uint8_t  Unknown08[4];
    void*    Ptr0c;
    void**   Table10;
    void**   Table14;
    void*    Ptr18;
    void**   Table1c;
    void**   Table20;
    void*    Ptr24;
    Rec_004e8b50* Table28;            // records of 0x10 bytes; freed pointer at +8
    void*    Ptr2c;
    void*    Ptr30;
    void*    Ptr34;
    void*    Ptr38;
    void**   Table3c;
    uint8_t  Unknown40[4];
    void*    Ptr44;
    void*    Ptr48;
    void*    Ptr4c;
    void**   Table50;
    void**   Table54;
    void**   Table58;
    void**   Table5c;
    void*    Ptr60;
    uint32_t Handle64;                // released through FUN_0044f350
    uint32_t Handle68;                // released through FUN_0044f3d0
    void*    Ptr6c;
};
struct Ctx_004e8b50 { uint8_t Unknown00[4]; void* Manager04; };
#pragma pack(pop)

// HeapFree through the IAT; the modelled stub leaves ecx/edx zeroed, which callers observe.
static void FreePtr_004e8b50(void* p, gp4::Regs& c) {
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    heapFree(getHeap(), 0, p);
    c.ecx = 0;
    c.edx = 0;
}

static void FreeOne_004e8b50(void** slot, gp4::Regs& c) {
    if (*slot != nullptr) {
        FreePtr_004e8b50(*slot, c);
        *slot = nullptr;
    }
}

static void FreeTable_004e8b50(void*** table, int32_t count, gp4::Regs& c) {
    if (*table != nullptr) {
        for (int32_t i = 0; i < count; i++) {
            void* p = (*table)[i];
            if (p != nullptr) {
                FreePtr_004e8b50(p, c);
                (*table)[i] = nullptr;
            }
        }
        if (*table != nullptr) {
            FreePtr_004e8b50(*table, c);
            *table = nullptr;
        }
    }
}

// Releases every buffer this renderer object owns: each pointer table (Count04 entries) has its
// non-null elements freed and cleared, then the table itself; the lone pointers are freed; the
// +0x28 table holds 0x10-byte records whose +8 pointer is freed per record. Finally the two
// handles (+0x64, +0x68) are released through the manager at [ctx+4]. Callers read edx after the
// call: it is the leftover chain, so the routine is regs; edx is 0 once any HeapFree ran, the
// last callee's edx otherwise, the incoming edx when nothing ran.
// FUNCTION: GP4 0x004e8b50
void __cdecl FUN_004e8b50(gp4::Regs* r, Ctx_004e8b50* ctx) {
    Unknown_004e8b50* self = reinterpret_cast<Unknown_004e8b50*>(r->ecx);
    gp4::Regs c = *r;
    FreeTable_004e8b50(&self->Table10, self->Count04, c);
    FreeTable_004e8b50(&self->Table14, self->Count04, c);
    FreeOne_004e8b50(&self->Ptr18, c);
    FreeTable_004e8b50(&self->Table1c, self->Count04, c);
    FreeTable_004e8b50(&self->Table20, self->Count04, c);
    FreeOne_004e8b50(&self->Ptr24, c);
    if (self->Table28 != nullptr) {
        for (int32_t i = 0; i < self->Count04; i++) {
            void* p = self->Table28[i].Ptr08;
            if (p != nullptr) {
                FreePtr_004e8b50(p, c);
                self->Table28[i].Ptr08 = nullptr;
            }
        }
        if (self->Table28 != nullptr) {
            FreePtr_004e8b50(self->Table28, c);
            self->Table28 = nullptr;
        }
    }
    FreeOne_004e8b50(&self->Ptr2c, c);
    FreeOne_004e8b50(&self->Ptr30, c);
    FreeOne_004e8b50(&self->Ptr34, c);
    FreeOne_004e8b50(&self->Ptr38, c);
    FreeTable_004e8b50(&self->Table3c, self->Count04, c);
    FreeOne_004e8b50(&self->Ptr44, c);
    FreeOne_004e8b50(&self->Ptr4c, c);
    FreeOne_004e8b50(&self->Ptr48, c);
    FreeOne_004e8b50(&self->Ptr60, c);
    FreeOne_004e8b50(&self->Ptr6c, c);
    FreeTable_004e8b50(&self->Table50, self->Count04, c);
    FreeTable_004e8b50(&self->Table54, self->Count04, c);
    FreeTable_004e8b50(&self->Table58, self->Count04, c);
    FreeTable_004e8b50(&self->Table5c, self->Count04, c);
    FreeOne_004e8b50(&self->Ptr0c, c);
    if (self->Handle64 != 0) {
        c.ecx = reinterpret_cast<uint32_t>(ctx->Manager04);
        const uint32_t args[1] = {reinterpret_cast<uint32_t>(&self->Handle64)};
        gp4::call_regs_stdcall(0x0044f350, c, args);
    }
    c.ecx = reinterpret_cast<uint32_t>(ctx->Manager04);
    const uint32_t args[1] = {reinterpret_cast<uint32_t>(&self->Handle68)};
    gp4::call_regs_stdcall(0x0044f3d0, c, args);
    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x004e8b50, FUN_004e8b50, "regs(ecx:ptr[0x100]:{4:i32[0..4], 0xc:nptr[8]:bytes, 0x10:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x14:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x18:nptr[8]:bytes, 0x1c:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x20:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x24:nptr[8]:bytes, 0x28:nptr[0x48]:{8*4/0x10:nptr[8]:bytes}, 0x2c:nptr[8]:bytes, 0x30:nptr[8]:bytes, 0x34:nptr[8]:bytes, 0x38:nptr[8]:bytes, 0x3c:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x44:nptr[8]:bytes, 0x48:nptr[8]:bytes, 0x4c:nptr[8]:bytes, 0x50:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x54:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x58:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x5c:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x60:nptr[8]:bytes, 0x64:u32{=0,0x00a80100,0x00a80200}, 0x68:u32{=0,0x00a58b88}, 0x6c:nptr[8]:bytes}, edx:u32, arg0:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}}) -> (eax, edx); pop=4; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")
