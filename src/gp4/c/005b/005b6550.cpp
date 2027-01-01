#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// A menu screen, as far as the frame routine reads it.
struct Screen_005b6550 {
    uint8_t Unknown00[0x20];
    int32_t Id20;
    float X24;
    float Y28;
    int32_t KeepOffset2c;           // nonzero: +0x30/+0x34 are fixed, not derived from the two screens
    float OffsetX30;
    float OffsetY34;
};
struct MenuEvent_005b6550 {
    uint32_t Unknown00;
    int32_t Kind04;                 // 0 = the queue is empty, 0xb = close the menu, 0x12 = absolute pointer
    uint32_t Unknown08[3];
};
// The menu front end object.
struct Menu_005b6550 {
    uint8_t Flag00;                 // set by Menu_SwitchInnerKind, cleared when a fade in ends
    uint8_t HasOverlay01;           // run the +0x54 member every frame
    uint8_t Unknown02[6];
    Screen_005b6550* Popup08;
    uint8_t Unknown0c[8];
    uint8_t Clock14[0x40];
    const uint32_t* OverlayVtable54;
    uint8_t Unknown58[0x5dc];
    float LastTick634;
    float Now638;
    uint8_t Unknown63c[4];
    int32_t RequestedScreen640;
    uint8_t Request644[0x49];
    uint8_t Fading68d;
    uint8_t FadeOut68e;
    uint8_t Closing68f;             // the closing fade of the image 0x00b348e0 runs
    uint8_t StartClosing690;
    uint8_t Unknown691[0x2003];
    uint8_t Suspended2694;
    uint8_t Suspend2695;
    uint8_t Resume2696;
    uint8_t HistoryBack2697;
    uint8_t HistoryForward2698;
    uint8_t FadeDone2699;
    uint8_t Unknown269a[2];
    uint32_t Saved269c;
    void* Pointer26a0;
    uint8_t Unknown26a4[0x20];
    uint8_t SwitchScreen26c4;
    uint8_t SkipHistory26c5;
    uint8_t Unknown26c6[2];
    Screen_005b6550* Current26c8;
    Screen_005b6550* Next26cc;
    uint8_t Input26d0[0xd0];
};
#pragma pack(pop)

#define DAT_005fa0cc GP4_GLOBAL(float, 0x005fa0cc)
#define DAT_009ed5c4 GP4_GLOBAL(uint8_t, 0x009ed5c4)       // input blocked while a screen switch runs
#define DAT_00b2dcf0 GP4_ARRAY(uint8_t, 0x00b2dcf0)        // display object
#define DAT_00b2ea18 GP4_ARRAY(uint8_t, 0x00b2ea18)        // message queue
#define DAT_00b2ee40 GP4_ARRAY(uint8_t, 0x00b2ee40)        // image with a text gadget at +0x40
#define DAT_00b30498 GP4_ARRAY(uint8_t, 0x00b30498)        // volume object
#define DAT_00b348e0 GP4_GLOBAL(void*, 0x00b348e0)         // closing image
#define DAT_00b348e8 GP4_ARRAY(uint8_t, 0x00b348e8)        // idle timer
#define DAT_00b348f8 GP4_ARRAY(uint8_t, 0x00b348f8)        // changed element list
#define DAT_00b36aa0 GP4_ARRAY(uint8_t, 0x00b36aa0)        // screen history
#define DAT_00b47188 GP4_ARRAY(uint8_t, 0x00b47188)        // fade quad
#define DAT_00b475c8 GP4_ARRAY(uint8_t, 0x00b475c8)        // viewport stack
#define DAT_00b4762c GP4_GLOBAL(uint8_t, 0x00b4762c)
#define DAT_00b4763c GP4_GLOBAL(void*, 0x00b4763c)         // mouse pointer image
#define DAT_00b47648 GP4_GLOBAL(uint8_t, 0x00b47648)
#define DAT_00b47649 GP4_GLOBAL(uint8_t, 0x00b47649)
#define DAT_00b4764a GP4_GLOBAL(uint8_t, 0x00b4764a)
#define DAT_00b4764b GP4_GLOBAL(uint8_t, 0x00b4764b)
#define DAT_00b47650 GP4_GLOBAL(int32_t, 0x00b47650)       // text field being edited
#define DAT_00b47654 GP4_GLOBAL(int32_t, 0x00b47654)
#define DAT_00b47658 GP4_GLOBAL(uint8_t, 0x00b47658)
#define DAT_00b47670 GP4_GLOBAL(uint32_t, 0x00b47670)      // head of the message list

static uint32_t Bits(const float& value) { return *reinterpret_cast<const uint32_t*>(&value); }
static uint32_t Addr(const void* p) { return reinterpret_cast<uint32_t>(p); }

// A thiscall whose edx result a caller of this function can still read.
static void Call(gp4::Regs& r, uint32_t routine, const void* self) {
    r.ecx = Addr(self);
    gp4::call_regs(routine, r);
}

static void Post(gp4::Regs& r, uint32_t kind, uint32_t b, uint32_t c) {
    const uint32_t args[5] = {kind, b, c, 0, 0};
    r.ecx = Addr(DAT_00b2ea18);
    gp4::call_regs_stdcall(0x005b7bf0, r, args);
}

static void NextEvent(Menu_005b6550* self, MenuEvent_005b6550* event) {
    MenuEvent_005b6550 taken;
    *event = *reinterpret_cast<const MenuEvent_005b6550*>(
        gp4::thiscall_<0x005bd1a0, int32_t>(self->Input26d0, &taken));
    gp4::thiscall_<0x005ae990, void>(&taken);
}

static uint8_t RunFade(int32_t fadeOut) {
    return static_cast<uint8_t>(gp4::thiscall_<0x005bafe0, int32_t>(DAT_00b47188, fadeOut));
}

// Hands the queued events to the popup screen, or to the current one while there is none.
static void DispatchEvents(Menu_005b6550* self, MenuEvent_005b6550* event) {
    if (DAT_009ed5c4 != 0 && event->Kind04 != 0x12) {
        while (event->Kind04 != 0) {
            NextEvent(self, event);
        }
        return;
    }
    while (event->Kind04 != 0) {
        Screen_005b6550* popup = self->Popup08;
        if (popup != nullptr && DAT_00b47654 == 0) {
            if (popup->KeepOffset2c == 0) {
                using namespace gp4::x87;
                popup->OffsetX30 =
                    narrow_f32((ext_f32(self->Current26c8->X24) - ext_f32(popup->X24)) * ext_f32(DAT_005fa0cc));
                popup = self->Popup08;
                popup->OffsetY34 =
                    narrow_f32((ext_f32(self->Current26c8->Y28) - ext_f32(popup->Y28)) * ext_f32(DAT_005fa0cc));
            }
            gp4::thiscall_<0x005c0a20, uint8_t>(self->Popup08, event);
        } else {
            gp4::thiscall_<0x005c0a20, uint8_t>(self->Current26c8, event);
        }
        NextEvent(self, event);
    }
    gp4::thiscall_<0x005c0a10, void>(self->Current26c8);
}

// Draws the current screen, the popup over it, the pointer and the running fades.
static void DrawScreens(Menu_005b6550* self) {
    gp4::thiscall_<0x005bb190, void>(DAT_00b348f8);
    if (DAT_00b4764b == 0) {
        gp4::thiscall_<0x005b7260, void>(self);
    }
    gp4::thiscall_<0x005bbee0, void>(DAT_00b30498);
    gp4::thiscall_<0x005bba20, void>(DAT_00b348e8);
    gp4::thiscall_<0x005b9ea0, void>(DAT_00b475c8, 0, 0, Bits(self->Current26c8->X24), Bits(self->Current26c8->Y28),
                                     0, 0, 0);
    gp4::thiscall_<0x005b5290, int32_t>(DAT_00b2dcf0);
    gp4::thiscall_<0x005c1200, void>(self->Current26c8);
    if (self->Popup08 != nullptr) {
        gp4::thiscall_<0x005b7320, void>(self);
        gp4::thiscall_<0x005c1200, void>(self->Popup08);
        gp4::thiscall_<0x005b9fe0, void>(DAT_00b475c8);
    }
    gp4::thiscall_<0x005b5b90, void>(self);
    gp4::thiscall_<0x005c1230, void>(self->Current26c8);
    if (gp4::thiscall_<0x005bb9f0, uint8_t>(DAT_00b348e8) != 0 && DAT_00b47650 == 0) {
        gp4::thiscall_<0x005c1ad0, void>(self->Current26c8);
    }
    if (DAT_00b4763c == nullptr) {
        gp4::thiscall_<0x005c2450, void>(self->Pointer26a0);
    }
    if (self->SwitchScreen26c4 != 0) {
        RunFade(0);
    }
    if (self->Fading68d != 0) {
        self->Fading68d = RunFade(self->FadeOut68e);
        if (self->Fading68d == 0) {
            self->FadeDone2699 = 1;
        }
    }
    if (DAT_00b4763c != nullptr) {
        gp4::thiscall_<0x005c2590, void>(DAT_00b4763c);
    }
    if (self->StartClosing690 != 0) {
        gp4::thiscall_<0x005c0330, void>(DAT_00b348e0, 1);
        self->Closing68f = 1;
        self->StartClosing690 = 0;
    }
    if (self->Closing68f != 0) {
        self->Closing68f = static_cast<uint8_t>(gp4::thiscall_<0x005c0370, int32_t>(DAT_00b348e0));
        if (self->Closing68f == 0) {
            gp4::thiscall_<0x005c26a0, int32_t>(DAT_00b348e0);
        }
    }
    gp4::thiscall_<0x005b9fe0, void>(DAT_00b475c8);
}

// The screen switch: the first call starts the fade out, the next one opens the new screen and records it in the
// history (unless the switch was a step back or forward in that history).
static void SwitchScreen(Menu_005b6550* self, gp4::Regs& r) {
    if (self->FadeOut68e == 0) {
        self->FadeOut68e = 1;
        Call(r, 0x005bb0d0, DAT_00b47188);
        DAT_009ed5c4 = 0;
        self->SwitchScreen26c4 = 0;
        return;
    }
    if (DAT_00b47649 != 0) {
        Call(r, 0x005bb250, DAT_00b36aa0);
        DAT_00b47649 = 0;
    }
    Call(r, 0x005ae990, DAT_00b36aa0);
    DAT_00b47658 = 1;
    if (self->Next26cc != nullptr) {
        if (self->Next26cc != self->Current26c8) {
            Call(r, 0x005c12c0, self->Next26cc);
            Call(r, 0x005c1250, self->Current26c8);
        }
        DAT_00b47658 = 0;
        self->Current26c8 = self->Next26cc;
        self->Next26cc = nullptr;
    }
    DAT_00b4762c = 0;
    self->FadeOut68e = 0;
    self->Fading68d = 1;
    if (self->HistoryBack2697 != 0) {
        Call(r, 0x005bb350, DAT_00b36aa0);
        self->HistoryBack2697 = 0;
    } else if (self->HistoryForward2698 != 0) {
        Call(r, 0x005bb3b0, DAT_00b36aa0);
        self->HistoryForward2698 = 0;
    } else {
        if (self->SkipHistory26c5 == 0) {
            const uint32_t args[1] = {static_cast<uint32_t>(self->Current26c8->Id20)};
            r.edx = args[0];
            r.ecx = Addr(DAT_00b36aa0);
            gp4::call_regs_stdcall(0x005bb260, r, args);
        }
        self->SkipHistory26c5 = 0;
    }
    self->SwitchScreen26c4 = 0;
}

// The end of a fade: a fade in clears the flag at +0, a fade out posts the pending request and asks for the switch.
static void FinishFade(Menu_005b6550* self, gp4::Regs& r) {
    DAT_00b4764a = 0;
    if (self->FadeOut68e != 0) {
        Post(r, 0xa, self->Saved269c, Addr(self->Request644));
        self->SwitchScreen26c4 = 1;
        self->Saved269c = 0;
    } else {
        self->FadeOut68e = 1;
        Call(r, 0x005bb0d0, DAT_00b47188);
        DAT_009ed5c4 = 0;
        self->Flag00 = 0;
    }
    self->FadeDone2699 = 0;
}

static void RunFrame(Menu_005b6550* self, gp4::Regs& r) {
    using namespace gp4::x87;
    if (self->RequestedScreen640 != 0) {
        gp4::thiscall_<0x005b6d90, void>(self, self->RequestedScreen640);
    }
    gp4::thiscall_<0x005b5290, int32_t>(DAT_00b2dcf0);
    gp4::thiscall_<0x005b5140, void>(DAT_00b2dcf0);
    if (self->Current26c8 != nullptr) {
        MenuEvent_005b6550 event;
        NextEvent(self, &event);
        if (event.Kind04 == 0xb) {
            do {
                NextEvent(self, &event);
            } while (event.Kind04 != 0);
            Post(r, 1, 0, 0);
        } else {
            DispatchEvents(self, &event);
            DrawScreens(self);
        }
        gp4::thiscall_<0x005bb190, void>(DAT_00b348f8);
    }

    gp4::Regs clock = {};
    clock.ecx = Addr(self->Clock14);
    clock.st_out = 1;
    gp4::call_regs(0x005c0260, clock);
    const Ext now = out_st(clock, 0);
    self->Now638 = narrow_f32(now);
    if ((fcom(now - ext_f32(self->LastTick634), ext_f32(DAT_005fa0cc)) & 0x4100) == 0) {
        gp4::cdecl_<0x005b4500, uint32_t>(0xe, 0, 0, 0, 0);
        self->LastTick634 = self->Now638;
    }
    if (self->HasOverlay01 != 0) {
        r.edx = Addr(self->OverlayVtable54);
        Call(r, self->OverlayVtable54[2], &self->OverlayVtable54);
    }
    Call(r, 0x005b51d0, DAT_00b2dcf0);
    if (self->SwitchScreen26c4 != 0) {
        SwitchScreen(self, r);
    }
    if (self->FadeDone2699 != 0) {
        FinishFade(self, r);
    }
}

// One frame of the menu: suspends or resumes the menu when asked to, else takes the input events, draws the screens
// and advances the fades and the screen switch. Returns the head of the message list; callers also read edx, which
// is what the last calls leave there.
// The spec pins the input queue to its playback mode (+0xbc = 2: events come from the list at +0xa4, not from the
// devices), the device to "not lost" and every image to loaded; the +0x54 member method is an empty one.
// FUNCTION: GP4 0x005b6550
uint64_t __fastcall FUN_005b6550(Menu_005b6550* self, uint32_t edx) {
    MenuEvent_005b6550 unused;
    gp4::Regs r = {};
    r.edx = edx;
    Call(r, 0x0050a0a0, &unused);
    DAT_00b47648 = 0;
    if (self->Suspended2694 != 0) {
        if (self->Resume2696 != 0) {
            self->Resume2696 = 0;
            self->Suspended2694 = 0;
            Call(r, 0x005c2560, DAT_00b4763c);
            Call(r, 0x005bb870, DAT_00b2ee40);
            Call(r, 0x005c12c0, self->Current26c8);
        }
    } else if (self->Suspend2695 != 0) {
        self->Suspended2694 = 1;
        self->Suspend2695 = 0;
        Call(r, 0x005c26a0, DAT_00b4763c);
        Call(r, 0x005bb900, DAT_00b2ee40);
        Call(r, 0x005c1250, self->Current26c8);
    } else {
        RunFrame(self, r);
    }
    gp4::call_regs(0x00509c80, r);
    Call(r, 0x005b5220, DAT_00b2dcf0);
    const uint32_t messages = DAT_00b47670;
    Call(r, 0x005ae990, &unused);
    return (static_cast<uint64_t>(r.edx) << 32) | messages;
}

#define SCREEN_005B6550 "ptr[0x80]:layout=screen_005c12c0"
// An event of the input queue: the next one, its kind and its values.
#define EVENT_005B6550(KINDS, NEXT) \
    "nptr[0x20]:{4:i32{=" KINDS "}, 8:i32{=0,0,1,5,-3}, 0xc:i32{=0,2,-7,100}, 0x10:u16{=0x20,0x41,0x31}, 0:" NEXT "}"
// One element of the element manager: the class its type names, as in menustate_00b3d52c.
#define ELEMENT_005B6550(VTABLE, TYPE) \
    "ptr[0x40]:{0:u32{=" VTABLE "}, 4:u32{=" TYPE "}, 8:i32[1..0x38], 0x18*2/4:i32[0..4], 0x20:i32[-1..4], 0x24:i32[0..7], " \
    "0x28:ptr[0x20]:{0*8/4:u32{=0,1,2,3}}}"
GP4_IMPL(0x005b6550, FUN_005b6550,
    "fastcall(ptr[0x27a0]:{0:u8{=1}, 1:u8{=0,1}, 8:n" SCREEN_005B6550 ", 0x18:i32[-1..4], 0x1c*2/4:f32[-100..100], "
    "0x38:nptr[16]:com=IDirect3DVertexBuffer8, 0x3c:i32[0..3], 0x48:u8{=0,0,1}, 0x54:ptr[0x10]:{8:u32{=0x005ae990}}, "
    "0x634:f32{=0,0.5,1000.0}, 0x640:i32{=0,0,1,2}, 0x64c*2/4:i32[-2000..2000], 0x68d*4/1:u8{=0,1}, "
    "0x2694:u8{=0,0,0,1}, 0x2695:u8{=0,0,0,1}, 0x2696*4/1:u8{=0,1}, 0x269c:u32[0..0xffff], "
    "0x26a0:ptr[0x100]:{0:u8{=0,1}, 0x1c:nptr[16]:com=IDirect3DVertexBuffer8}, 0x26c4*2/1:u8{=0,1}, "
    "0x26c8:n" SCREEN_005B6550 ", 0x26cc:n" SCREEN_005B6550 ", "
    "0x2774:" EVENT_005B6550("1,2,5,7,8,0xa,0xb,0xb,0x11,0x12", EVENT_005B6550("3,4,9,0xc,0xd,0x12,0x12", "u32{=0}"))
    ", 0x278c:u32{=2}}, u32) -> i64; cases=200; wall=3600; "
    "globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+viewstack_00b475c8+menustate_00b3d52c; comfail=off; "
    "corr={ecx+0x2694:const_if_zero[0x00b4763c,0,4], ecx+0x2694:const_if_zero[ecx+0x26c8,0,4], "
        "ecx+0x26c4:const_if_zero[ecx+0x26c8,0,4], ecx+0x26cc:copy[ecx+0x26c8], "
        // The editable text gadgets 1..3 edit element 1 or 2, and their character wheel uses the gadget's font.
        "0x00b3d530#3/4*+0x5d4:const_if_zero[0x00b3d530#3/4*+0x5d4,1], "
        "0x00b3d530#3/4*+0x158*+0x1d98:copy_always[0x00b3d530#3/4*+0x138]}; "
    "gfields={0x00b2dcf8:u8{=0}, 0x00b348e0:ptr[0x100]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8{length=576}, 0x30:u32{=1}, "
        "0x38:u32{=0}, 0x44:f32{=-2.0,-1.0,0.5,1.0,2.0,1e30}, 0x48:f32[-100..100], 0x4c:u8{=0,1}}, "
    "0x00b348ec:f32[0..100], 0x00b348f0*2/4:f32[0..2], "
    "0x00b348f8:nptr[0x10]:{0:u32[0..7], 8:nptr[0x10]:{0:u32[0..7], 8:u32{=0}}}, 0x00b348fc*8/4:i32{=0,1,1,2,3}, "
    "0x00b304d4*57/1:u8{=0,1}, 0x00b4765c:i32[1..0x38], "
    "0x00b30498*3/4:f32[0..2], 0x00b304a8*3/4:f32[0..2], 0x00b304b8:i32{=0,10000}, 0x00b304c0:u8{=0,1}, "
    "0x00b304c4*3/4:i32[1..0x38], "
    "0x00b2ee40:nptr[16]:com=IDirect3DVertexBuffer8, 0x00b2ee80:u32{=0x005fa138}, 0x00b2f478:u8{=0,1}, 0x00b2f47c:i32{=1,2}, "
        "0x00b2f480:u32{=0,0xffffffff}, 0x00b2f484:i32{=0,1}, 0x00b2f488:i32{=0,1}, "
    "0x00b47188:nptr[16]:com=IDirect3DVertexBuffer8, 0x00b471a4:u8{=0,1}, 0x00b471ac:f32{=0,1.0}, 0x00b471b8:f32{=0.5,1.0,4.0}, "
        "0x00b471bc:u8{=0,1}, "
    // The loaded images 1, 2 and 3 (0x00b2e5b4), so that no image is read from a file.
    "0x00b2e5b4:ptr[0x120]:{0:u32, 8:u32{=0}, 0x10c:i32[2..9], 0x114:i32{=1}, 4:ptr[0x120]:{0:u32, 0x10c:i32[2..9], 0x114:i32{=2}, "
        "4:ptr[0x120]:{0:u32, 4:u32{=0}, 0x10c:i32[2..9], 0x114:i32{=3}}}}, "
    "0x00b47649:u8{=0,1}, 0x00b4764b:u8{=0,1}, 0x00b47650:u32{=0,0,1,2,3}, "
    // 0x00b47654 names the open list control: control 17 here, with no row selected (+0x78c).
    "0x00b47654:u32{=0,0,17}, 0x00b3d570:ptr[0x820]:{0:u32{=0x005fa138}, 0x28:u32{=17}, 0x78c:u32{=0xffffffff}}, "
    // The element manager of menustate_00b3d52c, longer: the frame also reads element 0xbc (+0x300).
    "0x00b471c4:ptr[0x400]:{0x10*3/4:ptr[0x40]:{0:u32{=0x005fa544}, 4:u32{=3}, 8:i32[1..0x38], 0x18*2/4:i32[0..8], "
        "0x20:i32[0..5], 0x24:ptr[0x40]:{0*8/2:u16{=0,1,0x41}}}, "
        "0x1c*2/4:" ELEMENT_005B6550("0x005fa3e8", "1") ", 0x24*2/4:" ELEMENT_005B6550("0x005fa4d0", "2") ", "
        "0x2c*2/4:" ELEMENT_005B6550("0x005fa5b8", "4") ", 0x34*2/4:" ELEMENT_005B6550("0x005fa62c", "5") ", "
        "0x3c*2/4:" ELEMENT_005B6550("0x005fa45c", "6") ", 0x44*44/4:" ELEMENT_005B6550("0x005fa5b8", "4") ", "
        "0x300:" ELEMENT_005B6550("0x005fa5b8", "4") "}}")
