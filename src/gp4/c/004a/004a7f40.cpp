#include <gp4/gp4.h>
#include <gp4/x87.h>

// R2 renderer: queue a textured 2D quad (two triangles, six vertex records of stride
// 0x1c: x at +0, y at +4, u at +0x14, v at +0x18) into the buffer at 0x00a5ec20.
// The source point (srcX0, srcY0) is first remapped through the region table at
// 0x0064ac10 (records of 7 ints: count, minX, minY, maxX, maxY, outX, outY; a zero
// count ends the search). The matched record's count - 1 (0 when none matched)
// selects an entry of the index table 0x00a5ec10; that entry picks a 0x4c-byte
// texture record inside the object at 0x00a5ec1c (element array pointer at +0x24),
// whose +0x18/+0x1c fields scale the source rect into UV space via DAT_005f0428.
// The original keeps the source rect in its argument slots on the caller's
// stack: a remap match rewrites all four in place (mov [esp+0x28..0x34], pre-
// pop) and the later FILDs re-read them; it also spills two x87 temporaries
// there: v1 into the arg1 slot (fst [esp+0x1c]) and (float)dstY1 into the arg5
// slot (fst [esp+0x2c]), read back for the last three vertex records. The
// stores go through noinline helpers so they are always emitted.
static __declspec(noinline) void gp4_store_src_rect(int32_t* a0, int32_t* a1,
                                                  int32_t* a2, int32_t* a3,
                                                  int32_t v0, int32_t v1,
                                                  int32_t v2, int32_t v3) {
    *a0 = v0;
    *a1 = v1;
    *a2 = v2;
    *a3 = v3;
}

static __declspec(noinline) void gp4_spill_arg_slots(float* arg1, float* arg5,
                                                   float v1, float vy1) {
    *arg1 = v1;
    *arg5 = vy1;
}

// FUNCTION: GP4 0x004a7f40
uint8_t __cdecl R2_QueueTexturedQuad(int srcX0, int srcY0, int srcX1, int srcY1,
                             int dstX0, int dstY0, int dstX1, int dstY1) {
    if (GP4_GLOBAL(uint32_t, 0x00a5ec1c) == 0)
        return 1;
    if (GP4_GLOBAL(uint32_t, 0x00a60668) >= 0x40)
        return 0;
    if (GP4_GLOBAL(int32_t, 0x00a60664) >= 0xf0)
        return 0;

    GP4_GLOBAL(uint8_t, 0x00a6066c) = 0;
    GP4_GLOBAL(uint8_t, 0x00a6066d) = 0;

    // The original keeps the source rect in its argument slots (caller-owned
    // stack): a remap match rewrites them in place and the later FILDs re-read
    // them; it also spills two float temporaries into the arg1/arg5 slots.
    int32_t* const argX0 = &srcX0;
    int32_t* const argY0 = &srcY0;
    int32_t* const argX1 = &srcX1;
    int32_t* const argY1 = &srcY1;

    int32_t sel = 0;
    if (GP4_GLOBAL(int32_t, 0x0064ac10) != 0) {
        int32_t* box = GP4_ARRAY(int32_t, 0x0064ac20);
        int32_t i = 0;
        for (;;) {
            if (srcX0 < box[-1] && srcY0 < box[0] && srcX0 >= box[-3] && srcY0 >= box[-2]) {
                if (i == 0) {
                    GP4_GLOBAL(uint8_t, 0x00a6066d) = 1;
                } else if (i == 1) {
                    GP4_GLOBAL(uint8_t, 0x00a6066c) = 1;
                }
                const int32_t relX = srcX0 - GP4_ARRAY(int32_t, 0x0064ac14)[i * 7];
                const int32_t relY = srcY0 - GP4_ARRAY(int32_t, 0x0064ac18)[i * 7];
                const int32_t outX = GP4_ARRAY(int32_t, 0x0064ac24)[i * 7];
                const int32_t outY = GP4_ARRAY(int32_t, 0x0064ac28)[i * 7];
                const int32_t newX1 = srcX1 + (outX - srcX0 + relX);
                const int32_t newY1 = srcY1 + (outY - srcY0 + relY);
                gp4_store_src_rect(argX0, argY0, argX1, argY1,
                                   outX + relX, outY + relY, newX1, newY1);
                sel = GP4_ARRAY(int32_t, 0x0064ac10)[i * 7] - 1;
                break;
            }
            const int32_t next = box[3];
            box += 7;
            ++i;
            if (next == 0)
                break;
        }
    }

    const uint32_t slot = GP4_GLOBAL(uint32_t, 0x00a60668);
    GP4_ARRAY(int32_t, 0x00a5eb10)[slot] = sel;

    const int32_t tex = GP4_ARRAY(int32_t, 0x00a5ec10)[sel];
    uint8_t* texRec = (tex == -1) ? (uint8_t*)0
        : GP4_FIELD(uint8_t*, GP4_GLOBAL(uint8_t*, 0x00a5ec1c), 0x24) + tex * 0x4c;
    const uint32_t texW = GP4_FIELD(uint32_t, texRec, 0x18);
    uint8_t* texRec2 = (tex == -1) ? (uint8_t*)0
        : GP4_FIELD(uint8_t*, GP4_GLOBAL(uint8_t*, 0x00a5ec1c), 0x24) + tex * 0x4c;
    const uint32_t texH = GP4_FIELD(uint32_t, texRec2, 0x1c);
    GP4_GLOBAL(uint32_t, 0x00a60668) = slot + 1;

    const float fw = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<int64_t>(texW)));
    const float fh = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<int64_t>(texH)));
    const float scaleU = gp4::x87::narrow_f32(
        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428)) / gp4::x87::ext_f32(fw));
    const float scaleV = gp4::x87::narrow_f32(
        gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428)) / gp4::x87::ext_f32(fh));

    const float u0 = gp4::x87::narrow_f32(gp4::x87::ext_i32(*argX0) * gp4::x87::ext_f32(scaleU));
    const float v0 = gp4::x87::narrow_f32(gp4::x87::ext_i32(*argY0) * gp4::x87::ext_f32(scaleV));
    const float u1 = gp4::x87::narrow_f32(gp4::x87::ext_i32(*argX1) * gp4::x87::ext_f32(scaleU));
    const float v1 = gp4::x87::narrow_f32(gp4::x87::ext_i32(*argY1) * gp4::x87::ext_f32(scaleV));

    const float vx0 = gp4::x87::narrow_f32(gp4::x87::ext_i32(dstX0));
    const float vy0 = gp4::x87::narrow_f32(gp4::x87::ext_i32(dstY0));
    const float vx1 = gp4::x87::narrow_f32(gp4::x87::ext_i32(dstX1));
    const float vy1 = gp4::x87::narrow_f32(gp4::x87::ext_i32(dstY1));

    // The original spills v1 into the arg1 slot and vy1 into the arg5 slot
    // (fst [esp+0x1c] / fst [esp+0x2c]) and reads them back for the last
    // three vertex records; route the same stores/loads through the slots so
    // the caller-owned stack ends up identical.
    gp4_spill_arg_slots(reinterpret_cast<float*>(argX0),
                        reinterpret_cast<float*>(&dstX0), v1, vy1);
    const float v1slot = *reinterpret_cast<float*>(argX0);
    const float vy1slot = *reinterpret_cast<float*>(&dstX0);

    const int32_t vi = GP4_GLOBAL(int32_t, 0x00a60664);
    GP4_ARRAY(float, 0x00a5ec20)[vi * 7] = vx0;
    GP4_ARRAY(float, 0x00a5ec24)[vi * 7] = vy0;
    GP4_ARRAY(float, 0x00a5ec34)[vi * 7] = u0;
    GP4_ARRAY(float, 0x00a5ec38)[vi * 7] = v0;
    GP4_ARRAY(float, 0x00a5ec20)[(vi + 1) * 7] = vx1;
    GP4_ARRAY(float, 0x00a5ec24)[(vi + 1) * 7] = vy0;
    GP4_ARRAY(float, 0x00a5ec34)[(vi + 1) * 7] = u1;
    GP4_ARRAY(float, 0x00a5ec38)[(vi + 1) * 7] = v0;
    GP4_ARRAY(float, 0x00a5ec20)[(vi + 2) * 7] = vx1;
    GP4_ARRAY(float, 0x00a5ec24)[(vi + 2) * 7] = vy1slot;
    GP4_ARRAY(float, 0x00a5ec34)[(vi + 2) * 7] = u1;
    GP4_ARRAY(float, 0x00a5ec38)[(vi + 2) * 7] = v1slot;
    GP4_ARRAY(float, 0x00a5ec20)[(vi + 3) * 7] = vx0;
    GP4_ARRAY(float, 0x00a5ec24)[(vi + 3) * 7] = vy0;
    GP4_ARRAY(float, 0x00a5ec34)[(vi + 3) * 7] = u0;
    GP4_ARRAY(float, 0x00a5ec38)[(vi + 3) * 7] = v0;
    GP4_ARRAY(float, 0x00a5ec20)[(vi + 4) * 7] = vx1;
    GP4_ARRAY(float, 0x00a5ec24)[(vi + 4) * 7] = vy1slot;
    GP4_ARRAY(float, 0x00a5ec34)[(vi + 4) * 7] = u1;
    GP4_ARRAY(float, 0x00a5ec38)[(vi + 4) * 7] = v1slot;
    GP4_ARRAY(float, 0x00a5ec20)[(vi + 5) * 7] = vx0;
    GP4_ARRAY(float, 0x00a5ec24)[(vi + 5) * 7] = vy1slot;
    GP4_ARRAY(float, 0x00a5ec34)[(vi + 5) * 7] = u0;
    GP4_ARRAY(float, 0x00a5ec38)[(vi + 5) * 7] = v1slot;
    GP4_GLOBAL(int32_t, 0x00a60664) = vi + 6;
    return 1;
}
GP4_IMPL(0x004a7f40, R2_QueueTexturedQuad,
         "cdecl(i32[-600..1400],i32[-600..1400],i32[-2048..2047],i32[-2048..2047],i32[-2048..2047],i32[-2048..2047],i32[-2048..2047],i32[-2048..2047]) -> u8; gfields={0x00a5ec1c:nptr[0x28]:{0x24:ptr[0x150]:{0x18*4/0x4c:u32[1..4096],0x1c*4/0x4c:u32[1..4096]}},0x00a60664:i32[0..0x120],0x00a60668:u32[0..0x48],0x0064ac10:u32{=0,1,2},0x0064ac14:i32[-500..200],0x0064ac18:i32[-500..200],0x0064ac1c:i32[100..1400],0x0064ac20:i32[100..1400],0x0064ac24:i32[-2000..2000],0x0064ac28:i32[-2000..2000],0x0064ac2c:u32{=0,1,2},0x0064ac30:i32[-500..200],0x0064ac34:i32[-500..200],0x0064ac38:i32[100..1400],0x0064ac3c:i32[100..1400],0x0064ac40:i32[-2000..2000],0x0064ac44:i32[-2000..2000],0x0064ac48:u32{=1,3},0x0064ac4c:i32[-800..300],0x0064ac50:i32[-800..300],0x0064ac54:i32[200..2400],0x0064ac58:i32[200..2400],0x0064ac5c:i32[-2000..2000],0x0064ac60:i32[-2000..2000],0x0064ac64:u32{=0},0x00a5ec10*3/4:i32[0..3]}")
