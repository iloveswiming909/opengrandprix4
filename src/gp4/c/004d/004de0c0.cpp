#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct SceneGraph_004de0c0 {
    uint8_t Pad00[4];
    int32_t State04;
    int32_t* Ids08;
    float* Out0c;
    uint8_t Flag10;
    uint8_t Pad11[0x6f];
    int8_t TriCount80;
    int8_t PointCount81;
    uint8_t Pad82[2];
    uint8_t* AdjCount84;
    uint8_t** AdjLists88;
    float* Points8c;
    float* Tris90;
};
#pragma pack(pop)

#define DAT_00a539bc GP4_GLOBAL(uint8_t*, 0x00a539bc)
#define DAT_00a539c0 GP4_GLOBAL(void*, 0x00a539c0)
#define g_bCrewSys_TimeWentBackwards GP4_GLOBAL(uint8_t, 0x00a96a8c)

// Plans a walk path from (arg3, arg4) to (arg5, arg6) around the four-cornered obstacles in Tris90
// (0x004dedf0 is used as an edge-crossing test here). A free straight line gives the two end points.
// Otherwise both ends are added as points PointCount81 and PointCount81 + 1, linked to every graph point
// in sight (or to the nearest one within 500), and 0x004df540 searches the graph; the links are removed
// afterwards. The path goes to Ids08/Out0c (count in State04) and, unless the byte at [0x00a539bc] is
// set, to the replay as command 0x17. While time runs backwards the path comes from the crew record.
// The test spec gives every point its own x, because two linked points at the same place make the
// search reopen them without end.
// FUNCTION: GP4 0x004de0c0
int32_t __fastcall FUN_004de0c0(SceneGraph_004de0c0* self, void* /*edx*/, int32_t arg1, int32_t arg2,
                                float arg3, float arg4, float arg5, float arg6) {
    using namespace gp4::x87;
    const int8_t tc = self->TriCount80;
    const int8_t pc = self->PointCount81;
    uint8_t* cnt = self->AdjCount84;
    uint8_t** lists = self->AdjLists88;

    if (g_bCrewSys_TimeWentBackwards != 0) {
        // 004de0f2: time went backwards - copy a crew record payload into Out0c.
        uint8_t* base = *(uint8_t**)(DAT_00a539bc + 0x218);
        uint8_t* rec = *(uint8_t**)(base + (uint32_t)arg2 * 0xa0 + 0x9c);
        int32_t count = *(int32_t*)rec;
        self->State04 = count;
        int32_t* dst = (int32_t*)self->Out0c;
        int32_t* src = (int32_t*)(rec + 4);
        uint32_t n = (uint32_t)count * 2;
        for (uint32_t k = 0; k < n; k++) dst[k] = src[k];
        return 1;
    }

    // 004de158: scan the triangle records for one containing the query; stop at the first hit.
    int32_t i = 0;
    int32_t off = 0;
    bool flag = true;
    for (;;) {
        if (i >= (int32_t)tc) break;
        float* r = (float*)((uint8_t*)self->Tris90 + off);
        uint8_t hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, arg5, arg6, r[0], r[1], r[2], r[3]);
        if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, arg5, arg6, r[2], r[3], r[4], r[5]);
        if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, arg5, arg6, r[4], r[5], r[6], r[7]);
        if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, arg5, arg6, r[6], r[7], r[0], r[1]);
        if (hit) flag = false;
        i++;
        off += 0x20;
        if (!flag) break;
    }
    if (i >= (int32_t)tc && flag) {
        // 004de2ab: the query is in no triangle.
        self->State04 = 2;
        self->Ids08[0] = pc;
        self->Ids08[1] = pc;
        self->Out0c[0] = arg3;
        self->Out0c[1] = arg4;
        self->Out0c[2] = arg5;
        self->Out0c[3] = arg6;
        if (*DAT_00a539bc == 0) {
            int32_t rec[2];
            rec[0] = self->State04;
            rec[1] = (int32_t)(uintptr_t)self->Out0c;
            uint8_t buf[32];
            gp4::thiscall_<0x004dc340, int32_t>(DAT_00a539c0, arg2, 0x17, &rec[0], buf);
        }
        return 1;
    }

    // 004de25f: append the query as points at record index tc.
    float* pts = self->Points8c;
    pts[(int32_t)tc * 8 + 0] = arg3;
    pts[(int32_t)tc * 8 + 1] = arg4;
    pts[(int32_t)tc * 8 + 2] = arg5;
    pts[(int32_t)tc * 8 + 3] = arg6;

    if (pc <= 0) return 0;   // 004de29c -> 004de4f9 -> 004de568

    // 004de33c: link point pc to every point that no triangle contains (first query arg3,arg4).
    int32_t counter = 0;
    for (int32_t ebx = 0; ebx < (int32_t)pc; ebx++) {
        int32_t j = 0;
        int32_t off2 = 0;
        bool flag2 = true;
        for (;;) {
            if (j >= (int32_t)tc) break;
            float* r = (float*)((uint8_t*)self->Tris90 + off2);
            float* pt = self->Points8c + ebx * 2;
            uint8_t hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, pt[0], pt[1], r[0], r[1], r[2], r[3]);
            if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, pt[0], pt[1], r[2], r[3], r[4], r[5]);
            if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, pt[0], pt[1], r[4], r[5], r[6], r[7]);
            if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg3, arg4, pt[0], pt[1], r[6], r[7], r[0], r[1]);
            if (hit) flag2 = false;
            j++;
            off2 += 0x20;
            if (!flag2) break;
        }
        if (j >= (int32_t)tc && flag2) {
            *(uint8_t*)((uint8_t*)lists[pc] + (int8_t)cnt[pc]) = (uint8_t)ebx;
            cnt[pc]++;
            *(uint8_t*)((uint8_t*)lists[ebx] + (int8_t)cnt[ebx]) = (uint8_t)pc;
            cnt[ebx]++;
            counter++;
        }
    }
    if (counter == 0) {
        // 004de4f9: nearest existing point to (arg3,arg4); link it to pc.
        int32_t best = -1;
        float bestDist = 500.0f;
        for (int32_t k = 0; k < (int32_t)pc; k++) {
            float x = pts[k * 2];
            float y = pts[k * 2 + 1];
            Ext dx = ext_f32(x) - ext_f32(arg3);
            Ext dy = ext_f32(y) - ext_f32(arg4);
            Ext dist = fsqrt(dy * dy + dx * dx);
            uint16_t sw = fcom(dist, ext_f32(bestDist));
            if ((sw & 0x500) == 0x100) {   // dist < bestDist (C0 set, C2 clear)
                bestDist = narrow_f32(dist);
                best = k;
            }
        }
        if (best == -1) return 0;
        *(uint8_t*)((uint8_t*)lists[pc] + (int8_t)cnt[pc]) = (uint8_t)best;
        cnt[pc]++;
        *(uint8_t*)((uint8_t*)lists[best] + (int8_t)cnt[best]) = (uint8_t)pc;
        cnt[best]++;
    }

    // 004de5cc: same linking pass with the second query (arg5,arg6), anchored at pc+1.
    int32_t counter2 = 0;
    for (int32_t ebx = 0; ebx < (int32_t)pc; ebx++) {
        int32_t j = 0;
        int32_t off2 = 0;
        bool flag3 = true;
        for (;;) {
            if (j >= (int32_t)tc) break;
            float* r = (float*)((uint8_t*)self->Tris90 + off2);
            float* pt = self->Points8c + ebx * 2;
            uint8_t hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg5, arg6, pt[0], pt[1], r[0], r[1], r[2], r[3]);
            if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg5, arg6, pt[0], pt[1], r[2], r[3], r[4], r[5]);
            if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg5, arg6, pt[0], pt[1], r[4], r[5], r[6], r[7]);
            if (!hit) hit = gp4::stdcall_<0x004dedf0, uint8_t>(arg5, arg6, pt[0], pt[1], r[6], r[7], r[0], r[1]);
            if (hit) flag3 = false;
            j++;
            off2 += 0x20;
            if (!flag3) break;
        }
        if (j >= (int32_t)tc && flag3) {
            *(uint8_t*)((uint8_t*)lists[(int32_t)pc + 1] + (int8_t)cnt[(int32_t)pc + 1]) = (uint8_t)ebx;
            cnt[(int32_t)pc + 1]++;
            *(uint8_t*)((uint8_t*)lists[ebx] + (int8_t)cnt[ebx]) = (uint8_t)(pc + 1);
            cnt[ebx]++;
            counter2++;
        }
    }
    if (counter2 == 0) {
        // 004de77c: nearest existing point to (arg5,arg6); link it to pc+1.
        int32_t best = -1;
        float bestDist = 500.0f;
        for (int32_t k = 0; k < (int32_t)pc; k++) {
            float x = pts[k * 2];
            float y = pts[k * 2 + 1];
            Ext dx = ext_f32(x) - ext_f32(arg5);
            Ext dy = ext_f32(y) - ext_f32(arg6);
            Ext dist = fsqrt(dy * dy + dx * dx);
            uint16_t sw = fcom(dist, ext_f32(bestDist));
            if ((sw & 0x500) == 0x100) {
                bestDist = narrow_f32(dist);
                best = k;
            }
        }
        if (best == -1) return 0;
        *(uint8_t*)((uint8_t*)lists[(int32_t)pc + 1] + (int8_t)cnt[(int32_t)pc + 1]) = (uint8_t)best;
        cnt[(int32_t)pc + 1]++;
        *(uint8_t*)((uint8_t*)lists[best] + (int8_t)cnt[best]) = (uint8_t)(pc + 1);
        cnt[best]++;
    }

    // 004de83e: path search between points pc and pc+1 (todo callee, original code).
    int32_t ret = gp4::thiscall_<0x004df540, int32_t>(self, arg1, (int32_t)pc, (int32_t)pc + 1);
    bool flag4 = (uint8_t)ret != 0;

    // 004de866: drop trailing links to pc / pc+1 from every list.
    for (int32_t ecx = 0; ecx < (int32_t)pc; ecx++) {
        int32_t len = (int32_t)(int8_t)cnt[ecx];
        uint8_t* list = lists[ecx];
        int8_t e2 = (int8_t)list[len - 2];
        if ((int32_t)e2 == (int32_t)pc || (int32_t)e2 == (int32_t)pc + 1) cnt[ecx]--;
        int8_t e1 = (int8_t)list[len - 1];
        if ((int32_t)e1 == (int32_t)pc || (int32_t)e1 == (int32_t)pc + 1) cnt[ecx]--;
    }
    cnt[pc] = 0;
    cnt[(int32_t)pc + 1] = 0;

    if (flag4) {
        // 004de96a: the search found a path.
        if (*DAT_00a539bc == 0) {
            int32_t rec[2];
            rec[0] = self->State04;
            rec[1] = (int32_t)(uintptr_t)self->Out0c;
            uint8_t buf[32];
            gp4::thiscall_<0x004dc340, int32_t>(DAT_00a539c0, arg2, 0x17, &rec[0], buf);
        }
        self->Flag10 = 1;
        return 1;
    }
    // 004de8e9: no path.
    self->State04 = 2;
    self->Out0c[0] = arg3;
    self->Out0c[1] = arg4;
    self->Out0c[2] = arg5;
    self->Out0c[3] = arg6;
    self->Ids08[0] = 0;
    self->Ids08[1] = 0;
    if (*DAT_00a539bc == 0) {
        int32_t rec[2];
        rec[0] = self->State04;
        rec[1] = (int32_t)(uintptr_t)self->Out0c;
        uint8_t buf[32];
        gp4::thiscall_<0x004dc340, int32_t>(DAT_00a539c0, arg2, 0x17, &rec[0], buf);
    }
    return 0;
}
GP4_IMPL(0x004de0c0, FUN_004de0c0,
         "thiscall(ptr[0x100]:{0x04:i32[0..3], 0x08:ptr[0x80]:i32[0..15], 0x0c:ptr[0x100]:f32[-4..4], 0x10:u8{=0,1}, "
         "0x80:u8{=0,1,1,1,2}, 0x81:u8{=0,1,2,2,3,4,4,8}, "
         "0x84:ptr[0x10]:u8{=0,0,1,2,3}, "
         "0x88:ptr[0x28]:{0:ptr[0x28]+8:u8{=1,2,3}, 4:ptr[0x28]+8:u8{=0,2,3}, 8:ptr[0x28]+8:u8{=0,1,3}, "
         "0xc:ptr[0x28]+8:u8{=0,1,2}, 0x10:ptr[0x28]+8:u8{=1,5,6,7}, 0x14:ptr[0x28]+8:u8{=0,4,6,7}, "
         "0x18:ptr[0x28]+8:u8{=3,4,5,7}, 0x1c:ptr[0x28]+8:u8{=2,4,5,6}, 0x20:ptr[0x28]+8:u8{=0,5}, "
         "0x24:ptr[0x28]+8:u8{=1,4}}, "
         "0x8c:ptr[0x100]:{0:f32{=-1.125,-1.25,-8.125}, 4:f32[-5..-1], 8:f32{=1.125,1.25,8.125}, 0xc:f32[-5..-1], "
         "0x10:f32{=1.5,1.75,8.5}, 0x14:f32[1..5], 0x18:f32{=-1.5,-1.75,-8.5}, 0x1c:f32[1..5], "
         "0x20:f32{=-9.0,-9.5}, 0x24:f32[-5..5], 0x28:f32{=9.0,9.5}, 0x2c:f32[-5..5], "
         "0x30:f32{=10.0,10.5}, 0x34:f32[-5..5], 0x38:f32{=-10.0,-10.5}, 0x3c:f32[-5..5], "
         "0x40:f32{=-11.0,-11.5}, 0x44:f32[-5..5], 0x48:f32{=11.0,11.5}, 0x4c:f32[-5..5]}, "
         "0x90:ptr[0x80]:{0:f32{=-3.0,-2.5}, 4:f32{=-3.0,-2.75}, 8:f32{=3.0,2.5}, 0xc:f32{=-3.0,-2.75}, "
         "0x10:f32{=3.0,2.5}, 0x14:f32{=3.0,2.75}, 0x18:f32{=-3.0,-2.5}, 0x1c:f32{=3.0,2.75}, "
         "0x20:f32{=4.0,-5.0}, 0x24:f32{=-4.0}, 0x28:f32{=5.0,-4.0}, 0x2c:f32{=-4.0}, "
         "0x30:f32{=5.0,-4.0}, 0x34:f32{=4.0}, 0x38:f32{=4.0,-5.0}, 0x3c:f32{=4.0}}}, "
         "i32, i32[0..7], f32{=-20.5,-20.5,-499.0,-1000.5,0.25}, f32[-2..2], "
         "f32{=20.25,20.25,499.0,1000.5,0.5}, f32[-2..2]) -> i32; maxinsn=400000; wall=900; "
         "gfields={0x00a96a8c:u8{=0,0,0,0,0,0,0,1}, "
         "0x00a539bc:ptr[0x720]:{0:u8{=0,0,1}, 0x218:ptr[0x500]:{0x9c*8/0xa0:ptr[0x40]:{0:i32[0..3], 4*8/4:f32[-4..4]}}}, "
         "0x00a539c0:ptr[0x80]:{4:ptr[0x80]:{0x34:i32[0..3], 0x44:i32[1..4], 0x48:i32[1..4]}, 0xc:u32[0..3], "
         "0x34:i32[0..3], 0x44:ptr[0x2000]+0x880:{0*2048/4:u32[0..7]}, 0x5c:u8{=0,0,0,1}, "
         "0x60:ptr[0x200]:{0*128/4:u32[0..30], 4:u32{=0x100}}, 0x64:i32{=0,1,8}, 0x68:i32[0..9]}, "
         "0x00a96a84:u32[0..3], 0x00aa1b20:u32[1..3], 0x00aa1b24:u32[1..3], 0x00aa1b30:u32[1..3], 0x00aa1b34:u32[1..2], "
         "0x00aa1b38:u32[1..3], 0x00aa1b40:u32[1..16], 0x00aa1b44:u32[0..40], "
         "0x00a94c18:ptr[0x20]:{0:i32{=64}, 4:i32{=32}, 0xc:ptr[0x40]:u8{=0}, 0x10:ptr[0x800]:bytes}, "
         "0x00a94c1c:i32[0..3]}")
