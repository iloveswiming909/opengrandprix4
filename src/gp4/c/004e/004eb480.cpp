#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_004eb480)();
typedef int (__stdcall *HeapFree_004eb480)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Releasable_004eb480 {
    const uint32_t* Vtable00;
};
struct HandleBlock_004eb480 {
    uint32_t* Owner00;
    uint32_t Handle04;
};
struct Record_004eb480 {
    void* Ptr00;
    uint8_t Unknown04[8];
    void* Ptr0c;
    void* Ptr10;
    uint8_t Unknown14[0x4c];
};
struct Self_004eb480 {
    uint8_t Unknown00[4];
    int32_t Count04;
    int32_t Count08;
    uint8_t Unknown0c[0xc];
    void* Ptr18;
    uint8_t Unknown1c[4];
    uint32_t* Manager20;
    int32_t Count24;
    Releasable_004eb480** Objects28;
    uint8_t Unknown2c[0x10];
    Record_004eb480* Records3c;
    void* Ptr40;
    uint8_t Unknown44[4];
    void* Ptr48;
    uint8_t Unknown4c[0x8968 - 0x4c];
    void* Ptr8968;
    void* Ptr896c;
    void* Ptr8970;
    void** Table8974;
    void* Ptr8978;
    Releasable_004eb480** Objects897c;
    Releasable_004eb480** Objects8980;
    uint8_t Unknown8984[0x89c8 - 0x8984];
    void** Table89c8;
    void** Table89cc;
    void* Ptr89d0;
    void* Ptr89d4;
    uint8_t Unknown89d8[8];
    uint32_t Handle89e0;
    uint32_t Handle89e4;
    HandleBlock_004eb480* Block89e8;
    uint32_t Handle89ec;
    HandleBlock_004eb480* Block89f0;
};
#pragma pack(pop)

static void ReleaseObject_004eb480(gp4::Regs& c, Releasable_004eb480*& slot) {
    Releasable_004eb480* object = slot;
    if (object != nullptr) {
        c.eax = reinterpret_cast<uint32_t>(object);
        c.ecx = reinterpret_cast<uint32_t>(object->Vtable00);
        const uint32_t args[1] = {c.eax};
        gp4::call_regs_stdcall(object->Vtable00[2], c, args);
        slot = nullptr;
    }
}

static void Free_004eb480(void*& slot) {
    void* block = slot;
    if (block != nullptr) {
        GP4_IAT(HeapFree_004eb480, 0x005f02a0)(
            GP4_IAT(GetProcessHeap_004eb480, 0x005f02a4)(), 0, block);
        slot = nullptr;
    }
}

static void FreeElement_004eb480(void** table, int32_t index) {
    void* block = table[index];
    if (block != nullptr) {
        GP4_IAT(HeapFree_004eb480, 0x005f02a0)(
            GP4_IAT(GetProcessHeap_004eb480, 0x005f02a4)(), 0, block);
        table[index] = nullptr;
    }
}

static int __fastcall CallReleaseHandle_004eb480(void* owner, void* edx, uint32_t* handle) {
    return gp4::thiscall_<0x0044f350, int>(owner, handle);
}

static int __fastcall CallReleaseEntry_004eb480(void* owner, void* edx, uint32_t* handle) {
    return gp4::thiscall_<0x0044f3d0, int>(owner, handle);
}

static void ReleaseHandleBlock_004eb480(HandleBlock_004eb480*& slot) {
    HandleBlock_004eb480* block = slot;
    if (block != nullptr) {
        if (block->Handle04 != 0) {
            CallReleaseHandle_004eb480(reinterpret_cast<void*>(block->Owner00[1]),
                                      reinterpret_cast<void*>(block->Handle04),
                                      &block->Handle04);
        }
        void* mem = block;
        GP4_IAT(HeapFree_004eb480, 0x005f02a0)(
            GP4_IAT(GetProcessHeap_004eb480, 0x005f02a4)(), 0, mem);
        slot = nullptr;
    }
}

// Releases this renderer object's object tables, heap allocations and resource handles.
// FUNCTION: GP4 0x004eb480
int __fastcall RendererResources_Release(Self_004eb480* self, void* edx) {
    gp4::Regs c = {};
    c.edx = reinterpret_cast<uint32_t>(edx);

    for (int32_t i = 0; i < self->Count04; ++i) {
        ReleaseObject_004eb480(c, self->Objects8980[i]);
        ReleaseObject_004eb480(c, self->Objects897c[i]);
    }

    Free_004eb480(reinterpret_cast<void*&>(self->Objects8980));
    Free_004eb480(reinterpret_cast<void*&>(self->Objects897c));
    ReleaseHandleBlock_004eb480(self->Block89e8);
    CallReleaseEntry_004eb480(reinterpret_cast<void*>(self->Manager20[1]), self->Manager20, &self->Handle89ec);
    ReleaseHandleBlock_004eb480(self->Block89f0);

    for (int32_t i = 0; i < self->Count08; ++i) {
        Record_004eb480* rec = self->Records3c + i;
        Free_004eb480(rec->Ptr0c);
        Free_004eb480(rec->Ptr00);
        Free_004eb480(rec->Ptr10);
    }

    Free_004eb480(reinterpret_cast<void*&>(self->Records3c));
    Free_004eb480(self->Ptr40);
    Free_004eb480(self->Ptr18);
    Free_004eb480(self->Ptr48);
    Free_004eb480(self->Ptr8978);
    Free_004eb480(self->Ptr8968);
    Free_004eb480(self->Ptr896c);
    Free_004eb480(self->Ptr8970);

    if (self->Table8974 != nullptr) {
        for (int32_t i = 0; i < self->Count04; ++i) {
            FreeElement_004eb480(self->Table8974, i);
        }
        Free_004eb480(reinterpret_cast<void*&>(self->Table8974));
    }
    if (self->Table89c8 != nullptr) {
        for (int32_t i = 0; i < self->Count04; ++i) {
            FreeElement_004eb480(self->Table89c8, i);
        }
        Free_004eb480(reinterpret_cast<void*&>(self->Table89c8));
    }
    if (self->Table89cc != nullptr) {
        for (int32_t i = 0; i < self->Count04; ++i) {
            FreeElement_004eb480(self->Table89cc, i);
        }
        Free_004eb480(reinterpret_cast<void*&>(self->Table89cc));
    }

    Free_004eb480(self->Ptr89d0);
    Free_004eb480(self->Ptr89d4);

    if (self->Objects28 != nullptr) {
        for (int32_t i = 0; i < self->Count24; ++i) {
            ReleaseObject_004eb480(c, self->Objects28[i]);
        }
        Free_004eb480(reinterpret_cast<void*&>(self->Objects28));
    }

    CallReleaseHandle_004eb480(reinterpret_cast<void*>(self->Manager20[1]), self->Manager20, &self->Handle89e0);
    return CallReleaseEntry_004eb480(reinterpret_cast<void*>(self->Manager20[1]), self->Manager20, &self->Handle89e4);
}
GP4_IMPL(0x004eb480, RendererResources_Release, "thiscall(ptr[0x89f4]:{0x04:i32{=-1,0,1,2},0x08:i32{=-1,0,1,2},0x18:nptr[0x20]:bytes,0x20:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3},0xb84:u32{=0},0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}},0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88},0x14:u32{=0,0x00a58b88},0x20:u32{=0,0x00a58b88}}}},0x24:i32{=-1,0,1,2},0x28:nptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x3c:ptr[0xc0]:{0*2/0x60:nptr[0x20]:bytes,0xc*2/0x60:nptr[0x20]:bytes,0x10*2/0x60:nptr[0x20]:bytes},0x40:nptr[0x20]:bytes,0x48:nptr[0x20]:bytes,0x8968:nptr[0x20]:bytes,0x896c:nptr[0x20]:bytes,0x8970:nptr[0x20]:bytes,0x8974:nptr[0x10]:{0*2/4:nptr[0x20]:bytes},0x8978:nptr[0x20]:bytes,0x897c:ptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x8980:ptr[0x10]:{0*2/4:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x0046b3c0,0x005a82b0}}}},0x89c8:nptr[0x10]:{0*2/4:nptr[0x20]:bytes},0x89cc:nptr[0x10]:{0*2/4:nptr[0x20]:bytes},0x89d0:nptr[0x20]:bytes,0x89d4:nptr[0x20]:bytes,0x89e0:u32{=0,0x00a80100,0x00a80200},0x89e4:u32{=0x00a58b88},0x89e8:nptr[8]:{0:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3},0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}},4:u32{=0,0x00a80100,0x00a80200,0x00a80400}},0x89ec:u32{=0x00a58b88},0x89f0:nptr[8]:{0:ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3},0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}},4:u32{=0,0x00a80100,0x00a80200,0x00a80400}}}) -> i32; gfields={0x00a80000*0x500/1:u8,0x00a80100:u32{=0x00a80300},0x00a80200:u32{=0x00a80300},0x00a80308:u32{=0x0046b3c0},0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")
