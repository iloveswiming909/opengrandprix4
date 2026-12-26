#include <gp4/gp4.h>

#pragma pack(push, 1)
struct WeatherRec12 {
    int32_t State;
    int32_t Id;
    int32_t Next;
};

struct CWeatherManager_Vec12 {
    uint8_t Byte00;
    uint8_t Gap01[3];
    void*   Ptr04;
    void*   Ptr08;
    void*   Ptr0c;
};

struct CWeatherManager {
    void*                 Vptr;    // 0x000
    int32_t               Field04; // 0x004
    int32_t               Field08; // 0x008
    int32_t               Field0c; // 0x00c
    int32_t               Field10; // 0x010
    int32_t               Field14; // 0x014
    uint8_t               Gap18[0xbc];
    int32_t               FieldD4; // 0x0d4
    uint8_t               ByteD8;  // 0x0d8
    uint8_t               GapD9[0x0f];
    uint8_t               ByteE8;  // 0x0e8
    uint8_t               GapE9[0x53];
    int32_t               Field13c; // 0x13c
    int32_t               Field140; // 0x140
    CWeatherManager_Vec12 Vec144;   // 0x144
};
#pragma pack(pop)

// FUNCTION: GP4 0x004c7d70
CWeatherManager* __fastcall CWeatherManager_Ctor(CWeatherManager* self, void* /*edx*/,
    int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6)
{
    self->Vec144.Byte00 = static_cast<uint8_t>(arg6);
    self->Vec144.Ptr04 = 0;
    self->Vec144.Ptr08 = 0;
    self->Vec144.Ptr0c = 0;
    self->Field140 = 0xc;
    self->Vptr = GP4_ARRAY(void, 0x005f0cac);
    gp4::cdecl_<0x004c78d0, void>(arg6);
    self->Field04 = arg1;
    self->Field08 = arg2;
    self->Field0c = arg3;
    self->Field10 = arg4;
    self->Field14 = arg5;
    self->ByteD8 = 0;
    self->ByteE8 = 0;
    self->Field13c = 7;

    CWeatherManager_Vec12* vec = &self->Vec144;
    WeatherRec12 rec;

    rec.State = 0xd; rec.Id = 0; rec.Next = 0;
    gp4::thiscall_<0x004c9060, void>(vec, vec->Ptr08, 1, &rec);
    rec.State = 0xd; rec.Id = 1; rec.Next = 3;
    gp4::thiscall_<0x004c9060, void>(vec, vec->Ptr08, 1, &rec);
    rec.State = 0xd; rec.Id = 2; rec.Next = 4;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 0xd; rec.Id = 3; rec.Next = 5;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 0xd; rec.Id = 4; rec.Next = 6;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 0xd; rec.Id = 5; rec.Next = 7;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 0xd; rec.Id = 6; rec.Next = 8;
    gp4::thiscall_<0x004c9060, void>(vec, vec->Ptr08, 1, &rec);
    rec.State = 7; rec.Id = 1; rec.Next = 10;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 10; rec.Id = 1; rec.Next = 1;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 5; rec.Id = 1; rec.Next = 2;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 2; rec.Id = 1; rec.Next = 1;
    gp4::thiscall_<0x004c8e00, int>(vec, vec->Ptr08, &rec);
    rec.State = 1; rec.Id = 1; rec.Next = 0;
    gp4::thiscall_<0x004c9060, void>(vec, vec->Ptr08, 1, &rec);

    self->FieldD4 = 0;
    return self;
}
GP4_IMPL(0x004c7d70, CWeatherManager_Ctor, "thiscall(ptr[0x160]:bytes, i32, i32, i32, i32, i32, ptr[0x100]:{0:u32{=0}}) -> i32")
