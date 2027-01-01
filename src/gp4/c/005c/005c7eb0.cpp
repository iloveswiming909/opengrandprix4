#include <gp4/gp4.h>
#include <gp4/dinput8.h>

#pragma pack(push, 1)
// Menu-input object (same class as the constructor 0x005c7b30): DirectInput mouse device at +4,
// a FUN_005c7a20 message queue at +8, last client cursor pos at +0x44/+0x48, a re-sync flag at
// +0x4c and an absolute/delta mode flag at +0x64.
struct Unknown_005c7eb0 {
    uint8_t Unknown00[4];
    IDirectInputDevice8A* Mouse04;
    uint8_t Sub08[0x14];
    int32_t Delta1c;
    int32_t Delta20;
    uint8_t Unknown24[0x20];
    int32_t CursorX44;
    int32_t CursorY48;
    uint8_t Flag4c;
    uint8_t Unknown4d[0x17];
    uint8_t Flag64;
};
struct Rect_ { int32_t left, top, right, bottom; };
struct Point_ { int32_t x, y; };
// DIDEVICEOBJECTDATA under the c_dfDIMouse2 data format (element size 0x14).
struct DiObjData_ { uint32_t Ofs, Data, Stamp, Seq, App; };
#pragma pack(pop)

typedef int(__stdcall* GetCursorPos_t)(Point_*);
typedef int(__stdcall* ScreenToClient_t)(void*, Point_*);
typedef int(__stdcall* GetClientRect_t)(void*, Rect_*);
typedef int(__stdcall* PtInRect_t)(Rect_*, Point_);

#define g_MainWindow GP4_GLOBAL(void*, 0x00b2dd10)

// Polls the buffered mouse device once per tick: re-acquires on DIERR_INPUTLOST/NOTACQUIRED,
// flushes on DI_BUFFEROVERFLOW, then posts cursor-motion (0x12 absolute / 0xa delta), button
// (7/8/0xe) and wheel (0xf, accumulated /120) messages to the queue at +8. The 0x12-byte record
// the SEH frame guards is constructed by 0x0050a0a0 and "destroyed" by the empty 0x005ae990.
// FUNCTION: GP4 0x005c7eb0
void __fastcall MenuInput_PollMouse(Unknown_005c7eb0* self, void* /*edx*/) {
    uint8_t guard[0x20];
    gp4::thiscall_<0x0050a0a0, uint32_t>(guard);

    IDirectInputDevice8A* dev = self->Mouse04;
    dev->Acquire();
    DiObjData_ buf[0x20];
    uint32_t count = 0x20;
    HRESULT_ hr = dev->GetDeviceData(0x14, buf, &count, 0);
    if (hr == (HRESULT_)0x8007001e || hr == (HRESULT_)0x8007000c) {
        dev->Acquire();
        hr = dev->GetDeviceData(0x14, buf, &count, 0);
    } else if (hr == 1) {
        count = 0xffffffff;
        dev->GetDeviceData(0x14, nullptr, &count, 0);
    }

    if (self->Flag4c != 0) {
        GP4_IAT(GetCursorPos_t, 0x005f02d0)((Point_*)&self->CursorX44);
        GP4_IAT(ScreenToClient_t, 0x005f031c)(g_MainWindow, (Point_*)&self->CursorX44);
        self->Flag4c = 0;
    }
    Rect_ rc;
    GP4_IAT(GetClientRect_t, 0x005f02e8)(g_MainWindow, &rc);
    Point_ pt;
    GP4_IAT(GetCursorPos_t, 0x005f02d0)(&pt);
    GP4_IAT(ScreenToClient_t, 0x005f031c)(g_MainWindow, &pt);

    if (self->Flag64 != 0) {
        if (pt.x != self->CursorX44 || pt.y != self->CursorY48) {
            self->Delta1c = pt.x;
            self->Delta20 = pt.y;
            self->CursorX44 = pt.x;
            self->CursorY48 = pt.y;
            gp4::thiscall_<0x005c7a20, void>(self->Sub08, 0x12, pt.x, pt.y, 0);
        }
    } else {
        if (GP4_IAT(PtInRect_t, 0x005f02b4)(&rc, pt) != 0 &&
            (pt.x != self->CursorX44 || pt.y != self->CursorY48)) {
            int32_t dx = pt.x - self->CursorX44;
            int32_t dy = pt.y - self->CursorY48;
            self->Delta1c = dx;
            self->Delta20 = dy;
            self->CursorX44 = pt.x;
            self->CursorY48 = pt.y;
            gp4::thiscall_<0x005c7a20, void>(self->Sub08, 0xa, dx, dy, 0);
        }
    }

    if (count != 0 && hr == 0) {
        uint32_t i = 0;
        while (i < count) {
            DiObjData_* e = &buf[i];
            self->Delta1c = 0;
            self->Delta20 = 0;
            uint32_t msg = 0;
            uint32_t param = 0;
            if (e->Ofs != 8) {
                i++;
            }
            if (e->Ofs == 0xc) {
                msg = (e->Data & 0x80) != 0 ? 8 : 7;
                param = 1;
            } else if (e->Ofs == 0xd) {
                if ((e->Data & 0x80) == 0) {
                    msg = 0xe;
                    param = 1;
                }
            } else if (e->Ofs == 8) {
                do {
                    int32_t total = (int32_t)e->Data + self->Delta1c;
                    e++;
                    self->Delta1c = total / 120;
                    i++;
                } while (i < count && e->Ofs == 8);
                msg = 0xf;
                param = (uint32_t)self->Delta1c;
            }
            gp4::thiscall_<0x005c7a20, void>(self->Sub08, msg, param, 0, 0);
        }
    }

    gp4::Regs r = {};
    gp4::call_regs(0x005ae990, r);
}
GP4_IMPL(0x005c7eb0, MenuInput_PollMouse, "thiscall(ptr[0x100]:{4:ptr[16]:com=IDirectInputDevice8A, 8:i32[1..8], 0xc:ptr[0x200]:bytes, 0x10:i32[0..9], 0x18:i32[0..5], 0x1c:i32, 0x20:i32, 0x44:i32, 0x48:i32, 0x4c:u8{=0,1}, 0x64:u8{=0,1}}) -> void; gfields={0x00b2dd10:u32{=0,0x5678}}; env=mouse")
