#include <gp4/gp4.h>

const uint32_t kShareByName = 2;       // look for a loaded texture of the same name first
const uint32_t kScaleMask = 0x38;      // 1/2, 1/4, 1/8 size
const uint32_t kBumpMap = 0x400;
const uint32_t kUseDefault = 0x7fffffff;
const uint32_t kGrowBy = 0x800;

#pragma pack(push, 1)
struct TextureSlot_00450710 {
    uint32_t RefCount00;
    char* Name04;
    uint8_t Levels08;
    uint8_t Unknown09[3];
    uint32_t Format0c;
    uint32_t DepthFormat10;
    uint8_t Unknown14[0x10];
    uint32_t Usage24;
    uint32_t Flags28;
    uint32_t WantedWidth2c;
    uint32_t WantedHeight30;
    uint8_t Unknown34[4];
    void* Texture38;
    uint32_t Unknown3c;
    uint8_t Unknown40[0xc];
};
struct TextureManager_00450710 {
    uint8_t Unknown00[8];
    uint32_t Count08;
    uint8_t Unknown0c[0xc];
    uint32_t DefaultFlags18;
    uint8_t Unknown1c[8];
    TextureSlot_00450710* Slots24;
    uint8_t Unknown28[8];
    uint32_t FreeIndex30;              // slot freed last, -1: none
    uint8_t Unknown34[8];
    uint32_t Capacity3c;
    uint8_t Unknown40[0xb];
    char BaseDir4b[0x308];
    char Path353[0x104];
    char NamePrefix457[0x80];
    char Extension4d7[0x415];
    uint8_t DefaultLevels8ec;
    uint8_t Unknown8ed[3];
    uint32_t DefaultFormat8f0;
    uint32_t DefaultDepthFormat8f4;
};
#pragma pack(pop)
static_assert(sizeof(TextureSlot_00450710) == 0x4c, "slot stride");

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void* (__stdcall* HeapReAlloc_t)(void*, uint32_t, void*, uint32_t);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

static uint32_t TextLength(const char* text) {
    uint32_t length = 0;
    while (text[length] != 0) length++;
    return length;
}

static void CopyText(char* out, const char* text) {
    char ch;
    do {
        ch = *text++;
        *out++ = ch;
    } while (ch != 0);
}

static void AppendText(char* out, const char* text) { CopyText(out + TextLength(out), text); }

// Builds the full path in the manager: the base directory unless the name has a drive, then the prefix put
// before the file name and the forced extension.
static void BuildPath(TextureManager_00450710* self, const char* name, uint32_t flags) {
    char* path = self->Path353;
    if (name[1] == ':') {
        CopyText(path, name);
    } else {
        CopyText(path, self->BaseDir4b);
        if (name[0] == '.') {
            name += 2;                 // ".\"
        } else if (name[0] == '\\') {
            path[3] = 0;               // keeps the drive only
            name += 1;
        }
        AppendText(path, name);
    }

    const uint32_t prefixLength = TextLength(self->NamePrefix457);
    if (prefixLength != 0) {
        char* fileName = path;
        char* slash = gp4::cdecl_<0x005db7d0, char*>(path, '\\');
        while (slash != nullptr) {
            fileName = slash + 1;
            slash = gp4::cdecl_<0x005db7d0, char*>(fileName, '\\');
        }
        gp4::cdecl_<0x005db480, void*>(fileName + prefixLength, fileName, TextLength(fileName) + 1);
        for (uint32_t i = 0; i < prefixLength; i++) fileName[i] = self->NamePrefix457[i];
    }

    if (self->Extension4d7[0] != 0 && (flags & kBumpMap) == 0) {
        char* dot = gp4::cdecl_<0x005db3d0, char*>(path, '.');
        if (dot != nullptr) {
            CopyText(dot + 1, self->Extension4d7);
        } else {
            // "." and its terminator, copied as one word
            *reinterpret_cast<uint16_t*>(path + TextLength(path)) = GP4_GLOBAL(uint16_t, 0x0063ea7c);
            AppendText(path, self->Extension4d7);
        }
    }
}

static void GrowSlots(TextureManager_00450710* self) {
    const uint32_t oldCapacity = self->Capacity3c;
    self->Capacity3c = oldCapacity + kGrowBy;
    const uint32_t bytes = self->Capacity3c * sizeof(TextureSlot_00450710);
    void* slots;
    if (self->Slots24 == nullptr)
        slots = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes);
    else
        slots = GP4_IAT(HeapReAlloc_t, 0x005f029c)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Slots24, bytes);
    self->Slots24 = static_cast<TextureSlot_00450710*>(slots);
    uint8_t* raw = static_cast<uint8_t*>(slots);
    for (uint32_t i = oldCapacity * sizeof(TextureSlot_00450710); i < bytes; i++) raw[i] = 0;
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0063ea64));
}

// Returns the slot index of the texture `name` (null: an unnamed texture or render target). With kShareByName a
// slot in use under the same path (any case) only gains a reference. Otherwise a free slot, the slot freed last
// or a new one at the end is filled and its Direct3D resource created.
// The spec never has a null slot table (its first allocation is not exercised) and pins the back-buffer format
// inputs (format -2, the flag at +0x20): they are only handed on, and the model cannot lock such file textures.
// FUNCTION: GP4 0x00450710
int32_t __fastcall GetTextureIndex(TextureManager_00450710* self, void* /*edx*/, const char* name, uint32_t flags,
                                   uint32_t format, uint32_t depthFormat, uint32_t usage, uint32_t width,
                                   uint32_t height) {
    if (name != nullptr)
        BuildPath(self, name, flags);
    else
        flags &= ~kShareByName;

    uint32_t index = self->Count08;
    if ((flags & kShareByName) != 0) {
        for (uint32_t i = 0; i < self->Count08; i++) {
            TextureSlot_00450710* slot = &self->Slots24[i];
            if (slot->RefCount00 == 0) {
                if (index == self->Count08) index = i;
            } else if (slot->Name04 != nullptr &&
                       gp4::cdecl_<0x005dc930, int>(slot->Name04, self->Path353) == 0) {
                self->Slots24[i].RefCount00++;
                return static_cast<int32_t>(i);
            }
        }
    } else if (self->FreeIndex30 != 0xffffffffu) {
        index = self->FreeIndex30;
        self->FreeIndex30 = 0xffffffffu;
    }

    if (index == self->Count08) {
        if (self->Count08 >= self->Capacity3c) GrowSlots(self);
        self->Count08++;
    }
    if (index == self->FreeIndex30) self->FreeIndex30 = 0xffffffffu;

    TextureSlot_00450710* slot = &self->Slots24[index];
    uint32_t* words = reinterpret_cast<uint32_t*>(slot);
    for (int i = 0; i < 0x13; i++) words[i] = 0;

    if (name != nullptr) {
        if ((flags & kScaleMask) == 0) flags |= self->DefaultFlags18;
        const uint32_t size = TextLength(self->Path353) + 1;
        slot->Name04 = static_cast<char*>(
            GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size));
        CopyText(slot->Name04, self->Path353);
    } else {
        slot->Name04 = nullptr;
    }
    slot->Unknown3c = 0;
    slot->Texture38 = nullptr;
    slot->RefCount00 = 1;
    slot->Levels08 = self->DefaultLevels8ec == 0 ? 1 : self->DefaultLevels8ec;
    slot->Format0c = format == kUseDefault ? self->DefaultFormat8f0 : format;
    slot->DepthFormat10 = depthFormat == kUseDefault ? self->DefaultDepthFormat8f4 : depthFormat;
    slot->Usage24 = usage;
    slot->Flags28 = flags;
    slot->WantedWidth2c = width;
    slot->WantedHeight30 = height;
    gp4::thiscall_<0x0044f5f0, void>(self, index);
    return static_cast<int32_t>(index);
}
GP4_IMPL(0x00450710, GetTextureIndex,
         "thiscall(ptr[0x900]:{8:u32[0..7], 0x18:u32{=0,8,0x10,0x20}, 0x1c:u8{=0,1}, 0x1d:u8{=0,1}, 0x1e:u8{=0,1,8}, 0x1f:u8{=0,1}, 0x20:u8{=0}, 0x30:u32{=0xffffffff,0xffffffff,0,1,2,3,4,5,6,7}, 0x3c:u32{=1,3,0x1000}, "
         "0x4b:u8{=0x43,0x63}, 0x4c:u8{=0x3a}, 0x4d:u8{=0x5c}, 0x4e:u8{=0x44,0x64}, 0x457:u8{=0,0,0,0x50,0x70}, 0x4d7:u8{=0,0,0,0x54,0x74},0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "4:ptr[0x2ba0]:{0:u32{=0x005f04b8}, "
         "4:ptr[0x940]:{0x24:ptr[0x260]:{8*8/0x4c:u8{=0,1}, 0x28*8/0x4c:u32{=0}, 0x74:u32{=0x100}, 0x40*8/0x4c:ptr[16]:com=IDirect3DSurface8, "
         "0x44*8/0x4c:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005a8350}, 0x18:u32{=0x005a82b0}}}, 0x90:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005b73b0}, 0x24:u32{=0x005b73b0}, 0x28:u32{=0x005a82b0}}}, 0x48*8/0x4c:u32{=0xffffffff}}}, "
         "8:ptr[16]:com=IDirect3DDevice8, 0x1c*6/4:u32[0..640], 0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x534*8/4:u32{=0,1}, 0x554:u32{=2,3}, 0x559:u8{=0,1,2,8}, 0x55c*4/4:u32[0..4], 0x570:u32{=0xffffffff,0,1}, "
         "0x574*256/1:u8{=0xff,0xff,0xff,0,1,2}, 0x674*8/8:u32{=0,1,2}, 0x678*8/8:u8[0..255], 0xe74:u8[0..3], "
         "0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0x80}, 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*8/8:u32{=0,1,2}, 0x177c*8/8:u8[0..7], 0x177d*8/8:u8[0..31], 0x1f78:u8[0..3], "
         "0x1f7c*8/4:u32{=0,0x1000}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x14}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}, "
         "0x1fd8*16/4:f32{=0.0,1.0,-1.0,0.5}, 0x2018*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, "
         "0x2058:f32{=1.0,0.5}, 0x205c*4/4:f32{=0.0,0.25}, 0x206c:f32{=1.0,2.0}, 0x2070*4/4:f32{=0.0,0.25}, 0x2080:f32{=1.0,-1.0}, 0x2084:f32{=0.0}, 0x2088*3/4:f32{=0.0,3.0,-7.5}, 0x2094:f32{=1.0}, "
         "0x2098*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, 0x20d8:u8{=1,2}, 0x20e0*26/4:f32{=0.25,1.0,-2.0,3.5}, 0x24a4:u8{=0}, 0x24a8:u32{=0}, 0x24ac:u32{=0x400}, 0x24b0:ptr[0x1800]:bytes, 0x24b4:ptr[0x100]:bytes, "
         "0x24b8:u8{=0,1}, 0x24b9:u8{=1,1,0}, 0x24ba:u8{=0,1}, 0x24bc:u32{=0,1}, 0x24c0:u32{=0}}, "
         "0x24:ptr[0x260]:{*bytes, 0*8/0x4c:u32{=0,1,3}, 4*8/0x4c:nptr[0x10]:{0:u32{=0x445c3a43,0x645c3a63}, 4:u32{=0x41,0x61,0x42,0x5a}}}@heap}, "
         "nptr[0x20]:{0:u8{=0x41,0x61,0x41,0x2e,0x5c}, 1:u8{=0,0,0x3a,0x5c}, 2:u8{=0x42,0x62}}, "
         "u32{=0,2,2,2,2,4,0x40,0x80,0xc2,0x102,0x142,0x402,0x42,8,0x48,0x10}, "
         "u32{=0x15,0x16,0,0x7fffffff,0x7fffffff}, u32{=0x4b,0x50,0x7fffffff,0x7fffffff}, u32{=0}, u32{=0,16,32}, u32{=0,16,32}) -> i32; "
         "globals=layout=d3ddev_00b2e808; "
         "gfields={0x00a05c28:u32{=1}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a03608:u32{=3}, 0x00a03a1c:u32{=32}, 0x00a05c3c:u32{=0}, "
         "0x00a03a20:ptr[0x1100]:{0x80*32/0x88:u32{=0}, 0x84*32/0x88:u32{=0x52}, "
         "0x000:u32{=0x445c3a43}, 0x004:u32{=0x41}, "                              // C:\DA
         "0x088:u32{=0x505c3a43}, 0x08c:u32{=0x4144}, "                            // C:\PDA
         "0x110:u32{=0x445c3a43}, 0x114:u32{=0x542e41}, "                          // C:\DA.T
         "0x198:u32{=0x505c3a43}, 0x19c:u32{=0x542e4144}, "                        // C:\PDA.T
         "0x220:u32{=0x445c3a43}, 0x224:u32{=0x42}, "                              // C:\DB
         "0x2a8:u32{=0x505c3a43}, 0x2ac:u32{=0x4244}, "                            // C:\PDB
         "0x330:u32{=0x445c3a43}, 0x334:u32{=0x542e42}, "                          // C:\DB.T
         "0x3b8:u32{=0x505c3a43}, 0x3bc:u32{=0x542e4244}, "                        // C:\PDB.T
         "0x440:u32{=0x445c3a43}, 0x444:u32{=0x425c41}, "                          // C:\DA\B
         "0x4c8:u32{=0x445c3a43}, 0x4cc:u32{=0x42505c41}, "                        // C:\DA\PB
         "0x550:u32{=0x445c3a43}, 0x554:u32{=0x2e425c41}, 0x558:u32{=0x54}, "      // C:\DA\B.T
         "0x5d8:u32{=0x445c3a43}, 0x5dc:u32{=0x42505c41}, 0x5e0:u32{=0x542e}, "    // C:\DA\PB.T
         "0x660:u32{=0x5c3a43}, "                                                  // drive root
         "0x6e8:u32{=0x505c3a43}, "                                                // C:\P
         "0x770:u32{=0x2e5c3a43}, 0x774:u32{=0x54}, "                              // C:\.T
         "0x7f8:u32{=0x505c3a43}, 0x7fc:u32{=0x542e}, "                            // C:\P.T
         "0x880:u32{=0x5c5c3a43}, 0x884:u32{=0x42}, "                              // C:\\B
         "0x908:u32{=0x5c5c3a43}, 0x90c:u32{=0x4250}, "                            // C:\\PB
         "0x990:u32{=0x5c5c3a43}, 0x994:u32{=0x542e42}, "                          // C:\\B.T
         "0xa18:u32{=0x5c5c3a43}, 0xa1c:u32{=0x542e4250}, "                        // C:\\PB.T
         "0xaa0:u32{=0x423a41}, "                                                  // A:B
         "0xb28:u32{=0x423a4150}, "                                                // PA:B
         "0xbb0:u32{=0x2e423a41}, 0xbb4:u32{=0x54}, "                              // A:B.T
         "0xc38:u32{=0x423a4150}, 0xc3c:u32{=0x542e}, "                            // PA:B.T
         "0xcc0:u32{=0x423a2e}, "                                                  // .:B
         "0xd48:u32{=0x423a2e50}, "                                                // P.:B
         "0xdd0:u32{=0x542e}, "                                                    // .T
         "0xe58:u32{=0x542e50}, "                                                  // P.T
         "0xee0:u32{=0x423a5c}, "                                                  // \:B
         "0xf68:u32{=0x423a505c}, "                                                // \P:B
         "0xff0:u32{=0x2e423a5c}, 0xff4:u32{=0x54}, "                              // \:B.T
         "0x1078:u32{=0x423a505c}, 0x107c:u32{=0x542e}}, "                         // \P:B.T
         "0x00a03a18:ptr[0x40]:{0:ptr[0x400]:{0*256/4:u32, 0*6/0x56:u32{=0}, 4*6/0x56:u16{=0}, 6*6/0x56:u8{=2}, 7*6/0x56:u8{=0}, 8*6/0x56:u32{=0}, 0xc*6/0x56:u32{=0}, 0x10*6/0x56:u16{=4}, 0x12*6/0x56:u16{=4}, 0x14*6/0x56:u8{=32}, 0x15*6/0x56:u8{=8}}, "
         "4:u32{=0x380}, 0xc:u32{=0x108}, 0x10:u32{=0xffffffff}, 0x18:u32{=0x1000}}}; "
         "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode+IDirect3DDevice8::GetCreationParameters+IDirect3DDevice8::GetDirect3D+"
         "IDirect3DDevice8::CreateTexture+IDirect3DTexture8::GetSurfaceLevel+IDirect3DCubeTexture8::GetCubeMapSurface+"
         "IDirect3DSurface8::GetDesc+IDirect3DSurface8::LockRect+IDirect3DTexture8::GetLevelDesc+IDirect3DCubeTexture8::GetLevelDesc; maxinsn=64000000; wall=3600")
