#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Unknown_00455200 {
    uint8_t Unknown00[0x14];
    uint32_t Version14;
    uint8_t Unknown18[0x198];
    uint32_t Count1b0;
    uint8_t* Elements1b4;
    uint8_t* Table1b8;
    uint8_t* Records1bc;
    uint8_t* MatrixRecs1c0;
    uint8_t* Triples1c4;
    uint8_t* Records1c8;
    uint8_t* Records1cc;
    uint8_t* Names1d0;
    uint8_t Unknown1d4[0x10];
    uint32_t* Bitmask1e4;
    uint32_t BitmaskCount1e8;
    uint8_t Unknown1ec[0x10];
    int32_t FirstFree1fc;
    uint8_t Unknown200[0x1c];
    void* Parser21c;
    uint8_t Unknown220[0x74];
    uint8_t Flag294;
};

// One 0x34-byte element of the count-prefixed vector at +0x1b4: constructed by the CRT vector
// iterator 0x005dbb2e running ctor 0x0045afb0 (vtable 0x005f05bc, +4 cleared), then 0x0045afc0
// stores its three arguments at +4/+8/+0xc (+8 = &self->Table1b8, +0xc = element index).
struct Element_00455200 {
    uint32_t Vtable00;
    int32_t Owner04;
    uint32_t* Table08;
    int32_t Index0c;
};
#pragma pack(pop)

static int Fail_00455200(gp4::Regs& c) { return static_cast<int>(c.eax & 0xffffff00u); }

static bool Peek_00455200(gp4::Regs& c, void* parser, uint32_t tok) {
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    return c.eax == tok;
}

static void Commit_00455200(gp4::Regs& c, void* parser) {
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
}

// Reads a counted list of records from the token parser at +0x21c (a section of the
// GP4MESHBIN/GP4MESHTXT file format; reached only from 0x00456650). Expects index 0x11, reads the
// record count into +0x1b0, allocates seven parallel arrays (+0x1b8..+0x1d0) plus a count-prefixed
// vector of 0x34-byte elements at +0x1b4 (ctor 0x0045afb0, dtor 0x0045afe0), runs 0x0045afc0 on each
// element, allocates the bit mask at +0x1e4, then per index reads: a 0x40-char name token into
// +0x1d0, three ints into +0x1c4, four float triples into the 4x4 matrix at +0x1c0+0xc, optionally
// (file version >= 5) a second matrix + translation at +0x1d0+0x40 after index 0x38, three floats
// into +0x1bc, one float, six floats with a negated swap (version >= 4, index 0x31), two ints and a
// float into +0x1c8 (version >= 3, index 0x30) and an optional flag dword (index 0x2c or 0x2e)
// whose bits patch the +0x1b8 record, with two extra ints at version >= 7. Returns 0 on a wrong
// index (low byte of eax cleared, as the original's xor al,al), 1 at the end.
// FUNCTION: GP4 0x00455200
int __fastcall MeshBin_ReadNodeTable(Unknown_00455200* self, void* /*edx*/) {
    void* const parser = self->Parser21c;
    // eax/ecx/edx leftovers flow through the register calls exactly like the original's registers.
    gp4::Regs c = {};
    if (!Peek_00455200(c, parser, 0x11)) {
        return Fail_00455200(c);
    }
    gp4::thiscall_<0x0045a1d0, void>(parser);
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    self->Count1b0 = c.eax;
    Commit_00455200(c, parser);
    const uint32_t n = self->Count1b0;
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    self->Table1b8 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n * 0x14));
    self->Records1bc = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n * 0x3c));
    self->MatrixRecs1c0 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n * 0x94));
    self->Triples1c4 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n * 0xc));
    self->Records1c8 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n << 4));
    self->Records1cc = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n * 0x24));
    self->Names1d0 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n * 0x88));
    const uint32_t m = self->Count1b0;
    uint32_t* const block =
        static_cast<uint32_t*>(heapAlloc(getHeap(), 0, m * 0x34 + 4));
    uint8_t* elements = nullptr;
    if (block != nullptr) {
        *block = m;
        elements = reinterpret_cast<uint8_t*>(block + 1);
        gp4::stdcall_<0x005dbb2e, int32_t>(reinterpret_cast<uint32_t>(elements), 0x34, m,
                                         0x0045afb0, 0x0045afe0);
    }
    self->Elements1b4 = elements;
    if (self->Count1b0 != 0) {
        uint32_t off = 0;
        uint32_t i = 0;
        do {
            gp4::thiscall_<0x0045afc0, void>(
                self->Elements1b4 + off,
                static_cast<int32_t>(reinterpret_cast<uintptr_t>(self)),
                static_cast<void*>(&self->Table1b8), static_cast<int32_t>(i));
            ++i;
            off += 0x34;
        } while (i < self->Count1b0);
    }
    self->Flag294 = 1;
    self->BitmaskCount1e8 = (self->Count1b0 + 0x1f) >> 5;
    self->Bitmask1e4 =
        static_cast<uint32_t*>(heapAlloc(getHeap(), 0, self->BitmaskCount1e8 * 4));
    self->FirstFree1fc = -1;
    if (self->Count1b0 != 0) {
        uint32_t off1bc = 0;
        uint32_t off1d0 = 0;
        uint32_t off1c4 = 0;
        uint32_t off1c8 = 0;
        uint32_t off1b8 = 0;
        uint32_t off1b4 = 0;
        uint32_t off1c0 = 0;
        uint32_t i = 0;
        do {
            float* const mtx =
                reinterpret_cast<float*>(self->MatrixRecs1c0 + off1c0 + 0xc);
            mtx[0] = 1.0f;
            mtx[1] = 0.0f;
            mtx[2] = 0.0f;
            mtx[3] = 0.0f;
            mtx[4] = 0.0f;
            mtx[5] = 1.0f;
            mtx[6] = 0.0f;
            mtx[7] = 0.0f;
            mtx[8] = 0.0f;
            mtx[9] = 0.0f;
            mtx[10] = 1.0f;
            mtx[11] = 0.0f;
            mtx[12] = 0.0f;
            mtx[13] = 0.0f;
            mtx[14] = 0.0f;
            mtx[15] = 1.0f;
            if (!Peek_00455200(c, parser, 0x18)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            c.ecx = reinterpret_cast<uint32_t>(parser);
            gp4::call_regs(0x0045a490, c);
            char* const name = reinterpret_cast<char*>(self->Names1d0 + off1d0);
            gp4::cdecl_<0x005dba30, char*>(name, reinterpret_cast<char*>(parser) + 0x12,
                                         0x40);
            name[0x3f] = 0;
            gp4::cdecl_<0x0046f430, void>(name);
            Commit_00455200(c, parser);
            uint32_t* const tri =
                reinterpret_cast<uint32_t*>(self->Triples1c4 + off1c4);
            if (!Peek_00455200(c, parser, 0x23)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            c.eax = tri[0] = gp4::thiscall_<0x0045a230, uint32_t>(parser);
            Commit_00455200(c, parser);
            if (!Peek_00455200(c, parser, 0x24)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            c.eax = tri[1] = gp4::thiscall_<0x0045a230, uint32_t>(parser);
            Commit_00455200(c, parser);
            if (!Peek_00455200(c, parser, 0x25)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            c.eax = tri[2] = gp4::thiscall_<0x0045a230, uint32_t>(parser);
            Commit_00455200(c, parser);
            if (!Peek_00455200(c, parser, 0x19)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            mtx[0] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[1] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[2] = gp4::thiscall_<0x0045a3f0, float>(parser);
            Commit_00455200(c, parser);
            if (!Peek_00455200(c, parser, 0x1a)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            mtx[4] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[5] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[6] = gp4::thiscall_<0x0045a3f0, float>(parser);
            Commit_00455200(c, parser);
            if (!Peek_00455200(c, parser, 0x1b)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            mtx[8] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[9] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[10] = gp4::thiscall_<0x0045a3f0, float>(parser);
            Commit_00455200(c, parser);
            if (!Peek_00455200(c, parser, 0x1c)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            mtx[12] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[13] = gp4::thiscall_<0x0045a3f0, float>(parser);
            mtx[14] = gp4::thiscall_<0x0045a3f0, float>(parser);
            Commit_00455200(c, parser);
            if (self->Version14 >= 5) {
                c.ecx = reinterpret_cast<uint32_t>(parser);
                gp4::call_regs(0x0045a330, c);
                if (c.eax == 0x38) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    float* const m2 =
                        reinterpret_cast<float*>(self->Names1d0 + off1d0 + 0x40);
                    m2[0] = 1.0f;
                    m2[1] = 0.0f;
                    m2[2] = 0.0f;
                    m2[3] = 0.0f;
                    m2[4] = 0.0f;
                    m2[5] = 1.0f;
                    m2[6] = 0.0f;
                    m2[7] = 0.0f;
                    m2[8] = 0.0f;
                    m2[9] = 0.0f;
                    m2[10] = 1.0f;
                    m2[11] = 0.0f;
                    m2[12] = gp4::thiscall_<0x0045a3f0, float>(parser);
                    m2[13] = gp4::thiscall_<0x0045a3f0, float>(parser);
                    m2[14] = gp4::thiscall_<0x0045a3f0, float>(parser);
                    m2[15] = 1.0f;
                    Commit_00455200(c, parser);
                    c.ecx = reinterpret_cast<uint32_t>(parser);
                    gp4::call_regs(0x0045a330, c);
                }
            } else {
                c.ecx = reinterpret_cast<uint32_t>(parser);
                gp4::call_regs(0x0045a330, c);
            }
            if (c.eax != 0x1f) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            float* const rb = reinterpret_cast<float*>(self->Records1bc + off1bc);
            rb[2] = gp4::thiscall_<0x0045a3f0, float>(parser);
            rb[3] = gp4::thiscall_<0x0045a3f0, float>(parser);
            rb[4] = gp4::thiscall_<0x0045a3f0, float>(parser);
            Commit_00455200(c, parser);
            if (!Peek_00455200(c, parser, 0x20)) {
                return Fail_00455200(c);
            }
            gp4::thiscall_<0x0045a1d0, void>(parser);
            rb[1] = gp4::thiscall_<0x0045a3f0, float>(parser);
            Commit_00455200(c, parser);
            if (self->Version14 >= 4) {
                if (!Peek_00455200(c, parser, 0x31)) {
                    return Fail_00455200(c);
                }
                gp4::thiscall_<0x0045a1d0, void>(parser);
                rb[5] = gp4::thiscall_<0x0045a3f0, float>(parser);
                rb[6] = gp4::thiscall_<0x0045a3f0, float>(parser);
                rb[7] = gp4::thiscall_<0x0045a3f0, float>(parser);
                rb[8] = gp4::thiscall_<0x0045a3f0, float>(parser);
                rb[9] = gp4::thiscall_<0x0045a3f0, float>(parser);
                rb[10] = gp4::thiscall_<0x0045a3f0, float>(parser);
                const float neg10 = -rb[10];
                rb[10] = -rb[7];
                rb[7] = neg10;
                Commit_00455200(c, parser);
            } else {
                rb[5] = 0.0f;
                rb[6] = 0.0f;
                rb[7] = 0.0f;
                rb[8] = 0.0f;
                rb[9] = 0.0f;
                rb[10] = 0.0f;
            }
            if (self->Version14 >= 3) {
                if (!Peek_00455200(c, parser, 0x30)) {
                    return Fail_00455200(c);
                }
                gp4::thiscall_<0x0045a1d0, void>(parser);
                uint8_t* const rec = self->Records1c8 + off1c8;
                c.eax = *reinterpret_cast<uint32_t*>(rec) =
                    gp4::thiscall_<0x0045a230, uint32_t>(parser);
                c.eax = *reinterpret_cast<uint32_t*>(rec + 4) =
                    gp4::thiscall_<0x0045a230, uint32_t>(parser);
                *reinterpret_cast<float*>(rec + 8) =
                    gp4::thiscall_<0x0045a3f0, float>(parser);
                Commit_00455200(c, parser);
            }
            // Save the cursor, look for the optional flags section; on a miss restore it.
            uint32_t* const pf08 = reinterpret_cast<uint32_t*>(
                reinterpret_cast<char*>(parser) + 8);
            uint32_t* const pf0c = reinterpret_cast<uint32_t*>(
                reinterpret_cast<char*>(parser) + 0xc);
            *pf0c = *pf08;
            c.ecx = reinterpret_cast<uint32_t>(parser);
            gp4::call_regs(0x0045a330, c);
            if (c.eax == 0x2c || c.eax == 0x2e) {
                gp4::thiscall_<0x0045a1d0, void>(parser);
                const uint8_t flags =
                    static_cast<uint8_t>(gp4::thiscall_<0x0045a230, uint32_t>(parser));
                const Element_00455200* const elem =
                    reinterpret_cast<const Element_00455200*>(self->Elements1b4 + off1b4);
                uint32_t* const slot =
                    reinterpret_cast<uint32_t*>(elem->Table08[0]) +
                    elem->Index0c * 5;
                if ((flags & 1) != 0) {
                    *slot |= 0x100;
                }
                if ((flags & 2) != 0) {
                    *slot |= 0x200;
                }
                if ((flags & 4) != 0) {
                    *slot |= 0x400;
                }
                if ((flags & 8) != 0) {
                    *slot |= 0x800;
                }
                if ((flags & 0x10) != 0) {
                    *slot &= 0xfffffff7u;
                }
                if ((flags & 0x20) != 0) {
                    *slot |= 0x20;
                }
                if ((flags & 0x40) != 0) {
                    *slot |= 0x1000;
                }
                uint32_t* const rec =
                    reinterpret_cast<uint32_t*>(self->Table1b8 + off1b8);
                if (self->Version14 >= 7) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    c.eax = rec[3] = gp4::thiscall_<0x0045a230, uint32_t>(parser);
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    c.eax = rec[2] = gp4::thiscall_<0x0045a230, uint32_t>(parser);
                } else {
                    rec[3] = 0;
                    rec[2] = 0;
                }
                Commit_00455200(c, parser);
            } else {
                *pf08 = *pf0c;
            }
            self->MatrixRecs1c0[off1c0 + 0x91] = 0;
            if (self->FirstFree1fc == -1 &&
                *reinterpret_cast<int32_t*>(self->Triples1c4 + off1c4) == -1) {
                self->FirstFree1fc = static_cast<int32_t>(i);
            }
            off1d0 += 0x88;
            off1c0 += 0x94;
            off1bc += 0x3c;
            off1c4 += 0xc;
            off1c8 += 0x10;
            off1b8 += 0x14;
            off1b4 += 0x34;
            ++i;
        } while (i < self->Count1b0);
    }
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    Commit_00455200(c, parser);
    return static_cast<int>((c.eax & 0xffffff00u) | 1u);
}
GP4_IMPL(0x00455200, MeshBin_ReadNodeTable, "thiscall(ptr[0x2a0]:{0x14:u32{=2,3,4,5,7,8}, 0x21c:ptr[0x60]:{8:ptr[0x1c0]:{0:u32{=0x11,0x22}, 4:u32{=0,1,2}, 8:u32{=0x18,0x10}, 0xc:u8{=0x22}, 0xd:u8{=0x41}, 0xe:u8{=0x42}, 0xf:u8{=0x22}, 0x10:u32{=0x23}, 0x14:u32{=0xffffffff,0,1}, 0x18:u32{=0x24}, 0x1c:u32{=0,1,5}, 0x20:u32{=0x25}, 0x24:u32{=0,1,5}, 0x28:u32{=0x19}, 0x2c*3/4:f32, 0x38:u32{=0x1a}, 0x3c*3/4:f32, 0x48:u32{=0x1b}, 0x4c*3/4:f32, 0x58:u32{=0x1c}, 0x5c*3/4:f32, 0x68:u32{=0x38,0x1f}, 0x6c*3/4:f32, 0x78:u32{=0x1f,0x20}, 0x7c:f32, 0x80:u32{=0x31,0x30,0x2c,0x2e,0xffffffff}, 0x84:u32{=0,1,5,59,0xffffffff}, 0x88:u32{=0x20}, 0x8c:u32{=0,1,5}, 0x90:u32{=0x31}, 0x94:u32{=0,1,5,59,0xffffffff}, 0x98:u32{=0xffffffff,0,1,5}, 0x9c:u32{=0x30,0xffffffff}, 0xa0:u32{=0,1,5}, 0xa4:u32{=0,1,5}, 0xa8:u32{=0,1,5}, 0xac:u32{=0x30}, 0xb0:u32, 0xb4:u32{=0xffffffff,0,1,5}, 0xb8:u32{=0xffffffff,0,1,5}, 0xbc:u32{=0x2c,0x2e,0xffffffff}, 0xc0:u32, 0xc4:u32{=0xffffffff,0,1,5}, 0xc8:u32{=0xffffffff,0,1,5}, 0xcc:u32{=0x18}, 0xd0:u8{=0x22}, 0xd1:u8{=0x41}, 0xd2:u8{=0x42}, 0xd3:u8{=0x22}, 0xd4:u32{=0x23}, 0xd8:u32{=0xffffffff,0,1}, 0xdc:u32{=0x24}, 0xe0:u32{=0,1,5}, 0xe4:u32{=0x25}, 0xe8:u32{=0,1,5}, 0xec:u32{=0x19}, 0xf0*3/4:f32, 0xfc:u32{=0x1a}, 0x100*3/4:f32, 0x10c:u32{=0x1b}, 0x110*3/4:f32, 0x11c:u32{=0x1c}, 0x120*3/4:f32, 0x12c:u32{=0x38}, 0x130*3/4:f32, 0x13c:u32{=0x1f}, 0x140*3/4:f32, 0x14c:u32{=0x20}, 0x150:f32, 0x154:u32{=0x31}, 0x158*6/4:f32, 0x170:u32{=0x30}, 0x174:u32{=0,1,5}, 0x178:u32{=0,1,5}, 0x17c:f32, 0x180:u32{=0x2c,0x2e,0xffffffff}, 0x184:u32, 0x188:u32{=0xffffffff,0,1,5}, 0x18c:u32{=0xffffffff,0,1,5}, 0x190*8/4:u32{=0xffffffff,0,1,5,59}}, 0x10:u8{=1}, 0x11:u8{=1}}}) -> i32")
