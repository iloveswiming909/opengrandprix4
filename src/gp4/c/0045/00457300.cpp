#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Inner_00457300 {
    uint32_t* Table00;   // stride 0x14
    uint8_t Unknown04[0x10];
    uint32_t* Table14;   // stride 0x24
    uint8_t* Table18;    // stride 0x88
};

struct Rec_00457300 {
    uint8_t Unknown00[8];
    Inner_00457300* Obj08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};

struct Unknown_00457300 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Rec_00457300* Records1b4;
};
#pragma pack(pop)

// FUNCTION: GP4 0x00457300
void __fastcall FUN_00457300(Unknown_00457300* self, void*, int32_t index)
{
    if (index == -1) {
        uint32_t i = 0;
        if (self->Count1b0 != 0) {
            uint32_t offset = 0;
            do {
                Rec_00457300* rec = reinterpret_cast<Rec_00457300*>(
                    reinterpret_cast<uint8_t*>(self->Records1b4) + offset);
                int32_t j = rec->Index0c;
                Inner_00457300* s = rec->Obj08;
                *reinterpret_cast<uint32_t*>(s->Table18 + j * 0x88 + 0x80) = s->Table14[j * 9];
                j = rec->Index0c;
                s = rec->Obj08;
                *reinterpret_cast<uint32_t*>(s->Table18 + j * 0x88 + 0x84) = s->Table00[j * 5] & 4;
                i++;
                offset += 0x34;
            } while (i < self->Count1b0);
        }
    } else {
        Rec_00457300* records = self->Records1b4;
        if (records != nullptr && index >= 0 &&
            index < static_cast<int32_t>(self->Count1b0)) {
            Rec_00457300* rec = records + index;
            int32_t j = rec->Index0c;
            Inner_00457300* s = rec->Obj08;
            *reinterpret_cast<uint32_t*>(s->Table18 + j * 0x88 + 0x80) = s->Table14[j * 9];
            j = rec->Index0c;
            s = rec->Obj08;
            *reinterpret_cast<uint32_t*>(s->Table18 + j * 0x88 + 0x84) = s->Table00[j * 5] & 4;
        }
    }
}
GP4_IMPL(0x00457300, FUN_00457300, "thiscall(ptr[0x1b8]:{0x1b0:u32[1..2],0x1b4:ptr[0x68]:{0x08:ptr[0x1c]:{0x00:ptr[0x18]:bytes,0x14:ptr[0x28]:bytes,0x18:ptr[0x110]:bytes},0x0c:i32[0..1],0x3c:ptr[0x1c]:{0x00:ptr[0x18]:bytes,0x14:ptr[0x28]:bytes,0x18:ptr[0x110]:bytes},0x40:i32[0..1]}}, i32{=-2,-1,0,1,5}) -> void")
