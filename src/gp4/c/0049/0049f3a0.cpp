#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct DropPoint_0049f3a0 {
    float x;
    float y;
};
struct Droplet_0049f3a0 {
    float Interval;           // 0x00
    int32_t Size;             // 0x04
    uint32_t Count;           // 0x08
    uint32_t Head;            // 0x0c
    float Life;               // 0x10
    uint32_t State;           // 0x14
    DropPoint_0049f3a0 Trail[10]; // 0x18
    uint8_t Links[8];         // 0x68
};
struct DropletManager_0049f3a0 {
    uint32_t Unknown00;
    void* Engine;             // 0x04
    uint32_t Count;           // 0x08
    Droplet_0049f3a0* Drops;  // 0x0c
    uint8_t Active;           // 0x10
    uint8_t Unknown11[3];
    float Accumulator;        // 0x14
    int32_t NextFree;         // 0x18
    uint8_t Unknown1c[0x14];
    uint32_t Value30;         // 0x30
};
struct Viewport_0049f3a0 {
    uint32_t X;
    uint32_t Y;
    uint32_t Width;
    uint32_t Height;
    float MinZ;
    float MaxZ;
};
#pragma pack(pop)

#define G32(a) GP4_GLOBAL(float, a)
#define AccumLo GP4_GLOBAL(uint32_t, 0x00a565a0)
#define AccumHi GP4_GLOBAL(int32_t, 0x00a565a4)

static int Ftol(gp4::x87::Ext v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int)c.eax;
}

// Spawns rain drops on the screen and animates their trails.
// FUNCTION: GP4 0x0049f3a0
int __fastcall CDropletManager_SpawnAndAnimate(DropletManager_0049f3a0* self, void* /*edx*/, float frameTime,
                                              float interval, int64_t* ticks, uint32_t value, float vx0, float vy0,
                                              float vz0, float shiftX, float shiftY, int /*unused*/) {
    using namespace gp4::x87;

    if (GP4_ARRAY(uint8_t, 0x00a53aac)[GP4_GLOBAL(int32_t, 0x00a4df50)] != 0 &&
        GP4_GLOBAL(int32_t, 0x009fa978) != 0) {
        int r = gp4::thiscall_<0x004b06c0, int>(GP4_GLOBAL(void*, 0x00a519e8), 0);
        GP4_GLOBAL(uint8_t, 0x0064a7c0) = 1;
        if (r == 0) {
            GP4_GLOBAL(uint8_t, 0x0064a7c0) = 0;
        }
    } else {
        GP4_GLOBAL(uint8_t, 0x0064a7c0) = 0;
    }

    {
        Ext a = (ext_f32(G32(0x00a64e88)) * ext_f32(G32(0x005f0518)) + ext_f32(G32(0x005f06b4))) *
                ext_f32(frameTime);
        Ext b = ext_i64(*ticks) * ext_f32(G32(0x005f0880));
        Ext v = a * b * ext_f32(G32(0x005f04d8)) + ext_f32(self->Accumulator);
        self->Accumulator = narrow_f32(v);
        if ((fcom(v, ext_f32(G32(0x005f0420))) & 0x500) == 0x100) {
            self->Accumulator = 0.0f;
        }
    }

    {
        uint32_t lo = (uint32_t)*ticks;
        uint32_t sum = AccumLo + lo;
        uint32_t carry = sum < lo ? 1u : 0u;
        AccumLo = sum;
        AccumHi = (int32_t)((uint32_t)AccumHi + ((uint32_t*)ticks)[1] + carry);
    }
    GP4_GLOBAL(uint8_t, 0x00a565a8) = (uint8_t)(GP4_GLOBAL(uint8_t, 0x00a565a8) ^ 1);
    bool step = GP4_GLOBAL(uint8_t, 0x00a565a8) != 0;

    if ((fcom(ext_f32(self->Accumulator), ext_f32(interval)) & 0x4100) != 0 && !step) {
        return 0;
    }

    Viewport_0049f3a0 vp;
    self->Value30 = value;
    self->Active = 1;
    gp4::thiscall_<0x0044cb00, int>(self->Engine, &vp);

    float centreX;
    float centreY;
    double absShiftX;
    float widthF;
    float halfHeight;
    {
        Ext w = ext_i64((uint32_t)vp.Width);
        centreX = narrow_f32(ext_f32(G32(0x005f0424)) * w + ext_i32((int)vp.X));
        Ext h = ext_i64((uint32_t)vp.Height);
        centreY = narrow_f32(ext_f32(G32(0x005f0640)) * h + ext_i32((int)vp.Y));
        Ext ax = fabs(ext_f32(shiftX));
        absShiftX = narrow(ax);
        if ((fcom(ax, ext(GP4_GLOBAL(double, 0x005f0ac8))) & 0x4100) == 0) {
            centreX = narrow_f32(w * ext_f32(shiftX) * ext_f32(G32(0x005f0424)) + ext_f32(centreX));
        }
        if ((fcom(fabs(ext_f32(shiftY)), ext(GP4_GLOBAL(double, 0x005f0ac8))) & 0x4100) == 0) {
            centreY = narrow_f32(ext_f32(shiftY) * h * ext_f32(G32(0x005f06b4)) + ext_f32(centreY));
        }
        widthF = narrow_f32(w);
        halfHeight = narrow_f32(h * ext_f32(G32(0x005f0424)));
    }
    float rightEdge = centreX;
    float leftEdge = centreX;

    float speed;
    {
        Ext s = fsqrt(ext_f32(vz0) * ext_f32(vz0) + ext_f32(vy0) * ext_f32(vy0) +
                      ext_f32(vx0) * ext_f32(vx0)) *
                ext_f32(G32(0x005f08fc));
        speed = narrow_f32(s);
        if ((fcom(s, ext_f32(G32(0x005f06ac))) & 0x500) != 0x100) {
            speed = 2.0f;
        }
    }

    while ((fcom(ext_f32(self->Accumulator), ext_f32(interval)) & 0x4100) == 0) {
        self->Accumulator = narrow_f32(ext_f32(self->Accumulator) - ext_f32(interval));
        int index = self->NextFree;
        if (index == -1) {
            uint32_t count = self->Count;
            uint32_t left = count;
            bool found = false;
            if (left != 0) {
                Droplet_0049f3a0* drops = self->Drops;
                do {
                    uint32_t next = (uint32_t)(self->NextFree + 1) % count;
                    self->NextFree = (int32_t)next;
                    if ((fcom(ext_f32(drops[next].Life), ext_f32(G32(0x005f0420))) & 0x4400) == 0x4000) {
                        found = true;
                        index = (int)next;
                        break;
                    }
                } while (--left != 0);
            }
            if (!found || index == -1) {
                if (!found) {
                    self->NextFree = -1;
                }
                Ext limit = ext_f32(interval) * ext_f32(G32(0x005f065c));
                if ((fcom(ext_f32(self->Accumulator), limit) & 0x500) == 0x100) {
                    limit = ext_f32(self->Accumulator);
                }
                self->Accumulator = narrow_f32(limit);
                break;
            }
        }
        self->NextFree = -1;

        int r1 = gp4::cdecl_<0x005db0e7, int>();
        uint32_t offX = (uint32_t)Ftol((ext_i64((uint32_t)vp.Width) - ext_f32(G32(0x005f0ac4))) *
                                       (ext_i32(r1) * ext_f32(G32(0x005f04e0))));
        float posX = narrow_f32(ext_i64(offX) + ext_i32((int)vp.X) + ext_f32(G32(0x005f0a48)));
        int r2 = gp4::cdecl_<0x005db0e7, int>();
        uint32_t offY = (uint32_t)Ftol((ext_i64((uint32_t)vp.Height) - ext_f32(G32(0x005f0ac4))) *
                                       (ext_i32(r2) * ext_f32(G32(0x005f04e0))));
        Ext posY = ext_i64(offY) + ext_i32((int)vp.Y) + ext_f32(G32(0x005f0a48));

        self->Drops[index].Interval = interval;
        *(uint32_t*)&self->Drops[index].Life = 0x49f42400;
        self->Drops[index].Count = 1;
        self->Drops[index].Trail[0].x = posX;
        self->Drops[index].Trail[0].y = narrow_f32(posY);
        self->Drops[index].Head = 0;
        gp4::thiscall_<0x0049f300, int>(self, index, 0);

        int scale = (fcom(ext_f32(speed), ext_f32(G32(0x005f08f0))) & 0x500) == 0x100 ? 0x14 : 0xc;
        Ext w = ext_i64((uint32_t)vp.Width);
        int size = Ftol(ext_f32(G32(0x005f07b0)) * w * ext_f32(GP4_ARRAY(float, 0x0064a7c8)[index & 0x3f]) *
                        ext_i32(scale));
        float low = narrow_f32(ext_f32(G32(0x005f0ac0)) * w);
        float sizeF = narrow_f32(ext_i32(size));
        int timed = Ftol(ext_i32(size) * w * ext_f32(G32(0x005f0abc)) * ext_f32(interval));
        Ext pick = ext_i32(timed);
        Ext upper = (fcom(ext_f32(low), pick) & 0x4100) == 0 ? ext_f32(low) : pick;
        Ext result;
        if ((fcom(ext_f32(sizeF), upper) & 0x500) == 0x100) {
            result = ext_f32(sizeF);
        } else {
            result = (fcom(ext_f32(low), pick) & 0x4100) == 0 ? ext_f32(low) : pick;
        }
        self->Drops[index].Size = Ftol(result);
    }

    if (!step) {
        return 0;
    }
    if (AccumHi < 0) {
        return 0;
    }
    if (AccumHi <= 0 && AccumLo < 0x2710) {
        return 0;
    }

    float sideways = narrow_f32(ext_f32(G32(0x005f0428)) - ext(absShiftX));
    float tickF = 10000.0f;
    do {
        float spd = speed;
        {
            uint32_t lo = AccumLo;
            uint32_t sum = lo + 0xffffd8f0u;
            uint32_t carry = sum < lo ? 1u : 0u;
            int32_t hi = (int32_t)((uint32_t)AccumHi + 0xffffffffu + carry);
            AccumLo = sum;
            AccumHi = hi;
        }
        ((uint32_t*)ticks)[0] = 0x2710;
        ((uint32_t*)ticks)[1] = 0;
        Ext gain;
        if ((fcom(ext_f32(spd), ext_f32(G32(0x005f0428))) & 0x4100) == 0) {
            gain = ext_f32(spd);
            speed = narrow_f32((ext_f32(spd) - ext_f32(G32(0x005f0428))) * ext_f32(G32(0x005f0424)));
        } else {
            speed = 0.0f;
            centreY = narrow_f32(ext_f32(centreY) * ext_f32(G32(0x005f0420)));
            gain = ext_f32(G32(0x005f0420));
        }
        float stepX = narrow_f32(ext_i64((uint32_t)vp.Width) * ext_f32(tickF) * ext_f32(spd) *
                                 ext_f32(G32(0x005f0ab8)));
        float stepY = narrow_f32(ext_i64((uint32_t)vp.Height) * ext_f32(tickF) * ext_f32(G32(0x005f0ab8)) *
                                 ext_f32(sideways) * gain * ext_f32(G32(0x005f04d8)));

        for (uint32_t i = 0; i < self->Count; i++) {
            Droplet_0049f3a0* d = &self->Drops[i];
            if ((fcom(ext_f32(d->Life), ext_f32(G32(0x005f0420))) & 0x4400) == 0x4000) {
                continue;
            }
            {
                Ext t = ext_i64(*ticks);
                if ((fcom(t, ext_f32(d->Life)) & 0x4100) == 0) {
                    d->Life = 0.0f;
                    if (self->NextFree == -1) {
                        self->NextFree = (int32_t)i;
                    }
                    continue;
                }
                d->Life = narrow_f32(ext_f32(d->Life) - t);
            }
            d = &self->Drops[i];
            if (d->State < 3) {
                int q = Ftol(ext_f32(G32(0x005f0ab4)) - ext_f32(d->Life)) / 50000;
                if (q >= 3) {
                    int r = gp4::cdecl_<0x005db0e7, int>();
                    q = Ftol(ext_i32(r) * ext_f32(G32(0x005f04e0)) + ext_f32(G32(0x005f0570)));
                    if (q > 3) {
                        q = 3;
                    }
                }
                gp4::thiscall_<0x0049f300, int>(self, (int)i, q);
            } else {
                DropPoint_0049f3a0* p = &d->Trail[0] + (int)d->Head;
                Ext dx;
                if ((fcom(ext_f32(p->x), ext_f32(leftEdge)) & 0x500) == 0x100) {
                    dx = fchs((ext_f32(leftEdge) - ext_f32(p->x)) / (ext_f32(widthF) * ext_f32(G32(0x005f0424))));
                } else if ((fcom(ext_f32(p->x), ext_f32(rightEdge)) & 0x4100) == 0) {
                    dx = (ext_f32(p->x) - ext_f32(rightEdge)) / (ext_f32(widthF) * ext_f32(G32(0x005f0424)));
                } else {
                    dx = (ext_f32(p->x) - ext_f32(centreX)) / ext_f32(widthF);
                }
                float ey = narrow_f32((ext_f32(p->y) - ext_f32(centreY)) / ext_f32(halfHeight));
                if ((fcom(ext_f32(G32(0x005f0428)), dx) & 0x500) == 0x100) {
                    dx = ext_f32(G32(0x005f0428));
                }
                Ext half = ext_i32(d->Size) * ext_f32(G32(0x005f0424));
                float halfF = narrow_f32(half);
                Ext px = dx * half;
                Ext py = (fcom(ext_f32(G32(0x005f0428)), ext_f32(ey)) & 0x500) == 0x100
                             ? ext_f32(G32(0x005f0428))
                             : ext_f32(ey);
                Ext m = (ext_f32(G32(0x005f0ab4)) - ext_f32(d->Life)) * ext_f32(G32(0x005f0ab0)) *
                            ext_f32(G32(0x005f06dc)) +
                        ext_f32(G32(0x005f0428));
                float ox = narrow_f32(px * ext_f32(stepX) * m);
                float oy = narrow_f32(ext_f32(halfF) * py * ext_f32(stepY) * m);
                if ((fcom(fabs(ext_f32(oy)) + fabs(ext_f32(ox)), ext(GP4_GLOBAL(double, 0x005f0ac8))) & 0x4100) ==
                    0) {
                    gp4::thiscall_<0x0049f300, int>(self, (int)i, 3);
                    int r3 = gp4::cdecl_<0x005db0e7, int>();
                    {
                        Ext lim = ext_i64((uint32_t)vp.Width) * ext_f32(G32(0x005f0628));
                        if ((fcom(lim, ext_f32(ox)) & 0x500) != 0x100) {
                            lim = ext_f32(ox);
                        }
                        Ext sign = (r3 & 0x100) ? ext_f32(G32(0x005f06b0)) : ext_f32(G32(0x005f0428));
                        ox = narrow_f32(ext_i64((uint32_t)(r3 & 0xff)) * sign * lim * ext_f32(G32(0x005f07b0)) +
                                        ext_f32(ox));
                    }
                    int r4 = gp4::cdecl_<0x005db0e7, int>();
                    Ext lim = ext_i64((uint32_t)vp.Width) * ext_f32(G32(0x005f0628));
                    if ((fcom(lim, ext_f32(ox)) & 0x500) != 0x100) {
                        lim = ext_f32(ox);
                    }
                    Ext sign = (r4 & 0x100) ? ext_f32(G32(0x005f06b0)) : ext_f32(G32(0x005f0428));
                    Ext oyNew = lim * (ext_i64((uint32_t)(r4 & 0xff)) * sign) * ext_f32(G32(0x005f07b0)) +
                                ext_f32(oy);
                    uint32_t n = self->Drops[i].Count;
                    if (n < 10) {
                        Droplet_0049f3a0* e = &self->Drops[i];
                        DropPoint_0049f3a0* t = &e->Trail[0] + (int)n;
                        t->x = narrow_f32(ext_f32(ox) + ext_f32(t[-1].x));
                        e = &self->Drops[i];
                        t = &e->Trail[0] + (int)e->Count;
                        t->y = narrow_f32(oyNew + ext_f32(t[-1].y));
                        self->Drops[i].Head = self->Drops[i].Count;
                        self->Drops[i].Count++;
                    } else {
                        Droplet_0049f3a0* e = &self->Drops[i];
                        int cur = (int)e->Head;
                        int nx = (int)((uint32_t)cur + 1);
                        if (nx >= 10) {
                            nx = 0;
                        }
                        DropPoint_0049f3a0* t = &e->Trail[0];
                        t[nx].x = narrow_f32(ext_f32(ox) + ext_f32(t[cur].x));
                        e = &self->Drops[i];
                        cur = (int)e->Head;
                        e->Trail[nx].y = narrow_f32(oyNew + ext_f32((&e->Trail[0])[cur].y));
                        self->Drops[i].Head = (uint32_t)nx;
                    }
                }
            }
            d = &self->Drops[i];
            uint32_t x = vp.X;
            DropPoint_0049f3a0* p = &d->Trail[0] + (int)d->Head;
            bool outside = (fcom(ext_i64(x), ext_f32(p->x)) & 0x4100) == 0;
            if (!outside) {
                outside = (fcom(ext_i64((uint32_t)(x + vp.Width)), ext_f32(p->x)) & 0x500) == 0x100;
            }
            if (!outside) {
                outside = (fcom(ext_i64((uint32_t)(vp.Height + vp.Y)), ext_f32(p->y)) & 0x500) == 0x100;
            }
            if (!outside) {
                outside = (fcom(ext_i64((uint32_t)vp.Y), ext_f32(p->y)) & 0x4100) == 0;
            }
            if (outside) {
                d->Life = narrow_f32(ext_f32(d->Life) * ext_f32(G32(0x005f06b4)));
            }
        }
    } while (AccumHi > 0 || (AccumHi == 0 && AccumLo >= 0x2710));
    return 0;
}
GP4_IMPL(0x0049f3a0, CDropletManager_SpawnAndAnimate, "thiscall(ptr[0x200]:{4:ptr[0x40]:bytes, 8:u32{=0,1,2,4}, 0xc:ptr[0x1c0]:{0x4*4/0x70:i32[0..40], 0x8*4/0x70:u32{=0,1,5,10,12}, 0xc*4/0x70:u32{=0,3,9}, 0x10*4/0x70:f32{=0.0,5000.0,200000.0,400000.0}, 0x14*4/0x70:u32{=0,1,2,3}, 0x18*20/4:f32{=0.0,3.0,100.0,300.0,500.0,900.0}, 0x88*20/4:f32{=0.0,3.0,100.0,300.0,500.0,900.0}, 0xf8*20/4:f32{=0.0,3.0,100.0,300.0,500.0,900.0}, 0x168*20/4:f32{=0.0,3.0,100.0,300.0,500.0,900.0}}, 0x14:f32{=0.0,3.0,7.0}, 0x18:i32{=0xffffffff,0,1}, 0xa0*4/0x70:nptr[0x80]:bytes}, f32{=0.0,0.001,1.0}, f32{=1.0,2.5,10.0}, ptr[8]:{0:u32{=0,100,5000,15000,25000}}, i32, f32{=0.0,1.0,10.0,200.0}, f32{=0.0,1.0,50.0}, f32{=0.0,1.0,100.0}, f32{=0.0,0.5,-0.5}, f32{=0.0,0.25,-0.25}, i32) -> void; gfields={0x00a519e8:ptr[0x68]:{0x10:u32, 0x34:u32, 0x64:u32{=0,1,2,3,4}}, 0x009fa978:u32{=0,1}, 0x00a4df50:i32{=0,1}, 0x00a53aac:u8{=0,1}, 0x00a53aad:u8{=0,1}, 0x00a565a0:u32{=0,4000,9999,12000}, 0x00a565a4:u32{=0,0,0,0xffffffff}, 0x00a565a8:u8{=0,1}, 0x00a64e88:f32{=0.0,1.0,0.5}, 0x0064a7c8*64/4:f32{=0.5,1.0,2.0}}")
