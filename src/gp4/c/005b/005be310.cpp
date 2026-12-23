#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005be310 {
    uint8_t Unknown00[0x84];
    float Value84;          // 0x84: f32, added before cd400/cfde0
    float Value88;          // 0x88: f32, added to the flag-block value
    float Value8c;          // 0x8c: f32, compared and multiplied
    float Value90;          // 0x90: f32, compared and subtracted from be2c0's result
    uint8_t Unknown94[0x138 - 0x94];
    void* Ptr138;           // 0x138: object for cc3c0 (and be2c0 reads it at +0x21480)
    uint8_t Unknown13c[0x150 - 0x13c];
    void* Ptr150;           // 0x150: this for cd400 (null-checked)
    uint8_t Unknown154[0x158 - 0x154];
    void* Ptr158;           // 0x158: this for cfde0 (null-checked)
    uint8_t Unknown15c[0x168 - 0x15c];
    float Value168;         // 0x168: f32, loop-1 compare bound and range check
    float Value16c;         // 0x16c: f32, range check
    uint8_t Unknown170[0x17c - 0x170];
    uint32_t Value17c;      // 0x17c: flag dword, bits 1/4/5 tested (provisional)
    uint8_t Unknown180[0x184 - 0x180];
    float Value184;         // 0x184: f32, multiplied in the loops
    uint8_t Unknown188[0x1bc - 0x188];
    float Value1bc;         // 0x1bc: f32, read by be2c0 through its contract
    uint8_t Unknown1c0[0x5d4 - 0x1c0];
    int32_t Index5d4;       // 0x5d4: nonzero gate and cd00's table index
    uint8_t Unknown5d8[0x5dc - 0x5d8];
    uint8_t Value5dc;       // 0x5dc: u8 passed as b7d0's second argument
};
#pragma pack(pop)

static void* as_ptr(int32_t v) { return reinterpret_cast<void*>(static_cast<uint32_t>(v)); }
static int32_t f32_bits(float f) { union U { float f; int32_t i; } u; u.f = f; return u.i; }

// FUNCTION: GP4 0x005be310
void __fastcall FUN_005be310(Unknown_005be310* self, void* /*edx*/, int32_t arg0) {
    using namespace gp4::x87;
    float A = 0.0f;   // local [L+0x10], narrowed f32 in memory
    float D = 0.0f;   // local [L+0x14], loop-1 carried value (narrowed in memory)
    float B = 0.0f;   // local [L+0x18], loop-3 accumulator
    float C = 0.0f;   // local [L+0x1c], never updated; read as 0.0f
    int32_t counter = 0;   // ebp

    if (self->Index5d4 == 0) return;                 // 5be31e je 5be618

    if ((arg0 & 0xff) != 0) {                        // 5be32b test al,al
        counter = -1;                                // 5be357 or ebp,-1
        D = 0.0f;                                    // 5be35a
        // range checks 5be34b..5be3ac (skip to 5be45a on any failure)
        if ((fcom(ext_f32(self->Value16c), ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x100) == 0
         && (fcom(ext_f32(self->Value16c), ext_f32(self->Value90)) & 0x4100) != 0
         && (fcom(ext_f32(self->Value168), ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x100) == 0
         && (fcom(ext_f32(self->Value168), ext_f32(self->Value8c)) & 0x4100) != 0) {
            // ---- first block 5be3b2..5be455 ----
            int32_t r1 = gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Index5d4);
            int32_t P = gp4::thiscall_<0x005cb4c0, int32_t>(as_ptr(r1));
            uint16_t* arr = reinterpret_cast<uint16_t*>(as_ptr(P));   // edi
            Ext carry = ext_f32(D);                  // first check loads D from memory (5be3c5)
            for (;;) {                               // loop check 5be3cb
                int ecx = (fcom(carry, ext_f32(self->Value168)) & 0x100) ? 1 : 0;
                uint16_t ax = *arr;                  // mov ax,[edi] 5be3e1
                if ((ecx & (ax != 0 ? 1 : 0)) == 0) break;   // 5be3ee je 5be432
                int32_t g1 = GP4_GLOBAL(int32_t, 0x009ed5b8);          // fild 5be3f0
                float f32g1 = narrow_f32(ext_i32(g1));                 // fstp to the arg slot
                // pushed arg: only the low 16 bits are observable (cc3c0 masks arg & 0xffff)
                float R = gp4::thiscall_<0x005cc3c0, float>(self->Ptr138, static_cast<int32_t>(ax));
                Ext t = ext_f32(f32g1) * ext_f32(GP4_GLOBAL(float, 0x005fa1b8));  // fld; fmul DAT
                arr += 1;                            // add edi,2
                counter += 1;                        // inc ebp
                Ext u = ext_f32(R) * t;              // fmulp st(1)
                u = u + (ext_i32(GP4_GLOBAL(int32_t, 0x009ed5c0)) / ext_f32(f32g1));  // fild; fdiv [argslot]; faddp st(1)
                u = u * ext_f32(self->Value184);     // fmul [esi+0x184]
                u = u + ext_f32(D);                  // fadd [esp+0x14] (narrowed D)
                D = narrow_f32(u);                   // fst [esp+0x14]
                carry = u;                           // st0 keeps the 80-bit value
            }
            if (*arr == 0) counter += 1;             // 5be432 cmp word[edi],0; inc ebp
            int32_t r2 = gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Index5d4);
            gp4::thiscall_<0x005cb7d0, void>(as_ptr(r2), counter, self->Value5dc);
        }
    }

    // ---- common path 5be45a..5be4d5 ----
    int32_t r3 = gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Index5d4);
    int32_t P2 = gp4::thiscall_<0x005cb4c0, int32_t>(as_ptr(r3));
    int32_t r4 = gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Index5d4);
    int32_t count = gp4::thiscall_<0x005cb680, int32_t>(as_ptr(r4));
    counter = 0;                                     // xor ebp,ebp 5be48e
    uint16_t* arr2 = reinterpret_cast<uint16_t*>(as_ptr(P2));   // edi = P2
    if (count > 0) {                                 // 5be490 test eax,eax; jle
        int32_t ebx = count;                         // mov ebx,eax
        counter = count;                             // mov ebp,eax
        for (;;) {                                   // loop 2: 5be498..5be4d5
            int32_t g1 = GP4_GLOBAL(int32_t, 0x009ed5b8);          // fild
            float f32g1 = narrow_f32(ext_i32(g1));                 // fstp [argslot]
            // pushed arg: low 16 bits = *arr2 (high bits unobservable)
            float R2 = gp4::thiscall_<0x005cc3c0, float>(self->Ptr138, static_cast<int32_t>(*arr2));
            Ext t2 = ext_f32(f32g1) * ext_f32(GP4_GLOBAL(float, 0x005fa1b8));
            arr2 += 1;                               // add edi,2
            ebx -= 1;                                // dec ebx
            Ext u2 = ext_f32(R2) * t2;               // fmulp st(1)
            u2 = u2 + (ext_i32(GP4_GLOBAL(int32_t, 0x009ed5c0)) / ext_f32(f32g1));
            u2 = u2 + ext_f32(A);                    // fadd [esp+0x10]
            A = narrow_f32(u2);                      // fstp [esp+0x10]
            if (ebx == 0) break;                     // jne 5be498
        }
    }

    // ---- flag-2 block 5be4d7..5be56e ----
    if (self->Value17c & 2) {                        // test byte ptr [esi+0x17c],2
        int32_t r5 = gp4::thiscall_<0x005bcd00, int32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Index5d4);
        int32_t m = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(as_ptr(r5)) + 0x1c);  // mov eax,[eax+0x1c]
        if (counter < m) {                           // cmp ebp,eax; jge 5be540
            int32_t ebx3 = m - counter;              // sub eax,ebp
            for (;;) {                               // loop 3: 5be501..5be53e
                int32_t g1 = GP4_GLOBAL(int32_t, 0x009ed5b8);          // fild
                float f32g1 = narrow_f32(ext_i32(g1));                 // fstp [argslot]
                float R3 = gp4::thiscall_<0x005cc3c0, float>(self->Ptr138, static_cast<int32_t>(*arr2));
                Ext t3 = ext_f32(f32g1) * ext_f32(GP4_GLOBAL(float, 0x005fa1b8));
                arr2 += 1;                           // add edi,2
                ebx3 -= 1;                           // dec ebx
                Ext u3 = ext_f32(R3) * t3;           // fmulp st(1)
                u3 = u3 + (ext_i32(GP4_GLOBAL(int32_t, 0x009ed5c0)) / ext_f32(f32g1));
                u3 = u3 + ext_f32(B);                // fadd [esp+0x18]
                B = narrow_f32(u3);                  // fstp [esp+0x18]
                if (ebx3 == 0) break;                // jne 5be501
            }
        }
        // 5be540..5be56e: A = ((Value8c*g4 - (A+B)*g4) + A) - g3/g1, all 80-bit
        Ext t4 = ext_f32(self->Value8c) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
        Ext t5 = (ext_f32(B) + ext_f32(A)) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
        t4 = t4 - t5;                                // fsubp st(1): st1 - st0
        t4 = t4 + ext_f32(A);                        // fadd [esp+0x10]
        t4 = t4 - (ext_i32(GP4_GLOBAL(int32_t, 0x009ed5c0)) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)));  // fild; fidiv; fsubp st(1)
        A = narrow_f32(t4);                          // fstp [esp+0x10]
    }

    // ---- flag block 5be572..5be5a7 (esp = L+0xc here) ----
    Ext X;
    if (self->Value17c & 0x20) {                     // test al,0x20
        gp4::Regs rb{};
        rb.ecx = reinterpret_cast<uint32_t>(self);
        rb.st_out = 1;
        gp4::call_regs(0x005be2c0, rb);              // be2c0(this=self) -> (st0, ecx)
        X = (ext_f32(self->Value90) - out_st(rb, 0)) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc));  // fsubr; fmul DAT
    } else if (self->Value17c & 0x10) {              // test al,0x10
        gp4::Regs rb{};
        rb.ecx = reinterpret_cast<uint32_t>(self);
        rb.st_out = 1;
        gp4::call_regs(0x005be2c0, rb);
        X = ext_f32(self->Value90) - out_st(rb, 0);  // fsubr [esi+0x90]
    } else {
        X = ext_f32(C);                              // fld [L+0x1c] (C = 0.0f)
    }

    // ---- final dispatch 5be5ab.. ----
    if (GP4_GLOBAL(uint8_t, 0x009ed5cd) != 0) {      // 5be5b2 je 5be5e8
        if (self->Ptr150 != nullptr) {               // 5be5bc je 5be616
            Ext s1 = X + ext_f32(self->Value88);     // fadd [esi+0x88]
            float arg2 = narrow_f32(s1);             // fstp [esp]
            Ext s2 = ext_f32(A) * ext_f32(self->Value184);  // fld A; fmul [esi+0x184]
            s2 = s2 + ext_f32(self->Value84);        // fadd [esi+0x84]
            float arg1 = narrow_f32(s2);             // fstp [esp]
            gp4::thiscall_<0x005cd400, int32_t>(self->Ptr150, f32_bits(arg1), f32_bits(arg2));
            return;                                  // 5be5e1..5be5e5
        }
        return;                                      // 5be616: fstp st(0) discards X
    } else {
        if (self->Ptr158 != nullptr) {               // 5be5f0 je 5be616
            Ext s1 = X + ext_f32(self->Value88);     // fadd [esi+0x88]
            float arg2 = narrow_f32(s1);             // fstp [esp]
            Ext s2 = ext_f32(A) + ext_f32(self->Value84);  // fld A; fadd [esi+0x84]
            float arg1 = narrow_f32(s2);             // fstp [esp]
            gp4::thiscall_<0x005cfde0, int32_t>(self->Ptr158, f32_bits(arg1), f32_bits(arg2));
            return;                                  // 5be60f..5be613
        }
        return;                                      // 5be616
    }
}
GP4_IMPL(0x005be310, FUN_005be310, "thiscall(ptr[0x5e4]:{0x84:f32[-1000..1000], 0x88:f32[-1000..1000], 0x8c:f32[-1000..1000], 0x90:f32[-1000..1000], 0x138:ptr[0x21490]:{0*4/2:i16[-1..3], 0x20000*4/0x14:f32[-1000..1000], 0x20004*4/0x14:f32[-1000..1000], 0x20008*4/0x14:f32[-1000..1000], 0x2000c*4/0x14:f32[-1000..1000], 0x20010*4/0x14:f32[-1000..1000], 0x21480:f32[-1000..1000]}, 0x150:nptr[0x100]:bytes, 0x158:nptr[0x1d90]:{0x1c:f32[-1000..1000], 0x20:f32[-1000..1000], 0x24*5/0x5e0:u32{=0x005fa138}, 0x15c*5/0x5e0:ptr[0x21490]:{0x21480:f32[-1000..1000]}, 0x1e0*5/0x5e0:f32[-1000..1000], 0x1d8c:f32[-1000..1000]}, 0x168:f32[-1000..1000], 0x16c:f32[-1000..1000], 0x17c:u32[0..0x3f], 0x184:f32[-1000..1000], 0x1bc:f32[-1000..1000], 0x5d4:i32[0..0x38], 0x5dc:u8{=0,1}}, i32{=0,1}) -> void; gfields={0x009ed5b8:i32[1..1000], 0x009ed5c0:i32[-1000..1000], 0x009ed5cd:u8{=0,1}, 0x00b471c4:ptr[0x100]:{0x10*0x39/4:ptr[0x30]:{0x1c:i32[-2..8], 0x20:i32[0..8], 0x24:ptr[0x40]:u16{0,1,2,3,0x41}}}}")
