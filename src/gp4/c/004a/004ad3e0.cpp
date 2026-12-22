#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ObjBlock_004ad3e0 {
    int32_t (*Flags00)[5];          // records of 0x14 bytes; class flag dword at [i][1]
    uint8_t Unknown04[0x0c];
    int32_t (*Links10)[4];          // records of 0x10 bytes; [i][0] == -1 marks a root, [i][1] = next record index
    uint8_t Unknown14[4];
    char (*Names18)[0x88];          // per-object name strings
};
struct ObjRec_004ad3e0 {
    uint8_t Unknown00[8];
    ObjBlock_004ad3e0* Block08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct ObjSet_004ad3e0 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    ObjRec_004ad3e0* Records1b4;
};
struct ClassEntry_004ad3e0 {
    int32_t Flag00;
    char Name04[0xc];
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

static int local_strlen_004ad3e0(const char* s) {
    int n = 0;
    while (s[n] != 0) n++;
    return n;
}

// Assigns each object record's class flag from its name (CROWD / BESTLINE / PITLANE /
// PITVERGE / HAZE / STARTLIGHT, else the 28-entry name->flag table at 0x64bec0), then
// walks every root object's sub-LOD chain forcing the sub objects' flags equal to the
// root's, logging an error through sprintf + OutputDebugStringA on a mismatch.
// FUNCTION: GP4 0x004ad3e0
void __cdecl Track_AssignObjectClassFlags(ObjSet_004ad3e0* set) {
    char buf[256];
    OutputDebugStringA_t dbg = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    dbg(GP4_ARRAY(const char, 0x0064c140));
    uint32_t i = 0;
    while (i < set->Count1b0 && i != 0xffffffffu) {
        ObjRec_004ad3e0* rec = (i < set->Count1b0) ? set->Records1b4 + i : nullptr;
        const char* name = rec->Block08->Names18[rec->Index0c];
        i = i + 1;
        if (gp4::cdecl_<0x005eb150, int>(name, GP4_ARRAY(const char, 0x00640b10), 5) == 0) {
            rec->Block08->Flags00[rec->Index0c][1] = 0x10;
            continue;
        }
        if (gp4::cdecl_<0x005eb150, int>(name, GP4_ARRAY(const char, 0x0064c134), 8) == 0 ||
            gp4::cdecl_<0x005eb150, int>(name, GP4_ARRAY(const char, 0x0064c12c), 7) == 0 ||
            gp4::cdecl_<0x005eb150, int>(name, GP4_ARRAY(const char, 0x0064c120), 8) == 0 ||
            gp4::cdecl_<0x005eb150, int>(name, GP4_ARRAY(const char, 0x0064c118), 4) == 0) {
            rec->Block08->Flags00[rec->Index0c][1] = 0x40000;
            continue;
        }
        if (gp4::cdecl_<0x005eb150, int>(name, GP4_ARRAY(const char, 0x0064c10c), 10) == 0) {
            rec->Block08->Flags00[rec->Index0c][1] = 8;
            continue;
        }
        uint32_t t = 0;
        const char* entry = GP4_ARRAY(const char, 0x0064bec4);
        do {
            int len = local_strlen_004ad3e0(entry);
            if (gp4::cdecl_<0x005eb150, int>(name, entry, len) == 0) {
                rec->Block08->Flags00[rec->Index0c][1] = GP4_ARRAY(ClassEntry_004ad3e0, 0x0064bec0)[t].Flag00;
                break;
            }
            entry += 0x10;
            t = t + 1;
        } while (t < 0x1c);
        if (t == 0x1c) {
            dbg(GP4_ARRAY(const char, 0x0064c0d8));
            dbg(name);
            dbg(GP4_ARRAY(const char, 0x0063e31c));
        }
    }
    if (set->Count1b0 != 0) {
        ObjRec_004ad3e0* rec = set->Records1b4;
        uint32_t remaining = set->Count1b0;
        do {
            int32_t* link = rec->Block08->Links10[rec->Index0c];
            if (link[0] == -1) {
                int32_t flag = rec->Block08->Flags00[rec->Index0c][1];
                int32_t next = link[1];
                ObjRec_004ad3e0* cur = rec;
                while (next != -1) {
                    uint32_t u = (uint32_t)cur->Block08->Links10[cur->Index0c][1];
                    cur = (u < set->Count1b0) ? set->Records1b4 + u : nullptr;
                    if (flag != cur->Block08->Flags00[cur->Index0c][1]) {
                        gp4::cdecl_<0x005db088, int>(buf,
                            GP4_ARRAY(const char, 0x0064c088),
                            rec->Block08->Names18[rec->Index0c],
                            cur->Block08->Names18[cur->Index0c]);
                        dbg(buf);
                        cur->Block08->Flags00[cur->Index0c][1] = flag;
                    }
                    next = cur->Block08->Links10[cur->Index0c][1];
                }
            }
            rec = rec + 1;
            remaining = remaining - 1;
        } while (remaining != 0);
    }
    dbg(GP4_ARRAY(const char, 0x0064c080));
}
GP4_IMPL(0x004ad3e0, Track_AssignObjectClassFlags, "cdecl(ptr[0x1c0]:{0x1b0:u32{=0,9},0x1b4:ptr[0x1f0]:{0x08:ptr[0x20]:{0x00:ptr[0xc0]:{0x04:i32{=0,1}},0x10:ptr[0x90]:{0x00:i32{=0xffffffff,0},0x04:i32{=0xffffffff,1}},0x18:ptr[0x498]:{*bytes,0x00:u8{=0x43},0x01:u8{=0x52},0x02:u8{=0x4f},0x03:u8{=0x57},0x04:u8{=0x44},0x05:u8{=0x00}}},0x0c:i32{=0},0x3c:ptr[0x20]:{0x00:ptr[0xc0]:{0x18:i32{=0,1}},0x10:ptr[0x90]:{0x10:i32{=0xffffffff,0},0x14:i32{=0xffffffff,2}},0x18:ptr[0x498]:{*bytes,0x88:u8{=0x43},0x89:u8{=0x52},0x8a:u8{=0x4f},0x8b:u8{=0x57},0x8c:u8{=0x44},0x8d:u8{=0x00}}},0x40:i32{=1},0x70:ptr[0x20]:{0x00:ptr[0xc0]:{0x2c:i32{=0,1}},0x10:ptr[0x90]:{0x20:i32{=0xffffffff,0},0x24:i32{=0xffffffff,3}},0x18:ptr[0x498]:{*bytes,0x110:u8{=0x42},0x111:u8{=0x45},0x112:u8{=0x53},0x113:u8{=0x54},0x114:u8{=0x4c},0x115:u8{=0x49},0x116:u8{=0x4e},0x117:u8{=0x45},0x118:u8{=0x00}}},0x74:i32{=2},0xa4:ptr[0x20]:{0x00:ptr[0xc0]:{0x40:i32{=0,1}},0x10:ptr[0x90]:{0x30:i32{=0xffffffff,0},0x34:i32{=0xffffffff,4}},0x18:ptr[0x498]:{*bytes,0x198:u8{=0x50},0x199:u8{=0x49},0x19a:u8{=0x54},0x19b:u8{=0x4c},0x19c:u8{=0x41},0x19d:u8{=0x4e},0x19e:u8{=0x45},0x19f:u8{=0x00}}},0xa8:i32{=3},0xd8:ptr[0x20]:{0x00:ptr[0xc0]:{0x54:i32{=0,1}},0x10:ptr[0x90]:{0x40:i32{=0xffffffff,0},0x44:i32{=0xffffffff,5}},0x18:ptr[0x498]:{*bytes,0x220:u8{=0x50},0x221:u8{=0x49},0x222:u8{=0x54},0x223:u8{=0x56},0x224:u8{=0x45},0x225:u8{=0x52},0x226:u8{=0x47},0x227:u8{=0x45},0x228:u8{=0x00}}},0xdc:i32{=4},0x10c:ptr[0x20]:{0x00:ptr[0xc0]:{0x68:i32{=0,1}},0x10:ptr[0x90]:{0x50:i32{=0xffffffff,0},0x54:i32{=0xffffffff,6}},0x18:ptr[0x498]:{*bytes,0x2a8:u8{=0x48},0x2a9:u8{=0x41},0x2aa:u8{=0x5a},0x2ab:u8{=0x45},0x2ac:u8{=0x00}}},0x110:i32{=5},0x140:ptr[0x20]:{0x00:ptr[0xc0]:{0x7c:i32{=0,1}},0x10:ptr[0x90]:{0x60:i32{=0xffffffff,0},0x64:i32{=0xffffffff,7}},0x18:ptr[0x498]:{*bytes,0x330:u8{=0x53},0x331:u8{=0x54},0x332:u8{=0x41},0x333:u8{=0x52},0x334:u8{=0x54},0x335:u8{=0x4c},0x336:u8{=0x49},0x337:u8{=0x47},0x338:u8{=0x48},0x339:u8{=0x54},0x33a:u8{=0x00}}},0x144:i32{=6},0x174:ptr[0x20]:{0x00:ptr[0xc0]:{0x90:i32{=0,1}},0x10:ptr[0x90]:{0x70:i32{=0xffffffff,0},0x74:i32{=0xffffffff,8}},0x18:ptr[0x498]:{*bytes,0x3b8:u8{=0x46},0x3b9:u8{=0x45},0x3ba:u8{=0x4e},0x3bb:u8{=0x43},0x3bc:u8{=0x45},0x3bd:u8{=0x00}}},0x178:i32{=7},0x1a8:ptr[0x20]:{0x00:ptr[0xc0]:{0xa4:i32{=0,1}},0x10:ptr[0x90]:{0x80:i32{=0xffffffff,0},0x84:i32{=0xffffffff}},0x18:ptr[0x498]:{*bytes,0x440:u8{=0x01},0x441:u8{=0x00}}},0x1ac:i32{=8}}}) -> void")
