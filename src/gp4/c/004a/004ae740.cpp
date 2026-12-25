#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0b44.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void*, unsigned long, unsigned long);

struct Matrix16 { uint32_t m[16]; };
struct Vec3Value { uint32_t x, y, z; };

static uint8_t* ptr_at(const void* p, int off) { return *(uint8_t* const*)((const uint8_t*)p + off); }
static uint32_t u32_at(const void* p, int off) { return *(const uint32_t*)((const uint8_t*)p + off); }

// FUNCTION: GP4 0x004ae740
Class_005f0b44* __fastcall Class_005f0b44_Constructor(Class_005f0b44* self, void* /*edx*/, uint8_t* owner, int unused1,
                                                     char mode, int index, int unused4, float* height,
                                                     uint32_t* quat) {
    self->vtable = (const void*)0x005f0b44;
    self->owner_004 = owner;
    self->arg_008 = (void*)index;
    self->count_010 = *(int32_t*)(owner + 0x1b0);
    self->mode_00c = mode;
    if (self->count_010 == 0) return self;
    if (mode != 0) self->count_010 = 1;

    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    self->items64_018 = heapAlloc(getHeap(), 0, self->count_010 << 6);
    self->flags8_020 = heapAlloc(getHeap(), 0, self->count_010);
    self->items4_01c = heapAlloc(getHeap(), 0, self->count_010 << 2);
    self->items12_024 = heapAlloc(getHeap(), 0, self->count_010 * 12);

    float yOffset = 0.0f;
    float ground;
    float q[4];

    if (self->mode_00c != 0) {
        if (height != 0) {
            yOffset = *height;
        } else if (quat == 0) {
            if (index == -1) {
                gp4::thiscall_<0x00457f60, void>(self->owner_004, &q[0], self->items4_01c);  // Mesh_ComputeBoundingSphere
            } else {
                gp4::thiscall_<0x00457b80, int>(self->owner_004, &q[0], self->items4_01c, index);
            }
            if (gp4::cdecl_<0x00453330, int>(*(Vec3Value*)q, &ground) == -1) {  // CollisionMesh_QueryPoint
                *(uint8_t*)self->flags8_020 = 0;
                return self;
            }
            yOffset = (q[1] - ground) * GP4_GLOBAL(float, 0x005f0660);
        }

        uint8_t* o = (uint8_t*)self->owner_004;
        uint8_t* rec = ptr_at(o, 0x1b4) + u32_at(o, 0x1fc) * 0x34;
        Matrix16 mat = *(Matrix16*)(ptr_at(ptr_at(rec, 8), 8) + u32_at(rec, 0xc) * 0x94 + 0xc);
        float* matf = (float*)&mat;
        float scale[16];

        if (quat != 0) {
            ((uint32_t*)q)[0] = quat[0];
            ((uint32_t*)q)[1] = quat[1];
            ((uint32_t*)q)[2] = quat[2];
            ((uint32_t*)q)[3] = quat[3];
            if (height != 0) {
                ((uint32_t*)q)[3] = 0;
                gp4::stdcall_<0x0055d884, int>(&scale[0], &q[0]);  // D3DXMatrixRotationQuaternion
                *(Matrix16*)self->items64_018 = mat;
                *(uint32_t*)((uint8_t*)self->items64_018 + 0x30) = 0;
                *(uint32_t*)((uint8_t*)self->items64_018 + 0x34) = 0;
                *(uint32_t*)((uint8_t*)self->items64_018 + 0x38) = 0;
                gp4::stdcall_<0x0055c3ee, int>(self->items64_018, self->items64_018, &scale[0]);  // D3DXMatrixMultiply
                float* item = (float*)self->items64_018;
                item[12] = matf[12] + item[12];
                item = (float*)self->items64_018;
                item[13] = matf[13] + item[13] + yOffset;
                item = (float*)self->items64_018;
                item[14] = matf[14] + item[14];
                return self;
            }
            gp4::stdcall_<0x0055d884, int>(&scale[0], &q[0]);
            *(Matrix16*)self->items64_018 = mat;
            gp4::stdcall_<0x0055c3ee, int>(self->items64_018, self->items64_018, &scale[0]);
            return self;
        }

        float trans[16];
        gp4::stdcall_<0x0055ccbb, int>(&scale[0], 0x3f800000, 0xbf800000, 0x3f800000);  // D3DXMatrixScaling
        gp4::stdcall_<0x0055cd4b, int>(&trans[0], 0, yOffset, 0);                       // D3DXMatrixTranslation
        trans[12] = trans[12] + matf[12];
        trans[13] = trans[13] + matf[13];
        matf[12] = 0.0f;
        matf[13] = 0.0f;
        trans[14] = trans[14] + matf[14];
        matf[14] = 0.0f;
        gp4::stdcall_<0x0055c3ee, int>(&mat, &mat, &scale[0]);
        gp4::stdcall_<0x0055c3ee, int>(self->items64_018, &mat, &trans[0]);
        return self;
    }

    uint8_t* owner0 = (uint8_t*)self->owner_004;
    uint32_t cursor = 0;
    for (uint32_t i = 0; i < (uint32_t)self->count_010; i++) {
        int item;
        if (cursor < u32_at(owner0, 0x1b0)) {
            item = cursor++;
        } else {
            item = -1;
        }
        ((int*)self->items12_024)[1] = item;
        uint8_t flag = (uint8_t)gp4::thiscall_<0x00457710, uint32_t>(self->owner_004, item);  // GetItemFlag
        ((uint8_t*)self->flags8_020)[i] = flag;
        if (((uint8_t*)self->flags8_020)[i] != 1) continue;

        gp4::thiscall_<0x00457b80, int>(self->owner_004, &q[0], (float*)self->items4_01c + i, item);
        if (!gp4::cdecl_<0x00453630, uint8_t>(*(Vec3Value*)q, 1, 0)) {  // CollisionMesh_BeginQuery
            ((uint8_t*)self->flags8_020)[i] = 0;
            continue;
        }
        uint32_t* tri = gp4::cdecl_<0x00453ab0, uint32_t*>(&ground);  // SurfaceGrid_FindTri
        if (tri == 0) {
            ((uint8_t*)self->flags8_020)[i] = 0;
            continue;
        }
        uint32_t* dst = (uint32_t*)((uint8_t*)self->cursor_014 + i * 12);
        dst[0] = tri[2];
        dst[1] = tri[3];
        dst[2] = tri[4];
        if (ground < q[1]) {
        } else {
            ((uint32_t*)&ground)[0] = ((uint32_t*)q)[1];
        }
        yOffset = q[1] - ground;

        uint8_t* o = (uint8_t*)self->owner_004;
        if (o[0x1f8] != 0) {
            uint8_t* rec = ptr_at(o, 0x1b4) + u32_at(o, 0x1fc) * 0x34;
            gp4::x87::Ext negY = gp4::x87::fchs(gp4::x87::ext_f32(q[1]));
            gp4::x87::Ext height13 = gp4::x87::ext_f32(ground) - gp4::x87::ext_f32(yOffset) - negY;
            ((Matrix16*)self->items64_018)[i] = *(Matrix16*)(ptr_at(ptr_at(rec, 8), 8) + u32_at(rec, 0xc) * 0x94 + 0xc);
            ((float*)self->items64_018)[i * 16 + 13] = gp4::x87::narrow_f32(height13);
        } else {
            uint8_t* rec = i < u32_at(o, 0x1b0) ? ptr_at(o, 0x1b4) + i * 0x34 : 0;
            const Matrix16* src = (const Matrix16*)ptr_at(ptr_at(ptr_at(rec, 8), 8) + u32_at(rec, 0xc) * 0x94, 0x8c);
            float twice = yOffset;
            ((Matrix16*)self->items64_018)[i] = *src;
            float* m13 = &((float*)self->items64_018)[i * 16 + 13];
            *m13 = *m13 - (twice + twice);
        }

        float flip[16];
        gp4::stdcall_<0x0055ccbb, int>(&flip[0], 0x3f800000, 0xbf800000, 0x3f800000);
        Matrix16* out = (Matrix16*)self->items64_018 + i;
        gp4::stdcall_<0x0055c3ee, int>(out, &flip[0], out);
    }
    return self;
}
GP4_IMPL(0x004ae740, Class_005f0b44_Constructor, "thiscall(ptr[0x100]:{0x14:ptr[0x40]:bytes}, ptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes, 4:ptr[0x3c]:{0:f32, 0x2c*3/4:f32, 0x38:u8{=1}}, 8:ptr[0x260]:{0*152/4:f32, 0x8c*4/0x94:ptr[0x40]:f32}}, 0xc*4/0x34:i32[0..3]}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..3], 0x294:u8{=0}}, i32, i32{=0,1}, i32{=-1,0,1,2}, i32, nptr[8]:f32, nptr[0x10]:f32) -> u32; globals=layout=mesh_00453330+spatialgrid_009fb0a0; gfields={0x009fb0bc:ptr[48]:{0*2/24:u16[0..2], 2*2/24:u16[0..2], 4*2/24:u16[0..2], 6*2/24:u16{2,4,8,0x10,0x20,7,0xffff}, 8*2/24:f32[-1..1], 0xc*2/24:u32{0x3f000000,0x3f400000,0x3f800000}, 0x10*2/24:f32[-1..1], 0x14*2/24:f32[-1000..1000]}, 0x009fb2d0:u32{=0x3f000000,0x3f800000,0}, 0x009fb050:f32{=50.0,10.0,-5.0},0x009fb060:f32{=-50.0,-10.0,5.0},0x009fb068:f32{=50.0,10.0,-5.0},0x009fb09c:f32{=-50.0,-10.0,5.0},0x009fb070:f32{=0.0,25.0,-25.0},0x009fb074:f32{=0.0,50.0,-50.0},0x009fb078:f32{=0.0,25.0,-25.0}}; corr={0x009fb0a4:copy_always[0x009fb0a0*+0x40],0x009fb0a8:copy_always[0x009fb0a0*+0x44]}")
