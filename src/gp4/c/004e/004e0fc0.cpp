#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Vec2_004e0fc0 {
    float X;
    float Y;
};
// 0x24-byte command of the stream at desc+0x14; the callees take it by value.
struct Command_004e0fc0 {
    int32_t Type;
    Vec2_004e0fc0 Target04;     // types 3, 4, 10, 13: end position
    Vec2_004e0fc0 Dir0c;        // types 3, 4, 10, 13: end direction
    int32_t Clip14;             // clip or clip-group index (1000 and up: second table)
    int32_t Unknown18;
    int32_t Repeats1c;
    int32_t Unknown20;
};
// 0x50-byte item built from one command.
struct Item_004e0fc0 {
    int32_t Type;
    int32_t StartFrame04;
    int32_t EndFrame08;
    int32_t StartStep0c;
    int32_t EndStep10;
    uint8_t Unknown14[4];
    int32_t Count18;
    int32_t* Block1c;
    Vec2_004e0fc0 StartPos20;
    Vec2_004e0fc0 EndPos28;
    Vec2_004e0fc0 StartDir30;
    Vec2_004e0fc0 EndDir38;
    int32_t Count40;
    void* Block44;
    void* Block48;
    void* Block4c;
};
struct ItemList_004e0fc0 {
    int32_t Count;
    Item_004e0fc0* Items;
};
struct Desc_004e0fc0 {
    uint8_t Unknown00[8];
    int32_t Count08;
    uint8_t Unknown0c[8];
    Command_004e0fc0* Commands14;
    uint8_t HasStart18;         // start from StartPos1c / StartDir24
    uint8_t ContinueList19;     // start where list Previous2c of `lists` ends
    uint8_t ContinueOwner1a;    // start where a list of the owner ends
    uint8_t Unknown1b;
    Vec2_004e0fc0 StartPos1c;
    Vec2_004e0fc0 StartDir24;
    int32_t Previous2c;
};
struct Owner_004e0fc0 {
    uint8_t Unknown00[0x20];
    void* Scene20;
    uint8_t Unknown24[0x14];
    ItemList_004e0fc0* Lists38;
    ItemList_004e0fc0* Lists3c;
};
#pragma pack(pop)

static inline void Item_Begin(Item_004e0fc0* item, int32_t type, int32_t frame, int32_t step) {
    item->Type = type;
    item->StartFrame04 = frame;
    item->StartStep0c = step;
}

// Builds the items of lists[index] from the command stream of `desc`: each item starts at the
// frame, step, position and direction where the previous one ended. Items of type 6 wait for the
// direction the following item starts with, so they are finished in a second pass.
// FUNCTION: GP4 0x004e0fc0
void __fastcall FUN_004e0fc0(Owner_004e0fc0* self, void* /*edx*/, int32_t arg0, int32_t slot,
                             Desc_004e0fc0* desc, ItemList_004e0fc0* lists, int32_t index,
                             int32_t ownerList) {
    Item_004e0fc0* items = lists[index].Items;
    Vec2_004e0fc0 pos;
    Vec2_004e0fc0 dir;

    if (desc->HasStart18 != 0) {
        pos = desc->StartPos1c;
        dir = desc->StartDir24;
    } else {
        pos.X = GP4_GLOBAL(float, 0x005f0420);
        pos.Y = 0.0f;
        dir.X = 0.0f;
        dir.Y = 1.0f;
    }
    if (desc->ContinueList19 != 0) {
        const ItemList_004e0fc0* list = &lists[desc->Previous2c];
        const Item_004e0fc0* last = &list->Items[list->Count - 1];
        pos = last->EndPos28;
        dir = last->EndDir38;
    }
    if (desc->ContinueOwner1a != 0) {
        const ItemList_004e0fc0* list = ownerList == -1 ? &self->Lists38[desc->Previous2c]
                                                        : &self->Lists3c[ownerList];
        const Item_004e0fc0* last = &list->Items[list->Count - 1];
        pos = last->EndPos28;
        dir = last->EndDir38;
    }

    bool hasType6 = false;
    int32_t frame = 0;
    int32_t step = 0;
    for (int32_t i = 0; i < desc->Count08; i++) {
        Item_004e0fc0* item = &items[i];
        const Command_004e0fc0* cmd = &desc->Commands14[i];
        switch (cmd->Type) {
        case 3: {
            Item_Begin(item, 3, frame, step);
            item->StartPos20 = pos;
            item->StartDir30 = dir;
            Vec2_004e0fc0 target = cmd->Target04;
            Vec2_004e0fc0 endDir = cmd->Dir0c;
            gp4::thiscall_<0x004e3220, int>(self, arg0, slot, item, pos.X, pos.Y, &target, dir.X,
                                            dir.Y, &endDir, cmd->Clip14);
            pos = item->EndPos28;
            dir = item->EndDir38;
            break;
        }
        case 10: {
            Item_Begin(item, 3, frame, step);
            item->StartPos20 = pos;
            item->StartDir30 = dir;
            Vec2_004e0fc0 target = cmd->Target04;
            Vec2_004e0fc0 endDir = cmd->Dir0c;
            gp4::thiscall_<0x004e2ad0, void>(self, arg0, slot, item, pos.X, pos.Y, &target, dir.X,
                                             dir.Y, &endDir, cmd->Clip14);
            pos = item->EndPos28;
            dir = item->EndDir38;
            break;
        }
        case 4: {
            // Like type 3, with the target given in the scene object's frame.
            Item_Begin(item, 3, frame, step);
            item->StartPos20 = pos;
            const int32_t clip = cmd->Clip14;
            Vec2_004e0fc0 target;
            Vec2_004e0fc0 endDir;
            gp4::thiscall_<0x004de9c0, void>(self->Scene20, arg0, cmd->Target04.X, cmd->Target04.Y,
                                             cmd->Dir0c.X, cmd->Dir0c.Y, &target, &endDir);
            gp4::thiscall_<0x004e3220, int>(self, arg0, slot, item, pos.X, pos.Y, &target, dir.X,
                                            dir.Y, &endDir, clip);
            pos = item->EndPos28;
            dir = item->EndDir38;
            break;
        }
        case 5:
            Item_Begin(item, 5, frame, step);
            item->StartPos20 = pos;
            item->StartDir30 = dir;
            gp4::stdcall_<0x004e1f10, void>(item, *cmd);
            pos = item->StartPos20;
            dir = item->EndDir38;
            break;
        case 6:
            Item_Begin(item, 6, frame, step);
            item->StartPos20 = pos;
            item->StartDir30 = dir;
            item->EndStep10 = step + 1;
            hasType6 = true;
            // The original tests for the second clip table but computes the same length.
            if (cmd->Clip14 < 1000)
                item->EndFrame08 = cmd->Repeats1c * 100000 + frame;
            else
                item->EndFrame08 = cmd->Repeats1c * 100000 + frame;
            break;
        case 8:
            Item_Begin(item, 8, frame, step);
            item->StartPos20 = pos;
            item->StartDir30 = dir;
            item->EndDir38 = dir;
            gp4::stdcall_<0x004e1d40, void>(item, *cmd);
            pos = item->EndPos28;
            dir = item->EndDir38;
            break;
        case 9:
            Item_Begin(item, 9, frame, step);
            gp4::thiscall_<0x004e1970, void>(self, item, *cmd, slot);
            pos = item->EndPos28;
            dir = item->EndDir38;
            break;
        case 11:
            Item_Begin(item, 11, frame, step);
            item->StartPos20 = pos;
            item->StartDir30 = dir;
            gp4::thiscall_<0x004e1660, void>(self, item, cmd->Clip14);
            item->Count18 = 1;
            pos = item->EndPos28;
            dir = item->EndDir38;
            break;
        case 13: {
            Item_Begin(item, 13, frame, step);
            item->StartPos20 = cmd->Target04;
            item->StartDir30 = cmd->Dir0c;
            item->Count18 = 2;
            void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
            item->Block1c = (int32_t*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(heap, 0, 8);
            item->Block1c[0] = arg0;
            item->Block1c[1] = desc->Commands14[0].Clip14;   // the first command's, not this one's
            item->Count40 = 0;
            item->Block48 = 0;
            item->Block4c = 0;
            item->Block44 = 0;
            pos = item->StartPos20;
            dir = item->StartDir30;
            break;
        }
        case 14:
            Item_Begin(item, 14, frame, step);
            item->StartPos20 = pos;
            item->StartDir30 = dir;
            gp4::stdcall_<0x004e1830, void>(item, cmd->Clip14, cmd->Unknown18);
            item->EndPos28 = pos;
            item->EndDir38 = dir;
            break;
        default:
            break;
        }
        frame = item->EndFrame08;
        step = item->EndStep10;
    }

    if (hasType6) {
        for (int32_t i = 0; i < desc->Count08 - 1; i++) {
            Item_004e0fc0* item = &items[i];
            if (item->Type == 6) {
                item->EndDir38 = items[i + 1].StartDir30;
                desc->Commands14[i].Dir0c = item->EndDir38;
                gp4::stdcall_<0x004e1f10, void>(item, desc->Commands14[i]);
            }
        }
    }
}
// Commands 0, 2 and 3 of the stream draw the path types (clip group 0..2), commands 1, 4 and 5 the
// clip types (clip 0..2 or 1000..1001); command 0 is also drawn as a lone type 6. End positions differ per command: a path whose two ends
// coincide has no direction. The scene object's graph is empty (its counts at +0x80/+0x81 are 0).
GP4_IMPL(0x004e0fc0, FUN_004e0fc0,
         "thiscall(ptr[0x80]:{"
         "0x04:ptr[0x800]:f32{=0.0,1.0,-1.0,0.5}, 0x08:ptr[0x800]:f32{=0.0,1.0,-1.0,0.5}, 0x0c:i32[0..8], "
         "0x18:ptr[0x80]:{0*3/0x28:i32{=0,1,3}, 4*3/0x28:i32[1..4], 0x10*3/0x28:i32[0..500], "
         "0x20*3/0x28:ptr[8]:{0*2/4:ptr[0x20]:f32{=0.1,0.3,0.6,-0.2}}, 0x24*3/0x28:ptr[0x38]:f32{=0.37,-0.83,1.21,-1.57}}, "
         "0x1c:ptr[0x200]:{0x10*9/0x28:i32[1..8], 0x14*9/0x28:ptr[0x40]:{0:f32{=1.0},4:f32{=2.0},8:f32{=4.0},0xc:f32{=5.0}}, "
         "0x18*9/0x28:f32{=0.25,0.5,1.0,2.0}, 0x1c*9/0x28:ptr[0x40]:{0:i32{=0},4:i32{=3},8:i32{=7},0xc:i32{=12},0x10:i32{=10000}}, "
         "0x20*9/0x28:ptr[8]:{0*2/4:ptr[0x20]:f32{=0.1,0.3,0.6,-0.2}}}, "
         "0x20:ptr[0x100]:{0x08:ptr[0x20]:bytes, 0x0c:ptr[0x40]:bytes, 0x28:f32{=0.6,-0.9}, 0x30:f32{=0.35,-0.45}, "
         "0x48:f32{=0.55,-0.75}, 0x50:f32{=0.8,-0.65}, 0x68:f32{=11.3,-12.7}, 0x70:f32{=13.1,-10.9}, 0x80:u8{=0}, 0x81:u8{=0}}, "
         "0x38:ptr[0x10]:{0*2/8:i32[1..6], 4*2/8:ptr[0x1e0]:f32{=0.61,-0.83,1.13,-1.41}}, "
         "0x3c:ptr[0x10]:{0*2/8:i32[1..6], 4*2/8:ptr[0x1e0]:f32{=0.62,-0.84,1.14,-1.42}}, "
         "0x48:ptr[0x280]:{0*160/4:f32{=0.1,0.3,0.6,-0.2}, 0x28*4/0xa0:i32[0..1], 0x38*4/0xa0:i32[0..20], "
         "0x90*4/0xa0:ptr[0x60]:f32{=0.1,0.3,0.6,-0.2}, 0x94*4/0xa0:nptr[0x60]:bytes}, "
         "0x4c:ptr[0x80]:{0x1c*4/0x20:ptr[0x10]:{4:ptr[0xa8]:{0x14*2/0x50:f32{=0.5,1.0,2.0}, 0x18*2/0x50:i32[2..4], "
         "0x1c*2/0x50:ptr[0x20]:i32[0..8], 0x44*2/0x50:ptr[0x40]:{0:f32{=0.0},4:f32{=2.0},8:f32{=4.0},0xc:f32{=8.0},0x10:f32{=10000.0}}, "
         "0x48*2/0x50:ptr[0x40]:{0*16/4:f32{=0.0,1.0,-1.0,0.5,3.0}}, 0x4c*2/0x50:ptr[0x80]:{0*24/4:f32{=0.1,1.0,-1.0,0.5}}}}}}, "
         "i32[0..3], i32[0..3], "
         "ptr[0x30]:{8:i32[0..6], 0x14:ptr[0xd8]:{"
         "0:u32{=3,4,10,11,6,7,15}, 0x6c:u32{=3,4,10,11,7,2},0x48:u32{=3,4,10,11}, 0x24:u32{=5,6,8,9,13,14}, 0x90*2/0x24:u32{=5,6,8,9,12,13,14}, "
         "4:f32{=2.25,3.5}, 8:f32{=4.75,-3.25}, 0x4c:f32{=-5.5,6.25}, 0x50:f32{=5.75,-6.75}, 0x70:f32{=8.5,-7.75}, 0x74:f32{=9.25,-8.25}, "
         "0x28:f32{=0.63,-1.31}, 0x2c:f32{=0.71,-0.93}, 0x94*2/0x24:f32{=0.67,-1.37}, 0x98*2/0x24:f32{=0.73,-0.97}, "
         "0xc*6/0x24:f32{=0.6,-0.6,0.8,-0.8}, 0x10*6/0x24:f32{=0.6,-0.6,0.8,-0.8}, "
         "0x14*6/0x24:i32{=0,1,2}, 0x38:i32{=0,1,2,1000,1001}, 0xa4*2/0x24:i32{=0,1,2,1000,1001}, "
         "0x18*6/0x24:i32, 0x1c*6/0x24:i32, 0x20*6/0x24:i32}, "
         "0x18:u8{=0,1}, 0x19:u8{=0,1}, 0x1a:u8{=0,1}, 0x1c:f32{=0.25,-1.5}, 0x20:f32{=0.75,-1.25}, "
         "0x24:f32{=0.6,-0.8}, 0x28:f32{=0.8,-0.6}, 0x2c:i32[0..1]}, "
         "ptr[0x10]:{0*2/8:i32[1..6], 4*2/8:ptr[0x1e0]:{0*120/4:f32{=0.64,-0.86,1.16,-1.44}, 0x1c*6/0x50:nptr[8]:bytes}}, "
         "i32[0..1], i32{=0xffffffff,0,1}) -> void; "
         "gfields={0x006627f0:f32{=1.0}, 0x006627f4:f32{=1.0}, 0x006627f8:f32{=1.0}, 0x00a96a8c:u32{=0}, "
         "0x00a539bc:ptr[0x20]:{0:u8{=1}}, 0x00a539c0:u32{=0}}")
