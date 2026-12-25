#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct PathNode_004e3cd0 {
    uint32_t Words[7];
};
struct PathPoint_004e3cd0 {
    float X;
    float Y;
    float Z;
};
struct PathSet_004e3cd0 {
    int32_t LaneCount;
    int32_t PointCount;
    int32_t Unknown08;
    int32_t Unknown0c;
    int32_t Unknown10;
    float* Distances;
    float Length;
    int32_t* Keys;
    PathNode_004e3cd0** Lanes;
    PathPoint_004e3cd0* Points;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

// Kept noinline so the imports stay `call dword ptr [slot]` like the original.
static __declspec(noinline) void* CallGetProcessHeap_004e3cd0() {
    return GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
}
static __declspec(noinline) void* CallHeapAlloc_004e3cd0(void* heap, uint32_t flags, uint32_t bytes) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(heap, flags, bytes);
}
static __forceinline void* HeapBytes_004e3cd0(uint32_t bytes) {
    void* heap = CallGetProcessHeap_004e3cd0();
    return CallHeapAlloc_004e3cd0(heap, 0, bytes);
}

static __forceinline void Read_004e3cd0(void* dst, int size, int count, int file) {
    gp4::cdecl_<0x005dc726, int>(dst, size, count, file);
}

// FUNCTION: GP4 0x004e3cd0
int32_t __fastcall FUN_004e3cd0(PathSet_004e3cd0* self, void* /*edx*/, int32_t name, int32_t mode,
                                PathSet_004e3cd0* other) {
    self->Lanes = nullptr;
    self->Points = nullptr;
    self->Distances = nullptr;
    int file = gp4::stdcall_<0x0046b1a0, int>(gp4::stdcall_<0x0046b070, int>(name),
                                              GP4_ARRAY(const char, 0x0063ea60));
    if (file == 0) {
        return 0x80004005;
    }
    Read_004e3cd0(&self->LaneCount, 1, 4, file);
    Read_004e3cd0(&self->PointCount, 1, 4, file);
    Read_004e3cd0(&self->Unknown08, 1, 4, file);
    Read_004e3cd0(&self->Unknown0c, 1, 4, file);
    Read_004e3cd0(&self->Unknown10, 1, 4, file);

    {
        uint32_t bytes = self->PointCount << 2;
        self->Keys = static_cast<int32_t*>(HeapBytes_004e3cd0(bytes));
        bytes = self->LaneCount << 2;
        self->Lanes = static_cast<PathNode_004e3cd0**>(HeapBytes_004e3cd0(bytes));
    }

    for (int32_t lane = 0; lane < self->LaneCount; ++lane) {
        uint32_t bytes = self->PointCount * 0x1c;
        self->Lanes[lane] = static_cast<PathNode_004e3cd0*>(HeapBytes_004e3cd0(bytes));
        for (int32_t i = 0; i < self->PointCount; ++i) {
            int32_t key;
            Read_004e3cd0(&key, 1, 4, file);
            Read_004e3cd0(&self->Lanes[lane][i], 1, 0x1c, file);
            if (lane == 0) {
                self->Keys[i] = key;
            }
        }
    }

    {
        uint32_t bytes = self->PointCount * 0xc;
        self->Points = static_cast<PathPoint_004e3cd0*>(HeapBytes_004e3cd0(bytes));
        Read_004e3cd0(self->Points, self->PointCount, 0xc, file);
        bytes = self->PointCount << 2;
        self->Distances = static_cast<float*>(HeapBytes_004e3cd0(bytes));
    }
    self->Distances[0] = 0.0f;
    self->Length = 0.0f;
    for (int32_t i = 1; i < self->PointCount; ++i) {
        PathPoint_004e3cd0* p = &self->Points[i];
        gp4::x87::Ext dx = gp4::x87::ext_f32(p[0].X) - gp4::x87::ext_f32(p[-1].X);
        gp4::x87::Ext dz = gp4::x87::ext_f32(p[0].Z) - gp4::x87::ext_f32(p[-1].Z);
        float* d = &self->Distances[i];
        d[0] = gp4::x87::narrow_f32(gp4::x87::fsqrt(dz * dz + dx * dx) + gp4::x87::ext_f32(d[-1]));
    }
    self->Length = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Distances[self->PointCount - 1]) +
                                        gp4::x87::ext_f32(self->Length));

    if (mode == 1) {
        int32_t last = self->PointCount - 1;
        for (int32_t lane = 0; lane < self->LaneCount; ++lane) {
            self->Lanes[lane][last].Words[0] = self->Lanes[lane][0].Words[0];
            self->Lanes[lane][last].Words[1] = self->Lanes[lane][0].Words[1];
            self->Lanes[lane][last].Words[2] = self->Lanes[lane][0].Words[2];
            self->Lanes[lane][last].Words[3] = self->Lanes[lane][0].Words[3];
            self->Lanes[lane][last].Words[4] = self->Lanes[lane][0].Words[4];
            self->Lanes[lane][last].Words[5] = self->Lanes[lane][0].Words[5];
            self->Lanes[lane][last].Words[6] = self->Lanes[lane][0].Words[6];
        }
    } else if (mode == 2) {
        int32_t last = other->PointCount - 1;
        for (int32_t lane = 0; lane < self->LaneCount; ++lane) {
            self->Lanes[lane][0].Words[0] = other->Lanes[lane][last].Words[0];
            self->Lanes[lane][0].Words[1] = other->Lanes[lane][last].Words[1];
            self->Lanes[lane][0].Words[2] = other->Lanes[lane][last].Words[2];
            self->Lanes[lane][0].Words[3] = other->Lanes[lane][last].Words[3];
            self->Lanes[lane][0].Words[4] = other->Lanes[lane][last].Words[4];
            self->Lanes[lane][0].Words[5] = other->Lanes[lane][last].Words[5];
            self->Lanes[lane][0].Words[6] = other->Lanes[lane][last].Words[6];
        }
    }
    gp4::stdcall_<0x0046b280, int>(file);
    return 0;
}
GP4_IMPL(0x004e3cd0, FUN_004e3cd0,
         "thiscall(ptr[0x100]:bytes, ptr[0x20]:{0:u8{=0x41}, 1:u8{=0x42}}, i32{=0,1,2,3}, "
         "ptr[0x40]:{4:u32{=1,2,3}, 0x20:ptr[0x10]:{0*3/4:ptr[0x80]:bytes}}) -> i32; "
         "gfields={0x00a05c28:u32{=1}, 0x0063ea60:u8{=0x71}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, "
         "0x00a03608:u32{=2}, 0x00a03a1c:u32{=0,1,1,1}, 0x00a05c3c:u32{=0}, "
         "0x00a03a20:ptr[0x100]:{0:u8{=0x42}, 0x80:u32{=0xffffffff}}, "
         "0x00a03a18:ptr[0x40]:{0:ptr[0x400]:{0x14*200/4:f32{=0.0,1.0,-2.5,3.25,100.5,-7.75,0.1,1234.5}, "
         "0:u32{=0,1,2,2}, 4:u32{=1,2,3,3}, 8:u32, 0xc:u32, 0x10:u32}, 4:u32{=0x380}, 0xc:u32{=0x108}, "
         "0x10:u32{=0xffffffff}, 0x18:u32{=0x1000}}}")
