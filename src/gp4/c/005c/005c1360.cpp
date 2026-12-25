#include <gp4/gp4.h>

struct Unknown_005c1360_Node;
typedef uint32_t(__fastcall* Unknown_005c1360_Slot60)(Unknown_005c1360_Node* self, void* /*edx*/, int event,
                                                  int a, int b, int c);

#pragma pack(push, 1)
struct Unknown_005c1360_Node {
    const uint32_t* Vtable00;
    uint8_t Unknown04[8];
    Unknown_005c1360_Node* Next0c;
    uint8_t Unknown10[4];
    int Link14;
    int Link18;
    int Link1c;
    int Link20;
    int Link24;
    int Fallback28;
    uint8_t Unknown2c[4];
    int Type30;
    uint8_t Unknown34[4];
    int Enabled38;
    uint8_t Unknown3c[0x10];
    int Kind4c;
    uint32_t Mask50;
    uint8_t Unknown54[0x84];
    int Flag_d8;
    uint8_t Unknowndc[0x4f4];
    uint8_t Flag5d0;
    uint8_t Flag5d1;
    uint8_t Unknown5d2[2];
    int Flag5d4;
};
struct Unknown_005c1360 {
    uint8_t Unknown00[8];
    uint8_t Flag08;
    uint8_t Unknown09[7];
    int Mode10;
    Unknown_005c1360_Node* Forced14;
    Unknown_005c1360_Node* Head18;
    Unknown_005c1360_Node* Current1c;
    uint8_t Unknown20[0x28];
    int ForcedId48;
};
#pragma pack(pop)

#define DAT_00b3d52c GP4_ARRAY(Unknown_005c1360_Node*, 0x00b3d52c)
#define DAT_009ed5b4 GP4_GLOBAL(uint32_t, 0x009ed5b4)
#define DAT_00b4763c GP4_GLOBAL(int, 0x00b4763c)
#define DAT_00b47644 GP4_GLOBAL(void*, 0x00b47644)
#define DAT_00b47648 GP4_GLOBAL(uint8_t, 0x00b47648)

static __forceinline uint32_t Send(Unknown_005c1360_Node* node, int event) {
    return reinterpret_cast<Unknown_005c1360_Slot60>(node->Vtable00[0x60 / 4])(node, nullptr, event, 0, 0, 0);
}

static __forceinline bool Passive(int kind) {
    return kind == 0 || kind == 10 || kind == 1 || kind == 0xb;
}

// Follows one direction link from the current entry, skipping entries that cannot take the focus.
static __forceinline void Move(Unknown_005c1360* self, int Unknown_005c1360_Node::*link, bool checkTarget) {
    Unknown_005c1360_Node* cur = self->Current1c;
    Unknown_005c1360_Node* target = DAT_00b3d52c[cur->*link];
    if (checkTarget && target == nullptr) return;
    int kind = target->Kind4c;
    uint32_t mask = target->Mask50;
    Send(cur, 6);
    if (!(DAT_009ed5b4 & mask) && !Passive(kind)) {
        self->Current1c = DAT_00b3d52c[self->Current1c->*link];
        return;
    }
    int fallback = self->Current1c->Fallback28;
    while (((DAT_009ed5b4 & mask) && kind != 1000) || Passive(kind)) {
        int id = self->Current1c->*link;
        if (id != 0) {
            Unknown_005c1360_Node* next = DAT_00b3d52c[id];
            self->Current1c = next;
            if (next != nullptr) {
                kind = next->Kind4c;
                mask = next->Mask50;
            }
        } else {
            kind = 1000;
        }
    }
    if (kind == 1000) {
        if (self->Mode10 == 1) {
            self->Current1c = nullptr;
        } else {
            self->Current1c = DAT_00b3d52c[fallback];
        }
    }
}

static __forceinline void CloseSwitch(Unknown_005c1360* self, Unknown_005c1360_Node* node) {
    Send(node, 6);
    if (self->Current1c->Type30 == 3) {
        gp4::thiscall_<0x005bfba0, int>(self->Current1c);
    }
    self->Current1c = nullptr;
}

static __forceinline void CloseSend(Unknown_005c1360* self, Unknown_005c1360_Node* node) {
    Send(node, 6);
    self->Current1c = nullptr;
}

// FUNCTION: GP4 0x005c1360
uint32_t __fastcall FUN_005c1360(Unknown_005c1360* self, void* /*edx*/, int key) {
    int sel = 0;
    int handled = 1;
    Unknown_005c1360_Node* cur = self->Current1c;
    self->Flag08 = 0;
    if (cur == nullptr) {
        if (self->Forced14 != nullptr) {
            self->Current1c = self->Forced14;
        } else if (self->ForcedId48 != 0) {
            self->Current1c = DAT_00b3d52c[self->ForcedId48];
        } else {
            self->Current1c = self->Head18;
            if (self->Head18 != nullptr) {
                do {
                    Unknown_005c1360_Node* c = self->Current1c;
                    if (c->Enabled38 != 0 && !Passive(c->Kind4c)) break;
                    self->Current1c = c->Next0c;
                } while (self->Current1c != nullptr);
            }
        }
    } else {
        int type = cur->Type30;
        if (type == 3) {
            switch (key) {
            case 5:
                handled = gp4::thiscall_<0x005bf9a0, int>(cur);
                break;
            case 4:
                if (cur->Flag5d0) {
                    handled = gp4::thiscall_<0x005bf9a0, int>(cur);
                    sel = -1;
                } else {
                    sel = gp4::thiscall_<0x005bfba0, int>(cur);
                    handled = 1;
                }
                break;
            case 2:
                if (cur->Flag5d1) {
                    handled = gp4::thiscall_<0x005bf9a0, int>(cur);
                    sel = -1;
                } else {
                    sel = gp4::thiscall_<0x005bfba0, int>(cur);
                    handled = 1;
                }
                break;
            case 1:
                if (cur->Flag5d1) {
                    handled = gp4::thiscall_<0x005bfa90, int>(cur);
                    sel = -1;
                } else {
                    sel = gp4::thiscall_<0x005bfba0, int>(cur);
                    handled = 1;
                }
                break;
            case 3:
                if (cur->Flag5d0) {
                    handled = gp4::thiscall_<0x005bfa90, int>(cur);
                    sel = -1;
                } else {
                    sel = gp4::thiscall_<0x005bfba0, int>(cur);
                    handled = 1;
                }
                break;
            }
        } else if (type == 0xe) {
            handled = gp4::thiscall_<0x005d38b0, int>(cur, key) & 0xff;
        } else if (type == 0xf) {
            handled = gp4::thiscall_<0x005ca870, int>(cur, key) & 0xff;
        } else if (type == 4) {
            handled = gp4::thiscall_<0x005d8980, int>(cur, key) & 0xff;
        } else if (type == 10) {
            handled = gp4::thiscall_<0x0050a090, int>(cur, key) & 0xff;
        }

        switch (key) {
        case 5:
            if (handled) {
                Unknown_005c1360_Node* c = self->Current1c;
                if (c->Link14 != 0) {
                    Move(self, &Unknown_005c1360_Node::Link14, false);
                } else if (c->Type30 == 4) {
                    Send(c, 5);
                } else {
                    self->Current1c = self->Head18;
                    int mode = self->Mode10;
                    if (mode == 1) {
                        self->Current1c = nullptr;
                        self->Flag08 = static_cast<uint8_t>(mode);
                    }
                }
            }
            break;
        case 3:
            if (handled) {
                Unknown_005c1360_Node* c = self->Current1c;
                if (c->Link20 != 0) {
                    Move(self, &Unknown_005c1360_Node::Link20, true);
                } else if (c->Type30 == 3) {
                    if (sel != -1) {
                        gp4::thiscall_<0x005bf820, int>(c, sel);
                    } else {
                        gp4::thiscall_<0x005bf9a0, int>(c);
                    }
                    handled = 0;
                    if (self->Mode10 == 1) CloseSwitch(self, self->Current1c);
                } else if (c->Type30 == 4) {
                    Send(c, 5);
                } else if (self->Mode10 == 1) {
                    CloseSend(self, c);
                }
            }
            break;
        case 4:
            if (handled) {
                Unknown_005c1360_Node* c = self->Current1c;
                if (c->Link24 != 0) {
                    Move(self, &Unknown_005c1360_Node::Link24, true);
                } else if (c->Type30 == 3) {
                    if (sel != -1) {
                        gp4::thiscall_<0x005bf820, int>(c, sel);
                    } else {
                        gp4::thiscall_<0x005bfa90, int>(c);
                    }
                    handled = 0;
                    if (self->Mode10 == 1) CloseSend(self, self->Current1c);
                } else if (c->Type30 == 4) {
                    Send(c, 5);
                } else if (self->Mode10 == 1) {
                    CloseSwitch(self, c);
                }
            }
            break;
        case 1:
            if (handled) {
                Unknown_005c1360_Node* c = self->Current1c;
                if (c->Link18 != 0) {
                    Move(self, &Unknown_005c1360_Node::Link18, false);
                } else if (c->Type30 == 3) {
                    if (sel != -1) {
                        gp4::thiscall_<0x005bf820, int>(c, sel);
                    } else {
                        gp4::thiscall_<0x005bf9a0, int>(c);
                    }
                    handled = 0;
                    if (self->Mode10 == 1) CloseSend(self, self->Current1c);
                } else if (c->Type30 == 4) {
                    Send(c, 5);
                } else if (self->Mode10 == 1) {
                    CloseSwitch(self, c);
                }
            }
            break;
        case 2:
            if (handled) {
                Unknown_005c1360_Node* c = self->Current1c;
                if (c->Link1c != 0) {
                    Move(self, &Unknown_005c1360_Node::Link1c, false);
                } else if (c->Type30 == 3) {
                    if (sel != -1) {
                        gp4::thiscall_<0x005bf820, int>(c, sel);
                    } else {
                        gp4::thiscall_<0x005bfa90, int>(c);
                    }
                    handled = 0;
                    if (self->Mode10 == 1) CloseSwitch(self, self->Current1c);
                } else if (c->Type30 == 4) {
                    Send(c, 5);
                } else if (self->Mode10 == 1) {
                    CloseSend(self, c);
                }
            }
            break;
        }
    }

    Unknown_005c1360_Node* now = self->Current1c;
    if (now == nullptr || self->Flag08 != 0) return (reinterpret_cast<uint32_t>(now) & 0xffffff00) | 1;
    // The callers read all of eax: the low byte is the result, the rest is the last value left there.
    uint32_t last = reinterpret_cast<uint32_t>(now);
    if (handled != 0) {
        if (now->Enabled38 == 0) {
            do {
                now = now->Next0c;
                if (now == nullptr) now = self->Head18;
                self->Current1c = now;
            } while (now->Enabled38 == 0);
            last = reinterpret_cast<uint32_t>(now);
        }
        Unknown_005c1360_Node* c = self->Current1c;
        if (c != nullptr && c->Type30 == 3) {
            if (c->Flag5d4 != 0) {
                last = Send(c, 5);
            } else if (key == 5 || key == 2 || key == 4) {
                last = gp4::thiscall_<0x005bf9a0, uint32_t>(c);
            } else {
                last = gp4::thiscall_<0x005bfa90, uint32_t>(c);
            }
        } else if (c != nullptr && c->Type30 == 4) {
            last = Send(c, 5);
        } else {
            last = Send(c, 5);
        }
    }
    if (DAT_00b4763c == 0 && DAT_00b47648 == 0) {
        last = gp4::thiscall_<0x005b6be0, uint32_t>(DAT_00b47644, self->Current1c->Flag_d8 != 0 ? 1 : 0);
        DAT_00b47648 = 1;
    }
    return last & 0xffffff00;
}
GP4_IMPL(0x005c1360, FUN_005c1360,
    "thiscall(ptr[0x60]:{0x10:u32{=0,1}, 0x14:nptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32[0..3], 0x18:u32[0..3], 0x1c:u32[0..3], 0x20:u32[0..3], 0x24:u32[0..3], 0x28:u32[0..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d0:u8{=0,1}, 0x5d1:u8{=0,1}, 0x5d4:u32{=0,1}}, 0x18:nptr[0x600]:{0:u32{=0x005fa138}, 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0xd8:u32{=0,1}, 0x5d4:u32{=0,1}}, 0x1c:nptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32[0..3], 0x18:u32[0..3], 0x1c:u32[0..3], 0x20:u32[0..3], 0x24:u32[0..3], 0x28:u32[0..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d0:u8{=0,1}, 0x5d1:u8{=0,1}, 0x5d4:u32{=0,1}}, 0x48:u32[0..3]}, i32{=1,2,3,4,5,0,6}) -> u32; "
    "gfields={0x00b3d530:ptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32{=0,2,3}, 0x18:u32{=0,2,3}, 0x1c:u32{=0,2,3}, 0x20:u32{=0,2,3}, 0x24:u32{=0,2,3}, 0x28:u32[1..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d4:u32{=0,1}}, "
    "0x00b3d534:ptr[0x600]:{0:u32{=0x005fa138}, 0x14:u32{=0,3}, 0x18:u32{=0,3}, 0x1c:u32{=0,3}, 0x20:u32{=0,3}, 0x24:u32{=0,3}, 0x28:u32[1..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d4:u32{=0,1}}, "
    "0x00b3d538:ptr[0x600]:{0:u32{=0x005fa138}, 0x28:u32[1..3], 0x30:u32{=3,4,10,0}, 0x38:u32{=1}, 0x4c:u32{=2,0,1,0xa,0xb}, 0x50:u32{=0,1,2}, 0xd8:u32{=0,1}, 0x5d4:u32{=0,1}}, "
    "0x009ed5b4:u32{=0,1,3}, 0x00b4763c:u32{=0,0,1}, 0x00b47648:u8{=0,1}, 0x00b47644:ptr[0x26a8]:{0x26a0:ptr[0x10]:bytes}}")
