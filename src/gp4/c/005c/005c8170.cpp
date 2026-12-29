#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/dinput8.h>

#pragma pack(push, 1)
// Joystick menu-input object: DirectInput device at +0, FUN_005c7a20 message queue at +8,
// auto-repeat timers, latched buttons and per-axis calibration (min/centre/max).
struct Unknown_005c8170 {
    IDirectInputDevice8A* Device00;
    uint8_t Unknown04[4];
    uint8_t Queue08[0x20];
    float Timer28;
    float Timer2c;
    uint8_t Held30;
    uint8_t Held31;
    uint8_t Held32;
    uint8_t Unknown33;
    float Timer34;
    float LastTime38;
    uint8_t Clock3c;
    uint8_t Flag3d;
    uint8_t Unknown3e[0xf];
    uint8_t Flag4d;
    uint8_t Flag4e;
    uint8_t Unknown4f[0x19];
    int32_t Value68;
    int32_t Value6c;
    int32_t UseSlider70;
    int32_t UseExtra74;
    int32_t Low78;
    int32_t Low7c;
    int32_t Low80;
    int32_t Low84;
    int32_t Centre88;
    int32_t Centre8c;
    int32_t Centre90;
    uint8_t Axis94;
    uint8_t Axis95;
    uint8_t Axis96;
};
// The queue message record (constructed by 0x0050a0a0).
struct Msg_005c8170 {
    uint32_t Zero00;
    uint32_t Type04;
    int32_t A08;
    int32_t B0c;
    uint16_t C10;
    uint16_t Pad12;
};
struct JoyState_005c8170 {
    int32_t X, Y, Z, Rx, Ry, Rz;
    int32_t Slider[2];
    uint32_t Pov[4];
    uint8_t Buttons[32];
};
#pragma pack(pop)

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)

static int32_t AxisValue(uint8_t code, const JoyState_005c8170& s) {
    if (code == 6) return s.X;
    if (code == 7) return s.Y;
    if (code == 0x20) return s.Z;
    if (code == 0x22) return s.Rx;
    if (code == 0x23) return s.Ry;
    if (code == 0x24) return s.Rz;
    return 0;
}

static __forceinline bool Beyond(int32_t value, int32_t end, int32_t centre) {
    return (end > centre && value > (centre + end) / 2) || (end < centre && value < (centre + end) / 2);
}

static __forceinline void Post(Unknown_005c8170* self, uint32_t type, int32_t a, int32_t b, uint32_t c) {
    gp4::thiscall_<0x005c7a20, void>(self->Queue08, type, a, b, c);
}

// FUNCTION: GP4 0x005c8170
void __fastcall FUN_005c8170(Unknown_005c8170* self, void* /*edx*/) {
    Msg_005c8170 msg;
    gp4::thiscall_<0x0050a0a0, uint32_t>(&msg);

    {
        gp4::Regs t = {};
        t.ecx = (uint32_t)(uintptr_t)&self->Clock3c;
        t.st_out = 1;
        gp4::call_regs(0x005c0260, t);
        gp4::x87::Ext now = gp4::x87::out_st(t, 0);
        gp4::x87::Ext delta = now - gp4::x87::ext_f32(self->LastTime38);
        self->Timer28 = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Timer28) - delta);
        self->Timer2c = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Timer2c) - delta);
        self->Timer34 = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Timer34) - delta);
        self->LastTime38 = gp4::x87::narrow_f32(now);
    }

    JoyState_005c8170 state;
    HRESULT_ hr = self->Device00->Poll();
    if (hr < 0) {
        hr = self->Device00->Acquire();
        if (hr == (HRESULT_)0x8007001e || hr == (HRESULT_)0x8007000c) goto done;
    }
    if (self->Device00->GetDeviceState(0x50, &state) < 0) goto done;

    if (self->Flag4d != 0) {
        int32_t value94 = AxisValue(self->Axis94, state);
        int32_t value95 = AxisValue(self->Axis95, state);
        int32_t value96 = AxisValue(self->Axis96, state);
        if (self->Axis95 == self->Axis96 && self->Axis96 == 7) {
            if (self->UseExtra74 != 0) value95 += state.Rz + state.Z;
            if (self->UseSlider70 != 0) value95 += state.Slider[0];
            value96 = value95;
        }
        if (value96 != 0 && value95 != 0) {
            if (Beyond(value96, self->Low84, self->Centre90)) {
                if (!(self->Timer28 > DAT_005fa0c4)) {
                    if (state.Buttons[0] == 0 && self->Flag3d == 0) {
                        msg.Type04 = 2;
                    } else {
                        msg.Type04 = 0xf;
                        msg.A08 = -1;
                    }
                    self->Timer28 = 0.5f;
                }
            } else if (Beyond(value95, self->Low80, self->Centre8c)) {
                if (!(self->Timer28 > DAT_005fa0c4)) {
                    if (state.Buttons[0] == 0 && self->Flag3d == 0) {
                        msg.Type04 = 1;
                    } else {
                        msg.Type04 = 0xf;
                        msg.A08 = 1;
                    }
                    self->Timer28 = 0.5f;
                }
            } else {
                self->Timer28 = 0.0f;
            }
        }
        if (msg.Type04 != 0) {
            Post(self, msg.Type04, msg.A08, msg.B0c, msg.C10);
            msg.Type04 = 0;
        }

        if (value94 != 0) {
            if (Beyond(value94, self->Low7c, self->Centre88)) {
                if (!(self->Timer2c > DAT_005fa0c4)) {
                    if (state.Buttons[0] == 0 && self->Flag3d == 0) {
                        msg.Type04 = 4;
                    } else {
                        msg.Type04 = 0x10;
                        msg.A08 = 1;
                    }
                    self->Timer2c = 0.5f;
                }
            } else if (Beyond(value94, self->Low78, self->Centre88)) {
                if (!(self->Timer2c > DAT_005fa0c4)) {
                    if (state.Buttons[0] == 0 && self->Flag3d == 0) {
                        msg.Type04 = 3;
                    } else {
                        msg.Type04 = 0x10;
                        msg.A08 = -1;
                    }
                    self->Timer2c = 0.5f;
                }
            } else {
                self->Timer2c = 0.0f;
            }
            if (msg.Type04 != 0) {
                Post(self, msg.Type04, msg.A08, msg.B0c, msg.C10);
                msg.Type04 = 0;
            }
        }
    }

    if (self->Flag4e == 0) {
        uint32_t type = 0;
        msg.A08 = 0;
        msg.B0c = 0;
        msg.C10 = 0;
        if (state.Buttons[0] != 0 && self->Held30 == 0) {
            type = 8;
            self->Held30 = 1;
        }
        Post(self, type, 0, 0, 0);

        type = 0;
        if (state.Buttons[0] == 0 && self->Held30 != 0) {
            type = 7;
            self->Held30 = 0;
        }
        Post(self, type, 0, 0, 0);

        type = 0;
        if (state.Buttons[1] != 0) {
            if (self->Held31 == 0) {
                type = 0xe;
                self->Held31 = 1;
            }
        } else {
            self->Held31 = 0;
        }
        Post(self, type, 0, 0, 0);

        type = 0;
        if (state.Buttons[2] != 0) {
            if (self->Held32 == 0) {
                type = 0x11;
                self->Held32 = 1;
            }
        } else {
            self->Held32 = 0;
        }
        Post(self, type, 0, 0, 0);

        uint32_t pov = state.Pov[0];
        type = 0;
        if ((uint16_t)pov == 0xffff) {
            self->Timer34 = 0.0f;
        } else if (pov < 0x7b0c && pov >= 0x1194) {
            if (pov < 0x34bc) {
                if (!(self->Timer34 > DAT_005fa0c4)) {
                    type = 4;
                    self->Timer34 = 0.16666667f;
                }
            } else if (pov < 0x57e4) {
                if (!(self->Timer34 > DAT_005fa0c4)) {
                    type = 2;
                    self->Timer34 = 0.16666667f;
                }
            } else {
                if (!(self->Timer34 > DAT_005fa0c4)) {
                    type = 3;
                    self->Timer34 = 0.16666667f;
                }
            }
        } else {
            if (!(self->Timer34 > DAT_005fa0c4)) {
                type = 1;
                self->Timer34 = 0.16666667f;
            }
        }
        Post(self, type, 0, 0, 0);
    }

done:
    self->Value68 = 0;
    self->Value6c = 0;
    gp4::Regs r = {};
    gp4::call_regs(0x005ae990, r);
}
GP4_IMPL(0x005c8170, FUN_005c8170, "thiscall(ptr[0x100]:{0:ptr[16]:com=IDirectInputDevice8A, 8:i32[1..8], 0xc:ptr[0x200]:bytes, 0x10:i32[0..9], 0x18:i32[0..5], 0x28:f32{=0.0,1.0,100000.0}, 0x2c:f32{=0.0,1.0,100000.0}, 0x30:u8{=0,1}, 0x31:u8{=0,1}, 0x32:u8{=0,1}, 0x34:f32{=0.0,1.0,100000.0}, 0x38:f32{=0.0,1000.0}, 0x3d:u8{=0,0,1}, 0x4d:u8{=0,1,1}, 0x4e:u8{=0,0,1}, 0x70:u32{=0,1}, 0x74:u32{=0,1}, 0x78:i32{=0,1000,0xfffffc18}, 0x7c:i32{=0,1000,0xfffffc18}, 0x80:i32{=0,1000,0xfffffc18}, 0x84:i32{=0,1000,0xfffffc18}, 0x88:i32{=0,500}, 0x8c:i32{=0,500}, 0x90:i32{=0,500}, 0x94:u8{=6,7,0x20,0x22,0x23,0x24,0}, 0x95:u8{=6,7,7,0x20,0x22,0x23,0x24,0}, 0x96:u8{=6,7,7,0x20,0x22,0x23,0x24,0}}) -> void")
