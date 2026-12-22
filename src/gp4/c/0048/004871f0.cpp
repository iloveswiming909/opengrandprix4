#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct MeshSlots_4871f0 {
    uint8_t group;
    uint8_t pad_01[3];
    uint8_t* obj[5];
    int32_t index[5];
};
#pragma pack(pop)

// Shared sub-object slot table: byte +0 picks the entry count in the 0x00644294
// table; +4 holds five object pointers, +0x18 five mesh indices.  RemoveMesh's
// `this` is reached as [[obj + 0x1ac] + 4].
static void ReleaseSlotMeshes_4871f0(MeshSlots_4871f0* r) {
    for (uint32_t i = 0; i < GP4_ARRAY(uint32_t, 0x00644294)[r->group]; ++i) {
        if (r->index[i] != -1) {
            uint8_t* mgr = *reinterpret_cast<uint8_t**>(
                *reinterpret_cast<uint8_t**>(r->obj[i] + 0x1ac) + 4);
            gp4::thiscall_<0x00450e90, void>(mgr, r->index[i]);
            r->obj[i] = 0;
            r->index[i] = -1;
        }
    }
}

// TexMgr_ReleaseTexture(0x00451220) `this` is reached as [[self + 0x18] + 4].
static void ReleaseTexture_4871f0(uint8_t* self, int32_t index) {
    uint8_t* mgr = *reinterpret_cast<uint8_t**>(
        *reinterpret_cast<uint8_t**>(self + 0x18) + 4);
    gp4::thiscall_<0x00451220, void>(mgr, index);
}

// FUNCTION: GP4 0x004871f0
int __fastcall CockpitWheels_Dtor(uint8_t* self, void* /*edx*/) {
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);

    *reinterpret_cast<uint32_t*>(self) = 0x005f0940;
    if (--GP4_GLOBAL(uint8_t, 0x00a4d688) == 0) {
        MeshSlots_4871f0* wheels = reinterpret_cast<MeshSlots_4871f0*>(
            GP4_GLOBAL(uint8_t*, 0x00a4d684));
        ReleaseSlotMeshes_4871f0(wheels);
        uint8_t* wp = GP4_GLOBAL(uint8_t*, 0x00a4d684);
        if (wp != 0) {
            heapFree(getProcessHeap(), 0, wp);
        }
        GP4_GLOBAL(uint8_t*, 0x00a4d684) = 0;
        for (uint32_t i = 0; i < 5; ++i) {
            if (GP4_ARRAY(uint8_t, 0x0064428c)[i] != 0 &&
                GP4_ARRAY(uint8_t*, 0x00a4d670)[i] != 0) {
                ReleaseSlotMeshes_4871f0(reinterpret_cast<MeshSlots_4871f0*>(
                    GP4_ARRAY(uint8_t*, 0x00a4d670)[i]));
                uint8_t* r = GP4_ARRAY(uint8_t*, 0x00a4d670)[i];
                if (r != 0) {
                    heapFree(getProcessHeap(), 0, r);
                }
                GP4_ARRAY(uint8_t*, 0x00a4d670)[i] = 0;
            }
        }
        GP4_GLOBAL(int32_t, 0x00644274) = -1;
        if (GP4_GLOBAL(int32_t, 0x00644278) != -1) {
            ReleaseTexture_4871f0(self, GP4_GLOBAL(int32_t, 0x00644278));
        }
    }
    uint32_t* slot = reinterpret_cast<uint32_t*>(self + 4);
    for (uint32_t i = 0; i < 5; ++i) {
        if (GP4_ARRAY(uint8_t, 0x0064428c)[i] == 0) {
            uint8_t* r = reinterpret_cast<uint8_t*>(slot[i]);
            if (r != 0) {
                ReleaseSlotMeshes_4871f0(reinterpret_cast<MeshSlots_4871f0*>(r));
            }
            if (slot[i] != 0) {
                heapFree(getProcessHeap(), 0,
                         reinterpret_cast<void*>(slot[i]));
            }
        }
        slot[i] = 0;
    }
    if (*reinterpret_cast<int32_t*>(self + 0xb0) != -1) {
        ReleaseTexture_4871f0(self, *reinterpret_cast<int32_t*>(self + 0xb0));
    }
    if (*reinterpret_cast<int32_t*>(self + 0xa8) != -1) {
        ReleaseTexture_4871f0(self, *reinterpret_cast<int32_t*>(self + 0xa8));
    }
    if (*reinterpret_cast<int32_t*>(self + 0xac) != -1) {
        ReleaseTexture_4871f0(self, *reinterpret_cast<int32_t*>(self + 0xac));
    }
    heapFree(getProcessHeap(), 0, *reinterpret_cast<void**>(self + 0x28));
    heapFree(getProcessHeap(), 0, *reinterpret_cast<void**>(self + 0x2c));
    return gp4::stdcall_<0x005dbbb0, int>(
        reinterpret_cast<int>(self + 0x164), 0x2a0, 0x19, 0x005ae990);
}
GP4_IMPL(0x004871f0, CockpitWheels_Dtor, "thiscall(ptr[0x180]:{0x04*5/4:nptr[0x30]:{0:u8[0..3],0x04*5/4:ptr[0x1b8]:{0x1ac:ptr[0x10]:{4:ptr[0x40]:{0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14},4:ptr[0x20]:{0:u32{=0x005f0d14}}}}}}},0x18*5/4:i32[-1..7]},0x18:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2},4*2/0x4c:nptr[0x10]:bytes,0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}},0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}},0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}},0x28:nptr[0x10]:bytes,0x2c:nptr[0x10]:bytes,0xa8:i32[-1..1],0xac:i32[-1..1],0xb0:i32[-1..1]}) -> i32; gfields={0x00a4d688:u8{=0,1,2},0x00a4d684:ptr[0x30]:{0:u8[0..3],0x04*5/4:ptr[0x1b8]:{0x1ac:ptr[0x10]:{4:ptr[0x40]:{0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14},4:ptr[0x20]:{0:u32{=0x005f0d14}}}}}}},0x18*5/4:i32[-1..7]},0x0064428c*5/1:u8{=0,1},0x00a4d670*5/4:nptr[0x30]:{0:u8[0..3],0x04*5/4:ptr[0x1b8]:{0x1ac:ptr[0x10]:{4:ptr[0x40]:{0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14},4:ptr[0x20]:{0:u32{=0x005f0d14}}}}}}},0x18*5/4:i32[-1..7]},0x00644294*4/4:u32[0..5],0x00644278:i32[-1..1]}")
