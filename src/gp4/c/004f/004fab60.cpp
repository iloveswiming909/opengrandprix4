#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_004fab60 {
    uint8_t  Unknown000[0xc8];
    void*    ObjectC8;          // released through vtable slot 0 with argument 1
    void*    TableCc;           // FUN_004e4610's object
    uint8_t  Unknown0d0[0x18];
    uint32_t* ManagerE8;        // +4 is the manager object shared by TexMgr_ReleaseTexture/004e8b50
    uint8_t  Unknown0ec[0x80];
    int32_t  Count16c;          // element count of Table18c
    int32_t  Count170;          // element count of Table190
    int32_t  Count174;          // element count of Table188
    uint8_t  Unknown178[0x10];
    void*    Table188;          // records of 0x74 bytes torn down by FUN_004e8b50
    void*    Table18c;          // records of 0x28 bytes torn down by FUN_004e40a0
    void*    Table190;          // records of 0x28 bytes torn down by FUN_004e40a0
    void*    Resource194;       // RenderResource_ReleaseTables's object
    void*    Table198;          // RendererResources_Release's object
    uint8_t  Unknown19c[0x44];
    int32_t  Count1e0;          // element count of Table1e4
    uint32_t* Table1e4;         // dword table, each element released by TexMgr_ReleaseTexture
    void*    Ptr1e8;
    void*    Ptr1ec;
    uint8_t  Unknown1f0[0x430];
    void*    Ptr620;
    void*    Ptr624;
    void*    Block628;          // freed by FUN_004fce10 (its own block-release pair)
    void*    Block62c;          // record released through FUN_0044f350 then HeapFree
    int32_t  Resource630;       // freed by FUN_004fce10 when != -1
    uint8_t  Unknown634[4];
    void*    Object638;         // freed by FUN_004fce10 through vtable slot +8
};
#pragma pack(pop)

// eax = *slot always (the original reloads the field before the null test); after the
// modelled HeapFree the stub leaves ecx/edx zeroed, which our caller observes.
static void FreeSlot_004fab60(uint32_t* slot, gp4::Regs& c) {
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    c.eax = *slot;
    if (*slot != 0) {
        c.eax = heapFree(getHeap(), 0, reinterpret_cast<void*>(*slot));
        *slot = 0;
        c.ecx = 0;
        c.edx = 0;
    }
}

// Tears down every render object this holds: the lone heap blocks, the sub-objects torn
// down through their own release routines, the counted element tables (0x28- and
// 0x74-byte records), the TexMgr_ReleaseTexture dword table, the deleting-destructor object at
// +0xc8 and the handle record at +0x62c. Callers read edx after the call, so it is a
// regs routine and edx is threaded through the callees exactly like the original.
// FUNCTION: GP4 0x004fab60
void __cdecl RenderObject_ReleaseAll(gp4::Regs* r) {
    Unknown_004fab60* self = reinterpret_cast<Unknown_004fab60*>(r->ecx);
    gp4::Regs c = *r;
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);

    gp4::call_regs(0x004f4ab0, c);
    c.ecx = reinterpret_cast<uint32_t>(self);
    gp4::call_regs(0x004fce10, c);

    FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Ptr620), c);
    FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Ptr624), c);

    c.ecx = reinterpret_cast<uint32_t>(self->Resource194);
    if (c.ecx != 0) {
        gp4::call_regs(0x004dfaf0, c);              // RenderResource_ReleaseTables
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Resource194), c);
    }
    c.ecx = reinterpret_cast<uint32_t>(self->TableCc);
    if (c.ecx != 0) {
        gp4::call_regs(0x004e4610, c);
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->TableCc), c);
    }
    c.ecx = reinterpret_cast<uint32_t>(self->Table198);
    if (c.ecx != 0) {
        gp4::call_regs(0x004eb480, c);
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Table198), c);
    }

    if (self->Table18c != nullptr) {
        const int32_t count = self->Count16c;
        c.eax = static_cast<uint32_t>(count);
        for (int32_t i = 0; i < count; i++) {
            c.ecx = reinterpret_cast<uint32_t>(self->Table18c) + i * 0x28;
            gp4::call_regs(0x004e40a0, c);
            c.eax = self->Count16c;
        }
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Table18c), c);
    }
    if (self->Table190 != nullptr) {
        const int32_t count = self->Count170;
        c.eax = static_cast<uint32_t>(count);
        for (int32_t i = 0; i < count; i++) {
            c.ecx = reinterpret_cast<uint32_t>(self->Table190) + i * 0x28;
            gp4::call_regs(0x004e40a0, c);
            c.eax = self->Count170;
        }
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Table190), c);
    }

    if (self->Table1e4 != nullptr) {
        const int32_t count = self->Count1e0;
        c.eax = static_cast<uint32_t>(count);
        for (int32_t i = 0; i < count; i++) {
            c.edx = reinterpret_cast<uint32_t>(self->ManagerE8);
            c.ecx = self->ManagerE8[1];
            const uint32_t args[1] = {self->Table1e4[i]};
            gp4::call_regs_stdcall(0x00451220, c, args);
            c.eax = self->Count1e0;
        }
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Table1e4), c);
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Ptr1e8), c);
    }

    if (self->Table188 != nullptr) {
        const int32_t count = self->Count174;
        c.eax = static_cast<uint32_t>(count);
        for (int32_t i = 0; i < count; i++) {
            c.ecx = reinterpret_cast<uint32_t>(self->Table188) + i * 0x74;
            const uint32_t args[1] = {reinterpret_cast<uint32_t>(self->ManagerE8)};
            gp4::call_regs_stdcall(0x004e8b50, c, args);
            c.eax = self->Count174;
        }
        FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Table188), c);
    }

    uint32_t** obj = reinterpret_cast<uint32_t**>(self->ObjectC8);
    c.ecx = reinterpret_cast<uint32_t>(obj);
    if (obj != nullptr) {
        const uint32_t* vtbl = obj[0];
        c.edx = reinterpret_cast<uint32_t>(vtbl);
        const uint32_t args[1] = {1};
        gp4::call_regs_stdcall(vtbl[0], c, args);
        self->ObjectC8 = nullptr;
    }

    uint32_t* block = reinterpret_cast<uint32_t*>(self->Block62c);  // edi in the original
    if (block != nullptr) {
        c.ecx = block[1];
        c.eax = reinterpret_cast<uint32_t>(&block[1]);
        if (c.ecx != 0) {
            c.eax = block[0];
            c.ecx = reinterpret_cast<uint32_t*>(block[0])[1];
            const uint32_t args[1] = {reinterpret_cast<uint32_t>(&block[1])};
            gp4::call_regs_stdcall(0x0044f350, c, args);
        }
        c.eax = heapFree(getHeap(), 0, block);
        self->Block62c = nullptr;
        c.ecx = 0;
        c.edx = 0;
    }

    FreeSlot_004fab60(reinterpret_cast<uint32_t*>(&self->Ptr1ec), c);
    r->eax = c.eax;
    r->edx = c.edx;
}
GP4_IMPL(0x004fab60, RenderObject_ReleaseAll, "regs(ecx:ptr[0x640]:{0xc8:nptr[8]:{0:ptr[8]:{0:u32{=0x005a82b0,0x005a8270}}}, 0xcc:nptr[0x20]:{0:i32[0..4], 4:nptr[0x20]:bytes, 8:nptr[0x40]:{0*4/4:nptr[0x20]:bytes}}, 0xe8:ptr[0x10]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}}, 0x16c:i32[0..2], 0x170:i32[0..2], 0x174:i32[0..2], 0x188:nptr[0xe8]:{4:i32[0..4], 0xc:nptr[8]:bytes, 0x10:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x14:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x18:nptr[8]:bytes, 0x1c:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x20:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x24:nptr[8]:bytes, 0x28:nptr[0x48]:{8*4/0x10:nptr[8]:bytes}, 0x2c:nptr[8]:bytes, 0x30:nptr[8]:bytes, 0x34:nptr[8]:bytes, 0x38:nptr[8]:bytes, 0x3c:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x44:nptr[8]:bytes, 0x48:nptr[8]:bytes, 0x4c:nptr[8]:bytes, 0x50:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x54:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x58:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x5c:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x60:nptr[8]:bytes, 0x64:u32{=0,0x00a80100,0x00a80200}, 0x68:u32{=0,0x00a58b88}, 0x6c:nptr[8]:bytes, 0x78:i32[0..4], 0x80:nptr[8]:bytes, 0x84:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x88:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x8c:nptr[8]:bytes, 0x90:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x94:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0x98:nptr[8]:bytes, 0x9c:nptr[0x48]:{8*4/0x10:nptr[8]:bytes}, 0xa0:nptr[8]:bytes, 0xa4:nptr[8]:bytes, 0xa8:nptr[8]:bytes, 0xac:nptr[8]:bytes, 0xb0:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0xb8:nptr[8]:bytes, 0xbc:nptr[8]:bytes, 0xc0:nptr[8]:bytes, 0xc4:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0xc8:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0xcc:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0xd0:nptr[0x10]:{0*4/4:nptr[8]:bytes}, 0xd4:nptr[8]:bytes, 0xd8:u32{=0,0x00a80100,0x00a80200}, 0xdc:u32{=0,0x00a58b88}, 0xe0:nptr[8]:bytes}, 0x18c:nptr[0x50]:{0:i32[-1..6], 0x14:ptr[0x40]:bytes, 0x1c:nptr[0x40]:bytes, 0x20:nptr[0x40]:{0*6/4:nptr[0x40]:bytes}, 0x24:nptr[0x40]:bytes, 0x28:i32[-1..6], 0x3c:ptr[0x40]:bytes, 0x44:nptr[0x40]:bytes, 0x48:nptr[0x40]:{0*6/4:nptr[0x40]:bytes}, 0x4c:nptr[0x40]:bytes}, 0x190:nptr[0x50]:{0:i32[-1..6], 0x14:ptr[0x40]:bytes, 0x1c:nptr[0x40]:bytes, 0x20:nptr[0x40]:{0*6/4:nptr[0x40]:bytes}, 0x24:nptr[0x40]:bytes, 0x28:i32[-1..6], 0x3c:ptr[0x40]:bytes, 0x44:nptr[0x40]:bytes, 0x48:nptr[0x40]:{0*6/4:nptr[0x40]:bytes}, 0x4c:nptr[0x40]:bytes}, 0x194:nptr[0x48]:{0x4:nptr[0x10]:bytes, 0x8:nptr[0x10]:bytes, 0x24:i32[0..3], 0x28:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes, 0x30*4/0x38:nptr[0x10]:bytes}, 0x2c:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes, 0x30*4/0x38:nptr[0x10]:bytes}, 0x30:i32[0..3], 0x34:i32[0..3], 0x38:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes, 0x44:nptr[0x10]:bytes, 0x48:nptr[0x10]:bytes, 0x4c:nptr[0x10]:bytes, 0x6c:nptr[0x10]:bytes, 0x94:nptr[0x10]:bytes, 0x98:nptr[0x10]:bytes, 0x9c:nptr[0x10]:bytes}}, 0x3c:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes, 0x44:nptr[0x10]:bytes, 0x48:nptr[0x10]:bytes, 0x4c:nptr[0x10]:bytes, 0x6c:nptr[0x10]:bytes, 0x94:nptr[0x10]:bytes, 0x98:nptr[0x10]:bytes, 0x9c:nptr[0x10]:bytes}}}, 0x198:nptr[0x89f4]:{0x04:i32{=-1,0,1,2},0x08:i32{=-1,0,1,2},0x18:nptr[0x20]:bytes,0x20:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3},0xb84:u32{=0},0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}},0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}},0x24:i32{=-1,0,1,2},0x28:nptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x3c:ptr[0xc0]:{0*2/0x60:nptr[0x20]:bytes,0xc*2/0x60:nptr[0x20]:bytes,0x10*2/0x60:nptr[0x20]:bytes},0x40:nptr[0x20]:bytes,0x48:nptr[0x20]:bytes,0x8968:nptr[0x20]:bytes,0x896c:nptr[0x20]:bytes,0x8970:nptr[0x20]:bytes,0x8974:nptr[0x10]:{0*2/4:nptr[0x20]:bytes},0x8978:nptr[0x20]:bytes,0x897c:ptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x8980:ptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x89c8:nptr[0x10]:{0*2/4:nptr[0x20]:bytes},0x89cc:nptr[0x10]:{0*2/4:nptr[0x20]:bytes},0x89d0:nptr[0x20]:bytes,0x89d4:nptr[0x20]:bytes,0x89e0:u32{=0,0x00a80100,0x00a80200},0x89e4:u32{=0x00a58b88},0x89e8:nptr[8]:{0:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3},0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}},4:u32{=0,0x00a80100,0x00a80200,0x00a80400}},0x89ec:u32{=0x00a58b88},0x89f0:nptr[8]:{0:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3},0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}},4:u32{=0,0x00a80100,0x00a80200,0x00a80400}}}, 0x1e0:i32[0..2], 0x1e4:nptr[0x10]:{0*4/4:i32{=-1,0,1}}, 0x1e8:nptr[8]:bytes, 0x1ec:nptr[8]:bytes, 0x620:nptr[8]:bytes, 0x624:nptr[8]:bytes, 0x628:nptr[0x10]:{0:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:nptr[8]:{0:u32{=0x00a80100,0x00a80200,0x00a80400,0}}}, 0x62c:nptr[0x10]:{0:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:nptr[8]:{0:u32{=0x00a80100,0x00a80200,0x00a80400,0}}}, 0x630:i32{=-1,0,1}, 0x638:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, edx:u32) -> (eax, edx); gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}, 0x00a9ec60*40/8:i32[0..2], 0x00a9ec64*40/8:ptr[0x40]:{8:nptr[0x40]:bytes, 0xc:nptr[0x40]:bytes, 0x18:nptr[0x40]:bytes, 0x1c:nptr[0x40]:bytes}}")
