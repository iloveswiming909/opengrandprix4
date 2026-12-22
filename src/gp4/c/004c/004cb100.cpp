#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Object_004cb100 {
    uint8_t  Unknown00[0x20];
    uint32_t Value20;
    uint32_t Value24;
    float    Float28;
    float    Float2C;
    float    Float30;
    float    Float34;
    float    Float38;
    float    Float3C;
    uint16_t Word40;
    uint16_t Word42;
    uint16_t Word44;
    uint16_t Word46;
    uint16_t Word48;
    uint16_t Word4A;
    uint8_t  Byte4C;
    uint8_t  Unknown4D;
    uint8_t  Byte4E;
    uint8_t  Unknown4F;
    uint32_t Value50;
    uint8_t  Unknown54[4];
    uint32_t Value58;
    uint32_t Value5C;
    uint32_t Value60;
    uint32_t Value64;
    uint8_t  Order68[0x16];
    uint8_t  Count7E;
    uint8_t  Flag7F;
    uint8_t  Id80;
    uint8_t  Id81;
    uint8_t  Split82;
    uint8_t  Found83;
    uint8_t  Split84;
    uint8_t  Found85;
    uint8_t  Tail86;
    uint8_t  Tail87;
    uint16_t Word88;
    uint16_t Word8A;
    uint16_t Word8C;
    uint16_t Word8E;
    uint8_t  Byte90;
    uint8_t  Unknown91;
    uint8_t  Byte92;
    uint8_t  Byte93;
    uint16_t Word94;
    uint16_t Word96;
    uint8_t  Flag98;
    uint8_t  Flag99;
    uint8_t  Flag9A;
    uint8_t  Text9B[0x16];
};
#pragma pack(pop)

static gp4::Regs WithEsi(uintptr_t addr, uint32_t esi) {
    gp4::Regs r = {};
    r.esi = esi;
    gp4::call_regs(addr, r);
    return r;
}

// Standings snapshot: walks the car-order list at 0x66fe3c backwards and forwards from the
// selected car [0x679d30], collects the +0x202 id bytes into a 22-byte line split around the
// [0x853efc]/[0x853f00] cars, then fills the display record. The original's 22-byte merge
// buffer at [ebp-0x40] copies its unwritten tail too, so those bytes are the uninitialised
// stack fill - snapshot the same addresses before this frame's locals reuse them.
// FUNCTION: GP4 0x004cb100
int32_t __fastcall Hud_BuildCarOrderLine(Object_004cb100* self, void* /*edx*/) {
    uint8_t buf[0x16];
    {
        // buf is at [ebp-0x90]; the original's merge buffer is [ebp-0x40].
        const uint8_t* residue = buf + 0x50;
        for (int k = 0; k < 0x16; ++k) buf[k] = residue[k];
    }
    self->Word44 = GP4_GLOBAL(uint16_t, 0x00853f8c);
    self->Word46 = GP4_GLOBAL(uint16_t, 0x00853f90);
    self->Word48 = GP4_GLOBAL(uint16_t, 0x00853f98);
    self->Word4A = GP4_GLOBAL(uint16_t, 0x00853f9c);
    self->Word40 = GP4_GLOBAL(uint16_t, 0x00853ff8);
    self->Word42 = GP4_GLOBAL(uint16_t, 0x00853ffa);
    self->Value20 = GP4_GLOBAL(uint8_t, 0x00854013);
    self->Value24 = GP4_GLOBAL(uint8_t, 0x00854014);
    const gp4::x87::Ext s1 = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0828));
    const gp4::x87::Ext s2 = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0d74));
    self->Float28 = gp4::x87::narrow_f32(gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x00853f5c)) * s1 * s2);
    self->Float30 = gp4::x87::narrow_f32(gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x00853f68)) * s1 * s2);
    self->Float38 = gp4::x87::narrow_f32(gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x00853f74)) * s1 * s2);
    self->Float2C = gp4::x87::narrow_f32(gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x00853f60)) * s1 * s2);
    self->Float34 = gp4::x87::narrow_f32(gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x00853f6c)) * s1 * s2);
    self->Float3C = gp4::x87::narrow_f32(gp4::x87::ext_i32(GP4_GLOBAL(int32_t, 0x00853f78)) * s1 * s2);
    gp4::Regs r = {};
    r.eax = GP4_GLOBAL(uint32_t, 0x00853f8c);
    gp4::call_regs(0x0051adcd, r);
    const uint16_t w8c = static_cast<uint16_t>(r.eax);
    r = {};
    r.eax = GP4_GLOBAL(uint32_t, 0x00853f90);
    gp4::call_regs(0x0051adcd, r);
    self->Word8C = w8c;
    self->Word8E = static_cast<uint16_t>(r.eax);
    self->Byte4C = GP4_GLOBAL(uint8_t, 0x00a6c120);
    self->Value50 = GP4_GLOBAL(uint32_t, 0x00b1d404);
    self->Value64 = GP4_GLOBAL(uint8_t, 0x007ab020);
    self->Value58 = GP4_GLOBAL(uint32_t, 0x00b1d3fc);
    self->Value60 = GP4_GLOBAL(uint32_t, 0x00b1d408);
    self->Value5C = GP4_GLOBAL(uint32_t, 0x00b1d400);
    self->Byte4E = GP4_GLOBAL(uint8_t, 0x00b1d3e0);

    uint32_t id0 = 0;
    uint32_t id1 = 0xffffffffu;
    if (GP4_GLOBAL(uint32_t, 0x00853efc) != 0u) {
        id0 = WithEsi(0x0051adba, GP4_GLOBAL(uint32_t, 0x00853efc)).eax;
    }
    if (GP4_GLOBAL(uint32_t, 0x00853f00) != 0u) {
        id1 = WithEsi(0x0051adba, GP4_GLOBAL(uint32_t, 0x00853f00)).eax;
    }

    uint32_t list1[21];
    int count1 = 0;
    uint32_t node = GP4_GLOBAL(uint32_t, 0x00679d30);
    bool go = true;
    for (int i = 0; i < 0x15; ++i) {
        if (!go) break;
        const uint32_t prev = node;
        node = WithEsi(0x0051ad87, node).eax;
        uint32_t id = 0;
        go = false;
        if (node != 0u) {
            id = WithEsi(0x0051adba, node).eax;
            go = true;
        }
        if (prev == node) go = false;
        else if (go) list1[count1++] = id;
    }

    uint32_t list2[21];
    int count2 = 0;
    node = GP4_GLOBAL(uint32_t, 0x00679d30);
    go = true;
    for (int i = 0; i < 0x15; ++i) {
        if (!go) break;
        const uint32_t prev = node;
        node = WithEsi(0x0051ada1, node).eax;
        uint32_t id = 0;
        go = false;
        if (node != 0u) {
            id = WithEsi(0x0051adba, node).eax;
            go = true;
        }
        if (prev == node) go = false;
        else if (go) list2[count2++] = id;
    }

    int32_t found = 0;
    uint32_t edx = 0;
    if (count1 > 0) {
        int si = 0;
        for (;;) {
            const uint8_t b = static_cast<uint8_t>(list1[count1 - 1 - si]);
            buf[edx] = b;
            if (static_cast<int8_t>(b) == static_cast<int32_t>(id1)) found = static_cast<int32_t>(edx);
            ++edx;
            if (edx >= 0x15) break;
            ++si;
            if (si >= count1) break;
        }
    }
    if (GP4_GLOBAL(uint32_t, 0x00a53ad0) != 0u) buf[edx] = static_cast<uint8_t>(id1);
    else buf[edx] = static_cast<uint8_t>(id0);
    if (static_cast<int8_t>(buf[edx]) == static_cast<int32_t>(id1)) found = static_cast<int32_t>(edx);
    const uint32_t split = edx;
    ++edx;
    for (int ci = 0; ci < count2 && edx < 0x16; ++ci) {
        const uint8_t b = static_cast<uint8_t>(list2[ci]);
        buf[edx] = b;
        if (static_cast<int8_t>(b) == static_cast<int32_t>(id1)) found = static_cast<int32_t>(edx);
        ++edx;
    }

    self->Count7E = static_cast<uint8_t>(edx);
    for (int k = 0; k < 0x16; ++k) self->Order68[k] = buf[k];
    self->Byte92 = GP4_GLOBAL(uint8_t, 0x00a53ad0);
    self->Byte93 = GP4_GLOBAL(uint8_t, 0x0064594c);
    self->Id80 = static_cast<uint8_t>(id0);
    self->Tail86 = static_cast<uint8_t>(static_cast<uint8_t>(edx) - static_cast<uint8_t>(split) - 1u);
    self->Split82 = static_cast<uint8_t>(split);
    self->Split84 = static_cast<uint8_t>(split);
    self->Id81 = static_cast<uint8_t>(id1);
    self->Tail87 = static_cast<uint8_t>(static_cast<uint8_t>(edx) - static_cast<uint8_t>(found) - 1u);
    self->Found83 = static_cast<uint8_t>(found);
    self->Found85 = static_cast<uint8_t>(found);
    self->Byte90 = GP4_GLOBAL(uint8_t, 0x0086612c);
    self->Word94 = GP4_GLOBAL(uint16_t, 0x00868564);
    self->Word96 = GP4_GLOBAL(uint16_t, 0x00868566);

    uint32_t okA = 0;
    uint32_t okB = 0;
    r = WithEsi(0x0051ae01, GP4_GLOBAL(uint32_t, 0x00853efc));
    if ((r.eflags & gp4::CF) != 0u) okA = 1;
    if (GP4_GLOBAL(uint32_t, 0x00853f00) != 0u) {
        r = WithEsi(0x0051ae01, GP4_GLOBAL(uint32_t, 0x00853f00));
        if ((r.eflags & gp4::CF) != 0u) okB = 1;
    }
    self->Flag98 = static_cast<uint8_t>(okA);
    self->Flag99 = static_cast<uint8_t>(okB);
    r = {};
    gp4::call_regs(0x0051646c, r);
    self->Flag9A = (GP4_GLOBAL(uint32_t, 0x00a69878) == 1u) ? 1u : 0u;

    uint32_t segA = WithEsi(0x0051adc0, GP4_GLOBAL(uint32_t, 0x00853efc)).edx;
    uint32_t segB = 0;
    if (GP4_GLOBAL(uint32_t, 0x00853f00) != 0u) {
        segB = WithEsi(0x0051adc0, GP4_GLOBAL(uint32_t, 0x00853f00)).edx;
    }
    self->Word88 = static_cast<uint16_t>(segA);
    self->Word8A = static_cast<uint16_t>(segB);
    self->Flag7F = GP4_GLOBAL(uint8_t, 0x0066d0d9);
    const uint8_t* text = GP4_ARRAY(const uint8_t, 0x007c2a48);
    for (int k = 0; k < 0x16; ++k) self->Text9B[k] = text[k];
    if (GP4_GLOBAL(uint8_t, 0x0066d0d9) == 1u) GP4_GLOBAL(uint8_t, 0x0066d0d9) = 0;
    return static_cast<int32_t>(reinterpret_cast<uintptr_t>(self)) + 0xb1;
}
GP4_IMPL(0x004cb100, Hud_BuildCarOrderLine, "thiscall(ptr[0x100]:bytes) -> i32; globals=layout=list_0066fe3c+sign_00868582; gfields={0x00679d30:u32{=0x66fef0,0x67030c,0x670728,0x670b44,0x670f60,0x67137c,0x671798,0x671bb4,0x671fd0,0x6723ec,0x672808,0x672c24,0x673040,0x67345c,0x673878,0x673c94,0x6740b0,0x6744cc,0x6748e8,0x674d04,0x675120,0x67553c},0x00853efc:u32{=0x66fef0,0x67030c,0x670728,0x670b44,0x670f60,0x67137c,0x671798,0x671bb4,0x671fd0,0x6723ec,0x672808,0x672c24,0x673040,0x67345c,0x673878,0x673c94,0x6740b0,0x6744cc,0x6748e8,0x674d04,0x675120,0x67553c},0x00853f00:u32{=0,0x66fef0,0x67030c,0x670728,0x670b44,0x670f60,0x67137c,0x671798,0x671bb4,0x671fd0,0x6723ec,0x672808,0x672c24,0x673040,0x67345c,0x673878,0x673c94,0x6740b0,0x6744cc,0x6748e8,0x674d04,0x675120,0x67553c},0x00853f8c:u32[0..15],0x00853f90:u32[0..15],0x00a53ad0:u32{=0,1},0x0066d0d9:u8{=0,1,2},0x0066ff0c*22/0x41c:ptr[0x20]:bytes,0x006700f2*22/0x41c:u8{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21},0x0066ff7d*22/0x41c:u8,0x0066ff61*22/0x41c:u8,0x006700be*22/0x41c:u8,0x0066ff80*22/0x41c:i16,0x0066ffa0*22/0x41c:i16,0x0067015b*22/0x41c:u8,0x006f2f6c*16/4:ptr[0x20]:bytes}")
