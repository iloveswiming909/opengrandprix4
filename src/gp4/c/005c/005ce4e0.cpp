#include <gp4/gp4.h>
#include <gp4/types/Class_005fa6b0.h>

#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)
#define DAT_00b4761c GP4_GLOBAL(int32_t, 0x00b4761c)
#define DAT_00b47620 GP4_GLOBAL(uint8_t*, 0x00b47620)

static __forceinline void Read(void* dest, int32_t size, int32_t stream) {
    gp4::cdecl_<0x005c2890, void>(dest, size, 1, stream);  // Stream_ReadBuffer
}

// Loads the object (this, in ecx; one stack argument, the stream, popped by the callee) from the menu file
// stream; the fields present depend on g_nMenuGpm_FileVersion. The original has a C++ exception frame, so
// on return ecx holds the previous head of the exception chain (fs:[0]); a caller-visible register.
// FUNCTION: GP4 0x005ce4e0
void __cdecl FUN_005ce4e0(gp4::Regs* r, int32_t value) {
    Class_005fa6b0* self = reinterpret_cast<Class_005fa6b0*>(r->ecx);
    const int32_t stream = value;
    Read(&self->field_28, 4, stream);
    int32_t* field2c = &GP4_FIELD(int32_t, self, 0x2c);  // clamped to be non-negative
    Read(field2c, 4, stream);
    if (*field2c < 0) {
        *field2c = 0;
    }
    Read(&self->field_48, 4, stream);
    Read(&self->field_54[4], 4, stream);
    Read(&self->field_54[5], 4, stream);
    Read(&self->field_54[6], 4, stream);
    Read(&self->field_54[7], 4, stream);
    if (g_nMenuGpm_FileVersion >= 0x3ea) {
        Read(&self->field_54[0], 4, stream);
        Read(&self->field_54[1], 4, stream);
        Read(&self->field_54[2], 4, stream);
        Read(&self->field_54[3], 4, stream);
        if (g_nMenuGpm_FileVersion > 0x3f2) {
            for (int i = 0; i < 13; i++) {
                Read(&value, 4, stream);
                if (value != 0) {
                    void* item;
                    if (g_nMenuGpm_FileVersion < 0x444) {
                        item = gp4::cdecl_<0x00446a40, void*>(0x24);
                        if (item != nullptr) {
                            item = gp4::thiscall_<0x005c3a60, void*>(item);
                        }
                    } else {
                        item = DAT_00b47620 + DAT_00b4761c * 0x24;
                    }
                    self->field_9c[i] = reinterpret_cast<uint32_t>(item);
                    gp4::thiscall_<0x005c3bf0, void>(item, stream, value, self->field_28);
                    DAT_00b4761c++;
                } else {
                    self->field_9c[i] = 0;
                }
            }
        }
        if (g_nMenuGpm_FileVersion >= 0x3f6) {
            if (g_nMenuGpm_FileVersion >= 0x446) {
                for (int i = 0; i < 4; i++) {
                    Read(&value, 4, stream);
                    if (value != 0) {
                        void* list = gp4::cdecl_<0x00446a40, void*>(0x14);
                        if (list != nullptr) {
                            list = gp4::thiscall_<0x005d1da0, void*>(list, self->field_28);
                        }
                        self->field_d0[i] = list;
                        gp4::thiscall_<0x005d2050, void>(list, stream, value);  // MenuElement_InsertNode
                    } else {
                        self->field_d0[i] = nullptr;
                    }
                }
            } else if (g_nMenuGpm_FileVersion >= 0x41e) {
                for (int i = 0; i < 3; i++) {
                    Read(&value, 4, stream);
                    if (value != 0) {
                        void* list = gp4::cdecl_<0x00446a40, void*>(0x14);
                        if (list != nullptr) {
                            list = gp4::thiscall_<0x005d1da0, void*>(list, self->field_28);
                        }
                        self->field_d0[i] = list;
                        gp4::thiscall_<0x005d2050, void>(list, stream, value);
                    } else {
                        self->field_d0[i] = nullptr;
                    }
                }
            }
            if (g_nMenuGpm_FileVersion >= 0x3f7) {
                Read(&self->field_38, 4, stream);
                if (g_nMenuGpm_FileVersion >= 0x3fc) {
                    Read(&self->field_94, 4, stream);
                }
            }
            if (g_nMenuGpm_FileVersion >= 0x405) {
                Read(&self->field_14, 4, stream);
                Read(&self->field_18, 4, stream);
                Read(&self->field_1c, 4, stream);
                Read(&self->field_20, 4, stream);
                Read(&self->field_24, 4, stream);
            }
            if (g_nMenuGpm_FileVersion >= 0x41c) {
                Read(&self->field_34, 4, stream);
            }
            if (g_nMenuGpm_FileVersion >= 0x426) {
                Read(&self->field_98, 1, stream);
            }
            if (g_nMenuGpm_FileVersion >= 0x433) {
                Read(&self->field_50, 4, stream);
            }
        }
    }
    r->ecx = gp4::seh_head();
}
GP4_IMPL(0x005ce4e0, FUN_005ce4e0, "regs(ecx:ptr[0x100]:bytes, arg0:i32[0..3]) -> (ecx); pop=4; gfields={0x00b2ec24:i32{=0x3e9,0x3ea,0x3f2,0x3f3,0x3f5,0x3f6,0x3f7,0x3fc,0x405,0x41c,0x41d,0x41e,0x426,0x433,0x443,0x444,0x445,0x446,0x500}, 0x00b4771b*4/1:u8{=0,1}, 0x00b476b0*4/4:i32{=0x1000}, 0x00b476d0*4/4:i32{=0,4,8}, 0x00b47670*4/4:ptr[0x1000]:u8[0x80..0xff],0x00b4761c:i32[0..3], 0x00b47620:ptr[0x800]:{0:u8{=0}}, 0x00b47610:i32[0..2], 0x00b47614:ptr[0x2000]:{0:u8{=0}}}")
