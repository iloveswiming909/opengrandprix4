#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa138.h>

#pragma pack(push, 1)
// The menu screen: a holder of gadgets with one current gadget.
struct Unknown_005c0a20 {
    uint8_t Unknown00[8];
    uint8_t Flag08;                 // set when the screen has no current gadget after the event
    uint8_t Activate09;             // the current gadget is to be activated (0x005c1bb0)
    uint8_t Unknown0a[6];
    int32_t Mode10;
    uint8_t Unknown14[8];
    Class_005fa138* Current1c;
    int32_t ScreenId20;
};
// The input event.
struct Unknown_005c0a20_Event {
    uint8_t Unknown00[4];
    int32_t Kind04;                 // 1..0x16
    int32_t ValueX08;               // pointer x, wheel amount or "from the pointer" flag
    int32_t ValueY0c;
    int16_t Character10;
};
// The list control 0x00b427e8 (screen 0x31) names its scrolling helpers.
struct Unknown_005c0a20_List {
    uint8_t Unknown00[0x3ac];
    int32_t ScrollerA3ac;
    int32_t ScrollerB3b0;
    int32_t Slider3b4;
};
#pragma pack(pop)

#define DAT_005fa1cc       GP4_GLOBAL(float, 0x005fa1cc)
#define DAT_009ed5c4       GP4_GLOBAL(uint8_t, 0x009ed5c4)
#define DAT_009ed5cd       GP4_GLOBAL(uint8_t, 0x009ed5cd)
#define DAT_00b2f494       GP4_ARRAY(int32_t, 0x00b2f494)
#define DAT_00b304d4       GP4_ARRAY(uint8_t, 0x00b304d4)
#define DAT_00b348e8       GP4_ARRAY(uint8_t, 0x00b348e8)
#define DAT_00b348f8       GP4_ARRAY(uint8_t, 0x00b348f8)
#define g_apGuiControlById GP4_ARRAY(Class_005fa138*, 0x00b3d52c)
#define DAT_00b427e8       GP4_GLOBAL(Unknown_005c0a20_List*, 0x00b427e8)
#define DAT_00b471c4       GP4_GLOBAL(void*, 0x00b471c4)       // element manager
#define DAT_00b47634       GP4_GLOBAL(uint8_t, 0x00b47634)
#define DAT_00b4763c       GP4_GLOBAL(void*, 0x00b4763c)       // pointer object
#define DAT_00b47650       GP4_GLOBAL(int32_t, 0x00b47650)     // id of the text field being edited, 0 = none

static Class_005fa138* EditedControl() { return g_apGuiControlById[DAT_00b47650]; }

// The text element behind the field being edited.
static void* EditedElement() {
    return reinterpret_cast<void*>(gp4::thiscall_<0x005bcd00, int32_t>(DAT_00b471c4, EditedControl()->field_5d4));
}

// Marks the edited field's element as changed by this control and queues its refresh.
static void QueueEditedElement() {
    Class_005fa138* control = EditedControl();
    DAT_00b304d4[control->field_5d4] = 1;
    DAT_00b2f494[control->field_5d4] = control->field_28;
    gp4::thiscall_<0x005bb130, void>(DAT_00b348f8, control->field_5d4, 0);
}

static void TrackPointer(Unknown_005c0a20* self) { gp4::thiscall_<0x005c1d60, void>(self); }
static void ActivateCurrent(Unknown_005c0a20* self) { gp4::thiscall_<0x005c1bb0, void>(self); }
static void CloseCurrent(Unknown_005c0a20* self, int32_t fromPointer) {
    gp4::thiscall_<0x005c1b10, void>(self, fromPointer);
}
static void Navigate(Unknown_005c0a20* self, int32_t key) { gp4::thiscall_<0x005c1360, uint32_t>(self, key); }

static void MoveTextCursor(int32_t delta) {
    int32_t reserve = EditedControl()->field_5dc;
    gp4::thiscall_<0x005cb830, void>(EditedElement(), delta, reserve);
    gp4::thiscall_<0x005be310, void>(EditedControl(), 0);
}

// Handles one input event for the menu screen: navigation keys 1..5, accept/click 7, press 8, typed character 9,
// pointer movement 0xa (relative) and 0x12 (absolute), text editing 0xc/0xd, and scrolling of screen 0x31's list
// 0x13..0x16. While a text field is being edited (0x00b47650) the keys act on that field instead, or on its
// on-screen character wheel when 0x009ed5cd is clear. Returns the byte at +8.
// FUNCTION: GP4 0x005c0a20
uint8_t __fastcall FUN_005c0a20(Unknown_005c0a20* self, void* /*edx*/, Unknown_005c0a20_Event* event) {
    if (event->Kind04 == 0 && self->Activate09 != 0) {
        ActivateCurrent(self);
    }
    switch (event->Kind04) {
    case 1:
        if (DAT_00b47650 != 0 && DAT_009ed5cd == 0) {
            gp4::thiscall_<0x005c0020, void>(EditedControl(), 0);
        } else {
            self->Activate09 = 0;
            Navigate(self, event->Kind04);
            DAT_00b47650 = 0;
        }
        break;
    case 2:
        if (DAT_00b47650 != 0 && DAT_009ed5cd == 0) {
            gp4::thiscall_<0x005c0020, void>(EditedControl(), 1);
        } else {
            self->Activate09 = 0;
            Navigate(self, event->Kind04);
            DAT_00b47650 = 0;
        }
        break;
    case 3:
        if (DAT_00b47650 == 0) {
            self->Activate09 = 0;
            Navigate(self, event->Kind04);
        } else if (DAT_009ed5cd != 0) {
            MoveTextCursor(-1);
        }
        break;
    case 4:
        if (DAT_00b47650 == 0) {
            self->Activate09 = 0;
            Navigate(self, event->Kind04);
        } else if (DAT_009ed5cd != 0) {
            MoveTextCursor(1);
        }
        break;
    case 5:
        self->Activate09 = 0;
        if (DAT_00b47650 != 0) {
            CloseCurrent(self, 0);
        } else {
            Navigate(self, event->Kind04);
        }
        DAT_00b47650 = 0;
        break;
    case 7: {
        const int32_t fromPointer = event->ValueX08 != 0;
        if (DAT_00b47650 == 0) {
            if (event->ValueX08 != 0) {
                TrackPointer(self);
            }
            self->Activate09 = 0;
            CloseCurrent(self, fromPointer);
            break;
        }
        if (DAT_009ed5cd != 0) {
            if (event->Character10 == ' ') {
                gp4::thiscall_<0x005cb690, int32_t>(EditedElement(), &event->Character10);
                QueueEditedElement();
                self->Activate09 = 0;
                break;
            }
            Class_005fa138* control = EditedControl();
            if (control != nullptr && self->Current1c != nullptr && self->Current1c->field_28 != DAT_00b47650) {
                gp4::thiscall_<0x005be1d0, uint32_t>(control);
            }
            const int32_t edited = DAT_00b47650;
            if (fromPointer) {
                DAT_00b47650 = 0;
            } else {
                CloseCurrent(self, 0);
                DAT_00b47650 = edited;
            }
            if (event->ValueX08 != 0) {
                TrackPointer(self);
            }
            self->Activate09 = 0;
            if (self->Current1c != nullptr) {
                CloseCurrent(self, fromPointer);
                self->Activate09 = 0;
            }
            break;
        }
        // Character wheel: 0xc ends the editing, 8 deletes, anything else is typed.
        const int16_t* character =
            reinterpret_cast<const int16_t*>(gp4::thiscall_<0x005c0140, int32_t>(EditedControl()));
        if (*character == 0xc) {
            Class_005fa138* control = EditedControl();
            if (control != nullptr) {
                gp4::thiscall_<0x005be1d0, uint32_t>(control);
            }
            DAT_00b47650 = 0;
            if (event->ValueX08 != 0) {
                TrackPointer(self);
            }
            self->Activate09 = 0;
            CloseCurrent(self, fromPointer);
        } else if (*character == 8) {
            gp4::thiscall_<0x005cb780, void>(EditedElement());
            QueueEditedElement();
        } else {
            if (static_cast<uint8_t>(gp4::thiscall_<0x005cb690, int32_t>(EditedElement(), character)) != 0) {
                gp4::thiscall_<0x005c0150, void>(EditedControl());
            }
            QueueEditedElement();
        }
        self->Activate09 = 0;
        break;
    }
    case 8:
        if (event->ValueX08 != 0) {
            TrackPointer(self);
        }
        self->Activate09 = 1;
        break;
    case 9:
        if (DAT_00b47650 != 0 && (self->Mode10 == 0 || self->Mode10 == 2)) {
            if (gp4::thiscall_<0x005c00e0, uint8_t>(EditedControl(), static_cast<uint16_t>(event->Character10)) != 0) {
                gp4::thiscall_<0x005cb690, int32_t>(EditedElement(), &event->Character10);
                QueueEditedElement();
            }
        }
        break;
    case 0xa:
        if (DAT_00b47634 == 0) {
            if (DAT_00b4763c != nullptr) {
                gp4::thiscall_<0x005c2600, void>(DAT_00b4763c, event->ValueX08, event->ValueY0c);
                if (DAT_00b47650 == 0 && DAT_009ed5c4 == 0) {
                    TrackPointer(self);
                }
                gp4::thiscall_<0x005bb9d0, int64_t>(DAT_00b348e8);
            }
        } else if (DAT_00b47650 == 0 && DAT_009ed5c4 == 0) {
            TrackPointer(self);
        }
        break;
    case 0xc:
        if (DAT_00b47650 != 0) {
            gp4::thiscall_<0x005cb780, void>(EditedElement());
            QueueEditedElement();
        }
        break;
    case 0xd:
        if (DAT_00b47650 != 0) {
            int32_t reserve = EditedControl()->field_5dc;
            gp4::thiscall_<0x005cb720, void>(EditedElement(), reserve);
            QueueEditedElement();
        }
        break;
    case 0xe:
        if (event->ValueX08 != 0) {
            TrackPointer(self);
        }
        gp4::thiscall_<0x005c1b80, void>(self);
        break;
    case 0xf:
        if (self->Current1c != nullptr) {
            gp4::thiscall_<0x005c11e0, uint8_t>(self, event->ValueX08, 0);
        }
        break;
    case 0x10:
        if (self->Current1c != nullptr) {
            gp4::thiscall_<0x005c11e0, uint8_t>(self, event->ValueX08, 1);
        }
        break;
    case 0x11:
        gp4::thiscall_<0x005c2160, void>(self);
        break;
    case 0x12:
        if (DAT_00b47634 == 0) {
            if (DAT_00b4763c == nullptr) {
                break;
            }
            if (static_cast<uint8_t>(gp4::thiscall_<0x005c26b0, int32_t>(DAT_00b4763c, event->ValueX08,
                                                                         event->ValueY0c)) != 0) {
                gp4::thiscall_<0x005bb9d0, int64_t>(DAT_00b348e8);
            }
        }
        if (DAT_00b47650 == 0 && DAT_009ed5c4 == 0) {
            TrackPointer(self);
        }
        break;
    case 0x13:
        if (self->ScreenId20 == 0x31) {
            gp4::thiscall_<0x005d6970, void>(g_apGuiControlById[DAT_00b427e8->Slider3b4], 1, 9999);
        }
        break;
    case 0x14:
        if (self->ScreenId20 == 0x31) {
            gp4::thiscall_<0x005d6970, void>(g_apGuiControlById[DAT_00b427e8->Slider3b4], -1, 9999);
        }
        break;
    case 0x15:
        if (self->ScreenId20 == 0x31) {
            float amount = gp4::x87::narrow_f32(gp4::x87::ext_i32(event->ValueX08) * gp4::x87::ext_f32(DAT_005fa1cc));
            gp4::thiscall_<0x005d4c80, void>(g_apGuiControlById[DAT_00b427e8->ScrollerA3ac], amount);
        }
        break;
    case 0x16:
        if (self->ScreenId20 == 0x31) {
            float amount = gp4::x87::narrow_f32(gp4::x87::ext_i32(event->ValueX08) * gp4::x87::ext_f32(DAT_005fa1cc));
            gp4::thiscall_<0x005d4c80, void>(g_apGuiControlById[DAT_00b427e8->ScrollerB3b0], amount);
        }
        break;
    }
    if (self->Activate09 != 0) {
        ActivateCurrent(self);
    }
    if (self->Current1c == nullptr && event->Kind04 != 0xa) {
        self->Flag08 = 1;
    }
    return self->Flag08;
}

// One gadget record: the links and state 0x005c1360/0x005c1d60 read.
#define GADGET_005C0A20(TYPE, INDEXFC) \
    "0:u32{=0x005fa138},0x14*5/4:u32{=0,2,3},0x28:u32[1..3],0x30:u32{=" TYPE "},0x38:u32{=1}," \
    "0x4c:u32{=5,5,2,6,6,0,1,10,11},0x50:u32{=0,0,0,1},0xd8:u32{=0,1},0xfc:u32{=" INDEXFC "}," \
    "0x5d0*2/1:u8{=0,1},0x5d4:u32{=1,2}"
// The text-field part 0x005be310 and the character wheel at +0x158 read.
#define EDIT_005C0A20 \
    ",0x2c:u32{=0,1},0x8c*2/4:f32{=4},0x138:ptr[0x2151c]:layout=fontnode_hit_00b2ec28," \
    "0x158:ptr[0x1dac]:{0x24*5/0x5e0:u32{=0x005fa138},0x118*5/0x5e0:nptr[16]:com=IDirect3DVertexBuffer8," \
    "0x15c*5/0x5e0:ptr[0x21490]:{0x21480:f32{=1.0,2.0}},0x188*5/0x5e0:f32{=1.0},0x1b0*5/0x5e0:i32{=1}," \
    "0:i32{=3,4,6},4:i32{=0,1,2},0x18:ptr[0x20]:{0*16/2:u16{=8,8,0xc,0xc,0x41,0x31,0x5c}},0x1c*2/4:f32{=1.0,3.0}," \
    "0x1d84*2/4:f32{=0,10.5},0x1d8c*2/4:f32{=1.0,2.0},0x1d94:i32{=1,2},0x1d98:ptr[0x2151c]:layout=fontnode_hit_00b2ec28," \
    "0x1d9c*3/4:i32{=0,1}},0x168*2/4:f32{=1.0,3.0},0x17c:u32{=0,2,0x10,0x20},0x184:f32{=0.5,1.0},0x1bc:f32{=0.0,1.0}," \
    "0x5dc:u8{=0,1},0x78c:u32{=0xffffffff}"
#define SCROLLER_005C0A20 \
    "0x84*2/4:f32[-100..100],0x160*2/4:nptr[0x120]:{0x11c:u32{=0,1}},0x170:u32{=0,1},0x174:f32{=-1.0,0.5,2.0}," \
    "0x198*2/4:i32[-100..100],0x1a8*2/4:f32[-10..10],0x1b4:f32{=-1.0,0.0,1.0},0x1b8:f32{=-2.0,0.5,3.0}," \
    "0x1bc:f32{=-1.0,0.0,2.0},0x1d9:u8{=0,1}"
#define SLIDER_005C0A20 \
    "0x84*4/4:f32[-100..100],0x120:nptr[16]:com=IDirect3DVertexBuffer8,0x128*2/4:f32{=0.5,1.0,10.0}," \
    "0x130*2/4:i32{=0,1,2},0x138:u32{0,0xffffffff},0x13c:nptr[0x10]:f32,0x148:u32{=0,1},0x1ed4:i32{=0,1}," \
    "0x1f24*2/4:i32[-100..100],0x1f2c*2/4:f32[-100..100],0x1f34*2/4:f32[-10..10],0x1f44:i32[-3..6],0x1f4c:i32[1..6]," \
    "0x1f50:i32{=4,5,8,9}"
#define ELEMENT_005C0A20(VTABLE, TYPE) \
    "ptr[0x40]:{0:u32{=" VTABLE "},4:u32{=" TYPE "},8:i32[1..0x38],0x18*2/4:i32[0..4],0x20:i32[-1..4],0x24:i32[0..7]," \
    "0x28:ptr[0x20]:u32{0,1,2,3}}"

GP4_IMPL(0x005c0a20, FUN_005c0a20,
    "thiscall(ptr[0x100]:{0:nptr[0x900]:{" GADGET_005C0A20("4,0,8,9,10,11,15", "0,1") ",0x8c*2/4:f32{=4},"
            "0x138:ptr[0x2151c]:layout=fontnode_hit_00b2ec28,0x10:nptr[0x900]:{" GADGET_005C0A20("4,0,8,9,10,11,15", "0,1")
            ",0x8c*2/4:f32{=4},0x138:ptr[0x2151c]:layout=fontnode_hit_00b2ec28}}, "
        "8*3/1:u8{=0,1}, 0x10:u32{=0,0,1,2}, 0x14:nptr[0x900]:{" GADGET_005C0A20("3", "0") "}, "
        "0x18:nptr[0x900]:{" GADGET_005C0A20("4,0", "0,1") "}, 0x1c:nptr[0x900]:{" GADGET_005C0A20("3,3,0", "0")
            ",0x138:ptr[0x2151c]:layout=fontnode_hit_00b2ec28}, "
        "0x20:u32{=0x31,0x31,0x31,0,1}, 0x30*2/4:f32[-4..4], 0x48:u32[0..3], 0x58:i32{=0,1,2}, 0x60:i32{=0xffffffff,0,1}}, "
    "ptr[0x20]:{4:u32{=0,1,1,1,2,2,2,3,3,3,4,4,4,5,5,6,7,7,7,7,7,7,7,7,7,7,7,7,8,8,9,9,9,9,10,10,10,10,10,10,11,12,12,12,13,13,14,14,15,15,16,16,17,17,18,18,18,18,18,18,19,19,20,20,21,21,22,22,23}, 8:i32{=0,0,1,5,-3}, 0xc:i32{=0,2,-7,100}, 0x10:u16{=0x20,0x20,0x41,0x31,0x5c}}) -> u8; "
    "cases=500; wall=2400; "
    "globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={"
        "0x00b3d52c*2/4:ptr[0x2000]:{" GADGET_005C0A20("3", "0") EDIT_005C0A20 "}, "
        "0x00b3d534:ptr[0x2000]:{" GADGET_005C0A20("4,0,10", "0") EDIT_005C0A20 ",0x14*5/4:u32{=0,3}}, "
        "0x00b3d538:ptr[0x2000]:{" GADGET_005C0A20("4,0,10", "0") EDIT_005C0A20 ",0x4c:u32{=5,6},0x50:u32{=0}}, "
        "0x00b3d53c*2/4:ptr[0x2000]:{" SLIDER_005C0A20 "}, "
        "0x00b3d544*2/4:ptr[0x400]:{" SCROLLER_005C0A20 "}, "
        "0x00b427e8:ptr[0x400]:{0x3ac*2/4:u32{=6,7}, 0x3b4:u32{=4,5}}, "
        "0x00b35afc*4/4:ptr[0x60]:{0x1c:nptr[0x900]:{" GADGET_005C0A20("3,0", "0") "}}, "
        "0x00b471c4:ptr[0x100]:{0x10*3/4:ptr[0x40]:{0:u32{=0x005fa544},4:u32{=3},8:i32[1..0x38],0x18*2/4:i32[0..8],"
            "0x20:i32[0..5],0x24:ptr[0x40]:{0*8/2:u16{=0,1,0x41}}}, "
            "0x1c*2/4:" ELEMENT_005C0A20("0x005fa3e8", "1") ", 0x24*2/4:" ELEMENT_005C0A20("0x005fa4d0", "2") ", "
            "0x2c*2/4:" ELEMENT_005C0A20("0x005fa5b8", "4") ", 0x34*2/4:" ELEMENT_005C0A20("0x005fa62c", "5") ", "
            "0x3c*2/4:" ELEMENT_005C0A20("0x005fa45c", "6") ", 0x44*44/4:" ELEMENT_005C0A20("0x005fa5b8", "4") "}, "
        "0x009ed5b4:u32{=0,0,1}, 0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x009ed5c0:i32[-5..5], "
        "0x009ed5c4:u8{=0,1}, 0x009ed5cd:u8{=0,1}, 0x009ed5d0:ptr[16]:u8{=0}, "
        "0x00b2e7c0:ptr[0x300]+0x80:{0x5c*2/4:i32[2..9],0x88*2/4:i32[2..9],0xb4*2/4:i32[2..9],"
            "0x94:ptr[0x60]:bytes,0xc0:ptr[0x60]:bytes}, "
        "0x00b36aa4:u32{=0}, 0x00b36b0c*4/4:u32{=0}, 0x00b4716c*6/4:u32{=0}, "
        "0x00b47630:i32{=1,2}, 0x00b47634:u8{=0,0,1}, 0x00b47638:u32{=0,1}, "
        "0x00b4763c:nptr[0x100]:{0x40*2/4:f32{=0.0,0.5,1.0},0x4c*2/4:f32{=1,1,1,5}}, "
        "0x00b47644:ptr[0x2700]:{0x26a0:ptr[0x10]:bytes}, 0x00b47648:u8{=0,1}, 0x00b4764c:u32{=0,0,1,2,3}, "
        "0x00b47650:u32{=0,1,1,2,3}, 0x00b47654:u32{=0,0,0,1,2,3}, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, "
        "0x00b4766c:f32{=0,2.5}}")
