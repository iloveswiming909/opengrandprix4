#include <gp4/gp4.h>

#pragma pack(push, 1)
struct MenuAction_005d1e30 {
    uint8_t Unknown00[8];
    MenuAction_005d1e30* Next08;
    uint8_t Unknown0c[4];
    int32_t Kind10;
    uint8_t Unknown14[8];
    int32_t Last1c;
    uint8_t Unknown20[0x59];
    uint8_t Reached79;
};
struct MenuActionList_005d1e30 {
    uint8_t Unknown00[8];
    uint8_t Flag08;
    uint8_t Unknown09[3];
    MenuAction_005d1e30* Head0c;
};
#pragma pack(pop)

// Runs an action list from `node`: 0x005d1810 classifies each record as a plain action (dispatched by 0x005d09b0
// only when `active`), an "if"/"else if" that holds or fails, an "else" or an "end". The body of a branch is run by
// a recursive call, active or not, that stops at the closing record: a closing record met for the first time is
// marked (+0x79) and returned, and the caller resumes from it. Kind 0x16 jumps back to the list's kind 0x17 record.
// FUNCTION: GP4 0x005d1e30
void __cdecl FUN_005d1e30(gp4::Regs* r, MenuAction_005d1e30* node, int32_t active, uint32_t a, uint32_t b) {
    MenuActionList_005d1e30* self = reinterpret_cast<MenuActionList_005d1e30*>(r->ecx);
    gp4::Regs c = *r;
    bool branchTaken = false;
    uint32_t result = 0;
    while (node != nullptr) {
        if (node->Kind10 == 0x17) {
            node = node->Next08;
        }
        c.ecx = reinterpret_cast<uint32_t>(node);
        gp4::call_regs(0x005d1810, c);
        const uint32_t role = c.eax;
        bool enter = false;
        if (role == 0) {
            if (static_cast<uint8_t>(active) != 0) {
                if (node->Kind10 == 0x16) {
                    node = self->Head0c;
                    while (node != nullptr && node->Kind10 != 0x17) {
                        node = node->Next08;
                    }
                    continue;
                }
                const uint32_t args[2] = {a, b};
                c.ecx = reinterpret_cast<uint32_t>(node);
                gp4::call_regs_stdcall(0x005d09b0, c, args);
                if (static_cast<uint8_t>(c.eax) != 0) {
                    self->Flag08 = 1;
                }
                if (node->Last1c != 0) {
                    break;
                }
            }
            node = node->Next08;
            continue;
        }
        if (role > 6) {
            continue;
        }
        if (role >= 3) {
            if (node->Reached79 == 0) {
                node->Reached79 = 1;
                result = reinterpret_cast<uint32_t>(node);
                break;
            }
            node->Reached79 = 0;
        }
        if (role == 3) {
            node = node->Next08;
            branchTaken = false;
            continue;
        }
        if (role == 1) {
            enter = true;
        } else if (role == 4 || role == 5) {
            enter = !branchTaken;
        }
        if (!enter && role != 6) {
            c.edx = reinterpret_cast<uint32_t>(node->Next08);
        }
        const uint32_t args[4] = {reinterpret_cast<uint32_t>(node->Next08),
                                  enter ? static_cast<uint32_t>(active) : 0u, a, b};
        c.ecx = reinterpret_cast<uint32_t>(self);
        gp4::call_regs_stdcall(0x005d1e30, c, args);
        node = reinterpret_cast<MenuAction_005d1e30*>(c.eax);
        if (enter) {
            branchTaken = true;
        }
    }
    r->eax = result;
    r->edx = c.edx;
}
GP4_IMPL(0x005d1e30, FUN_005d1e30,
         "regs(ecx:ptr[0x20]:{8:u8{=0,1}, 0xc:nptr[0x100]:{0x10:i32{=0x26,0x10,0x17,0x17}, "
         "8:ptr[0x100]:{0x10:i32{=0x17,0x17,0x1c}, 8:ptr[0x100]:{0x10:i32{=0x1c,0x12,0x26}, 0x1c:u32{=0,1}, 0x79:u8{=0,1}, "
         "8:nptr[0x100]:{0x10:i32{=0x12,0x1c}, 0x1c:u32{=0,1}, 0x79:u8{=0,1}, 8:u32{=0}}}}}}, edx:u32, "
         "arg0:nptr[0x100]:{0x10:i32{=0x10,0x10,0x10,0x10,0x11,0x12,0x13,0x16,0x17,0x25,0x1c}, 0x18:u32{=0,1,2,3}, "
         "0x1c:u32{=0,0,0,1}, 0x54:u8{=0}, 0x60:u32{=1,1,2,3,4,5}, 0x64:i32{=1,4,6,8,10}, 0x68:i32{=0,1,-1,2}, "
         "0x6c:i32{=0,1,-1,2}, 0x70:u8{=0,1}, 0x74:u32{=0}, 0x78:u8{=0,1}, 0x79:u8{=0,1}, "
         "8:ptr[0x100]:{0x10:i32{=0x1c,0x1c,8,0x25,0x10,0x16,0x17}, 0x18:u32{=0,1,2,3}, "
         "0x1c:u32{=0,0,0,0,0,1}, 0x54:u8{=0}, 0x60:u32{=1,2,3}, 0x64:i32{=4,6}, 0x68:i32{=0,1,-1,2}, "
         "0x6c:i32{=0,1,-1,2}, 0x70:u8{=0,1}, 0x74:u32{=0}, 0x78:u8{=0,1}, 0x79:u8{=0}, "
         "8:ptr[0x100]:{0x10:i32{=0x11,0x13,0x13,0x12,0x12}, 0x60:u32{=1,2,3}, 0x64:i32{=4,6}, 0x68:i32{=0,1,-1,2}, "
         "0x6c:i32{=0,1,-1,2}, 0x70:u8{=0,1}, 0x74:u32{=0}, 0x78:u8{=0,1}, 0x79:u8{=0,0,0,1}, "
         "8:ptr[0x100]:{0x10:i32{=0x1c,8,0x26,0x16}, 0x18:u32{=0,1,2,3}, 0x1c:u32{=0,0,0,0,0,1}, 0x54:u8{=0}, "
         "8:nptr[0x100]:{0x10:i32{=0x12,0x12,0x12,0x11,0x13}, 0x60:u32{=1,2,3}, 0x64:i32{=4,6}, 0x68:i32{=0,1,-1,2}, "
         "0x6c:i32{=0,1,-1,2}, 0x70:u8{=0,1}, 0x74:u32{=0}, 0x78:u8{=0,1}, 0x79:u8{=0,0,0,1}, "
         "8:nptr[0x100]:{0x10:i32{=0x1c,8,0x26}, 0x1c:u32{=0,1}, 0x54:u8{=0}, 8:u32{=0}}}}}}}, "
         "arg1:u32{=1,1,1,0,0x100}, arg2:u32{=0,1,2}, arg3:u32{=0,1}) -> (eax, edx); pop=16; cases=200; "
         "globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c; comfail=off; "
         "gfields={0x00b2e5b4:ptr[0x120]:{0:u32, 8:u32{=0}, 0x10c:i32[2..9], 0x114:i32{=1}, 4:ptr[0x120]:{0:u32, "
         "0x10c:i32[2..9], 0x114:i32{=2}, 4:ptr[0x120]:{0:u32, 4:u32{=0}, 0x10c:i32[2..9], 0x114:i32{=3}}}}}")
