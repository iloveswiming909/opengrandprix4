#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005cf100 {
    int32_t First;          // +0x00
    int32_t Last;           // +0x04
    int32_t Key;            // +0x08
    uint8_t Block[0x44];    // +0x0c, filled by MenuStyle_UnpackColor
    Node_005cf100* Next;    // +0x50
    void* Sub;              // +0x54
};
struct Unknown_005cf100 {
    int32_t Flag00;         // +0x00
    int32_t Unknown04;
    Node_005cf100* Head;    // +0x08
    Node_005cf100* Tail;    // +0x0c
    int32_t Unknown10;
    int32_t Unknown14;
    int32_t Unknown18;
    void* Sub;              // +0x1c
    int32_t Limit;          // +0x20
    int32_t Unknown24;
    int32_t Unknown28;
    float* Cursor;          // +0x2c
    float Scale;            // +0x30
};
#pragma pack(pop)

// FUNCTION: GP4 0x005cf100
void __cdecl SpanBuffer_AddRun(gp4::Regs* r, uint32_t param_2, int32_t param_3,
                          float param_4, float param_5, int32_t param_6) {
    Unknown_005cf100* self = (Unknown_005cf100*)(uintptr_t)r->ecx;
    if (self->Flag00 == 0)
        return;
    if (self->Head == 0) {
        Node_005cf100* n = (Node_005cf100*)(uintptr_t)gp4::cdecl_<0x00446a40, int>(0x58);
        n->Key = param_6;
        gp4::Regs a = {};
        a.ecx = r->ecx;
        const uint32_t args[2] = {(uint32_t)(uintptr_t)&n->Block, (uint32_t)param_6};
        gp4::call_regs_stdcall(0x005cf020, a, args);
        n->Next = 0;
        n->First = param_3;
        n->Last = param_3 + 1;
        n->Sub = self->Sub;
        self->Head = n;
        self->Tail = n;
    } else if (self->Tail->Key == param_6) {
        self->Tail->Last = param_3 + 1;
    } else {
        Node_005cf100* n = (Node_005cf100*)(uintptr_t)gp4::cdecl_<0x00446a40, int>(0x58);
        n->Key = param_6;
        gp4::Regs a = {};
        a.ecx = r->ecx;
        const uint32_t args[2] = {(uint32_t)(uintptr_t)&n->Block, (uint32_t)param_6};
        gp4::call_regs_stdcall(0x005cf020, a, args);
        n->Next = 0;
        n->First = param_3;
        n->Last = param_3 + 1;
        self->Tail->Next = n;
        self->Tail = n;
        n->Sub = self->Sub;
    }
    float v[5];
    v[0] = param_4;
    v[2] = 0.5f;
    v[1] = gp4::thiscall_<0x005cc430, float>(self->Sub) * self->Scale + param_5;
    v[3] = gp4::thiscall_<0x005cc360, float>(self->Sub, param_2);
    float t = gp4::thiscall_<0x005cc390, float>(self->Sub, param_2);
    v[4] = gp4::thiscall_<0x005cc440, float>(self->Sub) + t;
    float* d = self->Cursor;
    for (int i = 0; i < 5; i++) d[i] = v[i];
    self->Cursor += 5;
    v[0] = param_4;
    v[1] = param_5;
    v[3] = gp4::thiscall_<0x005cc360, float>(self->Sub, param_2);
    v[4] = gp4::thiscall_<0x005cc390, float>(self->Sub, param_2);
    d = self->Cursor;
    for (int i = 0; i < 5; i++) d[i] = v[i];
    self->Cursor += 5;
    v[0] = gp4::thiscall_<0x005cc3c0, float>(self->Sub, param_2) * self->Scale + param_4;
    v[1] = gp4::thiscall_<0x005cc430, float>(self->Sub) * self->Scale + param_5;
    t = gp4::thiscall_<0x005cc3f0, float>(self->Sub, param_2);
    v[3] = gp4::thiscall_<0x005cc360, float>(self->Sub, param_2) + t;
    t = gp4::thiscall_<0x005cc390, float>(self->Sub, param_2);
    v[4] = gp4::thiscall_<0x005cc440, float>(self->Sub) + t;
    d = self->Cursor;
    for (int i = 0; i < 5; i++) d[i] = v[i];
    self->Cursor += 5;
    v[1] = param_5;
    t = gp4::thiscall_<0x005cc3f0, float>(self->Sub, param_2);
    v[3] = gp4::thiscall_<0x005cc360, float>(self->Sub, param_2) + t;
    v[4] = gp4::thiscall_<0x005cc390, float>(self->Sub, param_2);
    d = self->Cursor;
    for (int i = 0; i < 5; i++) d[i] = v[i];
    if (param_3 != self->Limit - 1)
        self->Cursor += 5;
    r->eax = (uint32_t)param_3;
}
GP4_IMPL(0x005cf100, SpanBuffer_AddRun, "regs(ecx:ptr[0x100]:{0x00:u32{=0,1},0x08:nptr[4]:bytes,0x0c:ptr[0x58]:{0x08:i32{=0,1,2}},0x1c:ptr[0x21490]:{0*4096/2:i16[-3..3],0x20000*32/4:f32[-4..4],0x20000*8/0x14:f32[-4..4]},0x20:i32{=1,2,3},0x2c:ptr[0x100]:f32,0x30:f32[-4..4]}, arg0:u32{0,1,2,3,0x7ff,0xfff}, arg1:i32{=0,1,2}, arg2:f32[-100..100], arg3:f32[-100..100], arg4:i32{=0,1,2}) -> (eax); pop=20")
