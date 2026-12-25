#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Elem_004e1970 {
    uint32_t q[7];
};
struct Rec_004e1970 {
    int32_t Unknown00;
    uint8_t Unknown04[8];
    float Unknown0c;
    float Unknown10;
    uint8_t Unknown14[0x24];
    uint32_t Unknown38;
    uint8_t Unknown3c[0x2c];
    uint32_t Unknown68;
    uint8_t Unknown6c[4];
    uint32_t Unknown70;
    uint8_t Unknown74[0xc];
    float Unknown80[4];
    Elem_004e1970* Unknown90;
    Elem_004e1970* Unknown94;
    uint8_t Unknown98;
    uint8_t Unknown99[7];
};
struct Out_004e1970 {
    int32_t Unknown00;
    int32_t Unknown04;
    int32_t Unknown08;
    int32_t Unknown0c;
    int32_t Unknown10;
    uint8_t Unknown14[4];
    int32_t Count18;
    int32_t* Block1c;
    uint32_t Unknown20;
    uint32_t Unknown24;
    uint32_t Unknown28;
    uint32_t Unknown2c;
    float Unknown30;
    float Unknown34;
    float Unknown38;
    float Unknown3c;
    int32_t Count40;
    uint32_t* Block44;
    uint32_t* Block48;
    uint32_t* Block4c;
};
struct Self_004e1970 {
    uint8_t Unknown00[0x18];
    int32_t* Table18;
    uint8_t* Table1c;
    uint8_t Unknown20[0x28];
    Rec_004e1970* Records48;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004e1970
void __fastcall FUN_004e1970(Self_004e1970* self, void* /*edx*/, Out_004e1970* out, int a1, int a2, int a3,
                             int a4, int a5, int value, int group, int a8, int a9, int index)
{
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    if (out->Block1c != 0) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, out->Block1c);
        out->Block1c = 0;
    }
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    out->Block1c = (int32_t*)heapAlloc(getHeap(), 0, 8);
    out->Count18 = 2;
    out->Block1c[0] = 0x6a;
    out->Block1c[1] = value;
    out->Count40 = 1;
    out->Block48 = (uint32_t*)heapAlloc(getHeap(), 0, 0x10);
    out->Block44 = (uint32_t*)heapAlloc(getHeap(), 0, out->Count40 * 4 + 4);
    out->Block4c = (uint32_t*)heapAlloc(getHeap(), 0, out->Count40 << 5);

    out->Block48[0] = self->Records48[index].Unknown68;
    out->Block48[1] = self->Records48[index].Unknown70;
    out->Block48[2] = out->Block48[0];
    out->Block48[3] = out->Block48[1];
    out->Block44[0] = 0;
    out->Block44[1] = 0;
    {
        Rec_004e1970* r = &self->Records48[index];
        gp4::stdcall_<0x0055dc11, int>(out->Block4c, r->Unknown90, &r->Unknown80[0]);
    }
    {
        uint32_t* q = out->Block4c;
        q[4] = q[0];
        q[5] = q[1];
        q[6] = q[2];
        q[7] = q[3];
    }
    float m[16];
    gp4::stdcall_<0x0055d0b3, int>(&m[0], out->Block4c);

    *(uint32_t*)&out->Unknown30 = *(uint32_t*)&m[10];
    *(uint32_t*)&out->Unknown34 = *(uint32_t*)&m[2];
    {
        using namespace gp4::x87;
        Ext sum = ext_f32(m[2]) * ext_f32(m[2]) + ext_f32(m[10]) * ext_f32(m[10]);
        float k = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) / fsqrt(sum));
        Ext x = ext_f32(k) * ext_f32(m[10]);
        out->Unknown30 = narrow_f32(x);
        Ext y = ext_f32(k) * ext_f32(m[2]);
        out->Unknown34 = narrow_f32(y);
        uint32_t p0 = out->Block48[0];
        out->Unknown20 = p0;
        uint32_t p1 = out->Block48[1];
        out->Unknown24 = p1;
        out->Unknown38 = narrow_f32(x);
        out->Unknown28 = p0;
        out->Unknown3c = narrow_f32(y);
        out->Unknown2c = p1;
    }
    out->Unknown10 = out->Unknown0c + 1;
    if (out->Block1c[1] < 1000)
        out->Unknown08 = group * 100000 + out->Unknown04;
    else
        out->Unknown08 = group * 100000 + out->Unknown04;

    if (self->Records48[index].Unknown94 == 0) {
        self->Records48[index].Unknown94 = (Elem_004e1970*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
            getHeap(), 0, *self->Table18 * sizeof(Elem_004e1970));
    }
    for (int i = 0; i < *self->Table18; i++) {
        self->Records48[index].Unknown94[i].q[4] = self->Records48[index].Unknown90[i].q[4];
        self->Records48[index].Unknown94[i].q[5] = self->Records48[index].Unknown90[i].q[5];
        self->Records48[index].Unknown94[i].q[6] = self->Records48[index].Unknown90[i].q[6];
        self->Records48[index].Unknown94[i].q[0] = self->Records48[index].Unknown90[i].q[0];
        self->Records48[index].Unknown94[i].q[1] = self->Records48[index].Unknown90[i].q[1];
        self->Records48[index].Unknown94[i].q[2] = self->Records48[index].Unknown90[i].q[2];
        self->Records48[index].Unknown94[i].q[3] = self->Records48[index].Unknown90[i].q[3];
    }
    self->Records48[index].Unknown98 = 1;

    int n = out->Block1c[1];
    int32_t* src;
    if (n >= 1000)
        src = *(int32_t**)(self->Table1c + n * 40 - 0x9c20);
    else
        src = *(int32_t**)((uint8_t*)self->Table18 + n * 40 + 0x20);

    gp4::stdcall_<0x0055d0b3, int>(&m[0], self->Records48[index].Unknown90);
    float f1, f2;
    {
        using namespace gp4::x87;
        Ext a = fchs(ext_f32(m[8]));
        Ext b = fchs(ext_f32(m[10]));
        Ext k = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / fsqrt(b * b + a * a);
        f1 = narrow_f32(k * a);
        f2 = narrow_f32(k * b);
    }
    gp4::stdcall_<0x0055d0b3, int>(&m[0], (void*)(*src + 0xc));
    {
        using namespace gp4::x87;
        Ext c = fchs(ext_f32(m[8]));
        Ext d = fchs(ext_f32(m[10]));
        Ext sum = d * d + c * c;
        self->Records48[index].Unknown00 = (int32_t)src;
        self->Records48[index].Unknown38 = 0;
        Ext k = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / fsqrt(sum);
        float g1 = narrow_f32(k * c);
        Ext h = k * d;
        self->Records48[index].Unknown0c = narrow_f32(ext_f32(f2) * h + ext_f32(g1) * ext_f32(f1));
        self->Records48[index].Unknown10 = narrow_f32(h * ext_f32(f1) - ext_f32(g1) * ext_f32(f2));
    }
}
GP4_IMPL(0x004e1970, FUN_004e1970, "thiscall(ptr[0x50]:{0x18:ptr[0x80]:{0:i32{=0,1,3},0x20:ptr[8]:{0:ptr[0x20]:f32},0x48:ptr[8]:{0:ptr[0x20]:f32},0x70:ptr[8]:{0:ptr[0x20]:f32}},0x1c:ptr[0x80]:{0x20:ptr[8]:{0:ptr[0x20]:f32},0x48:ptr[8]:{0:ptr[0x20]:f32}},0x48:ptr[0x140]:{0*80/4:f32,0x90:ptr[0x60]:f32,0x94:nptr[0x60]:bytes,0x130:ptr[0x60]:f32,0x134:nptr[0x60]:bytes}}, ptr[0x50]:{4:i32,0xc:i32,0x1c:nptr[8]:bytes}, i32, i32, i32, i32, i32, i32{=0,1,2,1000,1001}, i32, i32, i32, i32[0..1]) -> void")
