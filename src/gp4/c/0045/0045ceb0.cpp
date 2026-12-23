#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct FlagRec_0045ceb0 {   // 0x14 bytes
    uint32_t Flags00;
    uint32_t Mask04;
    uint8_t Unknown08[0xc];
};
struct Bounds_0045ceb0 {    // 0x3c bytes
    uint8_t Unknown00[4];
    float Radius04;
    float Center08[3];
    float Min14[3];
    float Max20[3];
    uint8_t Unknown2c[0x10];
};
struct Matrix_0045ceb0 {
    uint32_t M[16];
};
struct Part94_0045ceb0 {    // 0x94 bytes
    uint8_t Unknown00[0xc];
    Matrix_0045ceb0 Matrix0c;
    uint8_t Unknown4c[0x48];
};
struct Chain_0045ceb0 {     // 0x10 bytes
    int32_t Unknown00;
    int32_t Next04;
    uint8_t Unknown08[8];
};
struct Table_0045ceb0 {
    FlagRec_0045ceb0* Flags00;
    Bounds_0045ceb0* Bounds04;
    Part94_0045ceb0* Parts08;
    uint8_t Unknown0c[4];
    Chain_0045ceb0* Chain10;
};
struct Link_0045ceb0 {      // 0x34 bytes
    uint8_t Unknown00[8];
    Table_0045ceb0* Table08;
    int32_t Index0c;
    uint8_t Unknown10[4];
    int32_t HasBounds14;
    uint8_t Unknown18[0x1c];
};
struct View_0045ceb0 {
    uint8_t Unknown00[0x570];
    uint32_t Mask570;
};
struct Owner_0045ceb0 {
    uint8_t Unknown000[0x1ac];
    View_0045ceb0* View1ac;
    uint32_t Count1b0;
    Link_0045ceb0* Links1b4;
    uint8_t Unknown1b8[0x44];
    int32_t Active1fc;
};
struct Node_0045ceb0 {      // 0x3c bytes
    int32_t Child00[2];
    int32_t First08;        // Child00[2] of an inner node
    int32_t Count0c;        // Child00[3] of an inner node
    float Center10[3];
    float Radius1c;
    float Min20[3];
    float Max2c[3];
    uint8_t Culled38;
    uint8_t Unknown39[3];
};
struct Unknown_0045ceb0 {
    uint8_t Unknown00[4];
    Owner_0045ceb0* Owner04;
    uint8_t Unknown08[4];
    Node_0045ceb0* Nodes0c;
    uint8_t Unknown10[0x10];
    int32_t* Indices20;
    uint8_t UseBounds24;
    uint8_t ShowAll25;
    uint8_t NoChain26;
};
struct Vec3_0045ceb0 {
    float V[3];
};
#pragma pack(pop)

static float CopyFloat_0045ceb0(const float& x) {
    return gp4::x87::narrow_f32(gp4::x87::ext_f32(x));
}

static Link_0045ceb0* LinkAt_0045ceb0(Owner_0045ceb0* owner, uint32_t index) {
    if (index < owner->Count1b0) return &owner->Links1b4[index];
    return 0;
}

// Sets bit 0x10 of the visibility flags along the chain starting at `index`; an index out of range marks every link.
static __forceinline void HideChain_0045ceb0(Owner_0045ceb0* owner, int32_t index) {
    if (index >= 0 && index < (int32_t)owner->Count1b0) {
        do {
            Link_0045ceb0* e = &owner->Links1b4[index];
            e->Table08->Flags00[e->Index0c].Flags00 |= 0x10;
            e = &owner->Links1b4[index];
            index = e->Table08->Chain10[e->Index0c].Next04;
        } while (index != -1);
        return;
    }
}

static __forceinline void ShowChain_0045ceb0(Owner_0045ceb0* owner, int32_t index) {
    do {
        Link_0045ceb0* e = &owner->Links1b4[index];
        e->Table08->Flags00[e->Index0c].Flags00 &= ~0x10u;
        e = &owner->Links1b4[index];
        index = e->Table08->Chain10[e->Index0c].Next04;
    } while (index != -1);
}

// Frustum-culls node `node` of the 0x3c-byte-record tree at +0x0c. A culled node marks the links of the
// `leafCount` leaves from `leaf` as hidden; a fully visible one draws them; a straddling one recurses or
// tests each of its own links.
// FUNCTION: GP4 0x0045ceb0
void __fastcall FUN_0045ceb0(Unknown_0045ceb0* self, void* /*edx*/, uint8_t* view, int32_t node, int32_t leaf,
                             int32_t leafCount) {
    const int32_t off = node * 0x3c;
    Vec3_0045ceb0 center = *reinterpret_cast<Vec3_0045ceb0*>(
        reinterpret_cast<Node_0045ceb0*>(reinterpret_cast<uint8_t*>(self->Nodes0c) + off)->Center10);
    int result;
    if (self->UseBounds24 == 0) {
        Owner_0045ceb0* owner = self->Owner04;
        Link_0045ceb0* active = &owner->Links1b4[owner->Active1fc];
        Matrix_0045ceb0 m = active->Table08->Parts08[active->Index0c].Matrix0c;
        gp4::stdcall_<0x0055bdef, float*>(center.V, center.V, &m);
        result = gp4::cdecl_<0x00446620, int>(
            view, &reinterpret_cast<Node_0045ceb0*>(reinterpret_cast<uint8_t*>(self->Nodes0c) + off)->Radius1c,
            center.V, (float*)0, (float*)0, 0);
    } else {
        Node_0045ceb0* n = reinterpret_cast<Node_0045ceb0*>(reinterpret_cast<uint8_t*>(self->Nodes0c) + off);
        result = gp4::cdecl_<0x00446620, int>(view, &n->Radius1c, center.V, n->Min20, n->Max2c, 0);
    }

    if (result == 0) {
        reinterpret_cast<Node_0045ceb0*>(reinterpret_cast<uint8_t*>(self->Nodes0c) + off)->Culled38 = 1;
        if (leafCount != 0) {
            int32_t* cursor = &self->Nodes0c[leaf].Count0c;
            int32_t nodes = leafCount;
            do {
                if (*cursor != 0) {
                    uint32_t at = (uint32_t)cursor[-1];
                    uint32_t left = (uint32_t)*cursor;
                    do {
                        Owner_0045ceb0* owner = self->Owner04;
                        int32_t index = self->Indices20[at];
                        if (index >= 0 && index < (int32_t)owner->Count1b0) {
                            HideChain_0045ceb0(owner, index);
                        } else {
                            for (int32_t i = 0; i < (int32_t)owner->Count1b0; ++i) {
                                gp4::thiscall_<0x0044c480, void>(&owner->Links1b4[i], 0x10u, 1);
                            }
                        }
                        ++at;
                    } while (--left != 0);
                }
                cursor += 0xf;
            } while (--nodes != 0);
        }
        return;
    }

    reinterpret_cast<Node_0045ceb0*>(reinterpret_cast<uint8_t*>(self->Nodes0c) + off)->Culled38 = 0;
    if (result == 2) {
        Node_0045ceb0* first = &self->Nodes0c[leaf];
        const uint32_t mask = self->Owner04->View1ac->Mask570;
        if (leafCount != 0) {
            float radius = 0.0f;
            int32_t* cursor = &first->Count0c;
            int32_t nodes = leafCount;
            do {
                if (*cursor != 0) {
                    uint32_t at = (uint32_t)cursor[-1];
                    uint32_t left = (uint32_t)*cursor;
                    do {
                        Link_0045ceb0* e = LinkAt_0045ceb0(self->Owner04, (uint32_t)self->Indices20[at]);
                        if (self->ShowAll25 != 0 || !(e->Table08->Flags00[e->Index0c].Flags00 & 0x10)) {
                            if (e->Table08->Flags00[e->Index0c].Mask04 & mask) {
                                if (self->UseBounds24 != 0) {
                                    if (e->HasBounds14 != 0) {
                                        center = *reinterpret_cast<Vec3_0045ceb0*>(
                                            e->Table08->Bounds04[e->Index0c].Center08);
                                        radius = CopyFloat_0045ceb0(e->Table08->Bounds04[e->Index0c].Radius04);
                                    }
                                } else {
                                    gp4::thiscall_<0x0045b260, int>(e, center.V, &radius);
                                }
                                Owner_0045ceb0* owner = self->Owner04;
                                int32_t index = self->Indices20[at];
                                if (index >= 0 && index < (int32_t)owner->Count1b0) {
                                    ShowChain_0045ceb0(owner, index);
                                } else {
                                    for (int32_t i = 0; i < (int32_t)owner->Count1b0; ++i) {
                                        gp4::thiscall_<0x0044c480, void>(&owner->Links1b4[i], 0x10u, 0);
                                    }
                                }
                                gp4::thiscall_<0x00458d50, void>(self->Owner04, view, self->Indices20[at], center.V,
                                                                 radius);
                            }
                        }
                        ++at;
                    } while (--left != 0);
                }
                cursor += 0xf;
            } while (--nodes != 0);
        }
        return;
    }

    Node_0045ceb0* n = reinterpret_cast<Node_0045ceb0*>(reinterpret_cast<uint8_t*>(self->Nodes0c) + off);
    if (n->Child00[0] != -1) {
        const int32_t quarter = leafCount / 4;
        const int32_t* child = n->Child00;
        for (int k = 4; k != 0; --k) {
            if (*child != -2) {
                gp4::thiscall_<0x0045ceb0, void>(self, view, *child, leaf, quarter);
            }
            ++child;
            leaf += quarter;
        }
        return;
    }

    if (self->NoChain26 != 0 && self->ShowAll25 == 0) {
        uint32_t at = (uint32_t)n->First08;
        uint32_t left = (uint32_t)n->Count0c;
        const uint32_t mask = self->Owner04->View1ac->Mask570;
        if (left != 0) {
            float radius = 0.0f;
            do {
                Link_0045ceb0* e = LinkAt_0045ceb0(self->Owner04, (uint32_t)self->Indices20[at]);
                FlagRec_0045ceb0* flags = &e->Table08->Flags00[e->Index0c];
                if (!(flags->Flags00 & 0x10) && (flags->Mask04 & mask)) {
                    if (self->UseBounds24 != 0) {
                        if (e->HasBounds14 != 0) {
                            center = *reinterpret_cast<Vec3_0045ceb0*>(e->Table08->Bounds04[e->Index0c].Center08);
                            radius = CopyFloat_0045ceb0(e->Table08->Bounds04[e->Index0c].Radius04);
                        }
                    } else {
                        gp4::thiscall_<0x0045b260, int>(e, center.V, &radius);
                    }
                    gp4::thiscall_<0x00458d50, void>(self->Owner04, view, self->Indices20[at], center.V, radius);
                }
                ++at;
            } while (--left != 0);
        }
        return;
    }

    uint32_t at = (uint32_t)n->First08;
    uint32_t left = (uint32_t)n->Count0c;
    const uint32_t mask = self->Owner04->View1ac->Mask570;
    if (left == 0) return;
    float radius = 0.0f;
    Vec3_0045ceb0 point;
    Vec3_0045ceb0 lo;
    Vec3_0045ceb0 hi;
    do {
        Link_0045ceb0* e = LinkAt_0045ceb0(self->Owner04, (uint32_t)self->Indices20[at]);
        if (self->ShowAll25 != 0 || !(e->Table08->Flags00[e->Index0c].Flags00 & 0x10)) {
            if (e->Table08->Flags00[e->Index0c].Mask04 & mask) {
                int visible;
                if (self->UseBounds24 != 0) {
                    if (e->HasBounds14 != 0) {
                        point = *reinterpret_cast<Vec3_0045ceb0*>(e->Table08->Bounds04[e->Index0c].Center08);
                        radius = CopyFloat_0045ceb0(e->Table08->Bounds04[e->Index0c].Radius04);
                    }
                    if (e->HasBounds14 != 0) {
                        lo = *reinterpret_cast<Vec3_0045ceb0*>(e->Table08->Bounds04[e->Index0c].Min14);
                        hi = *reinterpret_cast<Vec3_0045ceb0*>(e->Table08->Bounds04[e->Index0c].Max20);
                    }
                    lo.V[0] = point.V[0] + lo.V[0];
                    lo.V[1] = lo.V[1] + point.V[1];
                    lo.V[2] = lo.V[2] + point.V[2];
                    hi.V[0] = hi.V[0] + point.V[0];
                    hi.V[1] = hi.V[1] + point.V[1];
                    hi.V[2] = hi.V[2] + point.V[2];
                    visible = gp4::cdecl_<0x00446620, int>(view, &radius, point.V, lo.V, hi.V, 0);
                } else {
                    gp4::thiscall_<0x0045b260, int>(e, point.V, &radius);
                    visible = gp4::cdecl_<0x00446620, int>(view, &radius, point.V, (float*)0, (float*)0, 0);
                }
                Owner_0045ceb0* owner = self->Owner04;
                int32_t index = self->Indices20[at];
                if (visible == 0) {
                    if (index >= 0 && index < (int32_t)owner->Count1b0) {
                        HideChain_0045ceb0(owner, index);
                    } else {
                        for (int32_t i = 0; i < (int32_t)owner->Count1b0; ++i) {
                            Link_0045ceb0* l = &owner->Links1b4[i];
                            l->Table08->Flags00[l->Index0c].Flags00 |= 0x10;
                        }
                    }
                } else {
                    if (index >= 0 && index < (int32_t)owner->Count1b0) {
                        ShowChain_0045ceb0(owner, index);
                    } else {
                        for (int32_t i = 0; i < (int32_t)owner->Count1b0; ++i) {
                            Link_0045ceb0* l = &owner->Links1b4[i];
                            l->Table08->Flags00[l->Index0c].Flags00 &= ~0x10u;
                        }
                    }
                    gp4::thiscall_<0x00458d50, void>(self->Owner04, view, self->Indices20[at], point.V, radius);
                }
            }
        }
        ++at;
    } while (--left != 0);
}
GP4_IMPL(0x0045ceb0, FUN_0045ceb0,
         "thiscall(ptr[0x28]:{4:ptr[0x2a0]:{0x1ac:ptr[0x578]:{0x570:u32{=0,1,3,0xffffffff}},0x1b0:u32{=2},0x1b4:ptr[0x68]:{0x08:ptr[0x18]:{0:ptr[0x28]:{0*2/0x14:u32{=0,0x10,0x40},4*2/0x14:u32{=0,1,2,3},0x10*2/0x14:f32{=0.25,1.0,2.0}},4:u32{=0x00a49000},8:ptr[0x128]:{0x0c*16/4:f32{=0.0,1.0,-1.0},0x8c*2/0x94:ptr[0x48]:{0*16/4:f32{=0.0,1.0,-1.0}},0x90*2/0x94:u8{=0,1}},0x10:ptr[0x28]:{0x04:i32{=-1,1},0x14:i32{=-1}}},0x0c:i32{=0},0x14:u32{=1},0x3c:ptr[0x18]:{0:ptr[0x28]:{0*2/0x14:u32{=0,0x10,0x40},4*2/0x14:u32{=0,1,2,3},0x10*2/0x14:f32{=0.25,1.0,2.0}},4:ptr[0x78]:{4*2/0x3c:f32{=0.5,1.0,2.0},8*2/0x3c:f32{=0.0,1.0,-1.0},0xc*2/0x3c:f32{=0.0,1.0,-1.0},0x10*2/0x3c:f32{=0.0,1.0,-1.0},0x14*2/0x3c:f32{=-1.0,0.0},0x18*2/0x3c:f32{=-1.0,0.0},0x1c*2/0x3c:f32{=-1.0,0.0},0x20*2/0x3c:f32{=1.0,0.5},0x24*2/0x3c:f32{=1.0,0.5},0x28*2/0x3c:f32{=1.0,0.5},0x38*2/0x3c:u8{=0,1}},8:ptr[0x128]:{0x0c*16/4:f32{=0.0,1.0,-1.0},0x8c*2/0x94:ptr[0x48]:{0*16/4:f32{=0.0,1.0,-1.0}},0x90*2/0x94:u8{=0,1}},0x10:ptr[0x28]:{0x04:i32{=-1},0x14:i32{=-1}}},0x40:i32{=1},0x48:u32{=1}},0x1b8:ptr[0x50]+0x14:{0*4/0x14:u32{=0,0x10}},0x1bc:ptr[0xf0]:{0x04*4/0x3c:u32{0x00000000,0x3f000000,0x3f800000,0x42c80000}},0x1c8:ptr[0x50]+0x10:{0x10:i32{=-1,0},0x14:i32{=-1,1},0x20:i32{=-1,1},0x24:i32{=-1},0x08*4/0x10:u32{0xc2c80000,0x38d1b717,0x00000000,0x3f800000,0x42c80000},0x0c*4/0x10:f32},0x1fc:i32{=0,1},0x280:f32{=0.0,0.001,0.5,1.0,10.0},0x284:f32{=0.0,0.001,0.5,1.0,100.0},0x28c:u32{0xbf800000,0x00000000,0x3f000000,0x3f800000,0x42c80000},0x290:u32{0x00000000,0x3f800000,0x41200000,0x42c80000}},0xc:ptr[0x2d0]:{0x00:i32{=1,1,1,-2},0x04:i32{=2,2,-2},0x08:i32{=3,3,4},0x0c:i32{=4,2},0x3c*11/0x3c:i32{=-1},0x44:i32{=0},0x80*3/0x3c:i32{=2,3},0x48*4/0x3c:i32{=0,1,1,1},0x134*4/0x3c:i32{=2,3},0x138*4/0x3c:i32{=1,2},0x224*3/0x3c:i32{=6},0x228*3/0x3c:i32{=1,2},0x10*12/0x3c:f32{=0.0,1.0,-1.0},0x14*12/0x3c:f32{=0.0,1.0,-1.0},0x18*12/0x3c:f32{=0.0,1.0,-1.0},0x1c*12/0x3c:f32{=1.0,2.0,3.0},0x20*12/0x3c:f32{=-1.0,0.0},0x24*12/0x3c:f32{=-1.0,0.0},0x28*12/0x3c:f32{=-1.0,0.0},0x2c*12/0x3c:f32{=1.0,0.5},0x30*12/0x3c:f32{=1.0,0.5},0x34*12/0x3c:f32{=1.0,0.5}},0x20:u32{=0x00a49000},0x24:u8{=0,0,0,1},0x25:u8{=0,1},0x26:u8{=0,1}}, ptr[0xc0]:{0x00*5/0x10:f32{=0.0,1.0,-1.0},0x04*5/0x10:f32{=0.0,1.0,-1.0},0x08*5/0x10:f32{=0.0,1.0,-1.0},0x0c*5/0x10:f32{=-10.0,-10.0,-10.0,-10.0,-10.0,-1.5,-1.5,0.0},0x60*10/4:i32{=0,1,2,3,4,5,6,7},0x90:f32{=0.5,1.0},0xac*3/4:f32{=0.0,1.0,-1.0,42.0}}, i32{=0,1,1,2,2}, i32{=1,2,3}, i32{=0,1,2,3}) -> void; gfields={0x00a49000:i32{=0,0,0,1},0x00a49004:u32{=0x80000000},0x00a49008*4/4:i32{=0,1},0x00a49018*2/4:i32{=0,1},0x00a49038:u8{=0,1},0x00a4903c:i32{=0},0x00a49040:f32{=0.5,1.0},0x00a49044*3/4:f32{=0.0,1.0,-1.0},0x00a49074:u8{=0,1}}")
